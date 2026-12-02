/*
 * linux/drivers/video/rdcfb.c -- Frame buffer device driver
 */

#include "rdcfb.h"
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <asm/uaccess.h>
#include <linux/sched.h>
#include <linux/workqueue.h>
#include <asm/io.h>

#include "Dsp/DspIoctl.h"
#include "Dsp/DspCtrl.h"
#include "Dsp/DspCmd.h"
#include "MM/memory.h"

#include <net/sock.h>
#include <net/netlink.h>
#include <linux/skbuff.h> 
#include <linux/proc_fs.h>

/* ------------------------------------------------------------------------- */
/* static global variables */

const char * const rdc_names[] = {"RDC Unknown","RDC M2010","RDC M2012","RDC M2013","RDC M2014","RDC M2200","RDC M2015"};

/* Module parameters */
char *mode_option __devinitdata = "640x480-8@60";

static bool mmio2d = false;
static bool irqon = true;
static bool No2d = false;


/* List of boards that we are trying to support */
static struct fb_ops rdcfb_ops = {
    .owner          = THIS_MODULE,
    .fb_open        = rdcfb_open,
    .fb_release     = rdcfb_release,
    .fb_check_var   = rdcfb_check_var,
    .fb_set_par     = rdcfb_set_par,
    .fb_setcolreg   = rdcfb_setcolreg,
    .fb_blank       = rdcfb_blank,
    .fb_pan_display = rdcfb_pan_display,
    .fb_fillrect    = rdcfb_fillrect,
    .fb_copyarea    = rdcfb_copyarea,
    .fb_imageblit   = rdcfb_imageblit,
    .fb_get_caps    = NULL, // svga_get_caps,
    .fb_sync        = rdcfb_sync,
    .fb_ioctl       = rdcfb_ioctl,
    .fb_mmap        = rdcfb_mmap
};


static struct pci_device_id rdc_devices[] __devinitdata = {
    {PCI_DEVICE(PCI_VENDOR_ID_RDC, 0x2010), .driver_data = CHIP_M2010},
    {PCI_DEVICE(PCI_VENDOR_ID_RDC, 0x2012), .driver_data = CHIP_M2012},
    {PCI_DEVICE(PCI_VENDOR_ID_RDC, 0x2013), .driver_data = CHIP_M2013},
    {PCI_DEVICE(PCI_VENDOR_ID_RDC, 0x2014), .driver_data = CHIP_M2014},
    {PCI_DEVICE(PCI_VENDOR_ID_RDC, 0x2200), .driver_data = CHIP_M2200},   
    {PCI_DEVICE(PCI_VENDOR_ID_RDC, 0x2015), .driver_data = CHIP_M2015},
    {0},
};

static struct pci_driver rdcfb_pci_driver = {
    .name        = "rdcfb",
    .id_table    = rdc_devices,
    .probe       = rdc_pci_probe,
    .remove      = __devexit_p(rdc_pci_remove),
    .suspend     = rdc_pci_suspend,
    .resume      = rdc_pci_resume,
};


static struct fb_var_screeninfo __devinitdata rdcfb_default_var = {
	.xres		= 640,
	.yres		= 480,
	.xres_virtual	= 640,
	.yres_virtual	= 480,
	.bits_per_pixel	= 8,
	.red		= {0, 8, 0},
	.green		= {0, 8, 0},
	.blue		= {0, 8, 0},
	.transp		= {0, 0, 0},
	.activate	= FB_ACTIVATE_NOW,
	.height		= -1,
	.width		= -1,
	.pixclock	= 39721,
	.left_margin	= 40,
	.right_margin	= 24,
	.upper_margin	= 32,
	.lower_margin	= 11,
	.hsync_len	= 96,
	.vsync_len	= 2,
	.vmode		= FB_VMODE_NONINTERLACED
};

#ifdef MODULE
MODULE_AUTHOR("(c) 2012 Carter Tsai rdc_fb@rdc.com.tw>");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("fbdev driver R0.0.1 for M2015");

module_param(mode_option, charp, 0444);
MODULE_PARM_DESC(mode_option, "Default video mode ('640x480-8@60', etc)");
module_param_named(mode, mode_option, charp, 0444);

MODULE_PARM_DESC(mode, "Default video mode ('640x480-8@60', etc) (deprecated)");

module_param(mmio2d, bool, 0444);
MODULE_PARM_DESC(mmio2d, "Default (false)");

module_param(irqon, bool, 0444);
MODULE_PARM_DESC(irqon, "Default (false)");
#endif

// Interrupt and Work Queue.
#define RDCFB_WORK_QUEUE "RdcfbWQ"
static struct workqueue_struct *rdcfb_wq = NULL;

static int iDSPIntCount = 1;
static int iHWIntCount = 1;

static struct sock *hotPlugEvent;
int nlpid;
int nlseq;
void *nldata;
bool bUserEvent = false;

long rdcrefresh_index[]=
{
    60000,
    0,
    0,
    50000,
    56000,
    59940,
    24000,
    70000,
    75000,
    80000,
    85000,
    90000,
    100000,
    120000,
    72000,
    65000
};

static __inline__ char* get_opt_string(const char *opt, const char *name)
{
    
    const char *p;
    int i;
    char *ret = NULL;
    ENTRYPRINT(KERN_INFO "rdcfb: get_opt_string()\n");
    p = opt + strlen(name);
    i=0;

    while(p[i] && p[i]!=',' && p[i]!=' ')
        i++;

    ret = kmalloc(i+1, GFP_KERNEL);

    if (ret)
    {
        strncpy(ret,p,i);
        ret[i]='\0';
    }
    return ret;
}


void vWaitEngIdle(struct rdcfb_info *par)
{
    u32  ulEngState, ulEngState2;
    
    DRAWPRINT(KERN_INFO "rdcfb: vWaitEngIdle()\n");
    if(par->b2DEnabled)
    {
        do  /* wait engine idle */
        {
            ulEngState = *((volatile u32*)(MMIOREG_ENG_STATUS));    
            ulEngState2 = *((volatile u32*)(MMIOREG_WRITE_PTR));        
        } while ((ulEngState & 0x80000000) || 
                ((ulEngState&0x3ffff) != (ulEngState2&0x3ffff)));
    }
}

void vCRWaitEngIdle(struct rdcfb_info *par)
{
    u32 ulReadPointor, ulWritePointor, ulEngState;
    
    DRAWPRINT(KERN_INFO "rdcfb: vCRWaitEngIdle()\n");
    if(par->b2DEnabled)
    {
        ulWritePointor = *((volatile u32*)(par->CMDQInfo.pjWritePort));
        ulWritePointor &= 0x3ffff;
    
        do  /* wait engine idle */
        {
            ulReadPointor = *((volatile u32*)(par->CMDQInfo.pjReadPort));
            ulEngState = *((volatile u32*)(par->CMDQInfo.pjEngStatePort));
        }
        while ((ulEngState & BIT12) || (ulWritePointor != ulReadPointor));
    }
}
void vEnable2D(struct fb_info *info)
{
    struct rdcfb_info * par = (struct rdcfb_info *)info->par;
    DRAWPRINT(KERN_INFO "rdcfb: vEnable2D()\n");

    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA4, 0xFE, 0x01);        /* enable 2D */

    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA3, ~0x20, 0x20);       /* enable flip */    

    writel(readl(MMIOREG_1ST_FLIP)|0x80000000, MMIOREG_1ST_FLIP); /* enable flip */

    if (!bInitCMDQInfo(info))
    {
        par->CMDQInfo.Disable2D(par);      
        return;
    }
        
    if (!bEnableCMDQ(par))
    {
        par->CMDQInfo.Disable2D(par);      
        return;
    }
}

void vCREnable2D(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    
    DRAWPRINT(KERN_INFO "rdcfb: vCREnable2D()\n");
    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA4, 0xFE, 0x01);        /* enable 2D */

    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA3, ~0x20, 0x20);       /* enable flip */    

    writel(readl(MMIOREG_1ST_FLIP)|0x80000000, MMIOREG_1ST_FLIP); /* enable flip */

    if (!bCRInitCMDQInfo(info))
    {
        vCRDisable2D(par);      
        return;
    }
        
    if (!bCREnableCMDQ(par))
    {
        vCRDisable2D(par);      
        return;
    }
    par->b2DEnabled = true; 
}


void vDisable2D(struct rdcfb_info *par)
{
    vWaitEngIdle(par);
    
    DRAWPRINT(KERN_INFO "rdcfb: vDisable2D()\n");
    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA4, 0xFE, 0x00);        /* disable 2D */

    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA3, ~0x20, 0x00);       /* disable flip */

    writel(readl(MMIOREG_1ST_FLIP)&(~0x80000000), MMIOREG_1ST_FLIP); /* disable flip */
}

void vCRDisable2D(struct rdcfb_info *par)
{
    vCRWaitEngIdle(par);
    
    DRAWPRINT(KERN_INFO "rdcfb: vCRDisable2D()\n");
    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA4, 0xFE, 0x00);        /* disable 2D */

    SetIndexRegMask(COLOR_CRTC_INDEX, 0xA3, ~0x20, 0x00);       /* disable flip */

    writel(readl(MMIOREG_1ST_FLIP)&(~0x80000000), MMIOREG_1ST_FLIP); /* disable flip */

    par->b2DEnabled = false;
}

void vNo2DNULLFun(struct rdcfb_info *par)
{
    return;
}

void vNo2DNULLFun_Info(struct fb_info *info)
{
    return;
}

bool bInitCMDQInfo(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    DRAWPRINT(KERN_INFO "rdcfb: bInitCMDQInfo()\n");

    par->CMDQInfo.pjCmdQBasePort    = MMIOREG_CMDQ_SET; 
    par->CMDQInfo.pjWritePort       = MMIOREG_WRITE_PTR;
    par->CMDQInfo.pjReadPort        = MMIOREG_ENG_STATUS;
    par->CMDQInfo.pjEngStatePort    = MMIOREG_ENG_STATUS;

    /* CMDQ mode Init */
    if (!mmio2d) 
    {
        par->CMDQInfo.ulCMDQType = VM_CMD_QUEUE;    
        par->CMDQInfo.pjCMDQVirtualAddr = info->screen_base + par->CMDQInfo.ulCMDQOffsetAddr;
        par->CMDQInfo.ulCurCMDQueueLen = par->CMDQInfo.ulCMDQSize - CMD_QUEUE_GUARD_BAND;
        par->CMDQInfo.ulCMDQMask = par->CMDQInfo.ulCMDQSize - 1 ; 
    }
    else if (mmio2d)
    {       
        par->CMDQInfo.ulCMDQType = VM_CMD_MMIO;        
    }
       
    return true;
}

bool bCRInitCMDQInfo(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    DRAWPRINT(KERN_INFO "rdcfb: bCRInitCMDQInfo()\n");

    par->CMDQInfo.pjCmdQCtrlPort    = CR_CTRL; 
    par->CMDQInfo.pjCmdQBasePort    = CR_BUFFER_START; 
    par->CMDQInfo.pjWritePort       = CR_BUFFER_WRITEPORT;
    par->CMDQInfo.pjReadPort        = CR_BUFFER_READPORT;
    par->CMDQInfo.pjCmdQEndPort     = CR_BUFFER_END; 
    par->CMDQInfo.pjEngStatePort    = CR_ENG_STATUS;

    /* CMDQ mode Init */
    if (!mmio2d) 
    {
        par->CMDQInfo.ulCMDQType = VM_CMD_QUEUE;    
        par->CMDQInfo.pjCMDQVirtualAddr = info->screen_base + par->CMDQInfo.ulCMDQOffsetAddr;
        par->CMDQInfo.ulCurCMDQueueLen = par->CMDQInfo.ulCMDQSize - CMD_QUEUE_GUARD_BAND;
        par->CMDQInfo.ulCMDQMask = par->CMDQInfo.ulCMDQSize - 1 ; 
    }
    else if (mmio2d)
    {
        par->CMDQInfo.ulCMDQType = VM_CMD_MMIO;        
    }
   
    return true;
}

bool bEnableCMDQ(struct rdcfb_info *par)
{
    ULONG ulVMCmdQBasePort = 0;
    
    DRAWPRINT(KERN_INFO "rdcfb: bEnableCMDQ()\n");
    vWaitEngIdle(par);  

    /* set CMDQ base */
    switch (par->CMDQInfo.ulCMDQType)
    {
    case VM_CMD_QUEUE:
        ulVMCmdQBasePort  = par->CMDQInfo.ulCMDQOffsetAddr >> 3;
 
        /* set CMDQ Threshold */
        ulVMCmdQBasePort |= 0xF0000000;               

        /* set CMDQ Size */
        switch (par->CMDQInfo.ulCMDQSize)
        {
        case CMD_QUEUE_SIZE_256K:
            ulVMCmdQBasePort |= 0x00000000;   
            break;

        case CMD_QUEUE_SIZE_512K:
            ulVMCmdQBasePort |= 0x04000000;   
            break;
      
        case CMD_QUEUE_SIZE_1M:
            ulVMCmdQBasePort |= 0x08000000;       
            break;
            
        case CMD_QUEUE_SIZE_2M:
            ulVMCmdQBasePort |= 0x0C000000;       
            break;        
            
        default:
            return false;
            break;
        }     
                                 
        *(ULONG *) (par->CMDQInfo.pjCmdQBasePort) = ulVMCmdQBasePort;         
        par->CMDQInfo.ulWritePointer = *(ULONG *) (par->CMDQInfo.pjWritePort) << 3;                 
        break;
        
    case VM_CMD_MMIO:
        /* set CMDQ Threshold */
        ulVMCmdQBasePort |= 0xF0000000;               
        ulVMCmdQBasePort |= 0x02000000;            /* MMIO mode */
        *(ULONG *) (par->CMDQInfo.pjCmdQBasePort) = ulVMCmdQBasePort;                                
        break;
        
    default:
        return false;
        break;
    }

    return true;
}

