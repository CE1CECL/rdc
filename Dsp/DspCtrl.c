#include "../rdcfb.h"

#include "DspCtrl.h"
#include "DspCmd.h"
#include "../MM/memory.h"

#include <linux/kernel.h> 
#include <linux/module.h> 
#include <linux/init.h> 
#include <linux/slab.h> 
#include <linux/unistd.h> 
#include <linux/sched.h> 
#include <linux/fs.h> 
#include <linux/file.h> 
#include <linux/mm.h> 
#include <asm/uaccess.h>
#include <linux/delay.h>

//mm_segment_t oldfs;

void initKernelEnv(void) 
{ 
    //oldfs = get_fs(); 
    //set_fs(KERNEL_DS); 
};

//
// DspInit
//
int DspInit(struct fb_info *info, u32 core, u32 type)
{
    int i;
    int iRet = 0;
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    LPDSP_CMD_BUF_INFO pDSPBufInfo = &par->dspbufCMDBufInfo;
	
    // init DSP buf
    par->ulStandardType = type;
    par->dwHWDLastBufID = HW_DECODER_IDLE;
    pDSPBufInfo->event_InPutBufWait = NULL;
    
    // interrupt multi slice handle
    pDSPBufInfo->dwFireSliceID = 0;
    pDSPBufInfo->dwDecodeSliceID = 0;
    par->dwLastPicFenceID = 1;
    par->debugflag = 1;
    par->debugcount = 0;
    par->pjOutCMDBuffer0 = NULL;
    par->pjOutCMDBuffer1 = NULL;
    par->pjOutCMDBuffer2 = NULL;
    par->pjOutCMDBuffer3 = NULL;
    par->pjOutCMDBuffer4 = NULL;
    par->pjOutCMDBuffer5 = NULL;

    for(i = 0; i < X86DSP_CORE_BUF; i++)
    {
        pDSPBufInfo->dwSliceDataBufSize[i] = 0;
        pDSPBufInfo->dwSliceDataBuf[i] = -1; 
        pDSPBufInfo->bInUsed[i] = false;
        pDSPBufInfo->bOutNeedFire[i] = false;
        pDSPBufInfo->dwOutputCMDQBufSize[i] = 0;
        pDSPBufInfo->dwOutputCMDQBuf[i] = -1;   
        pDSPBufInfo->dwPicFenceID[i] = 0;
    }

    //
    // For DSP SW Codec enable interrupt mode
    par->X86DSPInfo.bIsDSPINTEnable = true;
    par->ulNeedResetVDec = true;
    par->bFireVDASIC = true;
    par->dwUseDSP = true;
    par->dwHWDEINTRCount = 0;
    par->dwHWDEDPCCount = 0;
    par->dwDPCReEntry = 0;
    par->dwDPCReEntry2 = 0;
    par->dwUsedDSPNums = 2;
    par->dwWaitingPics = 0;

    // Enable Fake MMIO
    if (par->HWCAPS & ENG_CAPS_X86DSP_FAKEMMIO)
    {
        FakeDSPMMIO(info);
    }
    
    if (core & INIT_DSP_1)
        iRet |= X86DspInit(info, DSP1);

    if (core & INIT_DSP_2)
        iRet |= X86DspInit(info, DSP2);
    
    return iRet;
};

void vWaitX86DSPIdle(struct fb_info *info, int core)
{
    struct rdcfb_info *par;
    PX86DSP pX86DSP = NULL;
    PDSPCOMMON pDspCommon = NULL;
    u32 dwWaitCount = 100000;
    u32 *pdwWritePort, *pdwReadPort;

    par = (struct rdcfb_info *)info->par;
    pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    pDspCommon = (PDSPCOMMON)&(pX86DSP->DspCommon[core]);

    pdwWritePort = pDspCommon->pDSPRegCMDQWritePort;
    pdwReadPort = pDspCommon->pDSPRegCMDQReadPort;

    // The total delay time is about 3.6us * 10 * 100000 = 3600ms
    while((*(volatile u32*)pdwWritePort!=*(volatile u32*)pdwReadPort) &&
          (dwWaitCount))
    {
        DelayByIO(par, 10);
        dwWaitCount--;
    }

    if (!dwWaitCount)
        DETAILPRINT(KERN_ERR "DSP Decode is always busy!!\n");

}

void ResetX86DSP(struct fb_info *info, int core)
{
    struct rdcfb_info *par;
    PX86DSP pX86DSP = NULL;
    PDSPCOMMON pDspCommon = NULL;
    PDSPINFO pDspInfo = NULL;

    par = (struct rdcfb_info *)info->par;
    pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    pDspInfo = (PDSPINFO)&(pX86DSP->DspInfo[core]);
    pDspCommon = (PDSPCOMMON)&(pX86DSP->DspCommon[core]);

    pDspCommon[core].dwDSPReg_BootCode = (*(volatile u32*)pDspCommon[core].pDSPRegBootCode) & 0xFFFFFFFC;
    *pDspCommon[core].pDSPRegBootCode = pDspCommon[core].dwDSPReg_BootCode|X86DSP_RESET;
}

