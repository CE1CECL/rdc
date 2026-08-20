#ifndef _DSPCMD_H_
#define _DSPCMD_H_

#include <linux/types.h>
#include <linux/fb.h>

// Memory Information Definition
typedef struct  {
        u32        PhysicalAddr;
        u32        *pvVirtualAddr;
        u32        ulSize;
        bool       bDouble;
} MEM_INFO, *PMEM_INFO;

// VIDEO Register definition VPOST
#define MMIOBASE_VIDEO                  0x600
#define VP_VIDEO_SIZE                   0x620
#define VP_RO_REG                       0x624
#define VP_PARAMETERS_QUALITY           0x628
#define VP_COLOR_ENHANCE_CTL1           0x630
#define VP_COLOR_ENHANCE_CTL2           0x634
#define VP_COLOR_ENHANCE_CTL3           0x638
#define VP_COLOR_ENHANCE_CTL4           0x63C
#define VP_H_SCALE                      0x640
#define VP_V_SCALE                      0x644
#define VP_CSC_CTL                      0x648
#define VP_PULL_DOWN                    0x64C
#define VP_SUB_PIC_STRIDE_CONTROL       0x650
#define VP_SUB_PIC_START                0x654
#define VP_SUB_PIC_4X16_RAM_TABLE       0x658
#define VP_STREAM_CTL                   0x660
#define VP_SW_SRC_BUF_LUMA_START        0x664
#define VP_SW_SRC_BUF_CHROMA_START      0x668
#define VP_SRC_BUF_STRIDE               0x66C
#define VP_DEST_FB0                     0x670
#define VP_DEST_FB1                     0x674
#define VP_DEST_FB2                     0x678
#define VP_DEST_STRIDE                  0x67C
#define VP_YV12_Y_Base                  0x664
#define VP_YV12_U_Base                  0x668
#define VP_YV12_V_Base                  0x680
#define VP_ROTATION_CTL                 0x684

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

void NV12ToYUY2(struct fb_info *, u8 *, u8 *, int, int, u16, u16);
void ShowOnScreen(struct fb_info *, u8 *, u8 *, u8 *, int, int, u16, u16);
void InitX86DspCmdq(u32);
int DspCmdq(struct fb_info *, u32, u32, u32 *);
int DspIdleStatus(struct fb_info *, u32);
int CRIdleStatus(struct fb_info *, u32 eng);
int AsicCRIdleStatus(struct fb_info *);
int CRCmdq(struct fb_info *, u32, u32 *);

/*
 * CMDQ
 */
/* CMDQ Definition */
#define VM_CMD_QUEUE             0
#define VM_CMD_MMIO              2
    
#define CMD_QUEUE_SIZE_256K      0x00040000
#define CMD_QUEUE_SIZE_512K      0x00080000
#define CMD_QUEUE_SIZE_1M        0x00100000
#define CMD_QUEUE_SIZE_2M        0x00200000
#define CMD_QUEUE_SIZE_4M        0x00400000
    
/* The definition is for M2012 (R3308) later    */
/*#define CR_CTRL                     0x400
#define CRCTRL_ENABLE               BIT0
#define CRCTRL_RESET                BIT1
#define CRCTRL_VPOSTMMIO            BIT2
#define CRCTRL_DMAMMIO              BIT3
#define CRCTRL_VDISPMMIO            BIT4
#define CRCTRL_READPORT_DATABACK    BIT7
#define CRCTRL_THRESHOLD            0x20
#define CR_BUFFER_START             0x404
#define CR_BUFFER_WRITEPORT         0x408
#define CR_BUFFER_READPORT          0x40C
#define CR_BUFFER_END               0x410
#define CR_ENG_STATUS               0x414
#define CRENG_CRRESET               BIT11
#define CRENG_2DIDLE                BIT12
#define CRENG_DMAIDLE               BIT13
#define CRENG_VPOSTIDEL             BIT14
#define CRENG_CRIDLE                BIT15*/