bool bCREnableCMDQ(struct rdcfb_info *par)
{
    ULONG ulVMCmdQCtrlPort = 0;
    
    DRAWPRINT(KERN_INFO "rdcfb: bCREnableCMDQ()\n");
    vCRWaitEngIdle(par);  

    /*  Default 2d command from video frame buffer (CR Bufffer), video / vpost is from MMIO  */
    ulVMCmdQCtrlPort = CRCTRL_ENABLE | CRCTRL_VPOSTMMIO | CRCTRL_VDISPMMIO | (CRCTRL_THRESHOLD << 8);

    /* set CMDQ base */
    switch (par->CMDQInfo.ulCMDQType)
    {
        case VM_CMD_QUEUE:
            *(ULONG *) (par->CMDQInfo.pjCmdQBasePort) = par->CMDQInfo.ulCMDQOffsetAddr;
            *(ULONG *) (par->CMDQInfo.pjCmdQEndPort) = par->CMDQInfo.ulCMDQOffsetAddr + DEFAULT_CMDQ_SIZE - 8;
            *(ULONG *) (par->CMDQInfo.pjCmdQCtrlPort) = ulVMCmdQCtrlPort;

            par->CMDQInfo.ulWritePointer = *(ULONG *) (par->CMDQInfo.pjWritePort) << 3;                 
            break;
            
        case VM_CMD_MMIO:
            ulVMCmdQCtrlPort &= ~(CRCTRL_ENABLE);

            *(ULONG *) (par->CMDQInfo.pjCmdQCtrlPort) = ulVMCmdQCtrlPort;        
            break;
            
        default:
            return false;
            break;
    }

    return true;
}

bool bNo2DNULLFun(struct rdcfb_info *par)
{
    return true;
}

u32 query_vesa_mode_serial(CBIOS_Extension *pCBiosExtension, u16 u16serial_num)
{
    CBIOS_ARGUMENTS *pCBiosArguments = &(pCBiosExtension->CBiosArguments);
    
    DISPPRINT(KERN_INFO "rdcfb: query_vesa_mode_serial()\n");
    pCBiosArguments->reg.x.AX = OEMFunction;
    pCBiosArguments->reg.x.BX = QuerySupportedMode;
    pCBiosArguments->reg.x.CX = u16serial_num;

    CInt10(pCBiosExtension);

    return pCBiosArguments->reg.x.AX;
}

/* return true if match item is fount */
bool find_modedb_item(struct fb_videomode *modedb, int *modedb_cnt, u32 xres, u32 yres, u32 refresh)
{
    int     i;
    
    DISPPRINT(KERN_INFO "rdcfb: find_modedb_item()\n");
    for (i = 0; i <= *modedb_cnt; i++)
    {
        if ((refresh == modedb[i].refresh) && (xres == modedb[i].xres) && (yres == modedb[i].yres))
            return true;
    }

    return false;
}

bool build_modedb(struct fb_info *info)
{
    u32     refresh, xres, yres;
    CBIOS_Extension CBiosExtension;   
    struct fb_videomode *modedb;
    struct rdcfb_info   *par = (struct rdcfb_info *)info->par;
    u16     u16serial_num = 0;
    int     modedb_cnt = 0;
    CBIOS_ARGUMENTS *pCBiosArguments = &CBiosExtension.CBiosArguments;
 
    DISPPRINT(KERN_INFO "rdcfb: build_modedb()\n");
    
    modedb = (struct fb_videomode*)kzalloc(64 * sizeof(struct fb_videomode), GFP_KERNEL);
    if(!modedb)
    {
        return false;
    }

    CBiosExtension.IOAddress = (USHORT)(par->usrio);
    CBiosExtension.VideoVirtualAddress = (ULONG)(info->screen_base);

    /* query mode list from VESA table */
    while ((query_vesa_mode_serial(&CBiosExtension, u16serial_num) == VBEFunctionCallSuccessful) && (modedb_cnt < 64))
    {
        refresh = rdcrefresh_index[pCBiosArguments->reg.lh.CH];
        xres = pCBiosArguments->reg.ex._EDX & 0xffff;
        yres = pCBiosArguments->reg.ex._EDX >>16;
        
        if (!find_modedb_item(modedb, &modedb_cnt, xres, yres, refresh))
        {
            modedb[modedb_cnt].xres = xres;
            modedb[modedb_cnt].yres = yres;
            modedb[modedb_cnt].refresh = refresh;
            modedb_cnt++;
        }
        
        u16serial_num++;
    } 

    /* query mode from LCD table */
    if (((par->DeviceInfo.ucDeviceID == LCD_ID)||(par->DeviceInfo.ucDeviceID == LCD2_ID)) && (modedb_cnt < 64))
    {
        pCBiosArguments->reg.x.AX = OEMFunction;
        pCBiosArguments->reg.x.BX = QueryLCDPanelSizeMode;
        pCBiosArguments->reg.lh.CL = 0;
        CInt10(&CBiosExtension);
            
        refresh = rdcrefresh_index[pCBiosArguments->reg.lh.CH];
        xres = pCBiosArguments->reg.ex._EDX & 0xffff;
        yres = pCBiosArguments->reg.ex._EDX >>16;
        
        if (!find_modedb_item(modedb, &modedb_cnt, xres, yres, refresh))
        {
            modedb[modedb_cnt].xres = xres;
            modedb[modedb_cnt].yres = yres;
            modedb[modedb_cnt].refresh = refresh;
            modedb_cnt++;
        }
    }

    par->modedb = modedb;
    par->modedb_cnt = modedb_cnt;
    return true;
}

__inline ULONG ulGetCMDQLength(struct rdcfb_info *par, u32 ulWritePointer, u32 ulCMDQMask)
{
    ULONG ulReadPointer;
    
    DRAWPRINT(KERN_INFO "rdcfb: ulGetCMDQLength()\n");
    ulReadPointer  = *((volatile ULONG *)(par->CMDQInfo.pjReadPort)) & 0x000FFFFF;        

    //return ((ulReadPointer << 3) - ulWritePointer - CMD_QUEUE_GUARD_BAND) & ulCMDQMask;
    return ((ulReadPointer << 3) + par->CMDQInfo.ulCMDQSize - ulWritePointer - CMD_QUEUE_GUARD_BAND) & ulCMDQMask;
}

u8 *pjRequestCMDQ(struct rdcfb_info *par, u32 ulDataLen)
{
    u8      *pjBuffer;
    ULONG   i, ulWritePointer, ulCMDQMask, ulCurCMDQLen, ulContinueCMDQLen;

    DRAWPRINT(KERN_INFO "rdcfb: pjRequestCMDQ()\n");

    mutex_lock(&(par->cr_lock));    
        
    ulWritePointer = par->CMDQInfo.ulWritePointer;
    ulContinueCMDQLen = par->CMDQInfo.ulCMDQSize - ulWritePointer;
    ulCMDQMask = par->CMDQInfo.ulCMDQMask;        
    
    if (ulContinueCMDQLen >= ulDataLen)
    {
        /* Get CMDQ Buffer */                
        if (par->CMDQInfo.ulCurCMDQueueLen < ulDataLen)
        {
            do
            {
                ulCurCMDQLen = ulGetCMDQLength(par, ulWritePointer, ulCMDQMask);
            } while (ulCurCMDQLen < ulDataLen);
            
            par->CMDQInfo.ulCurCMDQueueLen = ulCurCMDQLen;
        }
        
        pjBuffer = par->CMDQInfo.pjCMDQVirtualAddr + ulWritePointer;
        par->CMDQInfo.ulCurCMDQueueLen -= ulDataLen;            
        par->CMDQInfo.ulWritePointer = (ulWritePointer + ulDataLen) & ulCMDQMask;
        
        mutex_unlock(&(par->cr_lock));
        return pjBuffer;
    }
    else
    {   

        /* Fill NULL CMD to the last of the CMDQ */
        if (par->CMDQInfo.ulCurCMDQueueLen < ulContinueCMDQLen)
        {
            do
            {
                ulCurCMDQLen = ulGetCMDQLength(par, ulWritePointer, ulCMDQMask);
            } while (ulCurCMDQLen < ulContinueCMDQLen);
            
            par->CMDQInfo.ulCurCMDQueueLen = ulCurCMDQLen;
        }
    
        pjBuffer = par->CMDQInfo.pjCMDQVirtualAddr + ulWritePointer;
        
        for (i = 0; i<ulContinueCMDQLen/8; i++, pjBuffer+=8)
        {
            *(ULONG *)pjBuffer = (ULONG) PKT_NULL_CMD;
            *(ULONG *) (pjBuffer+4) = 0;
        }
        
        par->CMDQInfo.ulCurCMDQueueLen -= ulContinueCMDQLen;
        par->CMDQInfo.ulWritePointer = ulWritePointer = 0;
            
        /* Get CMDQ Buffer */    
        if (par->CMDQInfo.ulCurCMDQueueLen < ulDataLen)
        {
            do
            {
                ulCurCMDQLen = ulGetCMDQLength(par, ulWritePointer, ulCMDQMask);
            } while (ulCurCMDQLen < ulDataLen);

            par->CMDQInfo.ulCurCMDQueueLen = ulCurCMDQLen;
        }

        par->CMDQInfo.ulCurCMDQueueLen -= ulDataLen;
        pjBuffer = par->CMDQInfo.pjCMDQVirtualAddr + ulWritePointer;
        par->CMDQInfo.ulWritePointer = (ulWritePointer + ulDataLen) & ulCMDQMask;

        mutex_unlock(&(par->cr_lock));
        return pjBuffer;
    }
} /* end of pjRequestCmdQ() */


int rdcfb_sync(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    DRAWPRINT(KERN_INFO "rdcfb: rdcfb_sync()\n");

    /* wait engle idle */
    par->CMDQInfo.WaitEngIdle(par);
    return 0;
}

int rdcfb_ioctl(struct fb_info *info, unsigned int cmd, unsigned long arg)
{
    int __user *argp = (int __user *) arg;
    int iRet = 0;
    
    //ENTRYPRINT(KERN_INFO "rdcfb:IOCTL Entry, cmd = 0x%x \n", cmd);

    if (!argp)
        return -EINVAL;

    switch (cmd)
    {
        
        // DSP Control
        
        case IOCTL_DSP_INIT:
        iRet = IoctlDspInit(info, argp);
        break;

        case IOCTL_DSP_CLOSE:
        iRet = IoctlDspClose(info, argp);
        break;

        case IOCTL_DSP_CMDQ:
        iRet = IoctlDspCmdq(info, argp);
        break;

        case IOCTL_DSP_IDLE_STATUS:
        iRet = IoctlDspIdleStatus(info, argp);
        break;

        case IOCTL_HW_ASIC_INFO:
        iRet = IoctlHWAsicInfo(info, argp);
        break;

        case IOCTL_QUERY_BUF_INDEX:
        iRet = IoctlQueryBufIndex(info, argp);
        break;

        case IOCTL_QUERY_SHARED_BUFF_OFFSET:
        iRet = IoctlQuerySharedBuffOffset(info, argp);
        break;

        case IOCTL_QUERY_RGB_BUF_INDEX:
        iRet = IoctlQueryRGBBufIndex(info, argp);
        break;

        case IOCTL_QUERY_PIC_FENCE_ID:
        iRet = IoctlQueryPicFenceID(info, argp);
        break;

        case IOCTL_FLUSH_DSP_ASIC:
        iRet = IoctlFlushDSPandASIC(info, argp);
        break;

        case IOCTL_SET_WAITING_PIC:
        iRet = IoctlSetWaitingPics(info, argp);
        break;

        case IOCTL_QUERY_WAITING_PIC:
        iRet = IoctlQueryWaitingPics(info, argp);
        break;
         
        // Memory Management
        
        case IOCTL_MM_INIT:
        iRet = IoctlMMInit(info, argp);
        break;

        case IOCTL_MM_CLOSE:
        iRet = IoctlMMClose(info, argp);
        break;
        
        case IOCTL_MM_MALLOC:
        iRet = IoctlMalloc(info, argp);
        break;

        case IOCTL_MM_REALLOC:
        iRet = IoctlRealloc(info, argp);
        break;

        case IOCTL_MM_ZALLOC:
        iRet = IoctlZalloc(info, argp);
        break;

        case IOCTL_MM_FREE:
        iRet = IoctlFree(info, argp);
        break;

        // VPOST / Overlay Control
        case IOCTL_OVERLAY_INIT:     
        iRet = IoctlVPOSTOverlayInit(info, argp);
        break;

        // VPOST / Overlay Update
        case IOCTL_OVERLAY_UPDATE:     
        iRet = IoctlVPOSTOverlayUpdate(info, argp);
        break;

        // VPOST / Overlay Scale
        case IOCTL_OVERLAY_SCALE:     
        iRet = IoctlVPOSTOverlayScale(info, argp);
        break;

        // VPOST / Overlay Stop
        case IOCTL_OVERLAY_STOP:     
        iRet = IoctlVPOSTOverlayStop(info, argp);
        break;
        
        // Engine Control
        case IOCTL_CR_IDLE_STATUS:
        iRet = IoctlCRIdleStatus(info, argp);
        break;

        case IOCTL_ASIC_CR_IDLE_STATUS:
        iRet = IoctlAsicCRIdleStatus(info, argp);
        break;

        case IOCTL_CR_CMDQ:
        iRet = IoctlCRCmdq(info, argp);
        break;

        case IOCTL_IF_CAPS:
        iRet = IoctlIFCaps(info, argp);
        break;

        
        // Test Function
         
        case IOCTL_FOR_TEST:
        iRet = IoctlForTest(info, argp);
        break;

        default:            
            DBPRINT(KERN_ERR "rdcfb:IOCTL NOT support.\n");
            iRet = -EINVAL;
    };

    //ENTRYPRINT(KERN_INFO "rdcfb:IOCTL Exit \n");

    return iRet;
};