int X86DspInit(struct fb_info *info, int core)
{    
    char PathToCodec[256];
    u8 *pDSPSWCode;
    struct file *fpBootCode; // Handle to codec bin.
    struct rdcfb_info *par;
    u32 dwCount = 0;
    u32 dwRstCount = 0;
    PX86DSP pX86DSP = NULL;
    PDSPCOMMON pDspCommon = NULL;
    PDSPINFO pDspInfo = NULL;
    PDSPCMDQ pDspCMDQ = NULL;
    
    par = (struct rdcfb_info *)info->par;
    pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    pDspCommon = (PDSPCOMMON)&(pX86DSP->DspCommon[core]);
    pDspInfo = (PDSPINFO)&(pX86DSP->DspInfo[core]);
    pDspCMDQ = (PDSPCMDQ)&(pDspInfo->DspCMDQCtrl);
    
    ENTRYPRINT(KERN_ERR "X86DspInit(%d) : Enter function\n", core);

    DBPRINT(KERN_INFO "ulStandardType = %d\n", par->ulStandardType);    
    switch (par->ulStandardType)
    {
        case Codec_MPEG2:
            strcpy(PathToCodec, PATH_TO_MPEG2);
            break;

        case Codec_MPEG4:
            strcpy(PathToCodec, PATH_TO_MPEG4);
            break;

        case Codec_VC1:
            strcpy(PathToCodec, PATH_TO_VC1);
            break;

        case Codec_H264:
            strcpy(PathToCodec, PATH_TO_H264);
            break;

        case Codec_H264FF:
            // Set uncache region
            pDspCommon->dwDSPReg_UnCacheBase1 = par->ulDSPUnCacheAligned;
            *pDspCommon->pDSPRegUnCacheBase1 = (pDspCommon->dwDSPReg_UnCacheBase1 >> 10) | BIT31;
            pDspCommon->dwDSPReg_UnCacheSize1 = (BUFFER_SIZE_1K * 4) >> 10;
            *pDspCommon->pDSPRegUnCacheSize1 = pDspCommon->dwDSPReg_UnCacheSize1;

            if (par->chip == CHIP_M2014)
            {
                if (core == DSP1)
                    strcpy(PathToCodec, PATH_TO_H26436C1);
                else
                    strcpy(PathToCodec, PATH_TO_H26436C2);
            }
            else
                strcpy(PathToCodec, PATH_TO_H264FF);
            break;

        case Codec_MPEG2_FD:
            strcpy(PathToCodec, PATH_TO_MPEG2_FD);
            break;

        case Codec_VC1_FD:
            strcpy(PathToCodec, PATH_TO_VC1_FD);
            break;

        case Codec_H264FF_MultiCore:
            strcpy(PathToCodec, PATH_TO_H264FF_MultiCore);
            break;

        case Codec_VC1FF:
            strcpy(PathToCodec, PATH_TO_VC1FF);
            break;
    
        default:
            break;
    };

    *pDspCommon->pDSPRegPowerSaving = 0;

    // Reset DSP 0xA20
    pDspCommon->dwDSPReg_BootCode = (*(volatile u32 *)pDspCommon->pDSPRegBootCode) & 0xFFFFFFFC;
    *pDspCommon->pDSPRegBootCode = pDspCommon->dwDSPReg_BootCode|X86DSP_RESET;

    DelayByIO(par,10);
    
    // A00 ==0 mean reset done.
    while((((*(volatile u32*)pDspCommon->pDSPRegStatus1)&0xf) != 0))
    {
        DETAILPRINT(KERN_ERR "Wait DSP reset done...\n");
    }

    // Get and Remap DSP codec base address.
    pDSPSWCode = ioremap((u32)info->fix.smem_start + pDspInfo->dwSWCodecBase, pDspInfo->dwSWCodecSize);
    pDspCMDQ->pjDSPCMDQVirAddr = ioremap(pDspCMDQ->dwDSPCMDQPhysicalAddr, pDspCMDQ->dwCMDQSize);

    DBPRINT(KERN_INFO "pDSPSWCode = 0x%x, pjDSPCMDQVirAddr = 0x%x\n", (u32)pDSPSWCode, (u32)pDspCMDQ->pjDSPCMDQVirAddr );

    // Open dsp boot loader.
    // Load DSP SW Code into code Address
    initKernelEnv();
    fpBootCode = filp_open(PathToCodec, O_RDONLY, 0);
    if (fpBootCode == NULL)
    {
        DETAILPRINT("KERN_ERR Dsp1Init() : can't open boot loader image. %u\n", (u32)fpBootCode);
        return -1;
    };

    if (fpBootCode->f_op) 
    {
        kernel_read(fpBootCode, pDSPSWCode, pDspInfo->dwSWCodecSize, &fpBootCode->f_pos);//vfs_read(fpBootCode, pDSPSWCode, pDspInfo->dwSWCodecSize, &fpBootCode->f_pos);
    }

    filp_close(fpBootCode, NULL);
    //set_fs(oldfs);

    // Set DSP Remap Register
    pDspCommon->dwDSPReg_RemapCtrl = ((pDspInfo->dwSWCodecBase >> 20) << 4) | X86DSP_REMAP_2MB;
    *pDspCommon->pDSPRegReMap = pDspCommon->dwDSPReg_RemapCtrl;

    // Set total video memory size to DSP
    switch (par->ulVRAMSize)
    {
        case X86DSPMEMSIZE_64M:
            pDspCommon->dwDSPReg_FBSize = X86DSP_FB_64M;
            break;
        case X86DSPMEMSIZE_128M:
            pDspCommon->dwDSPReg_FBSize = X86DSP_FB_128M;
            break;
        case X86DSPMEMSIZE_256M:
            pDspCommon->dwDSPReg_FBSize = X86DSP_FB_256M;
            break;
        case X86DSPMEMSIZE_512M:
            pDspCommon->dwDSPReg_FBSize = X86DSP_FB_512M;
            break;
    };
    *pDspCommon->pDSPRegFBSize = pDspCommon->dwDSPReg_FBSize;
    
    // Set DSP SW Codec CMDQ Start & End Address
    pDspCommon->dwDSPReg_CMDQStart = pDspInfo->dwCMDQBase;
    pDspCommon->dwDSPReg_CMDQEnd = pDspCommon->dwDSPReg_CMDQStart + pDspInfo->dwCMDQSize;
    
    *pDspCommon->pDSPRegCMDQStart = ((pDspCommon->dwDSPReg_CMDQStart)>>3);
    *pDspCommon->pDSPRegCMDQEnd = ((pDspCommon->dwDSPReg_CMDQEnd)>>3)-1;

    // Clean all DSP registers (write port must be clean)
    *pDspCommon->pDSPRegCMDQWritePort = 0;
    pDspInfo->DspCMDQCtrl.dwSWWritePort = 0;
    pDspInfo->DspCMDQCtrl.dwFreeSize = pDspInfo->DspCMDQCtrl.dwCMDQSize;

    // Set SW Codec reg 0xA18, info DSP boot code wait for driver
    pDspCommon->dwDSPReg_SWCodec = (0x400 << 1);
    *pDspCommon->pDSPRegSWCodecBase = pDspCommon->dwDSPReg_SWCodec; 
    
    // Release DSP Reset signal (Set DSP Boot Register)
    pDspCommon->dwDSPReg_BootCode = (*(volatile u32 *)pDspCommon->pDSPRegBootCode) & 0xFFFFFFFC;
    *pDspCommon->pDSPRegBootCode = pDspCommon->dwDSPReg_BootCode | X86DSP_ACTIVE;

    // Set DSP SW Codec Register Bit[0] to 1
    pDspCommon->dwDSPReg_SWCodec = (0x400 << 1) | X86DSP_CODEC_START;
    *pDspCommon->pDSPRegSWCodecBase = pDspCommon->dwDSPReg_SWCodec;

    // some I/O delay
    DelayByIO(par, 1);

    // Wait DSP SW Codec Register Bit[0] to 0
    //dwDSPCodeStatus = *(volatile u32 *)pDspCommon->pDSPRegSWCodecBase;
    while ((*(volatile u32 *)pDspCommon->pDSPRegSWCodecBase) & X86DSP_CODEC_START)
    {
        // temp patch for R3500 real chip verify
        // when DSP, hang we will reset it again

        // delay
        //udelay(100);
        DelayByIO(par, 1);

        if (dwCount > 10000)
        {
            dwRstCount++;
            if(dwRstCount > 10)
            {
                // DSP Fail
                DETAILPRINT(KERN_ERR "DspInit fail DSP%d Hang", core);
                return 1;
            }

            // Release DSP Reset signal (Set DSP Boot Register)
            pDspCommon->dwDSPReg_BootCode = (*(volatile u32 *)pDspCommon->pDSPRegBootCode) & 0xFFFFFFFC;
            *pDspCommon->pDSPRegBootCode = pDspCommon->dwDSPReg_BootCode | X86DSP_RESET;
            
            // A00 ==0 mean reset done.
            while((((*(volatile u32 *)pDspCommon->pDSPRegStatus1)&0xf) != 0))
            {}
            // inport i/o delay
            //udelay(1000);
            GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);

            DETAILPRINT(KERN_ERR "DSP reset %d Time", dwRstCount);
            // Set SW Codec reg 0xA18, info DSP boot code wait for driver
            pDspCommon->dwDSPReg_SWCodec = (0x400 << 1);
            *pDspCommon->pDSPRegSWCodecBase = pDspCommon->dwDSPReg_SWCodec;

            *pDspCommon->pDSPRegCMDQStart = ((pDspCommon->dwDSPReg_CMDQStart)>>3);
            *pDspCommon->pDSPRegCMDQEnd = ((pDspCommon->dwDSPReg_CMDQEnd)>>3)-1;            

            // Active DSP, Enable Jtag  0xA20
            *pDspCommon->pDSPRegBootCode = pDspCommon->dwDSPReg_BootCode | X86DSP_ACTIVE; 
            // Set SW Codec reg 0xA18, info DSP can enter main()
            pDspCommon->dwDSPReg_SWCodec = (0x400 << 1) | X86DSP_CODEC_START;
            *pDspCommon->pDSPRegSWCodecBase = pDspCommon->dwDSPReg_SWCodec;  
            dwCount = 0;

            // Some I/O delay 
            DelayByIO(par, 1);
            
        };

        dwCount++;
        
    };

    DBPRINT(KERN_INFO "DSP init Done \n");    

    // DSP power saving control is still buggy. Disable it by default.
    *pDspCommon->pDSPRegPowerSaving = 0;

    // Free memory
    iounmap(pDSPSWCode);

    ENTRYPRINT(KERN_ERR "X86DspInit(%d) : Leave function\n", core);
    
    return 0;
};

