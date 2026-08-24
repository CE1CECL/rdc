#ifndef _RDCFB_H_
#define _RDCFB_H_

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/string.h>
#include <linux/mm.h>
#include <linux/tty.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/fb.h>
#include <linux/svga.h>
#include <linux/init.h>
#include <linux/pci.h>
#include <linux/console.h> /* Why should fb driver call console functions? because acquire_console_sem() */
#include <video/vga.h>
#include <linux/interrupt.h>
#include <linux/spinlock.h>
//#include <linux/soft-fp.h>


#include "typedef.h"
#include "CInt10.h"
#include "Dsp/DspCmd.h"
#include "Dsp/DspCtrl.h"

#define     RDCFB_FUNENTRY             0
#define     RDCFB_DRAWINFO             0
#define     RDCFB_DETAILINFO           0
#define     RDCFB_IRQINFO              0
#define     RDCFB_MMINFO               0
#define     RDCFB_DISPINFO             0
#define     RDCFB_DBINFO               0

#ifndef __devinit
#define __devinit
#endif

#ifndef __devexit
#define __devexit
#endif

#ifndef __devinitdata
#define __devinitdata
#endif

#ifndef __devexit_p
#define __devexit_p
#endif

#define MM_INFO KERN_INFO //KERN_ERR

#if RDCFB_FUNENTRY
    #define ENTRYPRINT(fmt, args...)   printk(fmt, ##args)
#else
    #define ENTRYPRINT(fmt, args...)
#endif

#if RDCFB_DRAWINFO
    #define DRAWPRINT(fmt, args...)    printk(fmt, ##args)
#else
    #define DRAWPRINT(fmt, args...)
#endif

#if RDCFB_DETAILINFO
    #define DETAILPRINT(fmt, args...)    printk(fmt, ##args)
#else
    #define DETAILPRINT(fmt, args...)
#endif

#if RDCFB_DISPINFO
#define DISPPRINT(fmt,args...)   printk(fmt, ##args)
#else
#define DISPPRINT(fmt,args...)
#endif

#if RDCFB_IRQINFO
    #define IRQPRINT(fmt, args...)    printk(fmt, ##args)
#else
    #define IRQPRINT(fmt, args...)
#endif

#if RDCFB_MMINFO
    #define MMPRINT(fmt, args...)    printk(fmt, ##args)
#else
    #define MMPRINT(fmt, args...)
#endif

#if RDCFB_DBINFO
    #define DBPRINT(fmt, args...)    printk(fmt, ##args)
#else
    #define DBPRINT(fmt, args...)
#endif

// VPOST / Overlay BASE
#define VPOSTBASE       0x0B900000 // Offset : 185 MB
#define OVERLAYBASE0    0x0BD00000 // Offset : 189 MB
#define OVERLAYBASE1    0x0C100000 // Offset : 193 MB
#define OVERLAYBASE2    0x0C500000 // Offset : 197 MB

#define MASK_1ST_FLIP_BASE          0x0FFFFFF8
#define BIOS_ROM_PATH_FILE "/root/RDCVBIOS.ROM"

/* Eng Reg. Definition */  
/* MMIO Reg */
#define MMIOREG_SRC_BASE    (par->mmio_virt + 0x8000)                
#define MMIOREG_SRC_PITCH   (par->mmio_virt + 0x8004)
#define MMIOREG_DST_BASE    (par->mmio_virt + 0x8008)
#define MMIOREG_DST_PITCH   (par->mmio_virt + 0x800C)
#define MMIOREG_DST_XY      (par->mmio_virt + 0x8010)
#define MMIOREG_SRC_XY      (par->mmio_virt + 0x8014)
#define MMIOREG_RECT_XY     (par->mmio_virt + 0x8018)
#define MMIOREG_FG          (par->mmio_virt + 0x801C)
#define MMIOREG_BG          (par->mmio_virt + 0x8020)
#define MMIOREG_FG_SRC      (par->mmio_virt + 0x8024)
#define MMIOREG_BG_SRC      (par->mmio_virt + 0x8028)
#define MMIOREG_MONO1       (par->mmio_virt + 0x802C)
#define MMIOREG_MONO2       (par->mmio_virt + 0x8030)
#define MMIOREG_CLIP1       (par->mmio_virt + 0x8034)
#define MMIOREG_CLIP2       (par->mmio_virt + 0x8038)
#define MMIOREG_CMD         (par->mmio_virt + 0x803C)
#define MMIOREG_1ST_FLIP    (par->mmio_virt + 0x8040)
#define MMIOREG_CMDQ_SET    (par->mmio_virt + 0x8044)
#define MMIOREG_WRITE_PTR   (par->mmio_virt + 0x8048)
#define MMIOREG_ENG_STATUS  (par->mmio_virt + 0x804C)
#define MMIOREG_CFC         (par->mmio_virt + 0x8050)