int rdcfb_mmap(struct fb_info *info, struct vm_area_struct *vma)
{
    unsigned long size = vma->vm_end - vma->vm_start;
    unsigned long offset = vma->vm_pgoff << PAGE_SHIFT;
    unsigned long pos;

    //ENTRYPRINT(KERN_INFO "rdcfb:mmap entry \n");
    
    MMPRINT(MM_INFO "start=0x%08x size=0x%08x offset=0x%08x \n", vma->vm_start, size, offset);
    
    if (vma->vm_pgoff > (~0UL >> PAGE_SHIFT))
        return -EINVAL;
    if (size > info->fix.smem_len)
        return -EINVAL;
    if (offset > info->fix.smem_len - size)
        return -EINVAL;

	/* Modify real physcial address and set vma offset as zero*/
    pos = (unsigned long)info->fix.smem_start + offset;
	vma->vm_pgoff = 0;
		
	MMPRINT(MM_INFO "pos=0x%08x \n", pos);

	vma->vm_page_prot = vm_get_page_prot(vma->vm_flags);
	
    return vm_iomap_memory(vma,pos,size);
}



void rdcfb_imageblit(struct fb_info *info, const struct fb_image *image)
{

    DRAWPRINT(KERN_INFO "rdcfb: imageblit(dx=%d, dy=%d, w=%d, h=%d, fg=0x%08x, bg=0x%08x, depth=%d\n", image->dx,image->dy, image->width,image->height,image->fg_color,image->bg_color,image->depth);
    cfb_imageblit(info, image);
}

void rdcfb_copyarea(struct fb_info *info, const struct fb_copyarea *area)
{
    PKT_SC  *pSingleCMD;
    u32 dy = area->dy, sy = area->sy, direction = 0x0;
    u32 sx = area->sx, dx = area->dx, width = area->width, height = area->height;
    int pitch;
    u32 color_mode;
    u32 cmdreg;
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    DRAWPRINT(KERN_INFO "rdcfb: copyarea(dx=%d, dy=%d, w=%d, h=%d, sx=%d, sy=%d\n", area->dx,area->dy, area->width,area->height,area->sx,area->sy);

    if (!width || !height)
        return;
    if(No2d)
    {
        cfb_copyarea(info, area);
        return;
    }
    if (sy < dy) {
        dy += height - 1;
        sy += height - 1;
        direction |= 0x100000;
    }

    if (sx < dx) {
        dx += width - 1;
        sx += width - 1;
        direction |= 0x200000;
    }

    switch (info->var.bits_per_pixel)
    {
        case 8:
            color_mode = 0x00;
            break;
        case 16:
            color_mode = 0x10;
            break;
        case 24:
        case 32:
            color_mode = 0x20;
            break;
        default:
            return;
    }

    pitch = info->fix.line_length;

    cmdreg = direction | color_mode | (0xCC << 8);
    
    if (!mmio2d)
    {
        pSingleCMD = (PKT_SC *) pjRequestCMDQ(par, PKT_SINGLE_LENGTH*8);

        RDCSetupSRCBase(pSingleCMD, 0x0);
        pSingleCMD++;
        RDCSetupDSTBase(pSingleCMD, 0x0);
        pSingleCMD++;
        RDCSetupSRCPitch(pSingleCMD, pitch);
        pSingleCMD++;    
        RDCSetupDSTPitchHeight(pSingleCMD, pitch, -1);
        pSingleCMD++;    
        RDCSetupSRCXY(pSingleCMD, sx, sy);
        pSingleCMD++;    
        RDCSetupDSTXY(pSingleCMD, dx, dy);
        pSingleCMD++;    
        RDCSetupRECTXY(pSingleCMD, width, height);
        pSingleCMD++;    
        RDCSetupCMDReg(pSingleCMD, cmdreg);        
      
        /* Update Write Pointer */
        mUpdateWritePointer;

    }
    else
    {
        /* wait engine idle */
        par->CMDQInfo.WaitEngIdle(par);

        /* Source Base Address */
        writel(0x0, MMIOREG_SRC_BASE);
        
        /* Destination Base Address */
        writel(0x0, MMIOREG_DST_BASE);
        
        /* src pitch */
        writel(pitch << 16, MMIOREG_SRC_PITCH);
        
        /* dst pitch */
        writel((pitch << 16) | 0x7FF, MMIOREG_DST_PITCH);
                     
        /* BitBlt Source Address */
        writel(((sx & MASK_SRC_X) << 16) | (sy & MASK_SRC_Y),  MMIOREG_SRC_XY);
        
        /* BitBlt Destination Address */
        writel(((dx & MASK_DST_X) << 16) | (dy & MASK_DST_Y),  MMIOREG_DST_XY);
        
        /* Dimension: width & height */
        writel(((width & MASK_RECT_WIDTH) << 16) | (height & MASK_RECT_WIDTH), MMIOREG_RECT_XY);

        /* GE Command */
        writel(cmdreg, MMIOREG_CMD);
    }

}

void rdcfb_iplan_fillrect(struct fb_info *info, const struct fb_fillrect *rect)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    u32     dwColorDepth;
    u32     rop;
    u32     dstbase, col;
    PKT_SC  *pSingleCMD;
    u32     cmdreg;

	col = 0;
    DRAWPRINT(KERN_INFO "rdcfb: rdcfb_iplan_fillrect()\n");

    if (info->var.bits_per_pixel == 8)
        dwColorDepth = 0x00;
    if (info->var.bits_per_pixel == 16)
        dwColorDepth = 0x10;
    else if (info->var.bits_per_pixel == 24 || info->var.bits_per_pixel == 32)
        dwColorDepth = 0x20;

    switch (rect->rop)
    {
        case ROP_XOR:
            rop = 0x5A;
            break;
        case ROP_COPY:
        default:
            rop = 0xF0;
            break;
    }
    
    DRAWPRINT(KERN_INFO "fillrect: rop %x\n",rop);
   
    switch (info->var.bits_per_pixel)
    {
        case 8:
            col = rect->color;
            break;
        case 16:
        case 32:
            col = ((u32 *) (info->pseudo_palette))[rect->color];
            break;
    }
    
    DRAWPRINT(KERN_INFO "fillrect: info->var.yoffset %x\n",info->var.yoffset);
    DRAWPRINT(KERN_INFO "fillrect: info->var.xoffset %x\n",info->var.xoffset);
    DRAWPRINT(KERN_INFO "fillrect: info->var.bits_per_pixel %x\n",info->var.bits_per_pixel);
    dstbase = info->var.xoffset * info->var.bits_per_pixel + info->var.yoffset * info->fix.line_length;

    cmdreg = dwColorDepth | (rop << 8);
    
    DRAWPRINT(KERN_INFO "fillrect: mmio2d %x\n",mmio2d);
    if (!mmio2d)
    {

        DRAWPRINT(KERN_INFO "rdcfb: CMDQ\n");
        pSingleCMD = (PKT_SC *) pjRequestCMDQ(par, PKT_SINGLE_LENGTH*10);
         
        DRAWPRINT(KERN_INFO "fillrect: info->fix.line_length %x\n",info->fix.line_length);
        RDCSetupDSTPitchHeight(pSingleCMD, info->fix.line_length, -1);
        pSingleCMD++;
        DRAWPRINT(KERN_INFO "fillrect: col %x\n",col);
        RDCSetupFG(pSingleCMD, col);
        pSingleCMD++;
        DRAWPRINT(KERN_INFO "fillrect: dstbase %x\n",dstbase);
        RDCSetupDSTBase(pSingleCMD, dstbase);
        pSingleCMD++;    
        DRAWPRINT(KERN_INFO "fillrect: rect->dx %x, rect->dy %x \n",rect->dx,rect->dy);
        RDCSetupDSTXY(pSingleCMD, rect->dx, rect->dy);
        pSingleCMD++;    
        DRAWPRINT(KERN_INFO "fillrect: rect->width %x, rect->height %x \n",rect->width,rect->height);
        RDCSetupRECTXY(pSingleCMD, rect->width, rect->height);
        pSingleCMD++;    
        DRAWPRINT(KERN_INFO "fillrect: cmdreg %x\n",cmdreg);
        RDCSetupCMDReg(pSingleCMD, cmdreg);  
        // Write Null Command
        pSingleCMD++; 
        RDCNullCmd(pSingleCMD);
        pSingleCMD++; 
        RDCNullCmd(pSingleCMD);
        pSingleCMD++; 
        RDCNullCmd(pSingleCMD);
        pSingleCMD++; 
        RDCNullCmd(pSingleCMD);
        
      
        // Update Write Pointer
        mUpdateWritePointer;

    }
    else
    {
        DRAWPRINT(KERN_INFO "rdcfb: mmio2d\n");
        /* wait engine idle */
        par->CMDQInfo.WaitEngIdle(par);
        
        writel(dstbase, MMIOREG_DST_BASE);
        DRAWPRINT(KERN_INFO " *MMIOREG_DST_BASE = 0x%08x\n", info->var.xoffset * info->var.bits_per_pixel + info->var.yoffset * info->fix.line_length);

        writel((info->fix.line_length << 16) | (MASK_DST_HEIGHT), MMIOREG_DST_PITCH);
        DRAWPRINT(KERN_INFO " *MMIOREG_DST_PITCH = 0x%08x\n", ((info->fix.line_length) << 16) | (MASK_DST_HEIGHT));

        writel((rect->dx << 16) | (rect->dy & 0xFFFF), MMIOREG_DST_XY);
        DRAWPRINT(KERN_INFO " *MMIOREG_DST_XY = 0x%08x\n", ((rect->dx << 16) | (rect->dy & 0xFFFF)));

        writel((rect->width << 16) | (rect->height & 0xFFFF), MMIOREG_RECT_XY);
        DRAWPRINT(KERN_INFO " *MMIOREG_RECT_XY = 0x%08x\n", ((rect->width << 16) | (rect->height & 0xFFFF)));

        writel(col, MMIOREG_FG);
        DRAWPRINT(KERN_INFO " *MMIOREG_FG = 0x%08x\n", col);

        writel(cmdreg, MMIOREG_CMD);                                          
        DRAWPRINT(KERN_INFO " *MMIOREG_CMD = 0x%08x\n", cmdreg);
    }
}

void rdcfb_fillrect(struct fb_info *info, const struct fb_fillrect *rect)
{    
    DRAWPRINT(KERN_INFO "rdcfb: fillrect(dx=%d, dy=%d, w=%d, h=%d, color=0x%08x, rop=0x%08x\n", rect->dx,rect->dy, rect->width,rect->height,rect->color,rect->rop);

    if(No2d)
    {
        cfb_fillrect(info, rect);
        return;
    }
    
    // Only support 8, 16, 24 and 32 bpp currently.
    if (info->var.bits_per_pixel == 8 ||
        info->var.bits_per_pixel == 16 || 
        info->var.bits_per_pixel == 24 || 
        info->var.bits_per_pixel == 32)
        rdcfb_iplan_fillrect(info, rect);
    else
        cfb_fillrect(info, rect);
}

/* ------------------------------------------------------------------------- */


/* Open framebuffer */

#ifdef RESOURCE_MANAGER
static void udp_reply(int pid,int seq,void *payload) 
{ 
    struct sk_buff *skb;
    struct nlmsghdr *nlh;
    int size = strlen(payload)+1;
    int len = NLMSG_SPACE(size);
    void *data;
    int ret;
     
    skb = alloc_skb(len, GFP_ATOMIC);
    if (!skb) 
        return;
    
    nlh = nlmsg_put(skb, pid, seq, 0, (int)payload, 0);
    nlh->nlmsg_flags = 0;
    data = NLMSG_DATA(nlh);
    memcpy(data, payload, size);
    NETLINK_CB(skb).portid = pid; // from kernel  
    NETLINK_CB(skb).dst_group = 0; // unicast 
    
    ret = netlink_unicast(hotPlugEvent, skb, pid, MSG_DONTWAIT); 
    if (ret <0)
    { 
        DETAILPRINT(KERN_INFO "send failed\n");
        return;
    }
     
    if (skb) 
        kfree_skb(skb);
        
    return;
} 

// Receive messages from netlink socket. 
static void udp_receive(struct sk_buff *skb) 
{ 
    u_int uid, pid, seq;
    void *data;
    struct nlmsghdr *nlh;
     
    nlh = (struct nlmsghdr *)skb->data;
    pid = NETLINK_CREDS(skb)->pid;
    uid = NETLINK_CREDS(skb)->uid.val;
    //sid = NETLINK_CB(skb).sid;
    seq = nlh->nlmsg_seq;
    data = NLMSG_DATA(nlh);
    //DETAILPRINT(KERN_INFO "recv skb from user space uid:%d pid:%d seq:%d,sid:%d\n",uid,pid,seq,sid);
    //DETAILPRINT(KERN_INFO "data is :%s\n",(char *)data);

    // Store data in global variable.
    nlpid = pid;
    nlseq = seq;
    nldata = data;
    bUserEvent = true;
    
    return;
}

