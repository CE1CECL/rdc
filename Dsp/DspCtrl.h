#ifndef _DSPCTRL_H_
#define _DSPCTRL_H_

#define X86DSP_CORE_NUM         2
#define X86DSP_CORE_BUF         6

#define DSP1    0
#define DSP2    1

#define QUERYDSP1    1
#define QUERYDSP2    2

// Decoded Standard
#define Codec_MPEG2                           0
#define Codec_MPEG4                           1
#define Codec_VC1                             2
#define Codec_H264                            3
#define Codec_H264FF                          4
#define Codec_MPEG2_FD                        5
#define Codec_VC1_FD                          6
#define Codec_H264FF_MultiCore                7
#define Codec_VC1FF                           8

#define PATH_TO_MPEG2               "/home/test/mp2dsp.bin"
#define PATH_TO_MPEG4               "/home/test/mp4dsp.bin"
#define PATH_TO_VC1                 "/home/test/vc1dsp.bin"
#define PATH_TO_H264                "/home/test/264JMdsp.bin"
#define PATH_TO_H264FF              "/home/test/264dsp.bin"
#define PATH_TO_H26436C1            "/home/test/26436PC1.bin"
#define PATH_TO_H26436C2            "/home/test/26436PC2.bin"
#define PATH_TO_MPEG2_FD            "/home/test/mp2FDdsp.bin"
#define PATH_TO_VC1_FD              "/home/test/vc1FDdsp.bin"
#define PATH_TO_H264FF_MultiCore    "/home/test/image.bin"
#define PATH_TO_VC1FF               "/home/test/ffvc1dsp.bin"

// For DSP1 control REG by Host side
#define DSP1_STATUS1_REG               0xB00
#define DSP1_STATUS2_REG               0xB04
#define DSP1_CMDQ_START_REG            0xB08
#define DSP1_CMDQ_END_REG              0xB0C
#define DSP1_CMDQ_WRITEPORT_REG        0xB10
#define DSP1_CMDQ_READPORT_REG         0xB14
#define DSP1_CODEC_REG                 0xB18
#define DSP_MEM_SIZE_REG               0xB1C
#define DSP1_BOOT_REG                  0xB20
#define DSP1_INTR_REG                  0xB24
#define DSP1_TNTR_TABBASE_REG          0xB28
#define DSP1_REMAP_REG                 0xB2C
#define DSP1_UNCACHE_BASE1_REG         0xB30
#define DSP1_UNCACHE_RANGE1_REG        0xB34
#define DSP1_UNCACHE_BASE2_REG         0xB38
#define DSP1_UNCACHE_RANGE2_REG        0xB3C
#define DSP1_GP0_REG                   0xB40
#define DSP1_GP1_REG                   0xB44
#define DSP1_GP2_REG                   0xB48
#define DSP1_GP3_REG                   0xB4C
#define DSP1_GP4_REG                   0xB50
#define DSP1_GP5_REG                   0xB54
#define DSP1_GP6_REG                   0xB58
#define DSP1_GP7_REG                   0xB5C
#define DSP1_POWER_SAVING_REG          0xB7C

// For DSP2 control REG by Host side
#define DSP2_STATUS1_REG               0xB80
#define DSP2_STATUS2_REG               0xB84
#define DSP2_CMDQ_START_REG            0xB88
#define DSP2_CMDQ_END_REG              0xB8C
#define DSP2_CMDQ_WRITEPORT_REG        0xB90
#define DSP2_CMDQ_READPORT_REG         0xB94
#define DSP2_CODEC_REG                 0xB98
#define DSP2_BOOT_REG                  0xBA0
#define DSP2_INTR_REG                  0xBA4
#define DSP2_TNTR_TABBASE_REG          0xBA8
#define DSP2_REMAP_REG                 0xBAC
#define DSP2_UNCACHE_BASE1_REG         0xBB0
#define DSP2_UNCACHE_RANGE1_REG        0xBB4
#define DSP2_UNCACHE_BASE2_REG         0xBB8
#define DSP2_UNCACHE_RANGE2_REG        0xBBC
#define DSP2_GP0_REG                   0xBC0
#define DSP2_GP1_REG                   0xBC4
#define DSP2_GP2_REG                   0xBC8
#define DSP2_GP3_REG                   0xBCC
#define DSP2_GP4_REG                   0xBD0
#define DSP2_GP5_REG                   0xBD4
#define DSP2_GP6_REG                   0xBD8
#define DSP2_GP7_REG                   0xBDC
#define DSP2_POWER_SAVING_REG          0xBFC

#define X86DSPMEMSIZE_64M       0x04000000
#define X86DSPMEMSIZE_128M      0x08000000
#define X86DSPMEMSIZE_256M      0x10000000
#define X86DSPMEMSIZE_512M      0x20000000

