#include "DspIoctl.h"
#include "DspCtrl.h"
#include "../MM/memory.h"
#include "../Dsp/DspCmd.h"

#include <asm/uaccess.h>

#include <linux/mm.h>

extern volatile u32 *pFBBase;
/*******************************************************************************
Init. DSP.

Input :
    0x00 : parameter.
         1 : init DSP 1
         2 : init DSP 2

Output :
    0x00 : none
*******************************************************************************/
int IoctlDspInit(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 core;
    u32 type;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;

    if (get_user(core, InBuf++))
        return -EFAULT;

    if (get_user(type, InBuf))
        return -EFAULT;

    iRet = DspInit(info, core, type);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Close DSP.

Input :
    0x00 : None

Output :
    0x00 : none
*******************************************************************************/
int IoctlDspClose(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 core;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;

    if (get_user(core, InBuf))
        return -EFAULT;

    if (core & INIT_DSP_1)
        iRet = DspClose(info, DSP1);

    if (core & INIT_DSP_2)
        iRet = DspClose(info, DSP2);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Fire DSP CMDQ

Input :
    0x00 : size (number of double words of command.)
    0x01 : Core number
    0x02 : CMDQ data.

Output :
    0x00 : status
*******************************************************************************/
int IoctlDspCmdq(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 size;
    u32 core;
    u32 cmdq;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;

    if (get_user(size, InBuf++))
        return -EFAULT;

    if (get_user(core, InBuf++))
        return -EFAULT;

    if (get_user(cmdq, InBuf))
        return -EFAULT;

    iRet = DspCmdq(info, core, size, (u32 *)cmdq);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Return DSP Idle Status

Input :
    0x00 : which core

Output :
    0x00 : true, idle
           false, busy
*******************************************************************************/
int IoctlDspIdleStatus(struct fb_info *info, int *argp)
{
    int iRet1 = 0, iRet2 = 0, iRet = 0;
    u32 core;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;

    if (get_user(core, InBuf))
        return -EFAULT;

    if (core & QUERYDSP1)
    iRet1 = DspIdleStatus(info, DSP1);

    if (core & QUERYDSP2) 
    iRet2 = DspIdleStatus(info, DSP2);

    iRet = iRet1 | iRet2;
    
    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Query free buffer index

Input :
    0x00 : none

Output :
    0x00 : index (int)
*******************************************************************************/
int IoctlQueryBufIndex(struct fb_info *info, int *argp)
{
    int iRet = false;
    int i = 0;
    int dwWaitCount = 0;
    int bufIndx = -1;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;
    LPDSP_CMD_BUF_INFO pDSPBufInfo;

    par = (struct rdcfb_info *)info->par;
    pDSPBufInfo = &(par->dspbufCMDBufInfo);

    /*
    if ((par->debugcount == pDSPBufInfo->dwFireSliceID) && (pDSPBufInfo->dwFireSliceID <10))
    {
        DETAILPRINT(KERN_ERR "QueryBufIndex\n",j, pDSPBufInfo->bInUsed[j]);
        for (j = 0; j<6;j++)
            DETAILPRINT(KERN_ERR "pDSPBufInfo->bInUsed[%x]= %x  ,pDSPBufInfo->bOutNeedFire[%x]= %x",j, pDSPBufInfo->bInUsed[j], j, pDSPBufInfo->bOutNeedFire[j]);
        DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwHWDLastBufID= %x\n",pDSPBufInfo->dwHWDLastBufID);
        DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwFireSliceID= %x\n",pDSPBufInfo->dwFireSliceID);
        par->debugcount++;
        if (par->debugcount == 10)
            par->debugcount = 0;
    }
    */

    mutex_lock(&(par->query_lock));
    
    for (i=0 ; i<= X86DSP_CORE_BUF ; i++)
    {
        if(i == X86DSP_CORE_BUF)
        {
            // recheck DSP buffer status
            i = 0;     
            // Only to real chip
            if (dwWaitCount)
            {
                // Wait 3.6us to recheck DSP buffer status
                DelayByIO(par, 1);
                dwWaitCount--;
            }
            else
            {
                // Decoder time is too long
                /*
                if ((par->debugflag)&& (pDSPBufInfo->dwFireSliceID == 1))
                {
                    par->debugflag = 0;
                    DETAILPRINT(KERN_ERR "No free Buffer\n",j, pDSPBufInfo->bInUsed[j]);
                    for (j = 0; j<6;j++)
                        DETAILPRINT(KERN_ERR "pDSPBufInfo->bInUsed[%x]= %x  ,pDSPBufInfo->bOutNeedFire[%x]= %x",j, pDSPBufInfo->bInUsed[j], j, pDSPBufInfo->bOutNeedFire[j]);
                    DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwHWDLastBufID= %x\n",pDSPBufInfo->dwHWDLastBufID);
                    DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwFireSliceID= %x\n",pDSPBufInfo->dwFireSliceID);
                }
                else
                {
                    if (pDSPBufInfo->dwFireSliceID != 1)
                        par->debugflag = 1;
                }
                */
                break;
            }            
        }

        if((false == pDSPBufInfo->bInUsed[i])&&(pDSPBufInfo->dwHWDLastBufID != i))
        {
            pDSPBufInfo->bInUsed[i] = true;
            bufIndx = i;
            iRet = true;
            break;
        };
    };
/*
    if (!dwWaitCount)
    {
        // Assume video decode average time for one frame must be under 33ms for real chip
        // If dwWaitCount equals to 0, it means decode time for one frame is over 360ms
        // 3.6us * 1000000 = 3.6s
        // Reset ASIC decoder
        DETAILPRINT(KERN_INFO "Decode time is too long!!\n");

        bufIndx = (pDSPBufInfo->dwHWDLastBufID == 0) ? 1:0;

        ResetDecoderCR(bufIndx, info);
        
        // Reset DSPBufInfo variables
        pDSPBufInfo->dwFireSliceID = pDSPBufInfo->dwDecodeSliceID;

        memset(&pDSPBufInfo->bInUsed[0], 0, (X86DSP_CORE_BUF*sizeof(bool)));
        memset(&pDSPBufInfo->bOutNeedFire[0], 0, (X86DSP_CORE_BUF*sizeof(bool)));
        pDSPBufInfo->bInUsed[bufIndx] = true;
        iRet = true;
    }
*/
    mutex_unlock(&(par->query_lock));

    if (copy_to_user(OutBuf, &bufIndx, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Query DSP shared buffer offset

Input :
    0x00 : none

Output :
    0x00 : offset
*******************************************************************************/
int IoctlQuerySharedBuffOffset(struct fb_info *info, int *argp)
{
    int iRet = false;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    if (copy_to_user(OutBuf, &par->ulDSPUnCacheAligned, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Query DSP Index of RGB Buffer

Input :
    0x00 : none

Output :
    0x00 : index
*******************************************************************************/
int IoctlQueryRGBBufIndex(struct fb_info *info, int *argp)
{
    int iRet = false;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    if (copy_to_user(OutBuf, &par->dwLatestRGBBufID, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Query Picture Fence index

Input :
    0x00 : none

Output :
    0x00 : index (int)
*******************************************************************************/
int IoctlQueryPicFenceID(struct fb_info *info, int *argp)
{
    int iRet = true;
    int i = 0;
    int picfenceIndx = -1;
    int queriedbufIndx = -1;    
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;
    LPDSP_CMD_BUF_INFO pDSPBufInfo;

    par = (struct rdcfb_info *)info->par;
    pDSPBufInfo = &(par->dspbufCMDBufInfo);

    if (get_user(picfenceIndx, InBuf++))
        return -EFAULT;

    if (get_user(queriedbufIndx, InBuf))
        return -EFAULT;

    /*ENTRYPRINT(KERN_INFO "rdcfb: IoctlQueryPicFenceID = %d, picfenceIndx= %d\n",par->dwLastPicFenceID, picfenceIndx);

    if (par->dwLastPicFenceID >= picfenceIndx)
        iRet = true;
    */

    for (i=0 ; i<X86DSP_CORE_BUF ; i++)
    {
        if ((pDSPBufInfo->dwPicFenceID[i] == queriedbufIndx)&&(pDSPBufInfo->bInUsed[i] == true))
        {
            ENTRYPRINT(KERN_INFO "rdcfb: queriedbufIndx= %d in queue\n", queriedbufIndx);
            iRet = false;
            break;
        }
    };
    
    if (copy_to_user(OutBuf, &iRet, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Set Waitings Picture Count

Input :
    0x00 : none

Output :
    0x00 : none
*******************************************************************************/
int IoctlSetWaitingPics(struct fb_info *info, int *argp)
{
    int iRet = false;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    int type = -1;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    if (get_user(type, InBuf++))
        return -EFAULT;

    if (type == 0)
        par->dwWaitingPics = 0;
    else if (type == 1)
        par->dwWaitingPics++;
    else if (type == 2)
        par->dwWaitingPics--;

    if (copy_to_user(OutBuf, &par->dwWaitingPics, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Query Waitings Picture Count

Input :
    0x00 : none

Output :
    0x00 : Count
*******************************************************************************/
int IoctlQueryWaitingPics(struct fb_info *info, int *argp)
{
    int iRet = false;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    if (copy_to_user(OutBuf, &par->dwWaitingPics, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Reset DSP and HW ASIC

Input :
    0x00 : none

Output :
    0x00 : index (int)
*******************************************************************************/

int IoctlFlushDSPandASIC(struct fb_info *info, int *argp)
{
    int iRet = false, iRet1 = false, iRet2 = false, iRet3 = false;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;
    LPDSP_CMD_BUF_INFO pDSPBufInfo;

    // Get MMIO Virtual Address
    par = (struct rdcfb_info *)info->par;

    pDSPBufInfo = &(par->dspbufCMDBufInfo);

    par = (struct rdcfb_info *)info->par;

    //DETAILPRINT(KERN_INFO "IoctlFlushDSPandASIC Enter\n");

    mutex_lock(&(par->flush_lock));

    // wait DSP1, DSP2 Idle
    do
    {
        iRet1 = DspIdleStatus(info, DSP1);
        iRet2 = DspIdleStatus(info, DSP2);
    }while((!iRet1)||(!iRet2));

    DelayByIO(par, 10);

    // wait ASIC Idle
    do
    {
        iRet3 = AsicCRIdleStatus(info);
    }while(!iRet3);

    DelayByIO(par, 10);

    iRet = iRet1 | iRet2 | iRet3;

    DETAILPRINT(KERN_INFO "iRet1= %d , iRet2= %d, iRet3= %d\n", iRet1, iRet2, iRet3);

    // Reset HW ASIC and clear status
    if (iRet)
    {
        // ResetDecoderCR(pDSPBufInfo->dwHWDLastBufID,info);
        // ResetASICDecoder(par);
        // Reset DSPBufInfo variables
        pDSPBufInfo->dwDecodeSliceID = 0;
        pDSPBufInfo->dwFireSliceID = pDSPBufInfo->dwDecodeSliceID;
        pDSPBufInfo->dwHWDLastBufID = 0;
        par->dwHWDLastBufID = HW_DECODER_IDLE;
        par->ulNeedResetVDec = true;

        memset(&pDSPBufInfo->bInUsed[0], 0, (X86DSP_CORE_BUF*sizeof(bool)));
        memset(&pDSPBufInfo->bOutNeedFire[0], 0, (X86DSP_CORE_BUF*sizeof(bool)));
        memset(&pDSPBufInfo->dwPicFenceID[0], 0, (X86DSP_CORE_BUF*sizeof(u32)));
        memset(&pDSPBufInfo->dwSliceID[0], 0, (X86DSP_CORE_BUF*sizeof(u32)));
        
        iRet = true;
    }

    /*
    DETAILPRINT(KERN_ERR "IoctlFlushDSPandASIC\n",j, pDSPBufInfo->bInUsed[j]);
    for (j = 0; j<6;j++)
        DETAILPRINT(KERN_ERR "pDSPBufInfo->bInUsed[%x]= %x  ,pDSPBufInfo->bOutNeedFire[%x]= %x",j, pDSPBufInfo->bInUsed[j], j, pDSPBufInfo->bOutNeedFire[j]);
    DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwHWDLastBufID= %x\n",pDSPBufInfo->dwHWDLastBufID);
    DETAILPRINT(KERN_ERR "\npDSPBufInfo->dwFireSliceID= %x\n",pDSPBufInfo->dwFireSliceID);
    */

    mutex_unlock(&(par->flush_lock));

    if (copy_to_user(OutBuf, &iRet, sizeof(int)))
        return -EFAULT;
    
    return iRet;

}

/*******************************************************************************
Set HW ASIC CMDQ Info

Input :
    0x00 : offset
    0x04 : size

Output :
    0x00 : 
*******************************************************************************/
int IoctlHWAsicInfo(struct fb_info *info, int *argp)
{
    int iRet = false;
    u32 offset;
    u32 lumaBuf;
    u32 chromaBuf;
    u32 sliceBuf;
    u32 cmdqSize;
    u32 fenceId;
    u32 picbuffId;
    u32 rgbBuf;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;
    LPDSP_CMD_BUF_INFO pDSPBufInfo;

    par = (struct rdcfb_info *)info->par;
    pDSPBufInfo = &(par->dspbufCMDBufInfo);
        
    if (get_user(offset, InBuf++))
        return -EFAULT;

    if (get_user(lumaBuf, InBuf++))
        return -EFAULT;

    if (get_user(chromaBuf, InBuf++))
        return -EFAULT;

    if (get_user(sliceBuf, InBuf++))
        return -EFAULT;

    if (get_user(cmdqSize, InBuf++))
        return -EFAULT;
        
    if (get_user(fenceId, InBuf++))
        return -EFAULT;
        
    if (get_user(picbuffId, InBuf++))
        return -EFAULT;

    if (get_user(rgbBuf, InBuf))
        return -EFAULT;

    pDSPBufInfo->dwOutputCMDQBuf[fenceId] = offset;
    pDSPBufInfo->dwOutputCMDQBufSize[fenceId] = cmdqSize;
    pDSPBufInfo->dwSliceID[fenceId] = pDSPBufInfo->dwDecodeSliceID++;
    pDSPBufInfo->dwSliceDataBuf[fenceId] = sliceBuf;
    pDSPBufInfo->dwPicFenceID[fenceId] = picbuffId;    
    //par->pdwCurrDecodedBuf[fenceId] = resultBuf;
    par->pdwCurrLumaBuf[fenceId] = lumaBuf;
    par->pdwCurrChromaBuf[fenceId] = chromaBuf;
    par->pdwDecodedRGBBuf[fenceId] = rgbBuf;
    iRet = true;

    if (copy_to_user(OutBuf, &iRet, sizeof(int)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Init. Memory Management

Input :
    0x00 : none

Output :
    0x00 : size of header in bytes
*******************************************************************************/
int IoctlMMInit(struct fb_info *info, int *argp)
{
    u32 *OutBuf = argp;
    struct rdcfb_info *par;
    u32 RetValue = 0;

    par = (struct rdcfb_info *)info->par;

    mutex_lock(&(par->mm_lock));
    if (!(par->bMMInit))
    {
        RetValue = DspMapMem(info);
        
        if (copy_to_user(OutBuf, &RetValue, sizeof(u32)))
            return -EFAULT;
    };
    mutex_unlock(&(par->mm_lock));
    
    return 0;
};

/*******************************************************************************
Close Memory Management, after this MM can be reinitialized again.

Input :
    0x00 : none

Output :
    0x00 : status
*******************************************************************************/
int IoctlMMClose(struct fb_info *info, int *argp)
{
    u32 *OutBuf = argp;
    struct rdcfb_info *par;
    u32 RetValue = 0;

    par = (struct rdcfb_info *)info->par;

    mutex_lock(&(par->mm_lock));
    if (par->bMMInit)
        RetValue = DspUnmapMem(info);
    mutex_unlock(&(par->mm_lock));
    
    if (copy_to_user(OutBuf, &RetValue, sizeof(u32)))
        return -EFAULT;
    
    return 0;
};

/*******************************************************************************
malloc : allocate memory.

Input :
    0x00 : size

Output :
    pointer to new memory
*******************************************************************************/
int IoctlMalloc(struct fb_info *info, int *argp)
{
    u32 ptr = 0;
    u32 size;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    mutex_lock(&(par->mm_lock));

    if (get_user(size, InBuf))
        return -EFAULT;

    ptr = (u32) xmalloc(size, MM_FBPHY_MODE);
    ptr = ptr - (u32)pFBBase;
    if (copy_to_user(OutBuf, &ptr, sizeof(u32)))
        return -EFAULT;

    mutex_unlock(&(par->mm_lock));
    
    return 0;
};

/*******************************************************************************
Realloc : reallocate memory.

Input :
    0x00 : old pointer
    0x04 : new size

Output :
    pointer to new memory
*******************************************************************************/
int IoctlRealloc(struct fb_info *info, int *argp)
{
    u32 ptr = 0;
    u32 size;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    mutex_lock(&(par->mm_lock));

    if (get_user(ptr, InBuf++))
        return -EFAULT;

    if (get_user(size, InBuf))
        return -EFAULT;

    ptr = (u32) xrealloc((void*)ptr, size);

    if (copy_to_user(OutBuf, &ptr, sizeof(u32)))
        return -EFAULT;

    mutex_unlock(&(par->mm_lock));
    
    return ptr;
};


/*******************************************************************************
zalloc : allocate memory and initialize to zero.

Input :
    0x00 : size

Output :
    pointer to new memory
*******************************************************************************/
int IoctlZalloc(struct fb_info *info, int *argp)
{
    u32 ptr = 0;
    u32 size;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    mutex_lock(&(par->mm_lock));
    
    if (get_user(size, InBuf))
        return -EFAULT;

    ptr = (u32) xzalloc(size);

    if (copy_to_user(OutBuf, &ptr, sizeof(u32)))
        return -EFAULT;

    mutex_unlock(&(par->mm_lock));
    
    return ptr;
};


/*******************************************************************************
free : free memory

Input :
    0x00 : old pointer

Output :
    0
*******************************************************************************/
int IoctlFree(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 ptr = 0;
    u32 *InBuf = argp;
    u32 *OutBuf = argp;
    struct rdcfb_info *par;

    par = (struct rdcfb_info *)info->par;

    mutex_lock(&(par->mm_lock));

    if (get_user(ptr, InBuf))
        return -EFAULT;

    //ptr = ptr + (u32)pFBBase;
    xfree((void*)ptr);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;

    mutex_unlock(&(par->mm_lock));
    
    return iRet;
};

/*******************************************************************************
Return CR Idle Status

Input :
    0x00 : none

Output :
    0x00 : true, idle
           false, busy
*******************************************************************************/
int IoctlCRIdleStatus(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 eng;
    u32 *OutBuf = argp;
    u32 *InBuf = argp;
    
    if (get_user(eng, InBuf))
        return -EFAULT;

    iRet = CRIdleStatus(info, eng);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Return ASIC HW Decoder CR Idle Status

Input :
    0x00 : none

Output :
    0x00 : true, idle
           false, busy
*******************************************************************************/
int IoctlAsicCRIdleStatus(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 *OutBuf = argp;

    iRet = AsicCRIdleStatus(info);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Fire CR CMDQ

Input :
    0x00 : size (unit : 8 bytes)
    0x01 : CMDQ data.

Output :
    0x00 : status
*******************************************************************************/
int IoctlCRCmdq(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 size;
    u32 cmdq;
    u32 *OutBuf = argp;
    u32 *InBuf = argp;
    
    if (get_user(size, InBuf++))
        return -EFAULT;

    if (get_user(iRet, InBuf++))
        return -EFAULT;

    if (get_user(cmdq, InBuf))
        return -EFAULT;

    iRet = CRCmdq(info, size, (u32 *) cmdq);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Return Interface Capability

Input :
    0x00 : None

Output :
    0x00 : Caps
*******************************************************************************/
int IoctlIFCaps(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 dwCaps = 0;
    u32 *OutBuf = argp;

    dwCaps = IF_CAP_DSP_CR |
             IF_CAP_DSP |
             IF_CAP_MM |
             IF_CAP_CR;

    if (copy_to_user(OutBuf, &dwCaps, sizeof(u32)))
        return -EFAULT;
    
    return iRet;
};

/*******************************************************************************
Initial overlay and return physical offset.

Input :
    None

Output :
    None
*******************************************************************************/
int IoctlOverlayInit(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 dwOffset = OVERLAYBASE0; // 70MB temp
    u32 *OutBuf = argp;

    DBPRINT(KERN_ERR "IoctlOverlayInit Entry. \n");

    if (copy_to_user(OutBuf, &dwOffset, sizeof(u32)))
        return -EFAULT;

    iRet = OverlayInit(info);

    DBPRINT(KERN_ERR "IoctlOverlayInit Leave. \n");    
    return iRet;
}

/*******************************************************************************
Update overlay setting.

Input :
    VIDEOINFO structure

Output :
    None
*******************************************************************************/
int IoctlOverlayUpdate(struct fb_info *info, int *argp)
{
    int iRet = 0;
    VIDEOINFO *pvinfo = (PVIDEOINFO)argp;
    u32 *OutBuf = argp;

    DBPRINT(KERN_ERR "IoctlOverlayUpdate Entry. \n");

    DBPRINT(KERN_ERR "cx: %d \n",pvinfo->cx);
    DBPRINT(KERN_ERR "cy: %d \n",pvinfo->cy);
    DBPRINT(KERN_ERR "width: %d \n",pvinfo->width);
    DBPRINT(KERN_ERR "height: %d \n",pvinfo->height);
    DBPRINT(KERN_ERR "luma: %x \n",pvinfo->luma);
    DBPRINT(KERN_ERR "chroma: %x \n",pvinfo->chroma);

    iRet = OverlayUpdate(info,pvinfo);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;

    DBPRINT(KERN_ERR "IoctlOverlayUpdate Leave. \n");    
    return iRet;
}


/*******************************************************************************
Stop overlay.

Input :
    None

Output :
    None
*******************************************************************************/
int IoctlOverlayStop(struct fb_info *info, int *argp)
{
    int iRet = 0;

    DBPRINT(KERN_ERR "IoctlOverlayStop Entry. \n");

    iRet = OverlayStop(info);

    DBPRINT(KERN_ERR "IoctlOverlayStop Leave. \n");    
    return iRet;
}

/*******************************************************************************
Initial VPOST / overlay and return vpost physical offset.

Input :
    None

Output :
    None
*******************************************************************************/
int IoctlVPOSTOverlayInit(struct fb_info *info, int *argp)
{
    int iRet = 0;
    u32 dwOffset = VPOSTBASE;
    u32 *OutBuf = argp;

    DBPRINT(KERN_ERR "IoctlVPOSTOverlayInit Entry. \n");

    if (copy_to_user(OutBuf, &dwOffset, sizeof(u32)))
        return -EFAULT;

    iRet = VPOSTOverlayInit(info);

    DBPRINT(KERN_ERR "IoctlVPOSTOverlayInit Leave. \n");    
    return iRet;
}

/*******************************************************************************
Update VPOST overlay setting.

Input :
    VIDEOINFO structure

Output :
    None
*******************************************************************************/
int IoctlVPOSTOverlayUpdate(struct fb_info *info, int *argp)
{
    int iRet = 0;
    VIDEOINFO *pvinfo = (PVIDEOINFO)argp;
    u32 *OutBuf = argp;
/*
    DBPRINT(KERN_ERR "IoctlOverlayUpdate Entry. \n");

    DBPRINT(KERN_ERR "cx: %d \n",pvinfo->cx);
    DBPRINT(KERN_ERR "cy: %d \n",pvinfo->cy);
    DBPRINT(KERN_ERR "width: %d \n",pvinfo->width);
    DBPRINT(KERN_ERR "height: %d \n",pvinfo->height);
    DBPRINT(KERN_ERR "linelen: %d \n",pvinfo->linelen);
    DBPRINT(KERN_ERR "lines: %d \n",pvinfo->lines);
*/
    iRet = VPOSTOverlayUpdate(info,pvinfo);

    if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
        return -EFAULT;

    //DBPRINT(KERN_ERR "IoctlOverlayUpdate Leave. \n");    
    return iRet;
}


/*******************************************************************************
Stop VPOST overlay.

Input :
    None

Output :
    None
*******************************************************************************/
int IoctlVPOSTOverlayStop(struct fb_info *info, int *argp)
{
    int iRet = 0;

    DBPRINT(KERN_ERR "IoctlOverlayStop Entry. \n");

    iRet = VPOSTOverlayStop(info);

    DBPRINT(KERN_ERR "IoctlOverlayStop Leave. \n");    
    return iRet;
}


/*******************************************************************************
For Test Purpose.

Input :
    0x00 : offset
    0x04 : value

Output :
    kernel virtual address
*******************************************************************************/
int IoctlForTest(struct fb_info *info, int *argp)
{
    u32 offset;
    u32 value;
    u32 *OutBuf = argp;
    u32 *InBuf = argp;

    get_user(offset, InBuf++);
    get_user(value, InBuf);

    if (copy_to_user(OutBuf, &value, sizeof(u32)))
        return -EFAULT;

    return 0;
};