//
// DspClose
//
int DspClose(struct fb_info *info, u32 core)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    PX86DSP pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    PDSPINFO pDspInfo = (PDSPINFO)&(pX86DSP->DspInfo[core]);
    PDSPCMDQ pDspCMDQ = (PDSPCMDQ)&(pDspInfo->DspCMDQCtrl);

    // Reset DSP for Multi run
    if (core == (INIT_DSP_1 | INIT_DSP_2))
    {
        vWaitX86DSPIdle(info, DSP1);
        vWaitX86DSPIdle(info, DSP2);
        ResetX86DSP(info, DSP1);
        ResetX86DSP(info, DSP2);
    }
    
    // Unmap frame buffer memory.
    if (pDspCMDQ->pjDSPCMDQVirAddr)
        iounmap(pDspCMDQ->pjDSPCMDQVirAddr);

    if (par->pjOutCMDBuffer0 != NULL)
    {
        iounmap(par->pjOutCMDBuffer0);
        par->pjOutCMDBuffer0 = NULL;
    }

    if (par->pjOutCMDBuffer1 != NULL)
    {
        iounmap(par->pjOutCMDBuffer1);
        par->pjOutCMDBuffer1 = NULL;
    }

    if (par->pjOutCMDBuffer2 != NULL)
    {
        iounmap(par->pjOutCMDBuffer2);
        par->pjOutCMDBuffer2 = NULL;
    }

    if (par->pjOutCMDBuffer3 != NULL)
    {
        iounmap(par->pjOutCMDBuffer3);
        par->pjOutCMDBuffer3 = NULL;
    }

    if (par->pjOutCMDBuffer4 != NULL)
    {
        iounmap(par->pjOutCMDBuffer4);
        par->pjOutCMDBuffer4 = NULL;
    }

    if (par->pjOutCMDBuffer5 != NULL)
    {
        iounmap(par->pjOutCMDBuffer5);
        par->pjOutCMDBuffer5 = NULL;
    }

    return 0;
};