#define X86DSP_CORE_1           0
#define X86DSP_CORE_2           1

#define X86DSPMEMSIZE_64M       0x04000000
#define X86DSPMEMSIZE_128M      0x08000000
#define X86DSPMEMSIZE_256M      0x10000000
#define X86DSPMEMSIZE_512M      0x20000000

#define X86DSPBOOTSIZE_2M       0x00200000
#define X86DSPCMDQSIZE_64M      0x04000000
#define X86DSPCMDQSIZE_32M      0x02000000
#define X86DSPCMDQSIZE_16M      0x01000000
#define X86DSPCMDQSIZE_8M       0x00800000
#define X86DSPCMDQSIZE_4M       0x00400000
#define X86DSPCMDQSIZE_2M       0x00200000
#define X86DSPCMDQSIZE_1M       0x00100000

#define X86DSPCMDQSIZE          X86DSPCMDQSIZE_1M  

#define X86DSP_FENCEID          0xFFFF0000
#define X86DSP_STATUS_MASK      0x0000000F
#define X86DSP_STATUS_RESET     0
#define X86DSP_STATUS_ACTIVE    1
#define X86DSP_STATUS_EXCEPTION 2
#define X86DSP_STATUS_HALT      3
#define X86DSP_CMDQBASE_MASK    0x01FFFFFF
#define X86DSP_CMDQPORT_MASK    0x000FFFFF
#define X86DSP_CODEC_VER        0xFFFF0000
#define X86DSP_CODEC_SIZE       0x0000FFFE
#define X86DSP_CODEC_START      0x00000001
#define X86DSP_FB_MASK          0x00000003
#define X86DSP_FB_64M           0
#define X86DSP_FB_128M          1
#define X86DSP_FB_256M          2
#define X86DSP_FB_512M          3
#define X86DSP_ACTIVE           0
#define X86DSP_RESET            0x00000002
#define X86DSP_DONE             0x00000001
#define X86DSP_INT_PARAMETER    0x1FFFFF00
#define X86DSP_INT_VECTOR       0x000000FF
#define X86DSP_INT_BASE_MASK    0x1FFFFFFF
#define X86DSP_REMAP_4M         (1 << 1)
#define X86DSP_REMAP_8M         (2 << 1)
#define X86DSP_REMAP_16M        (3 << 1)
#define X86DSP_REMAP_32M        (4 << 1)
#define X86DSP_REMAP_DISABLE    0
#define X86DSP_REMAP_ENABLE     1
#define X86DSP_TIMESTAMP        0xFF000000
#define X86DSP_SEMAPORE_ID      0x00FFFFFF
#define X86DSP_REMAP_2MB        0
#define X86DSP_REMAP_4MB        2
#define X86DSP_REMAP_8MB        4
#define X86DSP_REMAP_16MB       6
#define X86DSP_REMAP_32MB       8

#define X86DSPREG_DSP0_BASE     0xB00
#define X86DSPREG_DSP1_BASE     0xB80
#define X86DSPREG_STATUS1       0x000
#define X86DSPREG_STATUS2       0x004
#define X86DSPREG_CMDQSTART     0x008
#define X86DSPREG_CMDQEND       0x00C
#define X86DSPREG_CMDQWPORT     0x010
#define X86DSPREG_CMDQRPORT     0x014
#define X86DSPREG_SWCODEC       0x018
#define X86DSPREG_FBSIZE        0x01C
#define X86DSPREG_BOOTCODE      0x020
#define X86DSPREG_INTROUTINE    0x024
#define X86DSPREG_INTTABBASE    0x028
#define X86DSPREG_REMAPCTRL     0x02C
#define X86DSPREG_UNCACHEBASE1  0x030
#define X86DSPREG_UNCACHESIZE1  0x034
#define X86DSPREG_UNCACHEBASE2  0x038
#define X86DSPREG_UNCACHESIZE2  0x03C
#define X86DSPREG_GPR0          0x040
#define X86DSPREG_GPR1          0x044
#define X86DSPREG_GPR2          0x048
#define X86DSPREG_GPR3          0x04C
#define X86DSPREG_GPR4          0x050
#define X86DSPREG_GPR5          0x054
#define X86DSPREG_GPR6          0x058
#define X86DSPREG_GPR7          0x05C
#define X86DSPREG_POWERSAVING   0x07C

#define DSPCMD_GUARD_BAND       0x00000020
#define DSPCMD_THRESHOLD        0x2000

#define DSPCMD_CONTROL          0x800
#define DSPCMD_CMDQSTART        0x804
#define DSPCMD_CMDQWPORT        0x808
#define DSPCMD_CMDQRPORT        0x80C
#define DSPCMD_CMDQEND          0x810
#define DSPCMD_STATUS           0x814
#define DSPCMD_HW_DECODER_FENCE 0x818