//  HWDDpcRoutine(PVOID HwDeviceExtension, PVOID ASICDpc)
//  input:
//  1 HwDeviceExtension
//  2 ASICDpc means DPC routine is from ASIC or DSP interrupt
//  behavior:
//  1 Find approprivate DSP output buffer & Fire it to ASIC decoder 
//  2 For ASIC decoder DPC routine, we need to update some control variables
void HWDDpcRoutine(struct fb_info *info, void *ASICDpc)
{
    u32 dwCMDCount;
    u8 bOutId; //,*pjOutCMDBuffer;
    u32 i;
    struct rdcfb_info *par = (struct rdcfb_info *) info->par;
    volatile u32 *mmiovirt = (u32 *)(par->mmio_virt);
    //LPDUMPDECODER   pDumpDecodeInfo = &par->DumpVideoDecodeInfo;
    LPDSP_CMD_BUF_INFO pDSPBufInfo = &(par->dspbufCMDBufInfo);
    
    //ENTRYPRINT(KERN_INFO "HWDDpcRoutine() : Entry\n");

    if (par->dwDPCReEntry)
        DETAILPRINT(KERN_INFO "HWDDpcRoutine() : !!! Reentry !!!\n");
        
    par->dwDPCReEntry++;

    //
    // ASIS deocder interrupt occurs, we need to clear some control flags.
    if(*(u32*)ASICDpc)
    {
        // While ASIC decoder interupt occurs,
        // It means HW ASIC finishes command in ASIC decoder command buffer (DSP output buffer).
        // At that time, Driver needs to free relative variables
        bOutId = (u8)(par->dwHWDLastBufID);  
        if(bOutId < X86DSP_CORE_BUF)
        {
            //
            // Trigger ASIC performance software envet 
            // and then it will wake up thread to write result to file
            #if 0
            if ((pDumpDecodeInfo->bDumpASICPerf)    ||
                (pDumpDecodeInfo->bDumpASICCmdSize) ||
                (pDumpDecodeInfo->bDumpHWSequence))
            {
                if (pDumpDecodeInfo->bDumpASICPerf)
                {
                    ULONGLONG StartTime, EndTime, PeriodTime;
                    
                    StartTime = pDumpDecodeInfo->HWStart;
                    EndTime = pDumpDecodeInfo->HWEnd;
                    
                    if (EndTime >= StartTime)
                        PeriodTime = EndTime - StartTime;
                    else
                        PeriodTime = (int)EndTime + 1 + (0xffffffff - (int)StartTime);

                    pDumpDecodeInfo->ASICPerf = PeriodTime;
                }

                if (pDumpDecodeInfo->bDumpASICCmdSize)
                {
                    pjOutCMDBuffer = (pHWDE->pjVideoMemoryAddress + pDSPBufInfo->dwOutputCMDQBuf[bOutId]);
                    pDumpDecodeInfo->ulASICCMDCount = (*(volatile ULONG*)(pjOutCMDBuffer+4));
                }
                
                pDumpDecodeInfo->ulHWDEndFrame = pDSPBufInfo->dwFireSliceID;

                if (pDumpDecodeInfo->pASICPerfEvent)
                    pMultiMon->pfnSetEvent(pHWDE,pDumpDecodeInfo->pASICPerfEvent);

                if (pDumpDecodeInfo->pHWEndEvent)
                    pMultiMon->pfnSetEvent(pHWDE,pDumpDecodeInfo->pHWEndEvent); 
            }
            
            //
            // Trigger Decode performance software envet 
            // and then it will wake up thread to wrtie result to file
            if (pDumpDecodeInfo->bDumpDecodePerf)
            {
                ULONGLONG StartTime, EndTime, PeriodTime;
                
                ULONG   ulASICBufIndex = pDumpDecodeInfo->ulASICBufIndex;

                // Get DSP start time by DSP In/Out buffer index
                StartTime = pDumpDecodeInfo->DSPStart[ulASICBufIndex];
                EndTime = pDumpDecodeInfo->HWEnd;
                
                if (EndTime >= StartTime)
                    PeriodTime = EndTime - StartTime;
                else
                    PeriodTime = (int)EndTime + 1 + (0xffffffff - (int)StartTime);

                pDumpDecodeInfo->DecodePerf = PeriodTime;
            
                pDumpDecodeInfo->ulHWDEndFrame = pDSPBufInfo->dwFireSliceID;

                if (pDumpDecodeInfo->pDecodePerfEvent)
                    pMultiMon->pfnSetEvent(pHWDE,pDumpDecodeInfo->pDecodePerfEvent);
            }
            #endif
            
            //ShowOnScreen(info, par->pdwCurrLumaBuf[bOutId], par->pdwCurrChromaBuf[bOutId], 0, 0, 0, 1280, 720);
            //ShowOnScreen(info, par->pdwCurrDecodedBuf[bOutId], par->pdwDecodedRGBBuf[bOutId], 0, 0, 1280, 720);
            //NV12ToYUY2(info, par->pdwCurrDecodedBuf[bOutId], par->pdwDecodedRGBBuf[bOutId], 0, 0, 1280, 720);
            par->dwLatestRGBBufID = bOutId;

            // Keep last buffer index and next require don't use this buffer 
            pDSPBufInfo->dwHWDLastBufID = bOutId;

            // Wait ASIC decoder done to free DSP input
            // We can not free bInUsed flag in firing ASIC CMD,
            // Because DSP will rewrite DSP output buffer before ASIC decoder done.
            pDSPBufInfo->bInUsed[bOutId] = false;

            // To record next  Slice ID processed by ASIC decoder
            // The inital value of the variable is 0
            pDSPBufInfo->dwFireSliceID++;
            par->dwLastPicFenceID++;
            par->dwHWDLastBufID = HW_DECODER_IDLE;

            // To record ASIC Decoder DPC routine count
            // For mormal case, dwHDEDPCCount must equal to dwHWDEINTRCount
            par->dwHWDEDPCCount++;

            //
            // Need to reset ASIC decoder becasue of Input CMD buffer changing
            par->ulNeedResetVDec = true;

            // Send event to notify app there's a free buffer.
            if (hotPlugEvent && bUserEvent)
            {
                udp_reply(nlpid, nlseq, nldata);
                bUserEvent = false;
            };            
        }
    }

    //
    // To check All DSP buffers status
    for(i = 0; i < X86DSP_CORE_BUF; i++)
    {
        //
        // First condition is that the Slice ID of the Output buffer equals to dwFireSliceID
        // Second condition is that the buffer must be in inused status.
        // It means the buffer has correct slice data & parameters.
        // Thrid condition is that the buffer must be in NeedFires status.
        // It means the buffer is process by DSP.
        if((pDSPBufInfo->dwSliceID[i] == pDSPBufInfo->dwFireSliceID) &&
           (pDSPBufInfo->bInUsed[i]) &&
           (pDSPBufInfo->bOutNeedFire[i])) 
        {
            u32 ulWritePort = 0;
            u8 bLastASICCMD = false;
            u32 *pdwCMDQWritePort = (u32 *)(mmiovirt + (DECODERCR_CMDQWPORT >> 2));

            // To get ASIC CMD buffer virtual address
            //pjOutCMDBuffer = (pHWDE->pjVideoMemoryAddress + pDSPBufInfo->dwOutputCMDQBuf[i]);

            if ((i == 0) && (par->pjOutCMDBuffer0 == NULL))
                par->pjOutCMDBuffer0 = ioremap(((u32)info->fix.smem_start) + ((u32)pDSPBufInfo->dwOutputCMDQBuf[i]), 8);
            if ((i == 1) && (par->pjOutCMDBuffer1 == NULL))
                par->pjOutCMDBuffer1 = ioremap(((u32)info->fix.smem_start) + ((u32)pDSPBufInfo->dwOutputCMDQBuf[i]), 8);
            if ((i == 2) && (par->pjOutCMDBuffer2 == NULL))
                par->pjOutCMDBuffer2 = ioremap(((u32)info->fix.smem_start) + ((u32)pDSPBufInfo->dwOutputCMDQBuf[i]), 8);
            if ((i == 3) && (par->pjOutCMDBuffer3 == NULL))
                par->pjOutCMDBuffer3 = ioremap(((u32)info->fix.smem_start) + ((u32)pDSPBufInfo->dwOutputCMDQBuf[i]), 8);
            if ((i == 4) && (par->pjOutCMDBuffer4 == NULL))
                par->pjOutCMDBuffer4 = ioremap(((u32)info->fix.smem_start) + ((u32)pDSPBufInfo->dwOutputCMDQBuf[i]), 8);
            if ((i == 5) && (par->pjOutCMDBuffer5 == NULL))
                par->pjOutCMDBuffer5 = ioremap(((u32)info->fix.smem_start) + ((u32)pDSPBufInfo->dwOutputCMDQBuf[i]), 8);
                                                                                                
            // To save ASIC CMD buffer ID
            par->dwHWDLastBufID = (u32)i;
            //
            // To avoid the same DPS output would be fired twice on next DSP interrupt. 
            // We update DSP output buffer flag at that time.
            pDSPBufInfo->bOutNeedFire[i] = false;                 

            // The validated command number in offset 4 for ASIC deocder CR   
            if ((i == 0) && (par->pjOutCMDBuffer0 != NULL))
                dwCMDCount = (*(volatile u32*)(par->pjOutCMDBuffer0+4));
            else if ((i == 1) && (par->pjOutCMDBuffer1 != NULL))
                dwCMDCount = (*(volatile u32*)(par->pjOutCMDBuffer1+4));
            else if ((i == 2) && (par->pjOutCMDBuffer2 != NULL))
                dwCMDCount = (*(volatile u32*)(par->pjOutCMDBuffer2+4));
            else if ((i == 3) && (par->pjOutCMDBuffer3 != NULL))
                dwCMDCount = (*(volatile u32*)(par->pjOutCMDBuffer3+4));
            else if ((i == 4) && (par->pjOutCMDBuffer4 != NULL))
                dwCMDCount = (*(volatile u32*)(par->pjOutCMDBuffer4+4));
            else if ((i == 5) && (par->pjOutCMDBuffer5 != NULL))
                dwCMDCount = (*(volatile u32*)(par->pjOutCMDBuffer5+4));

            //iounmap(pjOutCMDBuffer);

            // Check BIT31 to decide if last CMD block for slice                
            bLastASICCMD = (dwCMDCount & BIT31)?0:1;
            par->bLastASICDecoderCMD = bLastASICCMD;

            // To filter BIT31 to get validated number of Decoder Command
            dwCMDCount = dwCMDCount & ~BIT31;           

            if ((par->bFireVDASIC) && 
                (dwCMDCount != 0))
            {
                IRQPRINT(KERN_ERR "HWDDpcRoutine() : HW ASIC CMDQ length : %d\n", dwCMDCount);
                // To record ASIC decoder operates which buffer
                #if 0
                if ((pDumpDecodeInfo->bDumpASICPerf) ||
                    (pDumpDecodeInfo->bDumpDecodePerf))
                    pDumpDecodeInfo->ulASICBufIndex = i;
                #endif

                if (par->ulNeedResetVDec)
                {
                    // Change Decoder CR setting
                    ResetDecoderCR(i, info);

                    // Set Need Reset Video decoder flag to FALSE
                    par->ulNeedResetVDec = false;
                    
                }

                // The CMD offset need subtract 2 because of the CMD offest includes structure header 4 DWORD.
                // The one cmd unit is 64 bits (2 DWORDs), so need subtract 2 to get real ASIC HW cmd content.
                ulWritePort = dwCMDCount - 2;

                if (bLastASICCMD)
                {                    
                    // To update decoder CR writeport setting & enable interrupt
                    *pdwCMDQWritePort = ulWritePort | BIT30;
                }
                else
                {
                    //if (!(pDumpDecodeInfo->bDumpASICPerf))
                    //{
                        // To update decoder CR write port setting, but disable interrupt
                        //*pdwCMDQWritePort = ulWritePort;
                    //}
                }
                break;
            }
            else
            {
                //
                // This case is for Null ASIC decoder or Zero ASIC command count
                //
                
                // Depend on last ASIC CMD flag to update below variables
                if (bLastASICCMD)
                {
                    // Keep last buffer index and next require don't use this buffer 
                    pDSPBufInfo->dwHWDLastBufID = i;
                    
                    // Null ASIC decoder case
                    // In this case, we need to clean all slices need be fired.
                    pDSPBufInfo->bInUsed[i] = false;   
                    par->dwHWDLastBufID = i;    
                    // update ASIC decode frame id
                    pDSPBufInfo->dwFireSliceID++;   
                    // Need to reset ASIC decoder becasue of Input CMD buffer changing
                    par->ulNeedResetVDec = true;
                }
            }
        }
    }
    
    par->dwDPCReEntry--;
    //ENTRYPRINT(KERN_INFO "HWDDpcRoutine() : Exit\n");
}