//
// Reset Decoder CR (Command Regulator) setting
// includes CMDQ start & end address & threshold setting
void ResetDecoderCR(u32 index, struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    volatile u32 *pdwMMIOVirt = (u32*)(par->mmio_virt);
    u32 dwCMDQStatus = 0;
    u32 CheckingCount = 10000;
    u32 dwResetEngine = RESETDCCR;
    u32 dwCheckResetStatus = DCCRRESETDONE;    
    volatile u32 *pdwCMDQStartAddr = (u32 *)(pdwMMIOVirt + (DECODERCR_CMDQSTART >> 2));
    volatile u32 *pdwCMDQEndAddr = (u32 *)(pdwMMIOVirt + (DECODERCR_CMDQEND >> 2));
    volatile u32 *pdwCMDQControl = (u32 *)(pdwMMIOVirt + (DECODERCR_CONTROL >> 2));
    volatile u32 *pdwCMDQStatus = (u32 *)(pdwMMIOVirt + (DECODERCR_STATUS >> 2));
    LPDSP_CMD_BUF_INFO pDSPBufInfo = &par->dspbufCMDBufInfo;
    u32 dwCMDBufStart = pDSPBufInfo->dwOutputCMDQBuf[index];
    u32 dwCMDSize = pDSPBufInfo->dwOutputCMDQBufSize[index];

    mutex_lock(&(par->reset_lock));

    dwCMDQStatus = (*(volatile ULONG*)pdwCMDQStatus);
    while ((dwCMDQStatus & (DECODERCRBUSY | IDCTBUSY | MCBUSY | OVERLAPBUSY | ERRORCMD)) && CheckingCount)
    {
        dwCMDQStatus = (*(volatile ULONG*)pdwCMDQStatus);
        CheckingCount--;
        //TempByte = RDCgReadPortUchar((BYTE*)0x80);
    }    

    if (CheckingCount == 0)
    {
        DETAILPRINT(KERN_ERR "DE 0x%x\n",dwCMDQStatus);
        /*
        DETAILPRINT(KERN_ERR "CheckingCount == 0\n",j, pDSPBufInfo->bInUsed[j]);
        for (j = 0; j<6;j++)
            DETAILPRINT(KERN_ERR "pDSPBufInfo->bInUsed[%x]= %x  ,pDSPBufInfo->bOutNeedFire[%x]= %x",j, pDSPBufInfo->bInUsed[j], j, pDSPBufInfo->bOutNeedFire[j]);
        DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwHWDLastBufID= %x\n",pDSPBufInfo->dwHWDLastBufID);
        DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwFireSliceID= %x\n",pDSPBufInfo->dwFireSliceID);
        */
        // For checking, 
        // If want to check ASIC command correct, please enable this code statement
        //{_asm  int 3};
        dwResetEngine |= RESETMC | RESETIDCT;
        dwCheckResetStatus |= MCRESETDONE | IDCTRESETDONE;       
    }        

    // Rest decoder CR. 
    // While we reset decoder CR, HW will not reset IDCT & MC engine automatically.
    // It is only for decoder CR engine reset.
    *pdwCMDQControl   = (ENABLEDCCR | dwResetEngine);

    // Wait HW reset done
    do
    {
        dwCMDQStatus = (*(volatile u32*)pdwCMDQStatus);
    }while(!(dwCMDQStatus & dwCheckResetStatus));
    
    // Update Decoder CR ctrl register setting
    // Set Enable bit, Threshold value, CMDQ mode
    *pdwCMDQControl   = (DCCRTHRESHOLD | ENABLEDCCR);        

    // Upate Decoder CR buffer start & end offset
    // The data before offset 0x10 of the DSP output buffer is not CMD for decoder
    // So we have skip them.
    *pdwCMDQStartAddr = (dwCMDBufStart + 0x10);
    *pdwCMDQEndAddr   = (dwCMDBufStart + 0x10 + (dwCMDSize));

    mutex_unlock(&(par->reset_lock));
    
}