#define MMIOREG_PAT         (par->mmio_virt + 0x8100)    

// VIDEO Register definition VPOST
#define MMIOBASE_VIDEO                  (par->mmio_virt + 0x600)
#define VP_VIDEO_SIZE                   (par->mmio_virt + 0x620)
#define VP_RO_REG                       (par->mmio_virt + 0x624)
#define VP_PARAMETERS_QUALITY           (par->mmio_virt + 0x628)
#define VP_COLOR_ENHANCE_CTL1           (par->mmio_virt + 0x630)
#define VP_COLOR_ENHANCE_CTL2           (par->mmio_virt + 0x634)
#define VP_COLOR_ENHANCE_CTL3           (par->mmio_virt + 0x638)
#define VP_COLOR_ENHANCE_CTL4           (par->mmio_virt + 0x63C)
#define VP_H_SCALE                      (par->mmio_virt + 0x640)
#define VP_V_SCALE                      (par->mmio_virt + 0x644)
#define VP_CSC_CTL                      (par->mmio_virt + 0x648)
#define VP_PULL_DOWN                    (par->mmio_virt + 0x64C)
#define VP_SUB_PIC_STRIDE_CONTROL       (par->mmio_virt + 0x650)
#define VP_SUB_PIC_START                (par->mmio_virt + 0x654)
#define VP_SUB_PIC_4X16_RAM_TABLE       (par->mmio_virt + 0x658)
#define VP_STREAM_CTL                   (par->mmio_virt + 0x660)
#define VP_SW_SRC_BUF_LUMA_START        (par->mmio_virt + 0x664)
#define VP_SW_SRC_BUF_CHROMA_START      (par->mmio_virt + 0x668)
#define VP_SRC_BUF_STRIDE               (par->mmio_virt + 0x66C)
#define VP_DEST_FB0                     (par->mmio_virt + 0x670)
#define VP_DEST_FB1                     (par->mmio_virt + 0x674)
#define VP_DEST_FB2                     (par->mmio_virt + 0x678)
#define VP_DEST_STRIDE                  (par->mmio_virt + 0x67C)
#define VP_YV12_Y_Base                  (par->mmio_virt + 0x664)
#define VP_YV12_U_Base                  (par->mmio_virt + 0x668)
#define VP_YV12_V_Base                  (par->mmio_virt + 0x680)
#define VP_ROTATION_CTL                 (par->mmio_virt + 0x684)

// video post states
#define VPS_STREAM_YUY2                 0
#define VPS_STREAM_NV12                 0x10000000
#define VPS_STREAM_YV12                 0x20000000
#define VPS_TRIPLE_BUFFER               BIT26
#define VPS_DOUBLE_BUFFER               0
#define VPS_SINGLE_BUFFER               BIT6
#define VPS_SRC_CAPTURE                 0x02000000
#define VPS_SRC_SW                      0
#define VPS_WAVE_MODE                   0
#define VPS_BOB_MODE                    BIT23
#define VPS_SRC_CHROMINANCE_FRAME       0
#define VPS_SRC_CHROMINANCE_FIELD       BIT20
#define VPS_INVERSE_INPUT_FIELD         BIT19
#define VPS_FRAME_TO_FIELD              BIT18
#define VPS_FIELD_TO_FRAME              BIT17
#define VPS_SUB_PIC_FLIP                BIT15
#define VPS_INT_ENABLE                  BIT7
#define VPS_SRC_INPUT_TOP               0
#define VPS_SRC_INPUT_BOTTOM            BIT5
#define VPS_SRC_SW_FLIP                 BIT4
#define VPS_ENABLE                      BIT27
#define VPS_END_FRAME_STATUS            BIT0
#define VPS_SCALE_ENABLE                BIT31
#define VPS_SCALE_DOWN                  BIT30
#define VPS_ENABLE_PULL_DOWN            BIT15
#define VPS_FLIP_CTL_10                 BIT17   // FIFO Depth of VPOST Flip Control Engine
#define VPS_SRC_UV_FIELD_IN_PLANAR      BIT20
#define VPS_SUB_PIC_ENABLE              BIT16
#define VPS_CSC_ENABLE                  BIT30
#define VPS_RGB16_OUTPUT                0
#define VPS_RGB32_OUTPUT                BIT31
#define VPS_ROTATION_ENABLE             BIT31
#define VPS_IDEL_RO_REG                 BIT0
#define VPS_COLOR_HNHANCE               BIT28