// DSP memory size.
#define DSP_BUF_256M    256*1024*1024   // 256Mb
#define DSP_BUF_192M    192*1024*1024   // 256Mb
#define DSP_BUF_128M    128*1024*1024   // 128Mb
#define DSP_BUF_64M     64*1024*1024    // 64Mb
#define DSP_BUF_32M     32*1024*1024    // 32Mb
#define DSP_BUF_16M     16*1024*1024    // 16Mb
#define DSP_BUF_10M     10*1024*1024    // 10Mb
#define DSP_BUF_8M      8*1024*1024     // 8Mb
#define DSP_BUF_6M      6*1024*1024     // 6Mb
#define DSP_BUF_4M      4*1024*1024     // 4Mb
#define DSP_BUF_3M      3*1024*1024     // 3Mb
#define DSP_BUF_2M      2*1024*1024     // 2Mb
#define DSP_BUF_1M      1*1024*1024     // 1Mb

#define BUFFER_SIZE_1K      0x400

#define DSP_SWCODEC_SIZE          DSP_BUF_2M
#define DSP_CMDQ_SIZE             DSP_BUF_1M
#define DSP_BUF_SIZE              DSP_BUF_192M
#define DSP_MMIO_MAP_SIZE         128*1024
#define DSP_REIO_MAP_SIZE         128
#define DSP_SKIP_ONSCREEN         DSP_BUF_32M
#define DSP1_INNER_MEM            DSP_BUF_2M
#define DSP2_INNER_MEM            DSP_BUF_2M
#define DSP_MAP_SIZE              DSP_BUF_64M

typedef struct _DPC_INFO
{
    u32 dwDPCHandle;
    u32 dwDSP0FenceID;
    u32 dwDSP1FenceID;
    u32 dwASICFenceID;
} DPC_INFO, *LPDPC_INFO;

typedef struct _DSP_CMD_BUF_INFO
{
    u32 dwSliceDataBuf[X86DSP_CORE_BUF];  // slice data buffer address
    u32 dwSliceDataBufSize[X86DSP_CORE_BUF];  // slice data buffer size
    u32 dwSliceID[X86DSP_CORE_BUF]; // buf slice id rec
    u32 dwPicFenceID[X86DSP_CORE_BUF]; // buf pic fence id rec for DdMoCompQueryStatus 
    u32 dwDecodeSliceID; // which slice is decoding 
    u32 dwFireSliceID;   // next fire buf id and pic id
    bool bInUsed[X86DSP_CORE_BUF]; // buf in use valid
    void *event_InPutBufWait;   // wakeup event for interrupt in use
    u32 dwOutputCMDQBuf[X86DSP_CORE_BUF]; // ASIC buf address
    u32 dwOutputCMDQBufSize[X86DSP_CORE_BUF]; // ASIC buf size
    bool bOutNeedFire[X86DSP_CORE_BUF];  // CMD is ready but need some one fire it when interrupt inuse
    u32  dwHWDLastBufID;

    //SetCodecCtrl(0xEF01) information ,AllocateDSPBuffer function use. 
    u32  dwErrorMsgBufOffset[X86DSP_CORE_NUM]; //Error Msg Buffer Offset
    u32  dwDSPLocalLength[X86DSP_CORE_NUM];  // for dsp local mem
    u32  dwDSPLocalVirture[X86DSP_CORE_NUM];  // for dsp local mem 
    u32  dwDeblockingBuf;
    u32  dwShareMemSize;
    u32  dwShareMem;
    u32  dwMSRBufOffset;
    // output cmd fence id queue
} DSP_CMD_BUF_INFO, *LPDSP_CMD_BUF_INFO;

//
// Common DSP register setting
typedef struct _DSPCOMMON
{
    u32   dwDSPReg_Status1;
    u32   dwDSPReg_Status2;
    u32   dwDSPReg_CMDQStart;
    u32   dwDSPReg_CMDQEnd;
    u32   dwDSPReg_CMDQWPort;
    u32   dwDSPReg_CMDQRPort;
    u32   dwDSPReg_SWCodec;
    u32   dwDSPReg_FBSize;
    u32   dwDSPReg_BootCode;
    u32   dwDSPReg_INTRoutine;
    u32   dwDSPReg_INTTabBase;
    u32   dwDSPReg_RemapCtrl;
    u32   dwDSPReg_UnCacheBase1;
    u32   dwDSPReg_UnCacheSize1;
    u32   dwDSPReg_UnCacheBase2;
    u32   dwDSPReg_UnCacheSize2;    
    u32  *pDSPRegStatus1;
    u32  *pDSPRegStatus2;
    u32  *pDSPRegCMDQStart;
    u32  *pDSPRegCMDQEnd;
    u32  *pDSPRegCMDQWritePort;
    u32  *pDSPRegCMDQReadPort;
    u32  *pDSPRegSWCodecBase;
    u32  *pDSPRegFBSize;
    u32  *pDSPRegBootCode;
    u32  *pDSPRegINTRoutine;
    u32  *pDSPRegINTTABBase;
    u32  *pDSPRegReMap;
    u32  *pDSPRegUnCacheBase1;
    u32  *pDSPRegUnCacheSize1;
    u32  *pDSPRegUnCacheBase2;
    u32  *pDSPRegUnCacheSize2;     
    u32  *pDSPRegGPR0;
    u32  *pDSPRegGPR1;
    u32  *pDSPRegGPR2;
    u32  *pDSPRegGPR3;
    u32  *pDSPRegGPR4;
    u32  *pDSPRegGPR5;
    u32  *pDSPRegGPR6;
    u32  *pDSPRegGPR7;   
    u32  *pDSPRegPowerSaving;
} DSPCOMMON, *PDSPCOMMON;