void FakeDSPMMIO(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    PX86DSP pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    PDSPCOMMON pDSP1Common = (PDSPCOMMON)&(pX86DSP->DspCommon[X86DSP_CORE_1]);
    PDSPCOMMON pDSP2Common = (PDSPCOMMON)&(pX86DSP->DspCommon[X86DSP_CORE_2]);
    PDSPINFO pDsp1Info = (PDSPINFO)&(pX86DSP->DspInfo[X86DSP_CORE_1]);
    PDSPINFO pDsp2Info = (PDSPINFO)&(pX86DSP->DspInfo[X86DSP_CORE_2]);        

    // To clean DSP fake MMIO region
    memset((void*)par->dwFakeDSPMMIOVirt, 0, X86DSPCMDQSIZE_1M);

    // Use Displ V-sync interrupt to check DSP status.
    // so, we use this flag to notify interrupt service routine.
    par->dwUseDSP = 1;

    pDSP1Common->pDSPRegStatus1       = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_STATUS1 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQStart     = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQSTART + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQEnd       = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQEND + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQWritePort = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQWPORT + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQReadPort  = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQRPORT + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegSWCodecBase   = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_SWCODEC + X86DSPREG_DSP0_BASE);

    pDsp1Info->dwDSStatus1     = (u32)pDSP1Common->pDSPRegStatus1;
    pDsp1Info->dwCMDQStartAddr = (u32)pDSP1Common->pDSPRegCMDQStart;
    pDsp1Info->dwCMDQEndAddr   = (u32)pDSP1Common->pDSPRegCMDQEnd;
    pDsp1Info->dwCMDQWritePort = (u32)pDSP1Common->pDSPRegCMDQWritePort;
    pDsp1Info->dwCMDQReadPort  = (u32)pDSP1Common->pDSPRegCMDQReadPort;

    // Switch some registers to Fake DSP MMIO registers
    pDSP2Common->pDSPRegStatus1       = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_STATUS1 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQStart     = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQSTART + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQEnd       = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQEND + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQWritePort = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQWPORT + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQReadPort  = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_CMDQRPORT + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegSWCodecBase   = (u32 *)(par->dwFakeDSPMMIOVirt + X86DSPREG_SWCODEC + X86DSPREG_DSP1_BASE);

    pDsp2Info->dwDSStatus1     = (u32)pDSP2Common->pDSPRegStatus1;
    pDsp2Info->dwCMDQStartAddr = (u32)pDSP2Common->pDSPRegCMDQStart;
    pDsp2Info->dwCMDQEndAddr   = (u32)pDSP2Common->pDSPRegCMDQEnd;
    pDsp2Info->dwCMDQWritePort = (u32)pDSP2Common->pDSPRegCMDQWritePort;
    pDsp2Info->dwCMDQReadPort  = (u32)pDSP2Common->pDSPRegCMDQReadPort;
        
}

u8 GetIndexReg(u16 jPort, u8 index)
{
    u8 val;
    do 
    {
        outb(index, jPort);
        val = inb(jPort+1);
    } while (0);
    return (val);
}

void DelayByIO(struct rdcfb_info *par, ULONG dwCounter)
{
    while(dwCounter)
    {
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);
        GetIndexReg (par->usrio+COLOR_CRTC_INDEX, 0x80);

        dwCounter--;
    }
}

