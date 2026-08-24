#include "DspCmd.h"
#include "DspCtrl.h"
#include "../rdcfb.h"
#include "../MM/memory.h"

// CR_STATUS define
#define  CR_HEADER_ERROR             BIT10
#define  CR_2D_IDLE                  BIT12
#define  CR_DMA_IDLE                 BIT13
#define  CR_VIDEO_IDLE               BIT14
#define  CR_CR_IDLE                  BIT15

//******************************************************************************
//* DSP cmd functions
//******************************************************************************
u32 dwDumpIndex  = 0;

/*
void NV12ToYUY2(struct fb_info *info, u8 *srcbase, u8 *dstbase, int x, int y, u16 w, u16 h)
{
    u32 dwVPStreamCtrl;
    PKT_SC *pSingleCMD;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    // Convert
    // Color convertion.
    dwVPStreamCtrl = VPS_ENABLE | 
                     VPS_TRIPLE_BUFFER |
                     VPS_STREAM_NV12 |
                     VPS_SRC_SW;

    // CMDQ
    pSingleCMD = (PKT_SC *) pjRequestCMDQ(par, PKT_SINGLE_LENGTH*17);

    pSingleCMD->PKT_SC_dwHeader  = (u32) CR_LOCK_ID; 
    pSingleCMD->PKT_SC_dwData[0] = CR_LOCK_2D;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_STREAM_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = dwVPStreamCtrl;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_VIDEO_SIZE_I;
    pSingleCMD->PKT_SC_dwData[0] = (w-1)<<16 | (h-1);
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_H_SCALE_I;
    pSingleCMD->PKT_SC_dwData[0] = BIT31 | BIT30 | ((w<<12)/788);
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_V_SCALE_I;
    pSingleCMD->PKT_SC_dwData[0] = BIT31 | BIT30 | ((h<<12)/446); 
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_CSC_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = 0; 
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SW_SRC_BUF_LUMA_START_I;
    pSingleCMD->PKT_SC_dwData[0] = (ULONG)srcbase;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SW_SRC_BUF_CHROMA_START_I;
    pSingleCMD->PKT_SC_dwData[0] = (ULONG)srcbase + (w*h);  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SRC_BUF_STRIDE_I;
    pSingleCMD->PKT_SC_dwData[0] = w;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_FB0_I;
    pSingleCMD->PKT_SC_dwData[0] = (ULONG)dstbase;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_FB1_I;
    pSingleCMD->PKT_SC_dwData[0] = (ULONG)dstbase;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_FB2_I;
    pSingleCMD->PKT_SC_dwData[0] = (ULONG)dstbase;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_STRIDE_I;
    pSingleCMD->PKT_SC_dwData[0] = (w<<16) | 788<<1;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SUB_PIC_STRIDE_CONTROL_I;
    pSingleCMD->PKT_SC_dwData[0] = 0x0;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_STREAM_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = dwVPStreamCtrl | VPS_SRC_SW_FLIP;
    pSingleCMD++;

    // Turn VPOST off
    // This is a patch for VPOST performance issue.
    pSingleCMD->PKT_SC_dwHeader  = (u32) CR_LOCK_ID; 
    pSingleCMD->PKT_SC_dwData[0] = CR_LOCK_VIDEO;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_STREAM_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = 0;

    mUpdateWritePointer;
}
*/
void ShowOnScreen(struct fb_info *info, u8 *lumabase, u8 *chromabase, u8 *dstbase, int x, int y, u16 w, u16 h)
{
    u32 dwVPStreamCtrl;
    PKT_SC *pSingleCMD;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    // Convert
    // Color convertion.
    dwVPStreamCtrl = VPS_ENABLE | 
                     VPS_TRIPLE_BUFFER |
                     VPS_STREAM_NV12 |
                     VPS_SRC_SW;

    // CMDQ
    pSingleCMD = (PKT_SC *) pjRequestCMDQ(par, PKT_SINGLE_LENGTH*17);

    pSingleCMD->PKT_SC_dwHeader  = (u32) CR_LOCK_ID; 
    pSingleCMD->PKT_SC_dwData[0] = CR_LOCK_2D;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_STREAM_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = dwVPStreamCtrl;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_VIDEO_SIZE_I;
    pSingleCMD->PKT_SC_dwData[0] = (w-1)<<16 | (h-1);
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_H_SCALE_I;
    pSingleCMD->PKT_SC_dwData[0] = 0x0;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_V_SCALE_I;
    pSingleCMD->PKT_SC_dwData[0] = 0x0;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_CSC_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = VPS_CSC_ENABLE | VPS_RGB32_OUTPUT;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SW_SRC_BUF_LUMA_START_I;
    pSingleCMD->PKT_SC_dwData[0] = (u32)lumabase;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SW_SRC_BUF_CHROMA_START_I;
    pSingleCMD->PKT_SC_dwData[0] = (u32)chromabase;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SRC_BUF_STRIDE_I;
    pSingleCMD->PKT_SC_dwData[0] = w;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_FB0_I;
    pSingleCMD->PKT_SC_dwData[0] = (u32)dstbase;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_FB1_I;
    pSingleCMD->PKT_SC_dwData[0] = (u32)dstbase;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_FB2_I;
    pSingleCMD->PKT_SC_dwData[0] = (u32)dstbase;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_DEST_STRIDE_I;
    pSingleCMD->PKT_SC_dwData[0] = (w<<16) | 1920*4;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_SUB_PIC_STRIDE_CONTROL_I;
    pSingleCMD->PKT_SC_dwData[0] = 0x0;
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_STREAM_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = dwVPStreamCtrl | VPS_SRC_SW_FLIP;
    pSingleCMD++;

    // Turn VPOST off
    // This is a patch for VPOST performance issue.
    pSingleCMD->PKT_SC_dwHeader  = (u32) CR_LOCK_ID; 
    pSingleCMD->PKT_SC_dwData[0] = CR_LOCK_VIDEO;  
    pSingleCMD++;
    pSingleCMD->PKT_SC_dwHeader  = (u32) PKT_VIDEO_CMD_HEADER | VP_STREAM_CTL_I;
    pSingleCMD->PKT_SC_dwData[0] = 0;

    mUpdateWritePointer;
}