//CR Lock Control Header
#define CR_LOCK_ID                  0x00009570
#define CR_JUMP_ID                  0x00009571
#define CR_LOCK_2DDMA_ID            BIT31
//CR Lock Control Engine
#define CR_LOCK_2D                  BIT24
#define CR_LOCK_DMA                 BIT25
#define CR_LOCK_VIDEO               BIT26
#define CR_LOCK_SUB_PIC             BIT27
#define CR_LOCK_DSP                 BIT28
    
/* CMD Type Info */
#define PKT_NULL_CMD             0x00009561
#define PKT_SINGLE_LENGTH        8
#define PKT_SINGLE_CMD_HEADER    0x00009562
#define PKT_DMA_CMD_HEADER       0x0000956E
#define PKT_VIDEO_CMD_HEADER     0x0000956F

// VIDEO Register definition VPOST FROM CMDQ
#define VP_VIDEO_SIZE_I                 0x08000000
#define VP_RO_REG_I                     0x09000000
#define VP_PARAMETERS_QUALITY_I         0x0A000000
#define VP_COLOR_ENHANCE_CTL1_I         0x0C000000
#define VP_COLOR_ENHANCE_CTL2_I         0x0D000000
#define VP_COLOR_ENHANCE_CTL3_I         0x0E000000
#define VP_COLOR_ENHANCE_CTL4_I         0x0F000000
#define VP_H_SCALE_I                    0x10000000
#define VP_V_SCALE_I                    0x11000000
#define VP_CSC_CTL_I                    0x12000000
#define VP_PULL_DOWN_I                  0x13000000
#define VP_SUB_PIC_STRIDE_CONTROL_I     0x14000000
#define VP_SUB_PIC_START_I              0x15000000
#define VP_SUB_PIC_4X16_RAM_TABLE_I     0x16000000
#define VP_STREAM_CTL_I                 0x18000000
#define VP_SW_SRC_BUF_LUMA_START_I      0x19000000
#define VP_SW_SRC_BUF_CHROMA_START_I    0x1A000000
#define VP_SRC_BUF_STRIDE_I             0x1B000000
#define VP_DEST_FB0_I                   0x1C000000
#define VP_DEST_FB1_I                   0x1D000000
#define VP_DEST_FB2_I                   0x1E000000
#define VP_DEST_STRIDE_I                0x1F000000
#define VP_YV12_V_BASE_I                0x20000000
#define VP_ROTATION_CTL_I               0x21000000

/*
 * 2D
 */
#define CMD_Y_DEC               0x00100000

/* Eng Reg. Limitation */
#define    MAX_SRC_X                0x7FF
#define    MAX_SRC_Y                0x7FF
#define    MAX_DST_X                0x7FF
#define    MAX_DST_Y                0x7FF

#define    MASK_SRC_PITCH           0x1FFF
#define    MASK_DST_PITCH           0x1FFF
#define    MASK_DST_HEIGHT          0x7FF
#define    MASK_SRC_X               0xFFF
#define    MASK_SRC_Y               0xFFF
#define    MASK_DST_X               0xFFF
#define    MASK_DST_Y               0xFFF
#define    MASK_RECT_WIDTH          0x7FF
#define    MASK_RECT_HEIGHT         0x7FF
#define MASK_CLIP                   0xFFF
//#define MASK_1ST_FLIP_BASE          0x1FFFFFF8


#define MASK_LINE_X                 0xFFF   
#define MASK_LINE_Y                 0xFFF
#define MASK_LINE_ERR               0x3FFFFF        
#define MASK_LINE_WIDTH             0x7FF        
#define MASK_LINE_K1                0x3FFFFF           
#define MASK_LINE_K2                0x3FFFFF
#define MASK_M2010LINE_X            0xFFF   
#define MASK_M2010LINE_Y            0xFFF

#define MAX_PATReg_Size             256