void ResetASICDecoder(struct rdcfb_info *par)
{
    volatile u32 *pdwMMIOVirt = (u32*)(par->mmio_virt);
    u32 dwDCCRStatus = 0;
    volatile u32 *pdwCMDQControl = (u32 *)(pdwMMIOVirt + (DECODERCR_CONTROL >> 2));
    volatile u32 *pdwCMDQStatus = (u32 *)(pdwMMIOVirt + (DECODERCR_STATUS >> 2));
        
    // Reset Decoder CR, IDCT & MC engine
    *pdwCMDQControl   = (ENABLEDCCR | RESETDCCR | RESETIDCT | RESETMC);   

    // Wait HW reset done
    do
    {
        dwDCCRStatus = (*(volatile u32*)pdwCMDQStatus);
    }while(!(dwDCCRStatus & (DCCRRESETDONE|IDCTRESETDONE|MCRESETDONE)));
    
    // Update Decoder CR ctrl register setting
    // Set Enable bit, Threshold value, CMDQ mode
    *pdwCMDQControl   = (DCCRTHRESHOLD | ENABLEDCCR);     
}

//
// VPOSTOverlayInit
//
int VPOSTOverlayInit(struct fb_info *info)
{   
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    // Initial on erery init.
    par->dwVPOSTCtl = 0;
    par->dwVidCtl = 0;

    // Default setting
    par->dwVPOSTCtl |= VPS_STREAM_NV12;

    par->dwVPOSTCtl |= (VPS_ENABLE  | VPS_TRIPLE_BUFFER | VPS_SRC_SW | VPS_SRC_SW_FLIP | VPS_END_FRAME_STATUS );
    //par->dwVidCtl |=   (VDPS_STREAM_YUY2 | VDPS_ENABLE | VDPS_HW_FLIP | VDPS_DISP_REQ_EXPIRE | VDPS_DISP_PRE_FETCH | VDPS_DISP1 );
    par->dwVidCtl |=   (VDPS_STREAM_YUY2  | VDPS_HW_FLIP | VDPS_DISP_REQ_EXPIRE | VDPS_DISP_PRE_FETCH | VDPS_DISP1 );

    // vpost 
    // Initial setting
    writel(0, VP_H_SCALE);
    writel(0, VP_V_SCALE);

    // Turn off vpost advance setting
    writel(0, VP_CSC_CTL);
    writel(0, VP_ROTATION_CTL);

    // fixed output
    writel(OVERLAYBASE0, VP_DEST_FB0);
    writel(OVERLAYBASE1, VP_DEST_FB1);
    writel(OVERLAYBASE2, VP_DEST_FB2);

    // overlay     
    // Initial fixed setting
    writel(par->dwVidCtl, VDP_CTL);    
    writel(VDPS_FIFO_THRESHOLD, VDP_FIFO_THRESHOLD);
    
    writel(0x0, VDP_START_OFFSET);
    writel(0x0, VDP_SRC_DISP_COUNT_ON_SCR);    

    // Turn off overlay advance setting
    writel(0, VDP_FIRST_COLORKEY);
    writel(0, VDP_SECOND_COLORKEY);
    
    writel(0, VDP_COLOR_ENHANCE_CTL1);
    writel(0, VDP_COLOR_ENHANCE_CTL2);
    writel(0, VDP_COLOR_ENHANCE_CTL3);
    writel(0, VDP_COLOR_ENHANCE_CTL4);

    writel(0, VDP_CHROMA_KEY_LOW);
    writel(0, VDP_CHROMA_KEY_UPPER);
    
    writel(0, VDP_ZOOM_CTL);

    // fixed input
    writel(OVERLAYBASE0, VDP_FB0);
    writel(OVERLAYBASE1, VDP_FB1);
    writel(OVERLAYBASE2, VDP_FB2);
    
    // fire overlay
    writel(VDPS_FIRE, VDP_REG_UPDATE_MOD_SELECT);

    // update vpost-overlay by setting
    par->bupdateoverlayfirst = true;
    par->bupdateoverlaysizepos = false;

    return 0;
}