void *GetX86DSPCMDSpace(struct fb_info *info, u32 dwRegCMDQSize, u32 core)
{
    u32 *pdwReadPort;
    u8  *pjCMDBuffer;
    u32 dwReadPort, dwWritePort, ulContinueCMDQLen;
    u32 dwTotalCMDQSize, dwCMDQMask, dwFreeSize; 

    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    PX86DSP pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    PDSPINFO pDspInfo = (PDSPINFO)&(pX86DSP->DspInfo[core]);
    PDSPCMDQ pDspCMDQCtrl = (PDSPCMDQ)&(pDspInfo->DspCMDQCtrl);
    pdwReadPort = (u32 *)pDspInfo->dwCMDQReadPort;
    dwTotalCMDQSize = pDspCMDQCtrl->dwCMDQSize;
    dwCMDQMask = pDspCMDQCtrl->dwCMDQMask;
    dwWritePort = pDspCMDQCtrl->dwSWWritePort;
    dwFreeSize = pDspCMDQCtrl->dwFreeSize;

    pDspCMDQCtrl->dwGetSpaceSize = dwRegCMDQSize;

    if(pDspCMDQCtrl->bDoubleMapping)
    {
        if(dwFreeSize >= (dwRegCMDQSize + DSPCMD_GUARD_BAND))
        {
            ;
        }
        else
        {
            do
            {
                dwReadPort = (*(volatile u32 *)pDspInfo->dwCMDQReadPort << 3);
                dwFreeSize = (dwReadPort + dwTotalCMDQSize - dwWritePort - CMD_QUEUE_GUARD_BAND) & dwCMDQMask;
            }while (dwFreeSize < (dwRegCMDQSize + DSPCMD_GUARD_BAND));

            pDspCMDQCtrl->dwFreeSize = dwFreeSize;
        }

        pjCMDBuffer = pDspCMDQCtrl->pjDSPCMDQVirAddr + dwWritePort;
        pDspCMDQCtrl->dwFreeSize     = dwFreeSize - dwRegCMDQSize;
        pDspCMDQCtrl->dwSWWritePort  = (dwWritePort + dwRegCMDQSize)& dwCMDQMask;
        pDspCMDQCtrl->dwCMDStartAddr = (u32) pjCMDBuffer;
    }
    else
    {
        ulContinueCMDQLen = dwTotalCMDQSize - dwWritePort;

        if( ulContinueCMDQLen >= dwRegCMDQSize)
        {
            if( dwFreeSize >= (dwRegCMDQSize + DSPCMD_GUARD_BAND))
            {
                ;
            }
            else
            {
                do
                {
                    dwReadPort = (*(volatile u32 *)pDspInfo->dwCMDQReadPort << 3);
                    dwFreeSize = (dwReadPort + dwTotalCMDQSize - dwWritePort - CMD_QUEUE_GUARD_BAND) & dwCMDQMask;
                }while (dwFreeSize < (dwRegCMDQSize + DSPCMD_GUARD_BAND));

                pDspCMDQCtrl->dwFreeSize = dwFreeSize;
            }

            pjCMDBuffer = pDspCMDQCtrl->pjDSPCMDQVirAddr + dwWritePort;
            pDspCMDQCtrl->dwFreeSize     = dwFreeSize - dwRegCMDQSize;
            pDspCMDQCtrl->dwSWWritePort  = (dwWritePort + dwRegCMDQSize) & dwCMDQMask;
            pDspCMDQCtrl->dwCMDStartAddr = (u32) pjCMDBuffer;
        }
        else
        {
            DETAILPRINT("dwFreeSize = %x, ulContinueCMDQLen = %x\n", dwFreeSize, ulContinueCMDQLen);

            if( dwFreeSize >= ulContinueCMDQLen)
            {
                ;
            }
            else
            {
                do
                {
                    dwReadPort = (*(volatile u32 *)pDspInfo->dwCMDQReadPort << 3);
                    dwFreeSize = (dwReadPort + dwTotalCMDQSize - dwWritePort - CMD_QUEUE_GUARD_BAND) & dwCMDQMask;
                }while (dwFreeSize < ulContinueCMDQLen);

                pDspCMDQCtrl->dwFreeSize = dwFreeSize;
            }

            pjCMDBuffer = pDspCMDQCtrl->pjDSPCMDQVirAddr + dwWritePort;

            //DETAILPRINT("pjCMDBuffer = %x, ulContinueCMDQLen = %x\n", pjCMDBuffer, ulContinueCMDQLen);

            // End of CMDQ reached.
            copy_from_user(pjCMDBuffer, par->DspCMDQ, ulContinueCMDQLen);
            pjCMDBuffer += ulContinueCMDQLen;
            
            par->DspCMDQIndx = ulContinueCMDQLen/4; // DWORD

            //DETAILPRINT("par->DspCMDQIndx = %x, dwRegCMDQSize = %x\n", par->DspCMDQIndx, dwRegCMDQSize);
            
            par->bEndOfDspCMDQ = true;
            dwRegCMDQSize -= ulContinueCMDQLen;
            pDspCMDQCtrl->dwGetSpaceSize = dwRegCMDQSize;
            
            pDspCMDQCtrl->dwFreeSize   -= ulContinueCMDQLen;
            pDspCMDQCtrl->dwSWWritePort = dwWritePort = 0;

            //Get CMDQ Buffer
            if( dwFreeSize >= (dwRegCMDQSize + DSPCMD_GUARD_BAND))
            {
                ;
            }
            else
            {
                do
                {
                    dwReadPort = (*(volatile u32 *)pDspInfo->dwCMDQReadPort << 3);
                    dwFreeSize = (dwReadPort + dwTotalCMDQSize - dwWritePort - CMD_QUEUE_GUARD_BAND) & dwCMDQMask;
                }while (dwFreeSize < (dwRegCMDQSize + DSPCMD_GUARD_BAND));

                pDspCMDQCtrl->dwFreeSize = dwFreeSize;
            }

            pjCMDBuffer = pDspCMDQCtrl->pjDSPCMDQVirAddr + dwWritePort;
            pDspCMDQCtrl->dwFreeSize     = dwFreeSize - dwRegCMDQSize;
            pDspCMDQCtrl->dwSWWritePort  = (dwWritePort + dwRegCMDQSize) & dwCMDQMask;
            pDspCMDQCtrl->dwCMDStartAddr = (u32) pjCMDBuffer;
        }
    }
    return (pjCMDBuffer); 
}