// VIDEO Register definition VDISP
#define VDP_CTL                      (par->mmio_virt + 0x700)
#define VDP_REG_UPDATE_MOD_SELECT    (par->mmio_virt + 0x704)
#define VDP_FIFO_THRESHOLD           (par->mmio_virt + 0x708)
#define VDP_FETCH_COUNT              (par->mmio_virt + 0x70C)
#define VDP_START_OFFSET             (par->mmio_virt + 0x710)
#define VDP_SRC_DISP_COUNT_ON_SCR    (par->mmio_virt + 0x714)
#define VDP_START_LOCATION           (par->mmio_virt + 0x718)
#define VDP_END_LOCATION             (par->mmio_virt + 0x71C)
#define VDP_FIRST_COLORKEY           (par->mmio_virt + 0x720)
#define VDP_CHROMA_KEY_LOW           (par->mmio_virt + 0x724)
#define VDP_CHROMA_KEY_UPPER         (par->mmio_virt + 0x728)
#define VDP_ZOOM_CTL                 (par->mmio_virt + 0x72C)
#define VDP_FB0                      (par->mmio_virt + 0x730)
#define VDP_FB1                      (par->mmio_virt + 0x734)
#define VDP_FB2                      (par->mmio_virt + 0x738)
#define VDP_FB_STRIDE                (par->mmio_virt + 0x73C)
#define VDP_COLOR_ENHANCE_CTL1       (par->mmio_virt + 0x740)
#define VDP_COLOR_ENHANCE_CTL2       (par->mmio_virt + 0x744)
#define VDP_COLOR_ENHANCE_CTL3       (par->mmio_virt + 0x748)
#define VDP_COLOR_ENHANCE_CTL4       (par->mmio_virt + 0x74C)
#define VDP_SECOND_COLORKEY          (par->mmio_virt + 0x750)

// VIDEO states
#define VDPS_ENABLE                  BIT0
#define VDPS_SW_FLIP                 0x00010000
#define VDPS_HW_FLIP                 0
#define VDPS_DISP_REQ_EXPIRE         0x00000140
#define VDPS_DISP_PRE_FETCH          BIT20
#define VDPS_DISP1                   0x0
#define VDPS_DISP2                   BIT18
#define VDPS_FIRE                    BIT7
#define VDPS_FIFO_THRESHOLD          0x60006000
#define VDPS_H_ZOOM                  BIT31
#define VDPS_H_INTERPOLATION         BIT30
#define VDPS_V_ZOOM                  BIT15
#define VDPS_V_INTERPOLATION         BIT14
#define VDPS_STREAM_YUY2             0x00000000
#define VDPS_STREAM_RGB16            0x00000004
#define VDPS_CSC_DISENABLE           BIT1
#define VDPS_MAX_WIDTH               800
#define VDPS_COLOR_ENHANCE           BIT17


/* The definition is for M2012 (R3308) later    */
#define CR_CTRL                     (par->mmio_virt + 0x400)
#define CRCTRL_ENABLE               BIT0
#define CRCTRL_RESET                BIT1
#define CRCTRL_VPOSTMMIO            BIT2
#define CRCTRL_DMAMMIO              BIT3
#define CRCTRL_VDISPMMIO            BIT4
#define CRCTRL_READPORT_DATABACK    BIT7
#define CRCTRL_THRESHOLD            0x20
#define CR_BUFFER_START             (par->mmio_virt + 0x404)
#define CR_BUFFER_WRITEPORT         (par->mmio_virt + 0x408)
#define CR_BUFFER_READPORT          (par->mmio_virt + 0x40C)
#define CR_BUFFER_END               (par->mmio_virt + 0x410)
#define CR_ENG_STATUS               (par->mmio_virt + 0x414)
#define CRENG_CRRESET               BIT11
#define CRENG_2DIDLE                BIT12
#define CRENG_DMAIDLE               BIT13
#define CRENG_VPOSTIDEL             BIT14
#define CRENG_CRIDLE                BIT15

//
// For ASIC decoder register define
#define DECODERCR_CONTROL          0x800
#define ENABLEDCCR                 BIT0
#define RESETDCCR                  BIT1
#define RESETIDCT                  BIT2
#define RESETMC                    BIT3
#define DCCRTHRESHOLD              0x2000
#define DECODERCR_CMDQSTART        0x804
#define DECODERCR_CMDQWPORT        0x808
#define DECODERCR_CMDQRPORT        0x80C
#define DECODERCR_CMDQEND          0x810
#define DECODERCR_STATUS           0x814
#define DCCRRESETDONE              BIT11
#define IDCTRESETDONE              BIT8
#define MCRESETDONE                BIT7
#define DECODERCR_FENCEID          0x818
#define DECODERCRBUSY              BIT15
#define IDCTBUSY                   BIT14
#define MCBUSY                     BIT13
#define OVERLAPBUSY                BIT12
#define ERRORCMD                   BIT10