static void rdcfb_dpc(struct work_struct *work)
{
    struct WQ_DATA *wqData;
    struct rdcfb_info *par;
    u32 ulASICDPC = 0;

    //ENTRYPRINT(KERN_INFO "rdcfb_dpc() : Enter\n");

	wqData = container_of(work, struct WQ_DATA, task);
	par = (struct rdcfb_info *) ((wqData->info)->par);

    //mutex_lock(&(par->dpc_lock));
    spin_lock(&(par->dpc_sp_lock));

	if (par->dwDPCReEntry2)
        DETAILPRINT(KERN_INFO "rdcfb_dpc() : !!! Reentry !!!\n");
        
    par->dwDPCReEntry2++;

    if (par->dwDPCHandle & DPC_DSP0)
	{
	    iDSPIntCount++;
	    IRQPRINT(KERN_INFO "rdcfb_dpc() : DPC_DSP0(%d)\n", iDSPIntCount);
	    
	    ulASICDPC = false;
        HWDDpcRoutine(wqData->info, (void*)(&ulASICDPC));
        
        par->dwDPCHandle &= ~DPC_DSP0;
	}

	if (par->dwDPCHandle & DPC_DSP1)
	{
	    iDSPIntCount++;
	    IRQPRINT(KERN_INFO "rdcfb_dpc() : DPC_DSP1(%d)\n", iDSPIntCount);
	    
	    ulASICDPC = false;
        HWDDpcRoutine(wqData->info, (void*)(&ulASICDPC));
        
        par->dwDPCHandle &= ~DPC_DSP1;
	}
	
	if(par->dwHWDEINTRCount != par->dwHWDEDPCCount)
	{
	    iHWIntCount++;
	    IRQPRINT(KERN_INFO "rdcfb_dpc() : DPC_ASIC(%d)\n", iHWIntCount);

	    ulASICDPC = true;
        HWDDpcRoutine(wqData->info, (void*)(&ulASICDPC));
	}

	kfree(wqData);

    par->dwDPCReEntry2--;
    //mutex_unlock(&(par->dpc_lock));
    spin_unlock(&(par->dpc_sp_lock));
    
	//ENTRYPRINT(KERN_INFO "rdcfb_dpc() : Exit\n");
}

 irqreturn_t rdcfb_irq_handler(int irq, void *dev_id)
{
    //DETAILPRINT(KERN_INFO "rdcfb_irq_handler() : Enter\n");

    struct fb_info *info;
    struct rdcfb_info *par;
    volatile u32 *pulIntEnStatus, *pulStatus;
    u32 ulIntEnStatus, ulStatus;
    static struct WQ_DATA *wqData;
    u32 *pMMIOVirt;
    u32 dwDSP1INTR = 0;
    u32 dwDSP2INTR = 0;
    u32 dwHWDEINTR = 0;

    info = (struct fb_info *)dev_id;
    par = (struct rdcfb_info *) (info->par);
    pMMIOVirt = (u32 *)par->mmio_virt;
    pulIntEnStatus = pMMIOVirt + (INT_ENABLE >> 2);
    pulStatus = pMMIOVirt + (INT_STATES >> 2);
    ulIntEnStatus = *(volatile u32 *)(pMMIOVirt + (INT_ENABLE >> 2));
    ulStatus = *(volatile u32 *)(pMMIOVirt + (INT_STATES >> 2));

    // INT_DISP1_VSYNC
    if ((ulIntEnStatus & INT_ENABLE_Disp1_VSync) && (ulStatus & INT_DISP1_VSYNC))
    {               
        // For patching R3600 shuttle DSP MMIO can not be used issue.
        // Use Disp1 V-sync interrupt to check DSP status 
        if ((par->HWCAPS & ENG_CAPS_X86DSP_FAKEMMIO) && (par->dwUseDSP))
        {
            if (par->dwUsedDSPNums == 1)
                ulStatus |= INT_DSP1_STATES;

            if (par->dwUsedDSPNums == 2)
                ulStatus |= INT_DSP1_STATES |INT_DSP2_STATES;
        };

        *(volatile u32 *)pulStatus = INT_DISP1_VSYNC;
    };

    // INT_DSP1_STATES
    if ((ulIntEnStatus & INT_ENABLE_DSP1) && (ulStatus & INT_DSP1_STATES))
    {
        u32 dwDsp1Status1 = *(volatile u32 *)par->X86DSPInfo.DspCommon[X86DSP_CORE_1].pDSPRegStatus1;
	    LPDSP_CMD_BUF_INFO pDSPBufInfo = &par->dspbufCMDBufInfo;
        u32 dwBufIndex;        
        
        if(par->X86DSPInfo.bIsDSPINTEnable)
        {
            //IRQPRINT(KERN_INFO "rdcfb_irq_handler() : dwDsp1Status1 = %8X\n", dwDsp1Status1);
            if (dwDsp1Status1 & BIT4)
            {
                IRQPRINT(KERN_INFO "rdcfb_irq_handler() : INT_DSP1_STATES(%d)\n", iDSPIntCount);
                // To record DSP0 DPC routine handle
                par->dwDPCHandle |= DPC_DSP0;
                // get decoded buf index from DSP1 Status1 register
                dwBufIndex = dwDsp1Status1 >> 16;
                // Set DSP Output buffer bOutNeedFire flag, it means DSP decodes done.
                pDSPBufInfo->bOutNeedFire[dwBufIndex] = true;
                
                *(volatile u32 *)par->X86DSPInfo.DspCommon[X86DSP_CORE_1].pDSPRegStatus1 = (dwDsp1Status1 & ~BIT4);
                dwDSP1INTR = true;
            };
        };
        
        *(volatile u32 *)pulStatus = INT_DSP1_STATES;
    };

    // INT_DSP2_STATES
    if ((ulIntEnStatus & INT_ENABLE_DSP2) && (ulStatus & INT_DSP2_STATES))
    {
        u32 dwDsp2Status1 = *(volatile u32 *)par->X86DSPInfo.DspCommon[X86DSP_CORE_2].pDSPRegStatus1;
	    LPDSP_CMD_BUF_INFO pDSPBufInfo = &par->dspbufCMDBufInfo;
        u32 dwBufIndex;
        
        if(par->X86DSPInfo.bIsDSPINTEnable)
        {
            //IRQPRINT(KERN_INFO "rdcfb_irq_handler() : dwDsp2Status1 = %8X\n", dwDsp2Status1);
            if (dwDsp2Status1 & BIT4)
            {
                IRQPRINT(KERN_INFO "rdcfb_irq_handler() : INT_DSP2_STATES(%d)\n", iDSPIntCount);
                // To record DSP0 DPC routine handle
                par->dwDPCHandle |= DPC_DSP1;
                // get decoded buf index from DSP1 Status1 register
                dwBufIndex = dwDsp2Status1 >> 16;
                // Set DSP Output buffer bOutNeedFire flag, it means DSP decodes done.
                pDSPBufInfo->bOutNeedFire[dwBufIndex] = true;
                
                *(volatile u32*)par->X86DSPInfo.DspCommon[X86DSP_CORE_2].pDSPRegStatus1 = (dwDsp2Status1 & ~BIT4);
                dwDSP2INTR = true;
            };
        };
        
        *(volatile u32 *)pulStatus = INT_DSP2_STATES;
    };

    // INT_HW_DECODER
    if ((ulIntEnStatus & INT_ENABLE_HW_DECODER) && (ulStatus & INT_HW_DECODER))
    {
        // To record ASIC decoder Interrupt count
        // For normal case, 
        // dwHWDEINTRCount must equal to dwHWDEDPCCount after finishing ASIC decoder DPC         
        par->dwHWDEINTRCount++;
        
        *(volatile u32 *)pulStatus = INT_HW_DECODER;
        dwHWDEINTR = true;
    };

    // DSP0 & DSP1 & ASIC DPC Handle
    if (dwDSP1INTR | dwDSP2INTR | dwHWDEINTR)
    {
        wqData = kmalloc(sizeof(struct WQ_DATA), GFP_ATOMIC);
        wqData->info = info;
        
        INIT_WORK(&(wqData->task), rdcfb_dpc);
        queue_work(rdcfb_wq, &(wqData->task));
    };

    return IRQ_HANDLED;

    DETAILPRINT(KERN_INFO "rdcfb_irq_handler() : Exit\n");
}
#endif


int rdcfb_open(struct fb_info *info, int user)
{
    struct rdcfb_info *par;
    u32 *mmiovirt;
    unsigned int irq;
    u8 bValue;   
    par = (struct rdcfb_info *)info->par;

    ENTRYPRINT(KERN_INFO "rdcfb: rdcfb_open()\n");

    irq = par->irq;
    mmiovirt = (u32*)par->mmio_virt;

    mutex_lock(&(par->open_lock));

    if (irq)
    {
        if (irqon && !rdcfb_wq)
        {
            rdcfb_wq = create_workqueue(RDCFB_WORK_QUEUE);
            
            // Register IRQ
            request_irq(irq, 
                        rdcfb_irq_handler, 
                        IRQF_SHARED, 
                        "Rdcfb Interrupt Handler", 
                        (void *)(info));
    
            // Enable interrupt
            *(mmiovirt + (INT_ENABLE >> 2)) |= (INT_ENABLE_ALLMASK | 
                                                INT_ENABLE_DSP1 | 
                                                INT_ENABLE_DSP2 | 
                                                INT_ENABLE_HW_DECODER |
                                                INT_ENABLE_Disp1_VSync);
    
            // Enable VSYNC interrupt.
            bValue = GetIndexReg(par->usrio+COLOR_CRTC_INDEX, 0x11); 
            bValue = bValue | BIT4;            
            SetIndexReg(COLOR_CRTC_INDEX, 0x11, bValue);
        };
    }
    
    mutex_unlock(&(par->open_lock));
    ENTRYPRINT(KERN_INFO "rdcfb: rdcfb_open exit\n");

    return 0;
}

/* Close framebuffer */

int rdcfb_release(struct fb_info *info, int user)
{
    struct rdcfb_info *par;
    u32 *mmiovirt;
    //u8 bValue;
    unsigned int irq;    

    ENTRYPRINT(KERN_INFO "rdcfb: rdcfb_release()\n");

    par = (struct rdcfb_info *)info->par;
    irq = par->irq;
    mmiovirt = (u32*)par->mmio_virt;

    mutex_lock(&(par->open_lock));
/*    
    if (irqon && rdcfb_wq)
    {
        // Disable VSYNC interrupt.
        *(mmiovirt + (INT_ENABLE >> 2)) &= ~(INT_ENABLE_ALLMASK | 
                                            INT_ENABLE_DSP1 | 
                                            INT_ENABLE_DSP2 | 
                                            INT_ENABLE_HW_DECODER |
                                            INT_ENABLE_Disp1_VSync);

        // Disable VSYNC interrupt.
        bValue = GetIndexReg(par->usrio+COLOR_CRTC_INDEX, 0x11);
        SetIndexReg(COLOR_CRTC_INDEX, 0x11, bValue & ~BIT4);

        flush_workqueue(rdcfb_wq);
        destroy_workqueue(rdcfb_wq);
        rdcfb_wq = NULL;

        // Free IRQ
        free_irq(irq, (void *)(info));
    };
*/    
    mutex_unlock(&(par->open_lock));
    return 0;
}

/*
 *    rdc_check_var - Optional function. Validates a var passed in.
 *    @var: frame buffer variable screen structure
 *    @info: frame buffer structure that represents a single frame buffer
 *
 *    Checks to see if the hardware supports the state requested by
 *    var passed in.
 *
 *    Returns negative errno on error, or zero on success.
 */