void ReleaseX86DSPCMDSpace(struct fb_info *info, u32 dwCMDEndAddr, u32 core)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    PX86DSP pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    PDSPINFO pDspInfo = (PDSPINFO)&(pX86DSP->DspInfo[core]);
    PDSPCOMMON pDSPCommon = (PDSPCOMMON)&(pX86DSP->DspCommon[core]);
    PDSPCMDQ pDspCMDQCtrl = (PDSPCMDQ)&(pDspInfo->DspCMDQCtrl);
    u32 *pdwWritePort = pDSPCommon->pDSPRegCMDQWritePort;
    u32 dwCMDStartAddr = pDspCMDQCtrl->dwCMDStartAddr;
    u32 dwCMDQSize = pDspCMDQCtrl->dwCMDQSize;
    u32 dwCMDQMask = pDspCMDQCtrl->dwCMDQMask;
    u32 dwDataLen;
    static u32 dwPreWrite = 0;

    pDspCMDQCtrl->dwReleaseSpaceSize = ((dwCMDEndAddr + dwCMDQSize - dwCMDStartAddr) & dwCMDQMask);
        
    if (pDspCMDQCtrl->dwReleaseSpaceSize > pDspCMDQCtrl->dwGetSpaceSize)
        DETAILPRINT(KERN_ERR "*pdwReleaseSpaceSize > *pdwGetSpaceSize\n");
        
    if(dwPreWrite > pDspCMDQCtrl->dwSWWritePort)
        dwPreWrite = dwPreWrite; 

    *pdwWritePort = ((pDspCMDQCtrl->dwSWWritePort) >> 3);    

    dwPreWrite = pDspCMDQCtrl->dwSWWritePort;

    // Cal CMDQ
    if(pDspCMDQCtrl->dwGetSpaceSize < pDspCMDQCtrl->dwReleaseSpaceSize)
        DETAILPRINT(KERN_ERR "More then MAX Commands, Please check CODE_CMDQ Fire\n");
    else
    {
        dwDataLen = (ULONG)(pDspCMDQCtrl->dwGetSpaceSize - pDspCMDQCtrl->dwReleaseSpaceSize);
        pDspCMDQCtrl->dwSWWritePort = (pDspCMDQCtrl->dwSWWritePort - dwDataLen) & dwCMDQMask;
        pDspCMDQCtrl->dwFreeSize += dwDataLen;  
    }
}