#define PCI_VENDOR_RDC      0x17F3

#define CHIP_UNKNOWN        0x00
#define CHIP_M2010          0x01
#define CHIP_M2012          0x02
#define CHIP_M2013          0x03
#define CHIP_M2014          0x04
#define CHIP_M2200          0x05
#define CHIP_M2015          0x06


#define CHIP_MASK           0xFF
#define CHIP_UNDECIDED_FLAG 0x80

/* CMDQ definition*/
#define CMD_QUEUE_SIZE_256K     0x00040000
#define CMD_QUEUE_SIZE_512K     0x00080000
#define CMD_QUEUE_SIZE_1M       0x00100000
#define CMD_QUEUE_SIZE_2M       0x00200000
#define DEFAULT_CMDQ_SIZE       CMD_QUEUE_SIZE_1M

#define CMD_QUEUE_GUARD_BAND    0X20

#define VM_CMD_QUEUE            0
#define VM_CMD_MMIO             2

#define PKT_NULL_CMD            0x00009561
#define PKT_SINGLE_LENGTH       8
#define PKT_SINGLE_CMD_HEADER   0x00009562

#define CMDQREG_SRC_BASE        (0x00 << 24)                       
#define CMDQREG_SRC_PITCH       (0x01 << 24)
#define CMDQREG_DST_BASE        (0x02 << 24)
#define CMDQREG_DST_PITCH       (0x03 << 24)
#define CMDQREG_DST_XY          (0x04 << 24)
#define CMDQREG_SRC_XY          (0x05 << 24)
#define CMDQREG_RECT_XY         (0x06 << 24)
#define CMDQREG_FG              (0x07 << 24)
#define CMDQREG_BG              (0x08 << 24)
#define CMDQREG_FG_SRC          (0x09 << 24)
#define CMDQREG_BG_SRC          (0x0A << 24)
#define CMDQREG_MONO1           (0x0B << 24)
#define CMDQREG_MONO2           (0x0C << 24)
#define CMDQREG_CLIP1           (0x0D << 24)
#define CMDQREG_CLIP2           (0x0E << 24)
#define CMDQREG_CMD             (0x0F << 24)
#define CMDQREG_PAT             (0x40 << 24)
#define CMDQREQ_2DFENCE         (0x16 << 24)

/* Eng Reg. Limitation */
#define MAX_SRC_X               0x7FF
#define MAX_SRC_Y               0x7FF
#define MAX_DST_X               0x7FF
#define MAX_DST_Y               0x7FF

#define MASK_SRC_PITCH          0x1FFF
#define MASK_DST_PITCH          0x1FFF
#define MASK_DST_HEIGHT         0x7FF
#define MASK_SRC_X              0xFFF
#define MASK_SRC_Y              0xFFF
#define MASK_DST_X              0xFFF
#define MASK_DST_Y              0xFFF
#define MASK_RECT_WIDTH         0x7FF
#define MASK_RECT_HEIGHT        0x7FF
#define MASK_CLIP               0xFFF
#define MASK_1ST_FLIP_BASE      0x0FFFFFF8
#define MASK_1ST_FLIP_BASE_M2013      0x1FFFFFF8

// INT reg
#define INT_ENABLE                   0x04
#define INT_STATES                   0x00

//Interrupt Status
#define INT_CRT_SENSE_L2H           0x00000004
#define INT_CRT_SENSE_H2L           0x04000000
#define INT_DVP0_SENSE_L2H          0x00004000
#define INT_DVP0_SENSE_H2L          0x08000000
#define INT_DVP1_SENSE_L2H          0x00008000
#define INT_DVP1_SENSE_H2L          0x10000000
#define INT_DISP2_VSYNC             0x00000100
#define INT_DISP1_VSYNC             0x00000200
#define INT_I2C                     0x00000008
#define INT_DSP_EXT_STATES          0x00000040
#define INT_CAPTURE_VBI             0x00000400
#define INT_CAPTURE_ACT             0x00000800
#define INT_DMA                     0x00001000
#define INT_VPOST                  0x00000080
#define INT_HW_DECODER              BIT29
#define INT_DSP2_STATES             BIT30
#define INT_DSP1_STATES             BIT31