//
// VPOSTOverlayUpdate
//
int VPOSTOverlayUpdate(struct fb_info *info,VIDEOINFO *vinfo)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    double dbXfactor=1, dbYfactor=1;
    u32 dwCalWidth = 0, dwCalHeight = 0;
    u32 dwTmp;

    // Update vpost overlay 
    if(par->bupdateoverlayfirst)
    {
        // vpost   
        // Initial vpost zoom out factor
        par->dwVPOST_H_Scale = 0;
        par->dwVPOST_V_Scale = 0;
        writel(par->dwVPOST_H_Scale, VP_H_SCALE);
        writel(par->dwVPOST_V_Scale, VP_V_SCALE);
        
        par->dwVPOSTVideoSize = ((vinfo->width-1)<<16)|(vinfo->height-1);
        writel(par->dwVPOSTVideoSize, VP_VIDEO_SIZE);
        
        par->dwVPOSTDstPitch = (((vinfo->width)<<16)|(vinfo->width)<<1);
        writel(par->dwVPOSTDstPitch, VP_DEST_STRIDE);
        
        par->dwVPOSTSrcPitch = (vinfo->width) | VPS_FLIP_CTL_10;
        writel(par->dwVPOSTSrcPitch, VP_SRC_BUF_STRIDE);

        // overlay         
        // Initial overlay zoom in factor
        par->dwzoomCtl = 0;
        writel(par->dwzoomCtl, VDP_ZOOM_CTL);        
        
        par->dwFetch = (((vinfo->width+1)<<1)+0x7)>>3; 
        writel(par->dwFetch, VDP_FETCH_COUNT);

        par->dwWinEndXY = ((vinfo->width-1)<<16)|(vinfo->height-1);
        writel(0x0, VDP_START_LOCATION);
        writel(par->dwWinEndXY, VDP_END_LOCATION);

        par->dwVDisplayCount = ((((u32)(vinfo->height/dbYfactor)-1)<<16) & 0xFFFF0000)|
                               (((u32)(vinfo->width/dbXfactor)-1) & 0x0000FFFF);
        
        writel(par->dwVDisplayCount, VDP_SRC_DISP_COUNT_ON_SCR);

        writel(vinfo->width << 1, VDP_FB_STRIDE);
        
        par->bupdateoverlayfirst = false;
    }

    // Update vpost overlay size pos
    if(par->bupdateoverlaysizepos)
    {
        // Reset display end.
        par->dwWinEndXY = 0;

        // Record cal culation width & height.
        dwCalWidth  = vinfo->width;
        dwCalHeight = vinfo->height;

        DBPRINT(KERN_INFO "Ori video width  = %d \n", (u32)vinfo->width);        
        DBPRINT(KERN_INFO "Ori video height = %d \n", (u32)vinfo->height);

        // Update overlay scaling up or VPOST scaling down for width
        if(par->dwscreenwidth > dwCalWidth)
        {    
            DBPRINT(KERN_INFO "Overlay H scaling up. \n");

            par->dwzoomCtl |=((u32)((((dwCalWidth)<<12)/(par->dwscreenwidth))&0x0FFF)
                                         <<16)|VDPS_H_ZOOM|VDPS_H_INTERPOLATION;
            
            DBPRINT(KERN_INFO "dwzoomCtl = 0x%x \n", (u32)par->dwzoomCtl);

            par->dwWinEndXY |= (par->dwscreenwidth-1)<<16;
        }
        else if(par->dwscreenwidth < dwCalWidth)
        {
            // vpost            
            DBPRINT(KERN_INFO "VPOST H scaling down. \n");

            // Overlay don't support Zoom out, we have to use VPOST do it.
            dbXfactor = ((double)dwCalWidth/(double)(par->dwscreenwidth));
            
            // VPOST handle, calc width zoom factor
            par->dwVPOST_H_Scale = VPS_SCALE_ENABLE | VPS_SCALE_DOWN;
            
            if ( (dwTmp = dwCalWidth/par->dwscreenwidth) < 0x10 )
                par->dwVPOST_H_Scale |= ((dwCalWidth<<12)/par->dwscreenwidth);          
            else
                par->dwVPOST_H_Scale |= 0x0000FFFF;

            DBPRINT(KERN_INFO "dwVPOST_H_Scale = 0x%x \n", (u32)par->dwVPOST_H_Scale);
            
            // re cal overlay fetch count
            par->dwFetch = ((((par->dwscreenwidth+1)<<1)+0x7)>>3);            
            writel(par->dwFetch, VDP_FETCH_COUNT);

            par->dwWinEndXY |= (par->dwscreenwidth-1)<<16;
        }
        else
        {
            // H none            
            DBPRINT(KERN_INFO "H scaling none. \n");
        
            par->dwWinEndXY |= (dwCalWidth-1)<<16;
        }
        
        // Update scaling up or down for height
        if(par->dwscreenheight > dwCalHeight)
        {    
            DBPRINT(KERN_INFO "Overlay V scaling up. \n");
            
            par->dwzoomCtl |=(u32)((((dwCalHeight)<<12)/(par->dwscreenheight))&0x0FFF)
                                         |VDPS_V_ZOOM|VDPS_V_INTERPOLATION; 

            DBPRINT(KERN_INFO "dwzoomCtl = 0x%x \n", (u32)par->dwzoomCtl);
            
            par->dwWinEndXY |= (par->dwscreenheight-1);
        }
        else if(par->dwscreenheight < dwCalHeight)
        {
            // vpost            
            DBPRINT(KERN_INFO "VPOST V scaling down. \n");

            // Overlay don't support Zoom out, we have to use VPOST do it.
            dbYfactor = ((double)dwCalHeight/(double)(par->dwscreenheight));
            
            // VPOST handle, calc height zoom factor
            par->dwVPOST_V_Scale = VPS_SCALE_ENABLE | VPS_SCALE_DOWN;
            
            if ( (dwTmp = dwCalHeight/par->dwscreenheight) < 0x10 )
                par->dwVPOST_V_Scale |= ((dwCalHeight<<12)/par->dwscreenheight);          
            else
                par->dwVPOST_V_Scale |= 0x0000FFFF;

            DBPRINT(KERN_INFO "dwVPOST_V_Scale = 0x%x \n", (u32)par->dwVPOST_V_Scale);
            
            par->dwWinEndXY |= (par->dwscreenheight-1);
        }
        else
        {
            // V none            
            DBPRINT(KERN_INFO "V scaling none. \n");
        
            par->dwWinEndXY |= (dwCalHeight-1);
        }

        // Update zone    

        // VPOST
        writel(par->dwVPOST_H_Scale, VP_H_SCALE);
        writel(par->dwVPOST_V_Scale, VP_V_SCALE);

        // re cal overlay display count
        par->dwVDisplayCount = ((((u32)(dwCalHeight/dbYfactor)-1)<<16) & 0xFFFF0000)|
                               (((u32)(dwCalWidth/dbXfactor)-1) & 0x0000FFFF );
        
        writel(par->dwVDisplayCount, VDP_SRC_DISP_COUNT_ON_SCR);

        // Overlay
        writel(par->dwzoomCtl, VDP_ZOOM_CTL);                
        writel(par->dwWinEndXY, VDP_END_LOCATION);

        // Update Overlay display
        writel(VDPS_FIRE, VDP_REG_UPDATE_MOD_SELECT);
        par->dwVidCtl |= VDPS_ENABLE;
        writel(par->dwVidCtl, VDP_CTL);    

        par->bupdateoverlaysizepos = false;
    }

    // Update every time
    writel(vinfo->luma, VP_SW_SRC_BUF_LUMA_START);
    writel(vinfo->chroma, VP_SW_SRC_BUF_CHROMA_START);

    writel(par->dwVPOSTCtl, VP_STREAM_CTL);
    writel(VDPS_FIRE, VDP_REG_UPDATE_MOD_SELECT);

    return 0;
}

