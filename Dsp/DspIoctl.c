#include "DspIoctl.h"
#include "DspCtrl.h"
#include "../MM/memory.h"
#include "../Dsp/DspCmd.h"
#include <asm/uaccess.h>
#include <linux/mm.h>
extern volatile u32 *pFBBase;
int IoctlDspInit(struct fb_info *info, int *argp) {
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
int IoctlDspClose(struct fb_info *info, int *argp) {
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
int IoctlDspCmdq(struct fb_info *info, int *argp) {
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
int IoctlDspIdleStatus(struct fb_info *info, int *argp) {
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
int IoctlQueryBufIndex(struct fb_info *info, int *argp) {
  int iRet = false;
  int i = 0;
  int dwWaitCount = 0;
  int bufIndx = -1;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  LPDSP_CMD_BUF_INFO pDSPBufInfo;
  par = (struct rdcfb_info *)info->par;
  pDSPBufInfo = &(par->dspbufCMDBufInfo);
  mutex_lock(&(par->query_lock));
  for (i = 0; i <= X86DSP_CORE_BUF; i++) {
    if (i == X86DSP_CORE_BUF) {
      i = 0;
      if (dwWaitCount) {
        DelayByIO(par, 1);
        dwWaitCount--;
      } else {
        break;
      }
    }
    if ((false == pDSPBufInfo->bInUsed[i]) &&
        (pDSPBufInfo->dwHWDLastBufID != i)) {
      pDSPBufInfo->bInUsed[i] = true;
      bufIndx = i;
      iRet = true;
      break;
    };
  };
  mutex_unlock(&(par->query_lock));
  if (copy_to_user(OutBuf, &bufIndx, sizeof(int)))
    return -EFAULT;
  return iRet;
};
int IoctlQuerySharedBuffOffset(struct fb_info *info, int *argp) {
  int iRet = false;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  if (copy_to_user(OutBuf, &par->ulDSPUnCacheAligned, sizeof(int)))
    return -EFAULT;
  return iRet;
};
int IoctlQueryRGBBufIndex(struct fb_info *info, int *argp) {
  int iRet = false;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  if (copy_to_user(OutBuf, &par->dwLatestRGBBufID, sizeof(int)))
    return -EFAULT;
  return iRet;
};
int IoctlQueryPicFenceID(struct fb_info *info, int *argp) {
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
  for (i = 0; i < X86DSP_CORE_BUF; i++) {
    if ((pDSPBufInfo->dwPicFenceID[i] == queriedbufIndx) &&
        (pDSPBufInfo->bInUsed[i] == true)) {
      ENTRYPRINT(KERN_INFO "rdcfb: queriedbufIndx= %d in queue\n",
                 queriedbufIndx);
      iRet = false;
      break;
    }
  };
  if (copy_to_user(OutBuf, &iRet, sizeof(int)))
    return -EFAULT;
  return iRet;
};
int IoctlSetWaitingPics(struct fb_info *info, int *argp) {
  int iRet = 0;
  u32 *InBuf = argp;
  u32 *OutBuf = argp;
  int type = -1;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  if (get_user(type, InBuf))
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
int IoctlQueryWaitingPics(struct fb_info *info, int *argp) {
  int iRet = 0;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  if (copy_to_user(OutBuf, &par->dwWaitingPics, sizeof(int)))
    return -EFAULT;
  return iRet;
};
int IoctlFlushDSPandASIC(struct fb_info *info, int *argp) {
  int iRet = false, iRet1 = false, iRet2 = false, iRet3 = false;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  LPDSP_CMD_BUF_INFO pDSPBufInfo;
  par = (struct rdcfb_info *)info->par;
  pDSPBufInfo = &(par->dspbufCMDBufInfo);
  par = (struct rdcfb_info *)info->par;
  mutex_lock(&(par->flush_lock));
  do {
    iRet1 = DspIdleStatus(info, DSP1);
    iRet2 = DspIdleStatus(info, DSP2);
  } while ((!iRet1) || (!iRet2));
  DelayByIO(par, 10);
  do {
    iRet3 = AsicCRIdleStatus(info);
  } while (!iRet3);
  DelayByIO(par, 10);
  iRet = iRet1 | iRet2 | iRet3;
  DETAILPRINT(KERN_INFO "iRet1= %d , iRet2= %d, iRet3= %d\n", iRet1, iRet2,
              iRet3);
  if (iRet) {
    pDSPBufInfo->dwDecodeSliceID = 0;
    pDSPBufInfo->dwFireSliceID = pDSPBufInfo->dwDecodeSliceID;
    pDSPBufInfo->dwHWDLastBufID = 0;
    par->dwHWDLastBufID = HW_DECODER_IDLE;
    par->ulNeedResetVDec = true;
    memset(&pDSPBufInfo->bInUsed[0], 0, (X86DSP_CORE_BUF * sizeof(bool)));
    memset(&pDSPBufInfo->bOutNeedFire[0], 0, (X86DSP_CORE_BUF * sizeof(bool)));
    memset(&pDSPBufInfo->dwPicFenceID[0], 0, (X86DSP_CORE_BUF * sizeof(u32)));
    memset(&pDSPBufInfo->dwSliceID[0], 0, (X86DSP_CORE_BUF * sizeof(u32)));
    iRet = true;
  }
  mutex_unlock(&(par->flush_lock));
  if (copy_to_user(OutBuf, &iRet, sizeof(int)))
    return -EFAULT;
  return iRet;
}
int IoctlHWAsicInfo(struct fb_info *info, int *argp) {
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
  par->pdwCurrLumaBuf[fenceId] = lumaBuf;
  par->pdwCurrChromaBuf[fenceId] = chromaBuf;
  par->pdwDecodedRGBBuf[fenceId] = rgbBuf;
  iRet = true;
  if (copy_to_user(OutBuf, &iRet, sizeof(int)))
    return -EFAULT;
  return iRet;
};
int IoctlMMInit(struct fb_info *info, int *argp) {
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  u32 RetValue = 0;
  par = (struct rdcfb_info *)info->par;
  mutex_lock(&(par->mm_lock));
  if (!(par->bMMInit)) {
    RetValue = DspMapMem(info);
    if (copy_to_user(OutBuf, &RetValue, sizeof(u32)))
      return -EFAULT;
  };
  mutex_unlock(&(par->mm_lock));
  return 0;
};
int IoctlMMClose(struct fb_info *info, int *argp) {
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
int IoctlMalloc(struct fb_info *info, int *argp) {
  u32 ptr = 0;
  u32 size;
  u32 *InBuf = argp;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  mutex_lock(&(par->mm_lock));
  if (get_user(size, InBuf))
    return -EFAULT;
  ptr = (u32)xmalloc(size, MM_FBPHY_MODE);
  ptr = ptr - (u32)pFBBase;
  if (copy_to_user(OutBuf, &ptr, sizeof(u32)))
    return -EFAULT;
  mutex_unlock(&(par->mm_lock));
  return 0;
};
int IoctlRealloc(struct fb_info *info, int *argp) {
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
  ptr = (u32)xrealloc((void *)ptr, size);
  if (copy_to_user(OutBuf, &ptr, sizeof(u32)))
    return -EFAULT;
  mutex_unlock(&(par->mm_lock));
  return ptr;
};
int IoctlZalloc(struct fb_info *info, int *argp) {
  u32 ptr = 0;
  u32 size;
  u32 *InBuf = argp;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  mutex_lock(&(par->mm_lock));
  if (get_user(size, InBuf))
    return -EFAULT;
  ptr = (u32)xzalloc(size);
  if (copy_to_user(OutBuf, &ptr, sizeof(u32)))
    return -EFAULT;
  mutex_unlock(&(par->mm_lock));
  return ptr;
};
int IoctlFree(struct fb_info *info, int *argp) {
  int iRet = 0;
  u32 ptr = 0;
  u32 *InBuf = argp;
  u32 *OutBuf = argp;
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  mutex_lock(&(par->mm_lock));
  if (get_user(ptr, InBuf))
    return -EFAULT;
  xfree((void *)ptr);
  if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
    return -EFAULT;
  mutex_unlock(&(par->mm_lock));
  return iRet;
};
int IoctlCRIdleStatus(struct fb_info *info, int *argp) {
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
int IoctlAsicCRIdleStatus(struct fb_info *info, int *argp) {
  int iRet = 0;
  u32 *OutBuf = argp;
  iRet = AsicCRIdleStatus(info);
  if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
    return -EFAULT;
  return iRet;
};
int IoctlCRCmdq(struct fb_info *info, int *argp) {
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
  iRet = CRCmdq(info, size, (u32 *)cmdq);
  if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
    return -EFAULT;
  return iRet;
};
int IoctlIFCaps(struct fb_info *info, int *argp) {
  int iRet = 0;
  u32 dwCaps = 0;
  u32 *OutBuf = argp;
  dwCaps = IF_CAP_DSP_CR | IF_CAP_DSP | IF_CAP_MM | IF_CAP_CR;
  if (copy_to_user(OutBuf, &dwCaps, sizeof(u32)))
    return -EFAULT;
  return iRet;
};
int IoctlVPOSTOverlayInit(struct fb_info *info, int *argp) {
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
int IoctlVPOSTOverlayUpdate(struct fb_info *info, int *argp) {
  int iRet = 0;
  VIDEOINFO *pvinfo = (PVIDEOINFO)argp;
  u32 *OutBuf = argp;
  iRet = VPOSTOverlayUpdate(info, pvinfo);
  if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
    return -EFAULT;
  return iRet;
}
int IoctlVPOSTOverlayScale(struct fb_info *info, int *argp) {
  int iRet = 0;
  VIDEOINFO *pvinfo = (PVIDEOINFO)argp;
  u32 *OutBuf = argp;
  DBPRINT(KERN_ERR "IoctlVPOSTOverlayScale Entry. \n");
  iRet = VPOSTOverlayScale(info, pvinfo);
  if (copy_to_user(OutBuf, &iRet, sizeof(u32)))
    return -EFAULT;
  DBPRINT(KERN_ERR "IoctlVPOSTOverlayScale Leave. \n");
  return iRet;
}
int IoctlVPOSTOverlayStop(struct fb_info *info, int *argp) {
  int iRet = 0;
  iRet = VPOSTOverlayStop(info);
  return iRet;
}
int IoctlForTest(struct fb_info *info, int *argp) {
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