int rdcfb_check_var(struct fb_var_screeninfo *var, struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    unsigned short  usserial_num = 0;
    long            lrefresh_rate;
    unsigned char   uccolor_depth;

    CBIOS_Extension CBiosExtension;
    CBIOS_ARGUMENTS *pCBiosArguments = &CBiosExtension.CBiosArguments;

    ENTRYPRINT(KERN_INFO "rdcfb: rdcfb_check_var()\n");

    DISPPRINT(KERN_INFO "rdcfb: var->xres = %d\n", var->xres);
    DISPPRINT(KERN_INFO "rdcfb: var->yres = %d\n", var->yres);
    DISPPRINT(KERN_INFO "rdcfb: var->bits_per_pixel = %d\n", var->bits_per_pixel);
    DISPPRINT(KERN_INFO "rdcfb: var->pixclock = %d\n", var->pixclock);
    
    CBiosExtension.IOAddress = (USHORT)(par->usrio);
    CBiosExtension.VideoVirtualAddress = (ULONG)(info->screen_base);

    /* HW neither support interlacte nor double-scaned mode */
    if (var->vmode & FB_VMODE_INTERLACED || var->vmode & FB_VMODE_DOUBLE)
        return -EINVAL;

    /* adjust 24 bpp to 32 bpp*/
    if (24 == var->bits_per_pixel)
        var->bits_per_pixel = 32;
        
    /* only support 8/16/32 bpp*/
    if (var->bits_per_pixel != 8 && var->bits_per_pixel != 16 &&
        var->bits_per_pixel != 32)
        return -EINVAL;

    /* compute refresh rate of requested mode */
    lrefresh_rate = 60000;
    
    //DETAILPRINT(KERN_INFO "  lrefresh_rate = %ld\n", lrefresh_rate);

    /* query mode list from VESA table */
    do {
        pCBiosArguments->reg.x.AX = OEMFunction;
        pCBiosArguments->reg.x.BX = QuerySupportedMode;
        pCBiosArguments->reg.x.CX = usserial_num;

        CInt10(&CBiosExtension);

        DISPPRINT(KERN_INFO "  pCBiosArguments->reg.ex._EDX & 0x0000FFFF(x) = %d\n", (int)pCBiosArguments->reg.ex._EDX & 0x0000FFFF);
        DISPPRINT(KERN_INFO "  pCBiosArguments->reg.ex._EDX >> 16(y) = %d\n", (int)pCBiosArguments->reg.ex._EDX >> 16);
        DISPPRINT(KERN_INFO "  (__u32)pCBiosArguments->reg.lh.CL(bpp) = %d\n", (__u32)pCBiosArguments->reg.lh.CL);
        DISPPRINT(KERN_INFO "  abs(lrefresh_rate - rdcrefresh_index[pCBiosArguments->reg.lh.CH]) = %ld\n", abs(lrefresh_rate - rdcrefresh_index[pCBiosArguments->reg.lh.CH]));
        
        /* check if x-res, y-res, refresh rate, and color depth are all match */
        if ((var->xres == (pCBiosArguments->reg.ex._EDX & 0x0000FFFF)) &&
            (var->yres == (pCBiosArguments->reg.ex._EDX >> 16)) &&
            (var->bits_per_pixel == (__u32)pCBiosArguments->reg.lh.CL) &&
            (abs(lrefresh_rate - rdcrefresh_index[pCBiosArguments->reg.lh.CH]) <= 330))
        {
            par->usvar_mode_num = pCBiosArguments->reg.x.BX;
            par->ucvar_rrate_index = pCBiosArguments->reg.lh.CH;
            DISPPRINT(KERN_INFO "  find match VESA mode 0x%x\n", par->usvar_mode_num);
            break;
        }
        usserial_num++;
    } while (pCBiosArguments->reg.x.AX == VBEFunctionCallSuccessful);

    /* query mode from LCD table */
    if (((par->DeviceInfo.ucDeviceID == LCD_ID)||(par->DeviceInfo.ucDeviceID == LCD2_ID)) && (pCBiosArguments->reg.x.AX != VBEFunctionCallSuccessful))
    {
        uccolor_depth = 0;
        do {
            pCBiosArguments->reg.x.AX = OEMFunction;
            pCBiosArguments->reg.x.BX = QueryLCDPanelSizeMode;
            pCBiosArguments->reg.lh.CL = uccolor_depth;
            CInt10(&CBiosExtension);
            
            /* check if x-res, y-res, refresh rate, and color depth are all match */
            if ((var->xres == (pCBiosArguments->reg.ex._EDX & 0x0000FFFF)) &&
                (var->yres == (pCBiosArguments->reg.ex._EDX >> 16)) &&
                (var->bits_per_pixel == (__u32)pCBiosArguments->reg.lh.CL) &&
                (abs(lrefresh_rate - rdcrefresh_index[pCBiosArguments->reg.lh.CH]) <= 330))
            {
                par->usvar_mode_num = pCBiosArguments->reg.x.BX;
                par->ucvar_rrate_index = pCBiosArguments->reg.lh.CH;
                DISPPRINT(KERN_INFO "  find match LCD mode 0x%x\n", par->usvar_mode_num);
                break;
            }
            uccolor_depth++;
        } while (pCBiosArguments->reg.x.AX == VBEFunctionCallSuccessful);
    }

    if (pCBiosArguments->reg.x.AX != VBEFunctionCallSuccessful)
    {
        DISPPRINT(KERN_INFO "  return -EINVAL\n");
        return -EINVAL;
    }
    /* check TV mode */
    
    /* Validate Mode by memory bandwidth */
    
    /* If LCD enable, validate mode by panel size */
    
    /* Do not allow to have real resoulution larger than virtual */
    DISPPRINT(KERN_INFO "  var->xres = %d\n", var->xres);
    DISPPRINT(KERN_INFO "  var->xres_virtual = %d\n", var->xres_virtual);
    DISPPRINT(KERN_INFO "  var->yres = %d\n", var->yres);
    DISPPRINT(KERN_INFO "  var->yres_virtual = %d\n", var->yres_virtual);

    if (var->xres > var->xres_virtual)
    {
        var->xres_virtual = var->xres;
        info->fix.line_length = (var->xres_virtual * (info->var.bits_per_pixel >> 3) + 7) & ~7;
    }

    if (var->yres > var->yres_virtual)
        var->yres_virtual = var->yres;

    DISPPRINT(KERN_INFO "  var->xres_virtual = %d\n", var->xres_virtual);
    DISPPRINT(KERN_INFO "  var->yres_virtual = %d\n", var->yres_virtual);

    switch (var->bits_per_pixel)
    {
        case 8:
            var->red.offset = var->green.offset = var->blue.offset = 0;
            var->red.length = var->green.length = var->blue.length = 8;
            var->transp.offset = var->transp.length = 0;
            break;
        case 15:
            var->red.offset = 10;
            var->green.offset = 5;
            var->blue.offset = 0;
            var->red.length = var->green.length = var->blue.length = 5;
            var->transp.offset = var->transp.length = 0;
            break;
        case 16:
            var->red.offset = 11;
            var->green.offset = 5;
            var->blue.offset = 0;
            var->red.length = 5;
            var->green.length = 6;
            var->blue.length = 5;
            var->transp.offset = var->transp.length = 0;
            break;
        case 24:
            var->red.offset = 16;
            var->green.offset = 8;
            var->blue.offset = 0;
            var->red.length = var->green.length = var->blue.length = 8;
            var->transp.offset = var->transp.length = 0;
            break;
        case 32:
            var->red.offset = 16;
            var->green.offset = 8;
            var->blue.offset = 0;
            var->red.length = var->green.length = var->blue.length = 8;
            var->transp.offset = 24;
            var->transp.length = 8;
            break;
    }

    if (var->xoffset > (var->xres_virtual - var->xres))
        var->xoffset = var->xres_virtual - var->xres;
    if (var->yoffset > (var->yres_virtual - var->yres))
        var->yoffset = var->yres_virtual - var->yres;

    var->red.msb_right = var->green.msb_right = var->blue.msb_right =
              var->transp.msb_right = 0;

    ENTRYPRINT(KERN_INFO " rdcfb_check_var() return 0\n");
    return 0;
}

/* Set video mode from par */

int rdcfb_set_par(struct fb_info *info)
{
    CBIOS_Extension             CBiosExtension;
    CBIOS_ARGUMENTS             *pCBiosArguments = &CBiosExtension.CBiosArguments;
    struct rdcfb_info           *par = (struct rdcfb_info *)info->par;
    CI_STATUS                   status;

    CBiosExtension.IOAddress = (USHORT)(par->usrio);
    CBiosExtension.VideoVirtualAddress = (ULONG)(info->screen_base);

    ENTRYPRINT(KERN_INFO "rdcfb: par->usvar_mode_num = 0x%x\n", par->usvar_mode_num);
    /* hide HWC */

    /* disable 2D */
    par->CMDQInfo.Disable2D(par);
    
    /* set refresh rate */
    pCBiosArguments->reg.x.AX = OEMFunction;
    pCBiosArguments->reg.x.BX = SetDisplay1RefreshRate;
    pCBiosArguments->reg.lh.CL = par->ucvar_rrate_index;
    status = CInt10(&CBiosExtension);

    /* set mode */
    pCBiosArguments->reg.x.AX = VBESetMode;
    pCBiosArguments->reg.x.BX = (0x4000 | par->usvar_mode_num);
    status = CInt10(&CBiosExtension);

    /* check if CINT10 fail or set mode fail */
    if ((status == ci_false) || (pCBiosArguments->reg.x.AX != VBEFunctionCallSuccessful))
    {
        DISPPRINT(KERN_INFO " rdcfb_set_par() return -EINVAL\n");
        return -EINVAL;
    }

    /* record real timing size*/
    par->dwscreenwidth  = CBiosExtension.wScrTimingWidth;
    par->dwscreenheight = CBiosExtension.wScrTimingHeight; 

    info->fix.visual = (info->var.bits_per_pixel == 8) ? FB_VISUAL_PSEUDOCOLOR : FB_VISUAL_DIRECTCOLOR;

    /* set pitch */
    pCBiosArguments->reg.x.AX = VBESetGetScanLineLength;
    pCBiosArguments->reg.lh.BL = 0x00;
    pCBiosArguments->reg.x.CX = (USHORT)info->var.xres_virtual;
    CInt10(&CBiosExtension);

    info->fix.line_length = (info->var.xres_virtual * (info->var.bits_per_pixel >> 3) + 7) & ~7;

    /* enable 2D */
    par->CMDQInfo.Enable2D(info);
    
    /* enable HWC */

    /* update display path info */
    pCBiosArguments->reg.x.AX = OEMFunction;
    pCBiosArguments->reg.x.BX = QueryDisplayPathInfo;
    CInt10(&CBiosExtension);
    
    if (pCBiosArguments->reg.x.AX == VBEFunctionCallSuccessful)
    {
        par->DeviceInfo.ucDeviceID = (pCBiosArguments->reg.ex._EBX & 0x000F0000) >> 16;
        par->DeviceInfo.ucDisplayPath = DISP1;
        par->DeviceInfo.ScalerConfig.EnableHorScaler = ((pCBiosArguments->reg.ex._EBX & 0x00200000) ? true : false);
        par->DeviceInfo.ScalerConfig.EnableVerScaler = ((pCBiosArguments->reg.ex._EBX & 0x00100000) ? true : false);
    }


    ENTRYPRINT(KERN_INFO " rdcfb_set_par() return 0\n");

    return 0;
}

/* Set a colour register */

int rdcfb_setcolreg(u_int regno, u_int red, u_int green, u_int blue,
                u_int transp, struct fb_info *info)
{
    CBIOS_Extension     CBiosExtension;
    CBIOS_ARGUMENTS     *pCBiosArguments = &CBiosExtension.CBiosArguments;
    u32                 ulARGBData;
    u32                 LUTformat;
    struct rdcfb_info   *par = (struct rdcfb_info *)info->par;

    DRAWPRINT(KERN_INFO "rdcfb: rdcfb_setcolreg(0x%x, 0x%x, 0x%x, 0x%x, 0x%x)\n", regno, red, green, blue, transp);

    CBiosExtension.IOAddress = (USHORT)(par->usrio);
    CBiosExtension.VideoVirtualAddress = (ULONG)(info->screen_base);

    /* 4F08 get RAMDAC format */
    pCBiosArguments->reg.x.AX = VBESetGetDACPaletteFormat;
    pCBiosArguments->reg.lh.BL = 0x01;
    CInt10(&CBiosExtension);

    if (pCBiosArguments->reg.x.AX != VBEFunctionCallSuccessful)
    {
        DISPPRINT(KERN_INFO "    pCBiosArguments->reg.x.AX(=0x%x) != VBEFunctionCallSuccessful\n", pCBiosArguments->reg.x.AX);
        return -EINVAL;
    }

    LUTformat = (u32)pCBiosArguments->reg.lh.BH;
     
    if (LUTformat == 6) /* gamma disabled */
    {
        if (info->var.bits_per_pixel == 8)
        {
            if(regno > 256) return 1;
        }
        else if((info->var.bits_per_pixel == 16) ||(info->var.bits_per_pixel == 32))
        {
            if(regno >= 16) return 1;
        }
        else
            return 1;


        switch(info->var.bits_per_pixel)
        {
            case 8:
                red &= 0xfc00;
                green &= 0xfc00;
                blue &= 0xfc00;
                red >>= 2;
                green >>= 2;
                blue >>= 2;

                ulARGBData = (red<<8) | green | (blue>>8);

                /* write palette */
                pCBiosArguments->reg.x.AX = VBELoadUnloadPaletteData;
                pCBiosArguments->reg.lh.BL = 0x00;
                pCBiosArguments->reg.x.CX = 0x01;
                pCBiosArguments->reg.x.DX = (USHORT)regno;
                pCBiosArguments->reg.ex._EDI = (ULONG)&ulARGBData;
                CInt10(&CBiosExtension);
                break;
            case 16:
                ((u32 *)(info->pseudo_palette))[regno] =
                    (red & 0xf800)|
                    ((green & 0xfc00) >> 5) |
                    ((blue & 0xf800) >> 11);
                break;
            case 32:

                red >>= 8;
                green >>= 8;
                blue >>= 8;
                ((u32 *)(info->pseudo_palette))[regno] =
                    (red << 16) | (green << 8) | (blue);
                break;
        }

    }
    else /* gamma enabled */
    {
        if(regno > 256)
            return 1;

        ulARGBData = (red<<8) | green | (blue>>8);
        /* write palette */
        pCBiosArguments->reg.x.AX = VBELoadUnloadPaletteData;
        pCBiosArguments->reg.lh.BL = 0x00;
        pCBiosArguments->reg.x.CX = 0x01;
        pCBiosArguments->reg.x.DX = (USHORT)regno;
        pCBiosArguments->reg.ex._EDI = (ULONG)&ulARGBData;
        CInt10(&CBiosExtension);
    }

    DRAWPRINT(KERN_INFO " rdcfb_setcolreg() return 0\n");    
    
    return 0;
}

/* Set the display blanking state */

int rdcfb_blank(int blank_mode, struct fb_info *info)
{
    int retvalue = 0;
    CBIOS_Extension     CBiosExtension;
    CBIOS_ARGUMENTS     *pcbios_arguments = &CBiosExtension.CBiosArguments;
    struct rdcfb_info   *par = (struct rdcfb_info *)info->par;
    
    DETAILPRINT(KERN_INFO "rdcfb: rdcfb_blank(blank_mode = %d)\n", blank_mode);

    CBiosExtension.IOAddress = (USHORT)(par->usrio);
    CBiosExtension.VideoVirtualAddress = (ULONG)(info->screen_base);

    pcbios_arguments->reg.x.AX = OEMFunction;
    pcbios_arguments->reg.x.BX = SetDevicePowerState;
    pcbios_arguments->reg.lh.CL = par->DeviceInfo.ucDeviceID;
    
    switch (blank_mode)
    {
        case FB_BLANK_UNBLANK:
            DISPPRINT(KERN_INFO "  FB_BLANK_UNBLANK");
            pcbios_arguments->reg.lh.DL = DPMS__ON;
            break;
        case FB_BLANK_NORMAL:
            DISPPRINT(KERN_INFO "  FB_BLANK_NORMAL");
            pcbios_arguments->reg.lh.DL = DPMS__ON;
            break;
        case FB_BLANK_HSYNC_SUSPEND:
            DISPPRINT(KERN_INFO "  FB_BLANK_HSYNC_SUSPEND");
            pcbios_arguments->reg.lh.DL = DPMS__STANDBY;
            break;
        case FB_BLANK_VSYNC_SUSPEND:
            DISPPRINT(KERN_INFO "  FB_BLANK_VSYNC_SUSPEND");
            pcbios_arguments->reg.lh.DL = DPMS__SUSPEND;
            break;
        case FB_BLANK_POWERDOWN:
            DISPPRINT(KERN_INFO "  FB_BLANK_VSYNC_SUSPEND");
            pcbios_arguments->reg.lh.DL = DPMS__OFF;
            break;
    }
    
    if (CInt10(&CBiosExtension))
    {
        if (pcbios_arguments->reg.x.AX == VBEFunctionCallSuccessful)
            retvalue = 0;
        else
            retvalue = -EINVAL;
    }
    else
        retvalue = -EINVAL;
    
    DETAILPRINT(KERN_INFO "rdcfb: rdcfb_blank return\n");

    return retvalue;
}


/* Pan the display */