int DspCmdq(struct fb_info *info, u32 core, u32 size, u32 *cmdq)
{
    volatile u32 *pDspCMDQ;
    int index = 0;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;
    par->DspCMDQ = cmdq;
    pDspCMDQ = (u32 *) GetX86DSPCMDSpace(info, size*4, core);

    if (par->bEndOfDspCMDQ)
    {
        index = par->DspCMDQIndx;
        par->bEndOfDspCMDQ = false;
    };

    copy_from_user((void*)pDspCMDQ, (void*)&cmdq[index], size*4);
    pDspCMDQ += (size - index);

    ReleaseX86DSPCMDSpace(info, (u32)pDspCMDQ, core);

    return true;
};

int DspIdleStatus(struct fb_info *info, u32 core)
{    
    //volatile u32 *dwDSPReadPortReg;
    //volatile u32 *dwDSPWritePortReg;
    //volatile u32 *pdwMMIOVirt;
    u32 ulWritePointor, ulReadPointor;
    // Get MMIO Virtual Address
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    PX86DSP pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    PDSPCOMMON pDSPCommon = (PDSPCOMMON)&(pX86DSP->DspCommon[core]);

    //dwDSPWritePortReg = pDSPCommon->pDSPRegCMDQWritePort;
    //dwDSPReadPortReg = pDSPCommon->pDSPRegCMDQReadPort;
    
    ulWritePointor = *((volatile u32*)(pDSPCommon->pDSPRegCMDQWritePort));
    ulReadPointor = *((volatile u32*)(pDSPCommon->pDSPRegCMDQReadPort));
/*
    do
    {
        printk(KERN_ERR "rdcfb: DspIdleStatus(%x) : false\n", core);
    }
    while (*dwDSPWritePortReg != *dwDSPReadPortReg);

    return true;
    */
    if (ulWritePointor != ulReadPointor)
    {
        //DETAILPRINT(KERN_INFO "rdcfb: DspIdleStatus(%d) : false\n",core);
        return false;
    }
    else
        return true;
};