#define INT_ALL_MASK                (INT_CRT_SENSE_L2H|\
                                     INT_I2C|\
                                     INT_DSP_EXT_STATES|\
                                     INT_DISP2_VSYNC|\
                                     INT_DISP1_VSYNC|\
                                     INT_CAPTURE_VBI|\
                                     INT_CAPTURE_ACT|\
                                     INT_DMA|\
                                     INT_DVP0_SENSE_L2H|\
                                     INT_DVP0_SENSE_H2L|\
                                     INT_DVP1_SENSE_L2H|\
                                     INT_DVP1_SENSE_H2L|\
                                     INT_VPOST|\
                                     INT_CRT_SENSE_H2L|\
                                     INT_HW_DECODER|\
                                     INT_DSP2_STATES|\
                                     INT_DSP1_STATES)

// Interrupt Enable mask
#define INT_ENABLE_ALLMASK          BIT31
#define INT_ENABLE_HW_DECODER       BIT13
#define INT_ENABLE_DSP2             BIT12
#define INT_ENABLE_DSP1             BIT11
#define INT_ENABLE_VPOST            BIT10
#define INT_ENABLE_DSPS_EXT         BIT9
#define INT_ENABLE_I2C              BIT8
#define INT_ENABLE_CRT              BIT7
#define INT_ENABLE_DVP0             BIT6
#define INT_ENABLE_DVP1             BIT5
#define INT_ENABLE_DMA              BIT4
#define INT_ENABLE_CAP_VIDEO        BIT3
#define INT_ENABLE_VBI              BIT2
#define INT_ENABLE_Disp1_VSync      BIT1
#define INT_ENABLE_Disp2_VSync      BIT0

#define DPC_DSP0         BIT0
#define DPC_DSP1         BIT1
#define DPC_ASIC         BIT2
#define DPC_HDMI_DETECT  BIT3
#define DPC_CRT_DETECT   BIT4
#define DPC_DMA          BIT5
#define DPC_CAPTURE      BIT6

#define ENG_CAPS_X86DSP_FAKEMMIO        BIT0
#define ENG_CAP_EXTENDFLIPADDRS         BIT1

typedef struct  _PKT_SC
{
    ULONG    PKT_SC_dwHeader;
    ULONG    PKT_SC_dwData[1];
    
} PKT_SC, *PPKT_SC;

typedef struct {
    u32     ulHorMaxResolution;
    u32     ulVerMaxResolution;
} MONITORSIZE;

typedef struct {
    bool    EnableHorScaler;
    bool    EnableVerScaler;
    int     ulHorScalingFactor;
    int     ulVerScalingFactor;
} SCALER;

typedef struct {
    u8          ucDeviceID;     /* Current display deivce index ID */
    u8          ucDisplayPath;
    MONITORSIZE MonitorSize;
    SCALER      ScalerConfig;
    u8          ucNewDeviceID;  /* New dispaly device index ID  */
    /* current mode: uce pScrn->currentMode */
} DEVICEINFO;

struct rdcfb_info;

typedef struct {

    u32     ulCMDQSize;
    u32     ulCMDQType;
    
    u32     ulCMDQOffsetAddr;
    u8      *pjCMDQVirtualAddr;
    
    u8      *pjCmdQCtrlPort;    /* add for CR */
    u8      *pjCmdQBasePort;
    u8      *pjWritePort;
    u8      *pjReadPort;
    u8      *pjCmdQEndPort;     /* add for CR */
    u8      *pjEngStatePort;
          
    u32     ulCMDQMask;
    u32     ulCurCMDQueueLen;
                
    u32     ulWritePointer;
    u32     ulReadPointer;
    
    u32     ulReadPointer_OK;       /* for Eng_DBGChk */

    void (*Disable2D)(struct rdcfb_info *par);
    void (*Enable2D)(struct fb_info *info);
    void (*WaitEngIdle)(struct rdcfb_info *info);

    
} CMDQINFO, *PCMDQINFO;

struct rdcfb_info {
    int chip, rev;
    u32 u32ROMType;

    struct vgastate state;
    struct mutex open_lock;
    struct mutex mm_lock;
    struct mutex cr_lock;
    struct mutex dpc_lock;
    struct mutex flush_lock;    
    struct mutex query_lock;        
    struct mutex reset_lock;     
    spinlock_t dpc_sp_lock;