int rdcfb_pan_display(struct fb_var_screeninfo *var, struct fb_info *info)
{
    unsigned int        offset;
    unsigned long       ul1stFlippingCmdReg;
    struct rdcfb_info   *par = (struct rdcfb_info *) info->par;
    
    ENTRYPRINT(KERN_INFO "rdcfb_pan_display(var->xoffset = %d, var->yoffset = %d)\n", var->xoffset, var->yoffset);

    offset = (var->yoffset * ((var->xres_virtual * (var->bits_per_pixel >>3) +7) & (~7))) +
             var->xoffset * (var->bits_per_pixel >> 3);

   
    if (par->HWCAPS & ENG_CAP_EXTENDFLIPADDRS)        
    {
        /* clear [28:3] base address of flipping control */
        ul1stFlippingCmdReg = *(ULONG *)MMIOREG_1ST_FLIP & (~MASK_1ST_FLIP_BASE_M2013);
        ul1stFlippingCmdReg |= (offset & MASK_1ST_FLIP_BASE_M2013);
    }else{
        /* clear [27:3] base address of flipping control */
        ul1stFlippingCmdReg = *(ULONG *)MMIOREG_1ST_FLIP & (~MASK_1ST_FLIP_BASE);
        /* combine base with uc1stFlippingCmdReg */
        ul1stFlippingCmdReg |= (offset & MASK_1ST_FLIP_BASE);
    }
    
    *(ULONG *)MMIOREG_1ST_FLIP = ul1stFlippingCmdReg;

    ENTRYPRINT(KERN_INFO " rdcfb_pan_display() return 0\n");
    
    return 0;
}


int __devinit rdc_identification(int chip)
{
    ENTRYPRINT(KERN_INFO "rdcfb: rdc_identification()\n");
    return CHIP_UNKNOWN;
}

int __devinit rdcfb_set_fbinfo(struct fb_info *info)
{
    struct rdcfb_info   *par = (struct rdcfb_info *) info->par;

    ENTRYPRINT(KERN_INFO "  rdcfb_set_fbinfo()\n");

    info->flags = 0
        | FBINFO_HWACCEL_IMAGEBLIT
        | FBINFO_HWACCEL_FILLRECT
        | FBINFO_HWACCEL_COPYAREA
        | FBINFO_HWACCEL_YPAN;

    info->var = rdcfb_default_var;
    info->monspecs.modedb = NULL;
    info->fbops = &rdcfb_ops;
    info->pseudo_palette = (void*) (par->pseudo_palette);
    
    info->pixmap.size = 64*1024;
    info->pixmap.buf_align = 8;
    info->pixmap.access_align = 32;
    info->pixmap.flags = FB_PIXMAP_SYSTEM;
    info->pixmap.scan_align = 1;

    strcpy(info->fix.id, rdc_names [par->chip]);
    info->fix.visual = (info->var.bits_per_pixel == 8) ? FB_VISUAL_PSEUDOCOLOR : FB_VISUAL_TRUECOLOR;
    info->fix.type = FB_TYPE_PACKED_PIXELS;
    info->fix.type_aux = 0;
    info->fix.xpanstep = 1;
    info->fix.ypanstep = 1;
    info->fix.ywrapstep = 0;
    info->fix.accel = FB_ACCEL_NONE;
    info->fix.line_length = (info->var.xres_virtual * (info->var.bits_per_pixel >> 3) + 7) & ~7;

    ENTRYPRINT(KERN_INFO "  Exit rdcfb_set_fbinfo()\n");

    return 0;
}

void MMIO2D_FUNC_INIT(struct rdcfb_info *par)
{
    
    par->CMDQInfo.Disable2D = (void *) vDisable2D;
    par->CMDQInfo.Enable2D = (void *) vEnable2D;
    par->CMDQInfo.WaitEngIdle = (void *) vWaitEngIdle;
    ENTRYPRINT(KERN_INFO "rdcfb: MMIO2D init");
}

void CMDQ_FUNC_INIT(struct rdcfb_info *par)
{
    par->CMDQInfo.Disable2D = (void *) vCRDisable2D;
    par->CMDQInfo.Enable2D = (void *) vCREnable2D ;
    par->CMDQInfo.WaitEngIdle = (void *) vCRWaitEngIdle;
    
    ENTRYPRINT(KERN_INFO "rdcfb: CMDQ init");
}

void No2D_FUNC_INIT(struct rdcfb_info *par)
{
    par->CMDQInfo.Disable2D   = (void *) vNo2DNULLFun;
    par->CMDQInfo.Enable2D    = (void *) vNo2DNULLFun_Info;
    par->CMDQInfo.WaitEngIdle = (void *) vNo2DNULLFun;
    par->b2DEnabled           = false;
    ENTRYPRINT(KERN_INFO "rdcfb: No 2D init");
}

void X86DSPInfoSetting(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;
    PX86DSP pX86DSP = (PX86DSP)&(par->X86DSPInfo);
    PDSPCOMMON pDSP1Common = (PDSPCOMMON)&(pX86DSP->DspCommon[X86DSP_CORE_1]);
    PDSPCOMMON pDSP2Common = (PDSPCOMMON)&(pX86DSP->DspCommon[X86DSP_CORE_2]);

    PDSPINFO pDsp1Info = (PDSPINFO)&(pX86DSP->DspInfo[X86DSP_CORE_1]);
    PDSPINFO pDsp2Info = (PDSPINFO)&(pX86DSP->DspInfo[X86DSP_CORE_2]);        
    PDSPCMDQ pDsp1CMDQ = (PDSPCMDQ)&(pX86DSP->DspInfo[X86DSP_CORE_1].DspCMDQCtrl);
    PDSPCMDQ pDsp2CMDQ = (PDSPCMDQ)&(pX86DSP->DspInfo[X86DSP_CORE_2].DspCMDQCtrl);

    //
    // This is temporary solution, not final procedure.
    //
    pX86DSP->dwVideoMemBase = 0; // Not used.
    pX86DSP->dwVideoMemSize = par->ulVRAMSize;

    // Boot + SW codec size & location
    pX86DSP->dwCore1BootSize = X86DSPBOOTSIZE_2M;
    info->fix.smem_len = info->screen_size = info->screen_size - pX86DSP->dwCore1BootSize;
    pDsp1Info->dwSWCodecSize = pX86DSP->dwCore1BootSize;
    pDsp1Info->dwSWCodecBase = info->fix.smem_len;
    
    pX86DSP->dwCore2BootSize = X86DSPBOOTSIZE_2M;
    info->fix.smem_len = info->screen_size = info->screen_size - pX86DSP->dwCore2BootSize;
    pDsp2Info->dwSWCodecSize = pX86DSP->dwCore2BootSize;
    pDsp2Info->dwSWCodecBase = info->fix.smem_len;

    //if (par->HWCAPS & ENG_CAPS_X86DSP_FAKEMMIO)
    pX86DSP->dwMMIOBase = (u32)par->mmio_virt;
    
    //
    // Init DSP1 Control regisrers MMIO address
    // It is for current X86DSP, Maybe we will modify it in future.
    pDSP1Common->pDSPRegStatus1       = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_STATUS1 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegStatus2       = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_STATUS2 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQStart     = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQSTART + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQEnd       = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQEND + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQWritePort = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQWPORT + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegCMDQReadPort  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQRPORT + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegSWCodecBase   = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_SWCODEC + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegFBSize        = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_FBSIZE + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegBootCode      = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_BOOTCODE + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegINTRoutine    = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_INTROUTINE + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegINTTABBase    = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_INTTABBASE + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegReMap         = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_REMAPCTRL + X86DSPREG_DSP0_BASE);    
    pDSP1Common->pDSPRegUnCacheBase1  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHEBASE1 + X86DSPREG_DSP0_BASE);   
    pDSP1Common->pDSPRegUnCacheSize1  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHESIZE1 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegUnCacheBase2  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHEBASE2 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegUnCacheSize2  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHESIZE2 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR0          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR0 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR1          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR1 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR2          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR2 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR3          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR3 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR4          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR4 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR5          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR5 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR6          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR6 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegGPR7          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR7 + X86DSPREG_DSP0_BASE);
    pDSP1Common->pDSPRegPowerSaving   = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_POWERSAVING + X86DSPREG_DSP0_BASE);
   
    pDsp1Info->dwCMDQStartAddr = (u32)pDSP1Common->pDSPRegCMDQStart;
    pDsp1Info->dwCMDQWritePort = (u32)pDSP1Common->pDSPRegCMDQWritePort;
    pDsp1Info->dwCMDQReadPort  = (u32)pDSP1Common->pDSPRegCMDQReadPort;
    pDsp1Info->dwCMDQEndAddr   = (u32)pDSP1Common->pDSPRegCMDQEnd;
    pDsp1Info->dwDSStatus1     = (u32)pDSP1Common->pDSPRegStatus1;
    
    //
    // Init DSP2 Control regisrers MMIO address
    // It is for current X86DSP, Maybe we will modify it in future.
    pDSP2Common->pDSPRegStatus1       = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_STATUS1 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegStatus2       = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_STATUS2 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQStart     = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQSTART + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQEnd       = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQEND + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQWritePort = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQWPORT + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegCMDQReadPort  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_CMDQRPORT + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegSWCodecBase   = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_SWCODEC + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegFBSize        = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_FBSIZE + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegBootCode      = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_BOOTCODE + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegINTRoutine    = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_INTROUTINE + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegINTTABBase    = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_INTTABBASE + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegReMap         = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_REMAPCTRL + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegUnCacheBase1  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHEBASE1 + X86DSPREG_DSP1_BASE);   
    pDSP2Common->pDSPRegUnCacheSize1  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHESIZE1 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegUnCacheBase2  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHEBASE2 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegUnCacheSize2  = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_UNCACHESIZE2 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR0          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR0 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR1          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR1 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR2          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR2 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR3          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR3 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR4          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR4 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR5          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR5 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR6          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR6 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegGPR7          = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_GPR7 + X86DSPREG_DSP1_BASE);
    pDSP2Common->pDSPRegPowerSaving   = (u32 *)(pX86DSP->dwMMIOBase + X86DSPREG_POWERSAVING + X86DSPREG_DSP1_BASE);
    
    pDsp2Info->dwCMDQStartAddr = (u32)pDSP2Common->pDSPRegCMDQStart;
    pDsp2Info->dwCMDQWritePort = (u32)pDSP2Common->pDSPRegCMDQWritePort;
    pDsp2Info->dwCMDQReadPort  = (u32)pDSP2Common->pDSPRegCMDQReadPort;
    pDsp2Info->dwCMDQEndAddr   = (u32)pDSP2Common->pDSPRegCMDQEnd;
    pDsp2Info->dwDSStatus1     = (u32)pDSP2Common->pDSPRegStatus1;

    //
    // CMDQ size & location
    pDsp1Info->dwCMDQSize = X86DSPCMDQSIZE_1M;
    info->fix.smem_len = info->screen_size = info->screen_size - pDsp1Info->dwCMDQSize;
    pDsp1Info->dwCMDQBase = info->fix.smem_len;
    
    pDsp2Info->dwCMDQSize = X86DSPCMDQSIZE_1M;
    info->fix.smem_len = info->screen_size = info->screen_size - pDsp2Info->dwCMDQSize;
    pDsp2Info->dwCMDQBase = info->fix.smem_len;

    //
    // Init DSP1 CMDQ Control structure
    pDsp1CMDQ->dwDSPCMDQPhysicalAddr = info->fix.smem_start +
                                       pDsp1Info->dwCMDQBase;
    pDsp1CMDQ->dwCMDQSize = pDsp1Info->dwCMDQSize;
    pDsp1CMDQ->dwFreeSize = pDsp1Info->dwCMDQSize;
    pDsp1CMDQ->dwCMDQMask = pDsp1Info->dwCMDQSize-1;

    //
    // Init DSP2 CMDQ Control structure
    pDsp2CMDQ->dwDSPCMDQPhysicalAddr = info->fix.smem_start +
                                       pDsp2Info->dwCMDQBase;
    pDsp2CMDQ->dwCMDQSize = pDsp2Info->dwCMDQSize;
    pDsp2CMDQ->dwCMDQMask = pDsp2Info->dwCMDQSize-1;

    //
    // Set uncache region
    info->fix.smem_len = info->screen_size = info->screen_size - DSP_BUF_32M;
    par->ulDSPUnCacheAligned = info->fix.smem_len;
}

