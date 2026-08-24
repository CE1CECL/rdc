#ifndef _DSPIOCTL_H_
#define _DSPIOCTL_H_

#include "../rdcfb.h"

/*
 * Ioctl definition
 */
#define IOCTL_DSP_INIT                  _IOWR('R', 0x30, unsigned int)
#define IOCTL_DSP_CLOSE                 _IOWR('R', 0x31, unsigned int)
#define IOCTL_DSP_CMDQ                  _IOWR('R', 0x32, unsigned int)
#define IOCTL_DSP_IDLE_STATUS           _IOWR('R', 0x33, unsigned int)
#define IOCTL_HW_ASIC_INFO              _IOWR('R', 0x34, unsigned int)
#define IOCTL_QUERY_BUF_INDEX           _IOWR('R', 0x35, unsigned int)
#define IOCTL_QUERY_SHARED_BUFF_OFFSET  _IOWR('R', 0x36, unsigned int)
#define IOCTL_QUERY_RGB_BUF_INDEX       _IOWR('R', 0x37, unsigned int)
#define IOCTL_QUERY_PIC_FENCE_ID        _IOWR('R', 0x38, unsigned int)    
#define IOCTL_FLUSH_DSP_ASIC            _IOWR('R', 0x39, unsigned int)    
#define IOCTL_SET_WAITING_PIC           _IOWR('R', 0x3A, unsigned int)    
#define IOCTL_QUERY_WAITING_PIC         _IOWR('R', 0x3B, unsigned int) 

#define IOCTL_MM_INIT                   _IOWR('R', 0x50, unsigned int)
#define IOCTL_MM_CLOSE                  _IOWR('R', 0x51, unsigned int)
#define IOCTL_MM_MALLOC                 _IOWR('R', 0x52, unsigned int)
#define IOCTL_MM_REALLOC                _IOWR('R', 0x53, unsigned int)
#define IOCTL_MM_ZALLOC                 _IOWR('R', 0x54, unsigned int)
#define IOCTL_MM_FREE                   _IOWR('R', 0x55, unsigned int)

#define IOCTL_OVERLAY_INIT              _IOWR('R', 0x60, unsigned int)
#define IOCTL_OVERLAY_UPDATE            _IOWR('R', 0x61, unsigned int)
#define IOCTL_OVERLAY_STOP              _IOWR('R', 0x62, unsigned int)
#define IOCTL_OVERLAY_SCALE             _IOWR('R', 0x63, unsigned int)
#define IOCTL_VPOST_INIT                _IOWR('R', 0x65, unsigned int)
    
#define IOCTL_CR_IDLE_STATUS            _IOWR('R', 0x70, unsigned int)
#define IOCTL_ASIC_CR_IDLE_STATUS       _IOWR('R', 0x71, unsigned int)
#define IOCTL_CR_CMDQ                   _IOWR('R', 0x72, unsigned int)
#define IOCTL_IF_CAPS                   _IOWR('R', 0x73, unsigned int)
    
#define IOCTL_FOR_TEST          _IOWR('R', 0xFF, unsigned int)

/*
 * Interface Capability
 */
#define IF_CAP_DSP_CR   0x00000001
#define IF_CAP_DSP      0x00000002
#define IF_CAP_MM       0x00000004
#define IF_CAP_CR       0x00000008

/*
 * Ioctl functions
 */
int IoctlDspInit(struct fb_info *, int *);
int IoctlDspClose(struct fb_info *, int *);
int IoctlDspCmdq(struct fb_info *, int *);
int IoctlDspIdleStatus(struct fb_info *, int *);
int IoctlHWAsicInfo(struct fb_info *, int *);
int IoctlQueryBufIndex(struct fb_info *, int *);
int IoctlQuerySharedBuffOffset(struct fb_info *, int *);
int IoctlQueryRGBBufIndex(struct fb_info *, int *);
int IoctlQueryPicFenceID(struct fb_info *, int *);
int IoctlFlushDSPandASIC(struct fb_info *, int *);
int IoctlSetWaitingPics(struct fb_info *info, int *argp);
int IoctlQueryWaitingPics(struct fb_info *info, int *argp);

int IoctlMMInit(struct fb_info *, int *);
int IoctlMMClose(struct fb_info *, int *);
int IoctlMalloc(struct fb_info *, int *);
int IoctlRealloc(struct fb_info *, int *);
int IoctlZalloc(struct fb_info *, int *);
int IoctlFree(struct fb_info *, int *);

int IoctlCRIdleStatus(struct fb_info *, int *);
int IoctlAsicCRIdleStatus(struct fb_info *, int *);
int IoctlCRCmdq(struct fb_info *, int *);
int IoctlIFCaps(struct fb_info *, int *);

int IoctlVPOSTOverlayInit(struct fb_info *, int *);
int IoctlVPOSTOverlayUpdate(struct fb_info *info, int *argp);
int IoctlVPOSTOverlayScale(struct fb_info *info, int *argp);
int IoctlVPOSTOverlayStop(struct fb_info *, int *);

int IoctlForTest(struct fb_info *, int *);

#endif