/* Eng Reg. Definition */  
/* MMIO Reg */
/*#define MMIOREG_SRC_BASE        (pdwMMIOVirt + (0x8000 >> 2))                
#define MMIOREG_SRC_PITCH       (pdwMMIOVirt + (0x8004 >> 2))
#define MMIOREG_DST_BASE        (pdwMMIOVirt + (0x8008 >> 2))
#define MMIOREG_DST_PITCH       (pdwMMIOVirt + (0x800C >> 2))
#define MMIOREG_DST_XY          (pdwMMIOVirt + (0x8010 >> 2))
#define MMIOREG_SRC_XY          (pdwMMIOVirt + (0x8014 >> 2))
#define MMIOREG_RECT_XY         (pdwMMIOVirt + (0x8018 >> 2))
#define MMIOREG_FG              (pdwMMIOVirt + (0x801C >> 2))
#define MMIOREG_BG              (pdwMMIOVirt + (0x8020 >> 2))
#define MMIOREG_FG_SRC          (pdwMMIOVirt + (0x8024 >> 2))
#define MMIOREG_BG_SRC          (pdwMMIOVirt + (0x8028 >> 2))
#define MMIOREG_MONO1           (pdwMMIOVirt + (0x802C >> 2))
#define MMIOREG_MONO2           (pdwMMIOVirt + (0x8030 >> 2))
#define MMIOREG_CLIP1           (pdwMMIOVirt + (0x8034 >> 2))
#define MMIOREG_CLIP2           (pdwMMIOVirt + (0x8038 >> 2))
#define MMIOREG_CMD             (pdwMMIOVirt + (0x803C >> 2))
#define MMIOREG_1ST_FLIP        (pdwMMIOVirt + (0x8040 >> 2))
#define MMIOREG_1ST_ADV_FLIP    (pdwMMIOVirt + (0x8048 >> 2))
#define MMIOREG_CMDQ_SET        (pdwMMIOVirt + (0x8044 >> 2))
#define MMIOREG_PAT             (pdwMMIOVirt + (0x8100 >> 2))   

#define MMIOREG_LINE_XY         (pdwMMIOVirt + (0x8010 >> 2)) 
#define MMIOREG_LINE_Err        (pdwMMIOVirt + (0x8014 >> 2)) 
#define MMIOREG_LINE_WIDTH      (pdwMMIOVirt + (0x8018 >> 2)) 
#define MMIOREG_LINE_K1         (pdwMMIOVirt + (0x8024 >> 2)) 
#define MMIOREG_LINE_K2         (pdwMMIOVirt + (0x8028 >> 2)) 
#define MMIOREG_LINE_STYLE1     (pdwMMIOVirt + (0x802C >> 2)) 
#define MMIOREG_LINE_STYLE2     (pdwMMIOVirt + (0x8030 >> 2)) 
#define MMIOREG_LINE_XY2        (pdwMMIOVirt + (0x8014 >> 2))
#define MMIOREG_LINE_NUMBER     (pdwMMIOVirt + (0x8018 >> 2)) 
#define MMIOREG_2D_FENCE        (pdwMMIOVirt + (0x8058 >> 2))
#define MMIOREG_STRETCH_CTRL1   (pdwMMIOVirt + (0x8064 >> 2))
#define MMIOREG_STRETCH_CTRL2   (pdwMMIOVirt + (0x8068 >> 2))
#define MMIOREG_STRETCH_CTRL3   (pdwMMIOVirt + (0x806C >> 2))
#define MMIOREG_FUNCTION_ENABLE (pdwMMIOVirt + (0x8088 >> 2))*/
/* CMDQ Reg */
#define CMDQREG_SRC_BASE    (0x00 << 24)                       
#define CMDQREG_SRC_PITCH   (0x01 << 24)
#define CMDQREG_DST_BASE    (0x02 << 24)
#define CMDQREG_DST_PITCH   (0x03 << 24)
#define CMDQREG_DST_XY      (0x04 << 24)
#define CMDQREG_SRC_XY      (0x05 << 24)
#define CMDQREG_RECT_XY     (0x06 << 24)
#define CMDQREG_FG          (0x07 << 24)
#define CMDQREG_BG          (0x08 << 24)
#define CMDQREG_FG_SRC      (0x09 << 24)
#define CMDQREG_BG_SRC      (0x0A << 24)
#define CMDQREG_MONO1       (0x0B << 24)
#define CMDQREG_MONO2       (0x0C << 24)
#define CMDQREG_CLIP1       (0x0D << 24)
#define CMDQREG_CLIP2       (0x0E << 24)
#define CMDQREG_CMD         (0x0F << 24)
#define CMDQREG_2D_IDLE_COUNTER   (0x24 << 24)
#define CMDQREG_PAT         (0x40 << 24)
#define CMDQREQ_2DFENCE     (0x16 << 24)
#define CMDQREG_STRETCH_CTRL1   (0x19 << 24)
#define CMDQREG_STRETCH_CTRL2   (0x1A << 24)
#define CMDQREG_STRETCH_CTRL3   (0x1B << 24)
#define CMDQREG_FUNCTION_ENABLE (0x22 << 24)

