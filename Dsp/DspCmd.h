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

//void NV12ToYUY2(struct fb_info *, u8 *, u8 *, int, int, u16, u16);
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