//
// VPOSTOverlayScale
//
int VPOSTOverlayScale(struct fb_info *info,VIDEOINFO *vinfo)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    // Update information for pos / size
    //par->dwscreenwidth = vinfo->org_width;
    //par->dwscreenheight = vinfo->org_height;

    par->dwshrinkwidth  = 0;
    par->dwshrinkheight = 0;

    par->bupdateoverlaysizepos = true;
    
    return 0;
}

//
// VPOSTOverlayStop
//
int VPOSTOverlayStop(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    par->dwVidCtl &= ~(VDPS_ENABLE);

    /* disable overlay */
	writel(0x0, VDP_START_LOCATION);	
	writel(0x0, VDP_END_LOCATION);	
	writel(0x0, VDP_ZOOM_CTL);
    writel(par->dwVidCtl, VDP_CTL);      
    writel(VDPS_FIRE, VDP_REG_UPDATE_MOD_SELECT);

	/* disable VPOST */	
    writel(0x0, VP_STREAM_CTL);

	/* disable sub-picture */	
    writel(0x0, VP_SUB_PIC_STRIDE_CONTROL);

    return 0;
}

//
// OverlayInit
//
int OverlayInit(struct fb_info *info)
{   
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    // Display 1, SW flip and enable on
    par->dwVidCtl = (VDPS_ENABLE|VDPS_SW_FLIP|VDPS_DISP_REQ_EXPIRE|VDPS_DISP_PRE_FETCH|VDPS_DISP1);
    
    // Temp for fix value
    writel(par->dwVidCtl, VDP_CTL);    
    writel(VDPS_FIFO_THRESHOLD, VDP_FIFO_THRESHOLD);
    
    writel(0x0, VDP_START_OFFSET);
    
    writel(0x0, VDP_SRC_DISP_COUNT_ON_SCR);    

    // Color key is disable
    writel(0, VDP_FIRST_COLORKEY);
    writel(0, VDP_SECOND_COLORKEY);

    // Chroma key is disable
    writel(0, VDP_CHROMA_KEY_LOW);
    writel(0, VDP_CHROMA_KEY_UPPER);
    
    writel(0, VDP_ZOOM_CTL);
    
    //writel(0x4600000, VDP_FB0);
    //writel(0xA00, VDP_FB_STRIDE);

    // color enhance is disable
    writel(0, VDP_COLOR_ENHANCE_CTL1);
    writel(0, VDP_COLOR_ENHANCE_CTL2);
    writel(0, VDP_COLOR_ENHANCE_CTL3);
    writel(0, VDP_COLOR_ENHANCE_CTL4);

    writel(VDPS_FIRE, VDP_REG_UPDATE_MOD_SELECT);
    
    return 0;
}

//
// OverlayUpdate
//
int OverlayUpdate(struct fb_info *info,VIDEOINFO *vinfo)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    par->dwFetch = (((vinfo->width+1)<<1)+0x7)>>3; 
    writel(par->dwFetch, VDP_FETCH_COUNT);

    par->dwWinEndXY = ((vinfo->width-1)<<16)|(vinfo->height-1);
    writel(0x0, VDP_START_LOCATION);
    writel(par->dwWinEndXY, VDP_END_LOCATION);

    writel(vinfo->luma, VDP_FB0);
    writel(vinfo->width << 1, VDP_FB_STRIDE);

    writel(VDPS_FIRE, VDP_REG_UPDATE_MOD_SELECT);

    return 0;
}


//
// OverlayStop
//
int OverlayStop(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    par->dwVidCtl &= ~(VDPS_ENABLE);

    /* disable overlay */
    writel(par->dwVidCtl, VDP_CTL);  
    
    return 0;
}