    unsigned int ref_count;
    u32 pseudo_palette[16];
    char __iomem    *mmio_virt;     /* mmio virtual address */
    char __iomem    *bios_virt;     /* vbios vitrual address */
    unsigned short  usrio;          /* relocate IO base */
    DEVICEINFO      DeviceInfo;
    unsigned short  usvar_mode_num;
    unsigned char   ucvar_rrate_index;
    CMDQINFO        CMDQInfo;
    bool            b2DEnabled;
    struct fb_videomode *modedb;
    int modedb_cnt;

    unsigned int irq;
    bool bMMInit;

    // For X86DSP
    u32               ulVRAMSize;        // Total FB size
    X86DSP            X86DSPInfo;
    DSP_CMD_BUF_INFO  dspbufCMDBufInfo;
    u32               dwQUERYCHECK;      // DXVA QUERYSTATES check, TRUE for real check, false for return ok always
    u32               dwHWDLastBufID;    // for Last HW decoder buf index record
                                         // and 0xffffffff = HW Decoder Idle
    u32               ulNeedResetVDec;   // The flag is TRUE. Need to reset ASIC decoder CMDQ
                                         // The default value is TRUE.
                                         // After ASIC decoder INTR, set it to TRUE
                                         // After DSP INTR with the same frame, set it to FALSE
                                         // The flag is FALSE. 
                                         // It means we only update ASIC COMDQ write port.
    u32               dwLastPicFenceID;  // for Last Picture Fence ID
                                         // Default 1, will increase by ASICDpc
    bool              bDaulDSP;
    u32               dwUsedDSPNums;
    bool              bIsDSPCoreSwitch;
    bool              bFireVDASIC;
    u32               ulStandardType;
    u32               ulCodecCaps;    
    u32               ulCodecVersion;
    u32               ulCodecSubVersion;
    u32               ulH264Codec;
    u32               ulDSPUnCacheAligned;
    u32               ulVC1Codec;

    // If it is TRUE, it means DSP send the last ASIC command block
    bool              bLastASICDecoderCMD;
    bool              debugflag;
    u32               debugcount;

    // HW ASIC INFO
    u32 dwLatestRGBBufID;
    u32 pdwCurrLumaBuf[16];
    u32 pdwCurrChromaBuf[16];
    u32 pdwCurrDecodedBuf[16];
    u32 pdwDecodedRGBBuf[16];

    u8 *pjOutCMDBuffer0;
    u8 *pjOutCMDBuffer1;
    u8 *pjOutCMDBuffer2;
    u8 *pjOutCMDBuffer3;    
    u8 *pjOutCMDBuffer4;
    u8 *pjOutCMDBuffer5;

    // For DSP CMDQ
    bool bEndOfDspCMDQ;
    u32 *DspCMDQ;
    u32 DspCMDQIndx;

    // For patching R3600 DSP MMIO can not read issue
    // We need use one video memory space to simulate DSP MMIO for DSP & CPU communication
    // We would fixed DSP MMIO base at video memory size 254M.
    u32                dwFakeDSPMMIOVirt;
    u32                dwFakeDSPMMIOBase;
    u32                dwFakeDSPMMIORange;
    u32                dwUseDSP;

    // For Interrupt Dpc use
    u32               dwDPCHandle;      // dwDPCHandle keep
    u32               dwHWDEINTRCount;
    u32               dwHWDEDPCCount;
    u32               dwDPCReEntry;
    u32               dwDPCReEntry2;
    u32               HWCAPS;
    
    // vpost reg                                
    u32               dwVPOSTCtl;
    u32               dwVPOSTVideoSize;
    u32               dwVPOSTDstPitch;
    u32               dwVPOSTSrcPitch;
    u32               dwVPOST_H_Scale;
    u32               dwVPOST_V_Scale;
        
    // overlay reg                                
    u32               dwVidCtl;                               
    u32               dwVideoSrcOffest;                             
    u32               dwFetch;                  
    u32               dwVDisplayCount;          
    u32               dwVSrcPitch;              
    u32               dwWinStartXY;
    u32               dwWinEndXY;
    u32               dwzoomCtl;
    u32               dwColorKey;
    u32               dwLCDColorKey;
    u32               dwChromaKeyLow;
    u32               dwChromaKeyHigh;

    bool              bupdateoverlayfirst;    
    bool              bupdateoverlaysizepos;
    
    u32               dwscreenwidth;
    u32               dwscreenheight;

    u32               dwshrinkwidth;
    u32               dwshrinkheight;
    
    u32               dwWaitingPics;
};

struct WQ_DATA
{
    struct fb_info *info;
    struct work_struct task;
};

#define CAPTURE_RESERVED    (4*1024*1024)
/* ------------------------------------------------------------------------- */
/* function prototype declaration */