#define CMDQREG_LINE_XY     (0x04 << 24)
#define CMDQREG_LINE_Err    (0x05 << 24)  
#define CMDQREG_LINE_WIDTH  (0x06 << 24)    
#define CMDQREG_LINE_K1     (0x09 << 24) 
#define CMDQREG_LINE_K2     (0x0A << 24)
#define CMDQREG_LINE_STYLE1 (0x0B << 24) 
#define CMDQREG_LINE_STYLE2 (0x0C << 24)
#define CMDQREG_LINE_XY2    (0x05 << 24)
#define CMDQREG_LINE_NUMBER (0x06 << 24)

/* CMD Reg. Definition */
#define CMD_BITBLT              0x00000000
#define CMD_LINEDRAW            0x00000001
#define CMD_COLOREXP            0x00000002
#define CMD_ENHCOLOREXP         0x00000003
#define CMD_TRANSPARENTBLT      0x00000004
#define CMD_MASK                0x00000007
                  
#define CMD_DISABLE_CLIP        0x00000000   
#define CMD_ENABLE_CLIP         0x00000008

#define CMD_COLOR_08            0x00000000
#define CMD_COLOR_16            0x00000010
#define CMD_COLOR_32            0x00000020

#define CMD_SRC_SIQ             0x00000040

#define CMD_TRANSPARENT         0x00000080

#define CMD_PAT_FGCOLOR         0x00000000
#define CMD_PAT_MONOMASK        0x00010000
#define CMD_PAT_PATREG          0x00020000

#define CMD_OPAQUE              0x00000000
#define CMD_FONT_TRANSPARENT    0x00040000

#define CMD_X_INC               0x00000000    
#define CMD_X_DEC               0x00200000

#define CMD_Y_INC               0x00000000    
#define CMD_Y_DEC               0x00100000

#define CMD_NT_LINE             0x00000000
#define CMD_NORMAL_LINE         0x00400000

#define CMD_DRAW_LAST_PIXEL     0x00000000
#define CMD_NOT_DRAW_LAST_PIXEL 0x00800000

#define CMD_DISABLE_LINE_STYLE  0x00000000
#define CMD_ENABLE_LINE_STYLE   0x40000000

#define CMD_RESET_STYLE_COUNTER 0x80000000
#define CMD_NOT_RESET_STYLE_COUNTER 0x00000000

#define BURST_FORCE_CMD         0x80000000

/* Flip */
#define CMD_ENABLE_1STFLIP      0x80000000

/* Line */
#define LINEPARAM_XM            0x00000001
#define LINEPARAM_X_DEC         0x00000002
#define LINEPARAM_Y_DEC         0x00000004