// DSP CMDQ control structure
typedef struct _DSPCMDQ
{
    u32  dwDSPCMDQPhysicalAddr;
    u8   *pjDSPCMDQVirAddr;
    u32  dwCMDQSize;
    u32  dwCMDQMask;
    u32  dwSWWritePort;
    u32  dwSWReadPort;
    u32  dwFreeSize;
    u32  dwCMDStartAddr;
    u32  dwGetSpaceSize;
    u32  dwReleaseSpaceSize;
    u32  bDoubleMapping; // BOOL
} DSPCMDQ, *PDSPCMDQ;

//
// DSP information for per DSP core
typedef struct _DSPINFO
{
    u32   dwDSStatus1;
    u32   dwDSStatus2;
    u32   dwDSPID;
    u32   dwSWCodecBase;
    u32   dwSWCodecSize;
    u32   dwCMDQBase;
    u32   dwCMDQSize;
    u32   dwDataQBase;
    u32   dwDataQSize;
    u32   dwCMDQWritePort;
    u32   dwCMDQReadPort;
    u32   dwCMDQStartAddr;
    u32   dwCMDQEndAddr;
    u32   dwCMDQControl;
    u32   dwDataQWritePort;
    u32   dwDataQReadPort;
    u32   dwPictureFenceID;
    u32   dwSliceFenceID;    
    u32   dwLocalMemBase;
    DSPCMDQ DspCMDQCtrl;
} DSPINFO, *PDSPINFO;

typedef struct _X86DSP
{
    DSPINFO      DspInfo[X86DSP_CORE_NUM];    
    DSPCOMMON    DspCommon[X86DSP_CORE_NUM];
    u32        dwMMIOBase;          // GFX MMIO base
    u32        dwVideoMemBase;      // GFX Frame Buffer base
    u32        dwVideoMemSize;      // For total video memory size.
    u32        dwCore1BootSize;     // For now, we reserve 2M for DSP Core1.
    u32        dwCore1InfoBase;     // For simulate multi-core environment
    u32        dwCore2BootSize;     // For multi-core, we reserve 2M for DSP Core2.
    u32        dwCore2InfoBase;     // For simulate multi-core environment
    //FIO_ROUTINES FIO_Routines;
    bool bIsDSPINTEnable;
} X86DSP, *PX86DSP;

typedef struct _VIDEOINFO
{
    unsigned long Maj_ID;
    unsigned long Sec_ID;
    unsigned int cx;
    unsigned int cy;
    unsigned int width;
    unsigned int height;
    unsigned int org_width;
    unsigned int org_height;
    unsigned int size;
    unsigned int luma;
    unsigned int chroma;
    unsigned int chroma_v;
} VIDEOINFO, *PVIDEOINFO;

#define HW_DECODER_IDLE 0xffffffff

// definition of DSP init. ioctl parameter.
#define INIT_DSP_1  1
#define INIT_DSP_2  2

//
// Function Prototypes.
//
int DspInit(struct fb_info *, u32, u32);
int X86DspInit(struct fb_info *, int);
int DspClose(struct fb_info *, u32);
void FakeDSPMMIO(struct fb_info *info);
void ResetX86DSP(struct fb_info *info, int core);
void vWaitX86DSPIdle(struct fb_info *info, int core);

void ResetDecoderCR(u32, struct fb_info *);
int OverlayInit(struct fb_info *);
int OverlayUpdate(struct fb_info *,VIDEOINFO *);
int OverlayStop(struct fb_info *);
int VPOSTOverlayInit(struct fb_info *);
int VPOSTOverlayUpdate(struct fb_info *,VIDEOINFO *);
int VPOSTOverlayScale(struct fb_info *,VIDEOINFO *);
int VPOSTOverlayStop(struct fb_info *);

#endif