int CRIdleStatus(struct fb_info *info, u32 eng)
{    
    u32 ulReadPointor, ulWritePointor, ulEngState;
    struct rdcfb_info *par;
    int iRet = false;

    par = (struct rdcfb_info *)info->par;
    
    DETAILPRINT(KERN_INFO "rdcfb: CRIdleStatus()\n");

    if(par->b2DEnabled)
    {
        do
        {
            ulWritePointor = *((volatile u32*)(par->CMDQInfo.pjWritePort));
            ulReadPointor = *((volatile u32*)(par->CMDQInfo.pjReadPort));
            ulEngState = *((volatile u32*)(par->CMDQInfo.pjEngStatePort));
        }
        while ((ulEngState & eng) || (ulWritePointor != ulReadPointor));

        iRet = true;
    };
    
    return iRet;
};

int AsicCRIdleStatus(struct fb_info *info)
{    
    u32 ulReadPointor, ulWritePointor, ulEngState;
    struct rdcfb_info *par;
    u32 *pdwMMIOVirt;

    par = (struct rdcfb_info *)info->par;
    pdwMMIOVirt = (u32 *) (par->mmio_virt);
    
    //DETAILPRINT(KERN_INFO "rdcfb: AsicCRIdleStatus()\n");
/*
    do
    {
        ulWritePointor = *((volatile u32*)(pdwMMIOVirt + (DECODERCR_CMDQWPORT >> 2)));    
        ulReadPointor = *((volatile u32*)(pdwMMIOVirt + (DECODERCR_CMDQRPORT >> 2)));
        ulEngState = *((volatile u32*)(pdwMMIOVirt + (DECODERCR_STATUS >> 2)));
        printk(KERN_ERR "rdcfb: AsicCRIdleStatus() : false\n");
    }
    while ((ulEngState & (DECODERCRBUSY | IDCTBUSY | MCBUSY)) || (ulWritePointor != ulReadPointor));
    
    return true;
*/
    ulWritePointor = *((volatile u32*)(pdwMMIOVirt + (DECODERCR_CMDQWPORT >> 2)));    
    ulReadPointor = *((volatile u32*)(pdwMMIOVirt + (DECODERCR_CMDQRPORT >> 2)));
    ulEngState = *((volatile u32*)(pdwMMIOVirt + (DECODERCR_STATUS >> 2)));

    if ((ulEngState & (DECODERCRBUSY | IDCTBUSY | MCBUSY)) || (ulWritePointor != ulReadPointor))
    {
        //DETAILPRINT(KERN_INFO "rdcfb: AsicCRIdleStatus() : false\n");
        return false;
    }
    else
        return true;
};

int CRCmdq(struct fb_info *info, u32 size, u32 *cmdq)
{
    volatile u32  *pSingleCMD;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;
    pSingleCMD = (u32 *) pjRequestCMDQ(par, PKT_SINGLE_LENGTH*size);

    copy_from_user((void*)pSingleCMD, (void*)cmdq, PKT_SINGLE_LENGTH*size);

    mUpdateWritePointer;

    return 0;
};