void vEnable2D(struct fb_info *info);
void vCREnable2D(struct fb_info *info);
void vNo2DNULLFun_Info(struct fb_info *info);
void vDisable2D(struct rdcfb_info *par);
void vCRDisable2D(struct rdcfb_info *par);
void vWaitEngIdle(struct rdcfb_info *par);
void vNo2DNULLFun(struct rdcfb_info *par);
void vCRWaitEngIdle(struct rdcfb_info *par);
bool bInitCMDQInfo(struct fb_info *info);
bool bCRInitCMDQInfo(struct fb_info *info);
bool bEnableCMDQ(struct rdcfb_info *par);
bool bCREnableCMDQ(struct rdcfb_info *par);
bool bNo2DNULLFun(struct rdcfb_info *par);
u8 *pjRequestCMDQ(struct rdcfb_info *par, u32 ulDataLen);
void rdcfb_imageblit(struct fb_info *info, const struct fb_image *image);
void rdcfb_copyarea(struct fb_info *info, const struct fb_copyarea *area);
void rdcfb_iplan_fillrect(struct fb_info *info, const struct fb_fillrect *rect);
void rdcfb_fillrect(struct fb_info *info, const struct fb_fillrect *rect);
int rdcfb_sync(struct fb_info *info);
int rdcfb_ioctl(struct fb_info *info, unsigned int cmd, unsigned long arg);
int rdcfb_mmap(struct fb_info *info, struct vm_area_struct *vma);
irqreturn_t rdcfb_irq_handler(int irq, void *dev_id);
int rdcfb_open(struct fb_info *info, int user);
int rdcfb_release(struct fb_info *info, int user);
int rdcfb_check_var(struct fb_var_screeninfo *var, struct fb_info *info);
int rdcfb_set_par(struct fb_info *info);
int rdcfb_setcolreg(u_int regno, u_int red, u_int green, u_int blue, u_int transp, struct fb_info *info);
int rdcfb_blank(int blank_mode, struct fb_info *info);
int rdcfb_pan_display(struct fb_var_screeninfo *var, struct fb_info *info);
int __devinit rdc_identification(int chip);
int __devinit rdc_pci_probe(struct pci_dev *dev, const struct pci_device_id *id);
void __devexit rdc_pci_remove(struct pci_dev *dev);
int rdc_pci_suspend(struct pci_dev* dev, pm_message_t state);
int rdc_pci_resume(struct pci_dev* dev);
#ifndef MODULE
int  __init rdcfb_setup(char *options);
#endif
void __exit rdcfb_cleanup(void);
int __init rdcfb_init(void);

void DelayByIO(struct rdcfb_info *par, ULONG dwCounter);
void ResetASICDecoder(struct rdcfb_info *par);
u8 GetIndexReg(u16 jPort, u8 index);
                                        
#define SetIndexReg(base,index, val)    \
    do {                                \
        outb(index, par->usrio + base);               \
        outb(val, par->usrio + base+1);                 \
    } while (0)
                                        
#define GetIndexRegMask(base,index, and, val)   \
    do {                                        \
        outb(index, par->usrio + base);                       \
        val = (inb( par->usrio + base+1) & and);              \
    } while (0)
    
#define SetIndexRegMask(base,index, and, val)   \
    do {                                        \
        u8 __Temp;                           \
        outb(index, par->usrio + base);                       \
         __Temp = (inb((par->usrio + base)+1)&(and))|(val);  \
        SetIndexReg(base,index,__Temp);         \
    } while (0)

/* CMDQ Mode Macro */ 
#define mUpdateWritePointer *(u32 *) (par->CMDQInfo.pjWritePort) = (par->CMDQInfo.ulWritePointer >>3)

/* General CMD */
#define RDCSetupSRCBase(addr, base) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_SRC_BASE);     \
        addr->PKT_SC_dwData[0] = (ULONG)(base);                    \
      }
#define RDCSetupSRCPitch(addr, pitch) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_SRC_PITCH);     \
        addr->PKT_SC_dwData[0] = (ULONG)(pitch << 16);                    \
      }
#define RDCSetupDSTBase(addr, base) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_DST_BASE);     \
        DRAWPRINT(KERN_INFO "RDCSetupDSTBase: addr->PKT_SC_dwHeader %lx\n",addr->PKT_SC_dwHeader);   \
        addr->PKT_SC_dwData[0] = (ULONG)(base);                    \
        DRAWPRINT(KERN_INFO "RDCSetupDSTBase: addr->PKT_SC_dwData[0]) %lx\n", addr->PKT_SC_dwData[0]);   \
      }      