/* PCI probe */
__devinit int rdc_pci_probe(struct pci_dev *dev, const struct pci_device_id *id)
{

    struct fb_info      *info;
    struct rdcfb_info   *par;
	struct file         *f;
    u16                 cmd;
	//mm_segment_t        fs;   
    int                 rc = 0;
    int                 DSPon = 0;
    CBIOS_Extension     CBiosExtension;
    CBIOS_ARGUMENTS     *pCBiosArguments = &CBiosExtension.CBiosArguments;


    ENTRYPRINT(KERN_INFO "rdcfb: rdc_pci_probe()\n");
    
    // asm("int $3");
    /* Ignore secondary VGA device because there is no VGA arbitration */
    if (! svga_primary_device(dev)) {
        dev_info(&(dev->dev), "rdcfb: ignoring secondary device\n");
        return -ENODEV;
    }

    /* Allocate and fill driver data structure */
    info = framebuffer_alloc(sizeof(struct rdcfb_info), &(dev->dev));
    DETAILPRINT(KERN_INFO "rdcfb:pci_probe allocate rdcfb_info\n");
    
    if (!info)
    {
        dev_err(&(dev->dev), "rdcfb: cannot allocate memory\n");
        return -ENOMEM;
    }

    par = (struct rdcfb_info *)info->par;
    mutex_init(&par->open_lock);
    mutex_init(&par->mm_lock);
    mutex_init(&par->cr_lock);
    mutex_init(&par->dpc_lock);
    mutex_init(&par->flush_lock);
    mutex_init(&par->query_lock);    
    mutex_init(&par->reset_lock);    
    spin_lock_init(&par->dpc_sp_lock);

    /* Reserve pixmap space. */
    info->pixmap.addr = kzalloc(64 * 1024, GFP_KERNEL);
    
    if (info->pixmap.addr == NULL)
    {
        dev_err(info->device, "Cannot reserve pixmap memory.\n");
        goto err_alloc_pixmap;
    }

    /* Prepare PCI device */
    rc = pci_enable_device(dev);
    DETAILPRINT(KERN_INFO "rdcfb:pci_probe Enable device\n");
    
    if (rc < 0)
    {
        dev_err(info->device, "rdcfb: cannot enable PCI device\n");
        goto err_enable_device;
    }

    rc = pci_request_regions(dev, "rdcfb");
    if (rc < 0) {
        dev_err(info->device, "rdcfb: cannot reserve framebuffer region\n");
        goto err_request_regions;
    }
    DETAILPRINT(KERN_INFO "rdcfb:pci_probe Request region\n");
    
    /* get physical FB address and size */
    info->fix.smem_start = pci_resource_start(dev, 0);
    info->screen_size = par->ulVRAMSize = pci_resource_len(dev, 0);

    DETAILPRINT(KERN_INFO "rdcfb:probe: frame base = 0x%x\n",(u32)info->fix.smem_start);
    DETAILPRINT(KERN_INFO "rdcfb:probe: frame size = 0x%x\n",(u32)info->screen_size);
    
    /* enable IO and mem if not already done */
    pci_read_config_word(dev, PCI_COMMAND, &cmd);   
    cmd |= (PCI_COMMAND_IO | PCI_COMMAND_MEMORY);
    pci_write_config_word(dev, PCI_COMMAND, cmd);

    /* Map physical FB address into kernel space */
    info->screen_base = pci_iomap(dev, 0, 0);
    //info->screen_base = ioremap(info->fix.smem_start,(1 << 24));
    
    if (! info->screen_base)
    {
        rc = -ENOMEM;
        dev_err(info->device, "rdcfb:probe iomap for framebuffer failed\n");
        goto err_fb_map;
    }

    /* get physical MMIO address and size */
    info->fix.mmio_start = pci_resource_start(dev, 1);
    info->fix.mmio_len = pci_resource_len(dev, 1);

    /* Map MMIO virtual address*/
    par->mmio_virt = pci_iomap(dev, 1, 0);
    if (! par->mmio_virt)
    {
        rc = -ENOMEM;
        dev_err(info->device, "rdcfb:probe iomap for mmio failed\n");
        goto err_mmio_map;
    }

    par->chip = id->driver_data & CHIP_MASK;
    DETAILPRINT(KERN_INFO "rdcfb:probe CHIP ID %d\n", par->chip);

    // To check DSP strap & frame buffer size minimum requirement
    if (par->chip == CHIP_M2015)
    {
        u32 u32HWStrap = 0;
        pci_read_config_dword(dev, 0x60, &u32HWStrap);

        DETAILPRINT(KERN_INFO "rdcfb:M2015 HW Starp 0x%x\n",u32HWStrap);
        if (u32HWStrap & (BIT13|BIT14))
        {
            if (par->ulVRAMSize > 0x02000000)
                DSPon = 1;
            else
            {
                DSPon = 0;                
                DETAILPRINT(KERN_INFO "rdcfb:Frame Buffer Size is too small, it can't enable DSP\n");
            }
        }
    }

    // Init X86DSP Information Structure
    //if (DSPon)
    if (par->ulVRAMSize > 0x02000000)
    {
        DETAILPRINT(KERN_INFO "rdcfb:probe DSP Init setting\n");
    
        info->fix.smem_len = info->screen_size = par->ulVRAMSize;

        // For patching R3600 shuttle DSP MMIO can not be used issue.
        // Fixed the last one mega of video memory as DSP MMIO
        if (par->chip == CHIP_M2015)
        {
            info->fix.smem_len = info->screen_size = par->ulVRAMSize - X86DSPCMDQSIZE_1M;
        }
        
        X86DSPInfoSetting(info);
    
        GetIndexReg(par->usrio+0x3d4, 0x71);
        SetIndexReg(0x3d4, 0x71, 0x80);
    }
    else
    {
        DETAILPRINT(KERN_INFO "rdcfb:Frame Buffer Size is too small, it can't enable DSP\n");
    }
    
    info->fix.smem_len = info->screen_size = info->screen_size - CAPTURE_RESERVED;

    DETAILPRINT(KERN_INFO "rdcfb:probe fix.seme_len+C  : %u\n",info->fix.smem_len+CAPTURE_RESERVED);

    /* Map VBIOS virtual address*/
    par->bios_virt = NULL;
    par->u32ROMType = 0;
 
    // Map C000
    if (!par->bios_virt)
    {
        if ((par->bios_virt = ioremap(0xC0000, BIOS_ROM_SIZE)))
        { 
            DISPPRINT(KERN_INFO " par->bios_virt = 0x%08x\n", (int)par->bios_virt);
            par->u32ROMType = 1;
            if (!((*(u16*)par->bios_virt == 0xAA55) && (*(u16*)(par->bios_virt+0x40) == PCI_VENDOR_RDC)))
            {
                DETAILPRINT(KERN_INFO " Not RDC VBIOS\n");
                pci_iounmap(dev, par->bios_virt);
                par->bios_virt = NULL;
                par->u32ROMType = 0;
            }                                                                         
	    }
    }

#if 0

   // read ROM file
   if (!par->bios_virt)
   {
        // memory allocate
        par->bios_virt = kzalloc(BIOS_ROM_SIZE, GFP_KERNEL);
        if (par->bios_virt != NULL)
        {
            par->u32ROMType = 2;
        }
        else
        {
            rc = -ENOMEM;
            DISPPRINT (KERN_INFO "Read BIOS ROM file: Mem Allocate Fail!!==\n");
            goto err_bios_map;
        }

        // open BIOS ROM file
        f = filp_open(BIOS_ROM_PATH_FILE, O_RDONLY,0);
        if (IS_ERR(f))
        {
            rc = -ENOMEM;
            DISPPRINT (KERN_INFO "BIOS ROM file \"/root/RDCVBIOS.ROM\" not found()==\n");
            goto err_bios_map;
        }
	    fs = get_fs();
	    set_fs(get_ds());
        // set ROM type
	    vfs_read(f,par->bios_virt,BIOS_ROM_SIZE,&f->f_pos);
	    set_fs(fs);
        filp_close (f,NULL);
    }
  
#endif

    DISPPRINT(KERN_INFO "rdcfb par->bios_virt = %x",par->bios_virt);
    DISPPRINT(KERN_INFO "rdcfb par->bios_virt = %x",*(par->bios_virt));
    /* get relocate-IO address */
    par->usrio = pci_resource_start(dev, 2);
    DETAILPRINT(KERN_INFO "rdcfb:probe par->usrio = 0x%x\n", par->usrio);

    /* BIOS data init */
    CBiosExtension.IOAddress = (USHORT)(par->usrio);
    pCBiosArguments->reg.x.AX = OEMFunction;
    pCBiosArguments->reg.x.BX = CINT10DataInit;
    pCBiosArguments->reg.ex._ECX = (unsigned long)par->bios_virt;
    CInt10(&CBiosExtension);

    /* CMDQ initialize */
    par->CMDQInfo.ulCMDQSize = DEFAULT_CMDQ_SIZE;
    info->fix.smem_len = info->screen_size = info->screen_size - par->CMDQInfo.ulCMDQSize;
    par->CMDQInfo.ulCMDQOffsetAddr = info->fix.smem_len;
    par->CMDQInfo.ulCMDQType = VM_CMD_QUEUE;
    par->HWCAPS = 0;
    switch(par->chip)
    {
        case CHIP_M2010: 
                MMIO2D_FUNC_INIT(par);
                mmio2d = true;
                break;
        case CHIP_M2200:
                mmio2d = false;
                No2d   = true;
                No2D_FUNC_INIT(par);
                DETAILPRINT(KERN_INFO "rdcfb: NO 2D()\n");
                break;
        case CHIP_M2014:
            par->HWCAPS |= ENG_CAPS_X86DSP_FAKEMMIO;
        case CHIP_M2013:       
        case CHIP_M2015:
            par->HWCAPS |= ENG_CAP_EXTENDFLIPADDRS;
        case CHIP_M2012:
        default:
            if(mmio2d)
                MMIO2D_FUNC_INIT(par);
            else
                CMDQ_FUNC_INIT(par);
            break;    
    }

    par->rev = 0;
    if (par->chip & CHIP_UNDECIDED_FLAG)
        par->chip = rdc_identification(par->chip);

    rdcfb_set_fbinfo(info);

    pCBiosArguments->reg.x.AX = OEMFunction;
    pCBiosArguments->reg.x.BX = QueryDisplayPathInfo;
    CInt10(&CBiosExtension);

    par->DeviceInfo.ucDeviceID = par->DeviceInfo.ucNewDeviceID = (u8)((pCBiosArguments->reg.ex._EBX & 0xf0000) >>16);
    DISPPRINT(KERN_INFO "rdcfb:probe  pCBiosArguments->reg.ex._EBX = 0x%lx\n", pCBiosArguments->reg.ex._EBX);
    par->DeviceInfo.ucDisplayPath = DISP1;

    /* Prepare startup mode */
    build_modedb(info);
  
    DETAILPRINT(KERN_INFO "rdcfb:probe  mode_option = %s\n", mode_option);
    rc = fb_find_mode(&(info->var), info, mode_option, par->modedb, par->modedb_cnt, NULL, 8);
    if (! ((rc == 1) || (rc == 2)))
    {
        dev_err(info->device, "mode %s not found\n", mode_option);
        goto err_find_mode;
    }

    /* allocate color map */
    rc = fb_alloc_cmap(&info->cmap, 256, 0);
    if (rc < 0) {
        dev_err(info->device, "cannot allocate colormap\n");
        goto err_alloc_cmap;
    }

    /* register fb_info structure */
    rc = register_framebuffer(info);
    DETAILPRINT(KERN_INFO "rdcfb:probe register_framebuffer\n");
    
    if (rc < 0) {
        dev_err(info->device, "cannot register framebuffer\n");
        goto err_reg_fb;
    }

    if (par->chip == CHIP_UNKNOWN)
        DETAILPRINT(KERN_INFO "rdcfb: fb%d, unknown chip\n",    info->node);

    /* Record a reference to the driver data */
    pci_set_drvdata(dev, info);
    DETAILPRINT(KERN_INFO "rdcfb:probe set drvdata\n");

    // Get IRQ number
    par->irq = dev->irq;
    DETAILPRINT(KERN_INFO "rdcfb:probe IRQ : %d\n", par->irq);
    DETAILPRINT(KERN_INFO "rdcfb:probe exit\n");
    
    return 0;

    /* Error handling */
err_reg_fb:
    fb_dealloc_cmap(&info->cmap);
err_find_mode:
err_alloc_cmap:
    if (par->u32ROMType == 1)
        iounmap(par->bios_virt);
    else if (par->u32ROMType == 2)
        kfree(par->bios_virt);
//err_bios_map:
    pci_iounmap(dev, par->mmio_virt);
err_mmio_map:
err_bios_map:
    pci_iounmap(dev, info->screen_base);
err_fb_map:
    pci_release_regions(dev);
err_request_regions:
/*    pci_disable_device(dev); */
err_enable_device:
    kfree(info->pixmap.addr);
err_alloc_pixmap:
    framebuffer_release(info);
    return rc;
}


/* PCI remove */

void __devexit rdc_pci_remove(struct pci_dev *dev)
{
    ENTRYPRINT(KERN_INFO "rdcfb: rdc_pci_remove()\n");
}

/* PCI suspend */

int rdc_pci_suspend(struct pci_dev* dev, pm_message_t state)
{
    ENTRYPRINT(KERN_INFO "rdcfb: rdc_pci_suspend()\n");
    return 0;
}


/* PCI resume */

int rdc_pci_resume(struct pci_dev* dev)
{
    ENTRYPRINT(KERN_INFO "rdcfb: rdc_pci_resume()\n");
    return 0;
}

MODULE_DEVICE_TABLE(pci, rdc_devices);

/* Parse user speficied options */

#ifndef MODULE
int  __init rdcfb_setup(char *options)
{
    char *opt;

    if (!options || !*options)
        return 0;

    DETAILPRINT(KERN_INFO "rdcfb: opetions = %s\n", options);
    
    while ((opt = strsep(&options, ',')) != NULL) {

        if (!*opt)
            continue;
        else if (!strncmp(opt, "mmio2d", 6))
            mmio2d = true;
        else if (!strncmp(opt, "mode=", 5))
            mode_option = get_opt_string(opt, "mode=");
        else if (!strncmp(opt, "irqon", 5))
            irqon = true;
    }

    return 0;
}
#endif

/* Cleanup */

void __exit rdcfb_cleanup(void)
{
    ENTRYPRINT(KERN_INFO "rdcfb: rdcfb_cleanup()\n");

    // Release netlink function.
    sock_release(hotPlugEvent->sk_socket);

    // Destroy work queue    
    flush_workqueue(rdcfb_wq);
    destroy_workqueue(rdcfb_wq);
    
    pci_unregister_driver(&rdcfb_pci_driver);
}

/* Driver Initialisation */

int __init rdcfb_init(void)
{
    struct netlink_kernel_cfg cfg = {
        .input = udp_receive,
    };
    ENTRYPRINT(KERN_INFO "rdcfb: rdcfb_init()\n");

#ifndef MODULE
    char *option = NULL;

    if (fb_get_options("rdcfb", &option))
        return -ENODEV;
    rdcfb_setup(option);
#endif

    // Register netlink function.
    hotPlugEvent = netlink_kernel_create(&init_net, NETLINK_USERSOCK, &cfg);
    return pci_register_driver(&rdcfb_pci_driver);
}

/* ------------------------------------------------------------------------- */

/* Modularization */

module_init(rdcfb_init);
module_exit(rdcfb_cleanup);