/* Macro */
/* General CMD */
/*#define RDCSetupSRCBase(addr, base) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_SRC_BASE);     \
        addr->PKT_SC_dwData[0] = (u32)(base);                    \
      }
#define RDCSetupSRCPitch(addr, pitch) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_SRC_PITCH);     \
        addr->PKT_SC_dwData[0] = (u32)(pitch << 16);                    \
      }
#define RDCSetupDSTBase(addr, base) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_DST_BASE);     \
        addr->PKT_SC_dwData[0] = (u32)(base);                    \
      }      
#define RDCSetupDSTPitchHeight(addr, pitch, height) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_DST_PITCH);     \
        addr->PKT_SC_dwData[0] = (u32)((pitch << 16) + ((height) & MASK_DST_HEIGHT));                    \
      }      
#define RDCSetupDSTXY(addr, x, y) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_DST_XY);     \
        addr->PKT_SC_dwData[0] = (u32)(((x & MASK_DST_X) << 16) + (y & MASK_DST_Y));                    \
      }           
#define RDCSetupSRCXY(addr, x, y) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_SRC_XY);     \
        addr->PKT_SC_dwData[0] = (u32)(((x & MASK_SRC_X) << 16) + (y & MASK_SRC_Y));                    \
      }             
#define RDCSetupRECTXY(addr, x, y) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_RECT_XY);     \
        addr->PKT_SC_dwData[0] = (u32)(((x & MASK_RECT_WIDTH) << 16) + (y & MASK_RECT_WIDTH));                    \
      }  
#define RDCSetupFG(addr, color) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_FG);     \
        addr->PKT_SC_dwData[0] = (u32)(color);                    \
      }
#define RDCSetupBG(addr, color) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_BG);     \
        addr->PKT_SC_dwData[0] = (u32)(color);                    \
      }
#define RDCSetupMONO1(addr, pat) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_MONO1);     \
        addr->PKT_SC_dwData[0] = (u32)(pat);                \
      }            
#define RDCSetupMONO2(addr, pat) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_MONO2);     \
        addr->PKT_SC_dwData[0] = (u32)(pat);                \
      }     
#define RDCSetupCLIP1(addr, left, top) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_CLIP1);     \
        addr->PKT_SC_dwData[0] = (u32)(((left & MASK_CLIP) << 16) + (top & MASK_CLIP));    \
      }            
#define RDCSetupCLIP2(addr, right, bottom) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_CLIP2);     \
        addr->PKT_SC_dwData[0] = (u32)(((right & MASK_CLIP) << 16) + (bottom & MASK_CLIP));    \
      }                                                                                                    
#define RDCSetupCMDReg(addr, reg) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_CMD);     \
        addr->PKT_SC_dwData[0] = (u32)(reg);                    \
      }
#define RDCSetup2DIdleCounter(addr, reg) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_2D_IDLE_COUNTER);     \
        addr->PKT_SC_dwData[0] = (u32)(reg);                \
      } 
#define RDCSetupPatReg(addr, patreg, pat) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + (CMDQREG_PAT + (patreg << 24)));     \
        addr->PKT_SC_dwData[0] = (u32)(pat);                \
      }    
#define RDCSetupScaleCtrl1(addr, srcWidth, srcHeight) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_STRETCH_CTRL1);     \
        addr->PKT_SC_dwData[0] = (u32)(((srcWidth) << 16) | (srcHeight));             \
      }    
#define RDCSetupScaleCtrl2(addr, horScaleFactor, horScaleFunc) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_STRETCH_CTRL2);     \
        addr->PKT_SC_dwData[0] = (u32)(((horScaleFactor) << 4) | ((horScaleFunc) << 1));             \
      }    
#define RDCSetupScaleCtrl3(addr, verScaleFactor, verScaleFunc) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_STRETCH_CTRL3);     \
        addr->PKT_SC_dwData[0] = (u32)(((verScaleFactor) << 4) | ((verScaleFunc) << 1));             \
      }    
#define RDCSetupFunctionEnable(addr, reg) \
      { \
        addr->PKT_SC_dwHeader  = (u32)(PKT_SINGLE_CMD_HEADER + CMDQREG_FUNCTION_ENABLE);     \
        addr->PKT_SC_dwData[0] = (u32)(reg);                    \
      }*/

//void SetClippingRectangle(RFX_CONTEXT *context, int left, int top, int right, int bottom);

#endif