#define RDCSetupDSTPitchHeight(addr, pitch, height) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_DST_PITCH);      \
        DRAWPRINT(KERN_INFO "RDCSetupDSTPitchHeight: addr->PKT_SC_dwHeader %lx\n",addr->PKT_SC_dwHeader);   \
        addr->PKT_SC_dwData[0] = (ULONG)((pitch << 16) + ((height) & MASK_DST_HEIGHT));  \
        DRAWPRINT(KERN_INFO "RDCSetupDSTPitchHeight: addr->PKT_SC_dwData[0] %lx\n",addr->PKT_SC_dwData[0]);   \
      }      
#define RDCSetupDSTXY(addr, x, y) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_DST_XY);     \
        DRAWPRINT(KERN_INFO "RDCSetupDSTXY: addr->PKT_SC_dwHeader %lx\n",addr->PKT_SC_dwHeader);   \
        addr->PKT_SC_dwData[0] = (ULONG)(((x & MASK_DST_X) << 16) + (y & MASK_DST_Y));                    \
        DRAWPRINT(KERN_INFO "RDCSetupDSTXY: addr->PKT_SC_dwData[0] %lx\n",addr->PKT_SC_dwData[0]);   \
      }           
#define RDCSetupSRCXY(addr, x, y) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_SRC_XY);     \
        addr->PKT_SC_dwData[0] = (ULONG)(((x & MASK_SRC_X) << 16) + (y & MASK_SRC_Y));                    \
      }             
#define RDCSetupRECTXY(addr, x, y) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_RECT_XY);     \
        DRAWPRINT(KERN_INFO "RDCSetupRECTXY: addr->PKT_SC_dwHeader %lx\n",addr->PKT_SC_dwHeader);   \
        addr->PKT_SC_dwData[0] = (ULONG)(((x & MASK_RECT_WIDTH) << 16) + (y & MASK_RECT_WIDTH));                    \
        DRAWPRINT(KERN_INFO "RDCSetupRECTXY: addr->PKT_SC_dwData[0] %lx\n",addr->PKT_SC_dwData[0]);   \
      }  
#define RDCSetupFG(addr, color) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_FG);     \
        DRAWPRINT(KERN_INFO "RDCSetupFG: addr->PKT_SC_dwHeader %lx\n",addr->PKT_SC_dwHeader);   \
        addr->PKT_SC_dwData[0] = (ULONG)(color);          \
        DRAWPRINT(KERN_INFO "RDCSetupFG: addr->PKT_SC_dwData[0] %lx\n",addr->PKT_SC_dwData[0]);   \
      }
#define RDCSetupBG(addr, color) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_BG);     \
        addr->PKT_SC_dwData[0] = (ULONG)(color);                    \
      }
#define RDCSetupMONO1(addr, pat) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_MONO1);     \
        addr->PKT_SC_dwData[0] = (ULONG)(pat);                \
      }            
#define RDCSetupMONO2(addr, pat) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_MONO2);     \
        addr->PKT_SC_dwData[0] = (ULONG)(pat);                \
      }     
#define RDCSetupCLIP1(addr, left, top) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_CLIP1);     \
        addr->PKT_SC_dwData[0] = (ULONG)(((left & MASK_CLIP) << 16) + (top & MASK_CLIP));    \
      }            
#define RDCSetupCLIP2(addr, right, bottom) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_CLIP2);     \
        addr->PKT_SC_dwData[0] = (ULONG)(((right & MASK_CLIP) << 16) + (bottom & MASK_CLIP));    \
      }                                                                                                    
#define RDCSetupCMDReg(addr, reg) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + CMDQREG_CMD);     \
        DRAWPRINT(KERN_INFO "RDCSetupCMDReg: addr->PKT_SC_dwHeader %lx\n",addr->PKT_SC_dwHeader);   \
        addr->PKT_SC_dwData[0] = (ULONG)(reg);                    \
        DRAWPRINT(KERN_INFO "RDCSetupCMDReg: addr->PKT_SC_dwData[0] %lx\n",addr->PKT_SC_dwData[0]);   \
      }
#define RDCSetupPatReg(addr, patreg, pat) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_SINGLE_CMD_HEADER + (CMDQREG_PAT + (patreg << 24)));     \
        addr->PKT_SC_dwData[0] = (ULONG)(pat);                \
      }    
#define RDCNullCmd(addr) \
      { \
        addr->PKT_SC_dwHeader  = (ULONG)(PKT_NULL_CMD);     \
        addr->PKT_SC_dwData[0] = (ULONG) 0;                \
      }  

/* ------------------------------------------------------------------------- */
extern const struct fb_videomode vesa_modes[];

#endif
