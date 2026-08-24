/* 
 * Copyright (C) 2009 RDC Semiconductor Co.,Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * For technical support : 
 *     <jason.lin@rdc.com.tw>
 */

void *PCIDataStruct;

rdcbool bCRTSUPPORT = rdc_false;
rdcbool bLCDSUPPORT = rdc_false;
rdcbool bDVISUPPORT = rdc_false;
rdcbool bTVSUPPORT = rdc_false;
rdcbool bHDMISUPPORT = rdc_false;

/* common table for all VESA modes on display1 */
void *Display1VESAModeInitRegs;

/* table pointers for VBIOS POST */
void *POSTInItRegs;
void *DDRII400Tbl;
void *DDRII533Tbl;
void *ExtendRegs2;

/* Display 1 registers table */
/* Display 1 H total */
REG_OP HTotal1[] = {
            {SR,BIT2+BIT1+BIT0,0x33,0},   // low 3 bits
            {CR, 0xFF, 0x00,3},                 // [7:0]
            {CR, BIT0, 0xAC,11},                  // [8]
            {NR,0x0,0x0,0x0}
};

/* Display 1 H DispEnd */
REG_OP HDispEnd1[] = {
            {SR, BIT6+BIT5+BIT4, 0x33,0},
            {CR, 0xFF, 0x01,3},
            {CR, BIT2, 0xAC,11},
            {NR,0x0,0x0,0x0}
};

/* Display 1 H BnkSt */
REG_OP HBnkSt1[] = {
            {SR, BIT2+BIT1+BIT0, 0x34,0},
            {CR, 0xFF, 0x02,3},
            {CR, BIT4, 0xAC,11},
            {NR,0x0,0x0,0x0}
};

/* Display 1 H BnkEnd */
REG_OP HBnkEnd1[] = {
            {SR, BIT6+BIT5+BIT4, 0x34,0},
            {CR, 0x1F, 0x03,3},
            {CR, BIT7, 0x05,8},
            {CR, BIT0, 0xAD,9},
            {NR,0x0,0x0,0x0}
};

/* Display 1 H SyncSt */
REG_OP HSyncSt1[] = {
            {SR, BIT2+BIT1+BIT0, 0x35,0},
            {CR, 0xFF, 0x04,3},
            {CR, BIT6, 0xAC,11},
            {NR,0x0,0x0,0x0}
};

/* Display 1 H SyncEnd */
REG_OP HSyncEnd1[] = {
            {SR, BIT6+BIT5+BIT4, 0x35,0},
            {CR, 0x1F, 0x05,3},
            {CR, BIT2, 0xAD,8},
            {NR,0x0,0x0,0x0}
};

/* Display 1 V Total */
REG_OP VTotal1[] = {
            {CR, 0xFF, 0x06,0},
            {CR, BIT0, 0x07,8},
            {CR, BIT5, 0x07,9},
            {CR, BIT0, 0xAE,10},
            {NR,0x0,0x0,0x0}
};

/* Display 1 V DispEnd */
REG_OP VDispEnd1[] = {
            {CR, 0xFF, 0x12,0},
            {CR, BIT1, 0x07,8},
            {CR, BIT6, 0x07,9},
            {CR, BIT1, 0xAE,10},
            {NR,0x0,0x0,0x0}
};

/* Display 1 V BnkSt */
REG_OP VBnkSt1[] = {
            {CR, 0xFF, 0x15,0},
            {CR, BIT3, 0x07,8},
            {CR, BIT5, 0x09,9},
            {CR, BIT2, 0xAE,10},
            {NR,0x0,0x0,0x0}
};

/* Display 1 V BnkEnd */
REG_OP VBnkEnd1[] = {
            {CR, 0xFF, 0x16,0},
            {CR, BIT4, 0xAE,8},
            {NR,0x0,0x0,0x0}
};

/* Display 1 V SyncSt */
REG_OP VSyncSt1[] = {
             {CR, 0xFF, 0x10,0},
             {CR, BIT2, 0x07,8},
             {CR, BIT7, 0x07,9},
             {CR, BIT3, 0xAE,10},
             {NR,0x0,0x0,0x0}
};

/* Display 1 V SyncEnd */
REG_OP VSyncEnd1[] = {
             {CR, BIT3+BIT2+BIT1+BIT0, 0x11,0},
             {CR, BIT6+BIT5, 0xAE,4},
             {NR,0x0,0x0,0x0}
};

/* Display 1 Pitch */
REG_OP Pitch1[] = {
             {CR, 0xFF, 0x13,0},
             {CR, 0x3F, 0xB0,8},
             {NR,0x0,0x0,0x0}
};

/* Display 2 registers table */

/* Display 2 H total */
REG_OP HTotal2[] = {
            {SR, BIT2+BIT1+BIT0,0x36,0},   // low 3 bits
            {CR, 0xFF, 0x23,3},                 // [7:0]
            {CR, BIT0, 0x29,11},                  // [8]
            {NR,0x0,0x0,0x0}
};

/* Display 2 H DispEnd */
REG_OP HDispEnd2[] = {
            {SR, BIT6+BIT5+BIT4, 0x36,0},
            {CR, 0xFF, 0x24,3},
            {CR, BIT2, 0x29,11},
            {NR,0x0,0x0,0x0}
};

/* Display 2 H BnkSt */
REG_OP HBnkSt2[] = {
            {SR, BIT2+BIT1+BIT0, 0x37,0},
            {CR, 0xFF, 0x25,3},
            {CR, BIT4, 0x29,11},
            {NR,0x0,0x0,0x0}
};

/* Display 2 H BnkEnd */
REG_OP HBnkEnd2[] = {
            {SR, BIT6+BIT5+BIT4, 0x37,0},
            {CR, 0x1F, 0x26,3},
            {CR, BIT7, 0x28,8},
            {CR, BIT0, 0x2A,9},
            {NR,0x0,0x0,0x0}
};

/* Display 2 H SyncSt */
REG_OP HSyncSt2[] = {
            {SR, BIT2+BIT1+BIT0, 0x38,0},
            {CR, 0xFF, 0x27,3},
            {CR, BIT6, 0x29,11},
            {NR,0x0,0x0,0x0}
};

/* Display 2 H SyncEnd */
REG_OP HSyncEnd2[] = {
            {SR, BIT6+BIT5+BIT4, 0x38,0},
            {CR, 0x1F, 0x28,3},
            {CR, BIT2, 0x2A,8},
            {NR,0x0,0x0,0x0}
};

/* Display 2 V Total */
REG_OP VTotal2[] = {
            {CR, 0xFF, 0x2B,0},
            {CR, BIT0, 0x31,8},
            {CR, BIT5, 0x31,9},
            {CR, BIT0, 0x32,10},
            {NR,0x0,0x0,0x0}
};

/* Display 2 V DispEnd */
REG_OP VDispEnd2[] = {
            {CR, 0xFF, 0x2C,0},
            {CR, BIT1, 0x31,8},
            {CR, BIT6, 0x31,9},
            {CR, BIT1, 0x32,10},
            {NR,0x0,0x0,0x0}
};

/* Display 2 V BnkSt */
REG_OP VBnkSt2[] = {
            {CR, 0xFF, 0x2D,0},
            {CR, BIT3, 0x31,8},
            {CR, BIT5, 0x29,9},
            {CR, BIT2, 0x32,10},
            {NR,0x0,0x0,0x0}
};

/* Display 2 V VBnkEnd2 */
REG_OP VBnkEnd2[] = {
            {CR, 0xFF, 0x2E,0},
            {CR, BIT4, 0x32,8},
            {NR,0x0,0x0,0x0}
};

/* Display 2 V SyncSt */
REG_OP VSyncSt2[] = {
             {CR, 0xFF, 0x2F,0},
             {CR, BIT2, 0x31,8},
             {CR, BIT7, 0x31,9},
             {CR, BIT3, 0x32,10},
             {NR,0x0,0x0,0x0}
};

/* Display 2 V SyncEnd */
REG_OP VSyncEnd2[] = {
             {CR, BIT3+BIT2+BIT1+BIT0, 0x30,0},
             {CR, BIT6+BIT5, 0x32,4},
             {NR,0x0,0x0,0x0}
};

/* Display 2 Pitch */
REG_OP Pitch2[] = {
             {CR, 0xFF, 0x3A,0},
             {CR, 0x3F, 0x3B,8},
             {NR,0x0,0x0,0x0}
};


// VESA mode table
RRATE_TABLE RRateTable0640x0480[] = {
        { 25175, RR60, NHS+NVS+HB+VB,            800, 656, 752,  525, 490, 492},
};

RRATE_TABLE RRateTable0800x0600[] = {
        { 40000, RR60, PHS+PVS,                 1056, 840, 968,  628, 601, 604},
};

RRATE_TABLE RRateTable1024x0768[] = {
        { 65000, RR60, NHS+NVS,                1344, 1048, 1184, 806, 771, 777},
};

RRATE_TABLE RRateTable1280x0720[] = {
        { 74250, RR60, PHS+PVS,                 1648, 1390, 1430,  750,  725,  730},
};

RRATE_TABLE RRateTable1280x0768[] = {
        { 79500, RR60, NHS+PVS,                 1664, 1344, 1472,  798,  771,  778}
};


RRATE_TABLE RRateTable1280x0960[] = {
        {108000, RR60, PHS+PVS,                 1800, 1376, 1488, 1000, 961, 964}
};

RRATE_TABLE RRateTable1280x1024[] = {
        {108000, RR60, PHS+PVS,                 1688, 1328, 1440, 1066, 1025, 1028}
};

RRATE_TABLE RRateTable1920x1080[] = {
        //{148500, RR60, PHS+PVS,                 2200, 2008, 2052, 1125, 1084, 1089}        
        {148500, RR60, PHS+PVS,                 2200, 1948, 2052, 1125, 1084, 1089}
};

MODE_INFO VESATable[] = {
        { 640, 480, 0x101, 0x111, 0x112, RRateTable0640x0480, sizeof(RRateTable0640x0480)/sizeof(RRATE_TABLE)},
        { 800, 600, 0x103, 0x114, 0x115, RRateTable0800x0600, sizeof(RRateTable0800x0600)/sizeof(RRATE_TABLE)},
        {1024, 768, 0x105, 0x117, 0x118, RRateTable1024x0768, sizeof(RRateTable1024x0768)/sizeof(RRATE_TABLE)},
        {1280, 720, 0x147, 0x148, 0x149, RRateTable1280x0720, sizeof(RRateTable1280x0720)/sizeof(RRATE_TABLE)},
        {1280, 768, 0x129, 0x12A, 0x12B, RRateTable1280x0768, sizeof(RRateTable1280x0768)/sizeof(RRATE_TABLE)},        
        {1280, 960, 0x135, 0x136, 0x137, RRateTable1280x0960, sizeof(RRateTable1280x0960)/sizeof(RRATE_TABLE)},
        {1280,1024, 0x107, 0x11A, 0x11B, RRateTable1280x1024, sizeof(RRateTable1280x1024)/sizeof(RRATE_TABLE)},
        {1920,1080, 0x156, 0x157, 0x158, RRateTable1920x1080, sizeof(RRateTable1920x1080)/sizeof(RRATE_TABLE)},
        {0, 0, 0, 0, 0, NULL, 0}
};

// LCD mode table
PANEL_INFO LCDTable[] = {
        { 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0}}}
};

RRATE_TABLE RRateTableHDMI0640[] = {
        { 25175, RR60, NHS+NVS,                  800,  656,  752,  525,  490,  492}
};

RRATE_TABLE RRateTableHDMI0480[] = {
        { 27000, RR60, NHS+NVS,                  858,  736,  798,  525,  485,  491}
};

RRATE_TABLE RRateTableHDMI0720[] = {
        { 74250, RR60, PHS+PVS,                 1650, 1390, 1430,  750,  725,  730}
};

RRATE_TABLE RRateTableHDMI1080[] = {
        //{148500, RR60, PHS+PVS,                 2200, 2008, 2052, 1125, 1084, 1089}        
        {148500, RR60, PHS+PVS,                 2200, 1948, 2052, 1125, 1084, 1089}
};


MODE_INFO HDMITable[] = {
        { 640, 480, 0x101, 0x111, 0x112, RRateTableHDMI0640,  sizeof(RRateTableHDMI0640)/sizeof(RRATE_TABLE)}, // HDMI TYPE 0 : CEA 640x480 
        {1280, 720, 0x147, 0x148, 0x149, RRateTableHDMI0720,  sizeof(RRateTableHDMI0720)/sizeof(RRATE_TABLE)}, // HDMI TYPE 1 : CEA 1280x720
        {1920, 540, 0x0  , 0x0  , 0x0  , RRateTableHDMI1080,  sizeof(RRateTableHDMI1080)/sizeof(RRATE_TABLE)}, // HDMI TYPE 2 : CEA 1920x1080i
        { 720, 480, 0x126, 0x127, 0x128, RRateTableHDMI0480,  sizeof(RRateTableHDMI0480)/sizeof(RRATE_TABLE)}, // HDMI TYPE 3 : CEA 720x480
        {1920,1080, 0x156, 0x157, 0x158, RRateTableHDMI1080,  sizeof(RRateTableHDMI1080)/sizeof(RRATE_TABLE)}, // HDMI TYPE 4 : CEA 1920x1080P
};

//=============================================================================
// Port Config table
PORT_CONFIG PortConfig[]={
        {0,0,0,0,0}, //For Update from VGA ROM
        {0,0,0,0,0}, //For Update from VGA ROM
        {0,0,0,0,0}, //For Update from VGA ROM
        {0,0,0,0,0}  //For Update from VGA ROM
};

// common table fot all VESA modes on display1
REG_PACKAGE Disp1VESAModeInitRegs[] = {
        // SR
        {SR, 0x00, 0x03, 0xFF},//SR00
        {SR, 0x01, 0x01, ~BIT5},//SR01 reserve BIT5
        {SR, 0x02, 0x0F, 0xFF},
        {SR, 0x03, 0x00, 0xFF},
        {SR, 0x04, 0x0E, 0xFF},
        {SR, 0x4F, 0x00, BIT3+BIT1}, //clear DAC delay
        // CR
        {CR, 0x05, 0x00, BIT6+BIT5},// CR05[6:5]
        {CR, 0x08, 0x00, 0x7F},// CR08[6:0]
        {CR, 0x09, 0x00, 0x9F},// CR09[7,4:0]
        {CR, 0x17, 0x23, 0x7F},//CR17[6:0]
        {CR, 0xA0, 0x70, BIT6+BIT5+BIT4},//CRA0[6:4]
        {CR, 0xAE, 0x80, BIT7},//CRAE[7] line compare
        {CR, 0xA8, 0x00, BIT1},//CRA8[2] Gamma Enable
        {CR, 0xD1, 0x80, BIT7},
        // GR
        {GR, 0x06, 0x05, 0xFF},
        // End
        {NR, 0x00, 0x00, 0x00}// End
};


HDMI_I2C_REG EP932M_INIT_Reg[]=
{
    {0x00, 0x80},
    {0x08, 0x0B},
    {0x0D, 0x08},
    {0x0E, 0x01},
    {0x63, 0x00},
    {0x64, 0x18},
    {0x65, 0x00},
    {0x3F, 0xF8},
    {0xFF, 0xFF}
};

DVPDPA_TABLE TMDS_EP932M[] = {
        {     0, 0x0, 0x0A, 0x8F},   // No need setting anymore
        { 70000, 0x4, 0x0A, 0x8F},   // Like HDMI 720P
        { 90000, 0x0, 0x0A, 0x8F},   // No need setting anymore
        {120000, 0x0, 0x0A, 0x1F},   // Like HDMI 1080P
        {150000, 0x0, 0x0A, 0x1F}    //End
};


VDO_SETTINGS EP932_VDO_Settings[] = {
    //                   HVRes_Type,                    DE_Gen(DLY,CNT,TOP,LIN),                E_Sync,                 AR_PR,       Pix_Freq_Type,
    {  0,{       0,   0,   0,    0},{  0,   0,  0,   0},{0x00,  0,  0,  0,  0,   0},  0x00,                  PIX_FREQ_25175KHz}, // 0:
    // HDMI Mode
    {  1,{VNegHNeg, 800, 525,16666},{ 48, 640, 34, 480},{0x00, 12, 96, 10,  2,   0},  0x10,  PIX_FREQ_25175KHz}, // 1:    640 x  480p
    {  2,{VNegHNeg, 858, 525,16666},{ 60, 720, 31, 480},{0x00, 12, 62,  9,  6,   0},  0x10,  PIX_FREQ_27000KHz}, // 2:    720 x  480p  4:3
    {  3,{VNegHNeg, 858, 525,16666},{ 60, 720, 31, 480},{0x00, 12, 62,  9,  6,   0},  0x20,  PIX_FREQ_27000KHz}, // 3:    720 x  480p 16:9
    {  4,{VPosHPos,1650, 750,16666},{220,1280, 21, 720},{0x00,106, 40,  5,  5,   0},  0x20,  PIX_FREQ_74176KHz}, // 4:   1280 x  720p
    {  5,{VPosHPos,2200, 563,16666},{148,1920, 16, 540},{0x09, 84, 44,  2,  5,1100},  0x20,  PIX_FREQ_74176KHz}, // 5:   1920 x 1080i
    {  6,{VNegHNeg, 858, 262,16666},{ 57, 720, 16, 240},{0x09, 15, 62,  4,  3, 429},  0x15,  PIX_FREQ_27000KHz}, // 6:    720 x  480i, pix repl
    {  7,{VNegHNeg, 858, 262,16666},{ 57, 720, 16, 240},{0x09, 15, 62,  4,  3, 429},  0x25,  PIX_FREQ_27000KHz}, // 7:    720 x  480i, pix repl
    {  8,{VNegHNeg, 858, 262,16666},{ 57, 720, 16, 240},{0x00, 15, 62,  4,  3,   0},  0x15,  PIX_FREQ_27000KHz}, // 8:    720 x  240p, pix repl
    {  9,{VNegHNeg, 858, 262,16666},{ 57, 720, 16, 240},{0x00, 15, 62,  4,  3,   0},  0x25,  PIX_FREQ_27000KHz}, // 9:    720 x  240p, pix repl
    { 10,{VNegHNeg,3432, 262,16666},{228,2880, 16, 240},{0x09, 72,248,  4,  3,1716},  0x10,  PIX_FREQ_54000KHz}, // 10:  2880 x  480i 4:3
    { 11,{VNegHNeg,3432, 262,16666},{228,2880, 16, 240},{0x09, 72,248,  4,  3,1716},  0x20,  PIX_FREQ_54000KHz}, // 11:  2880 x  480i 16:9
    { 12,{VNegHNeg,3432, 262,16666},{228,2880, 16, 240},{0x00, 72,248,  4,  3,   0},  0x10,  PIX_FREQ_54000KHz}, // 12:  2880 x  240p 4:3
    { 13,{VNegHNeg,3432, 262,16666},{228,2880, 16, 240},{0x00, 72,248,  4,  3,   0},  0x20,  PIX_FREQ_54000KHz}, // 13:  2880 x  240p 16:9
    { 14,{VNegHNeg,1716, 525,16666},{120,1440, 31, 480},{0x00, 28,124,  9,  6,   0},  0x10,  PIX_FREQ_54000KHz}, // 14:  1440 x  480p 4:3
    { 15,{VNegHNeg,1716, 525,16666},{120,1440, 31, 480},{0x00, 28,124,  9,  6,   0},  0x20,  PIX_FREQ_54000KHz}, // 15:  1440 x  480p 16:9
    { 16,{VPosHPos,2200,1125,16666},{148,1920, 37,1080},{0x00, 84, 44,  4,  5,   0},  0x20, PIX_FREQ_148500KHz}, // 16:  1920 x 1080p
    { 17,{VNegHNeg, 864, 625,20000},{ 68, 720, 40, 576},{0x00,  8, 64,  5,  5,   0},  0x10,  PIX_FREQ_27000KHz}, // 17:   720 x  576p 4:3
    { 18,{VNegHNeg, 864, 625,20000},{ 68, 720, 40, 576},{0x00,  8, 64,  5,  5,   0},  0x20,  PIX_FREQ_27000KHz}, // 18:   720 x  576p 16:9
    { 19,{VPosHPos,1980, 750,20000},{220,1280, 21, 720},{0x00,436, 40,  5,  5,   0},  0x20,  PIX_FREQ_74250KHz}, // 19:  1280 x  720p, 50 Hz
    { 20,{VPosHPos,2640, 563,20000},{148,1920, 16, 540},{0x09,524, 44,  2,  5,1320},  0x20,  PIX_FREQ_74250KHz}, // 20:  1920 x 1080i, 50 Hz
    { 21,{VNegHNeg, 864, 313,20000},{ 69, 720, 20, 288},{0x09,  8, 63,  2,  3, 432},  0x15,  PIX_FREQ_27000KHz}, // 21:   720 x  576i, pix repl
    { 22,{VNegHNeg, 864, 313,20000},{ 69, 720, 20, 288},{0x09,  8, 63,  2,  3, 432},  0x25,  PIX_FREQ_27000KHz}, // 22:   720 x  576i, pix repl
    { 23,{VNegHNeg, 864, 313,20000},{ 69, 720, 20, 288},{0x00,  8, 63,  3,  3,   0},  0x15,  PIX_FREQ_27000KHz}, // 23:   720 x  288p, pix repl
    { 24,{VNegHNeg, 864, 313,20000},{ 69, 720, 20, 288},{0x00,  8, 63,  3,  3,   0},  0x25,  PIX_FREQ_27000KHz}, // 24:   720 x  288p, pix repl
    { 25,{VNegHNeg,3456, 313,20000},{276,2880, 20, 288},{0x09, 44,252,  2,  3,1728},  0x10,  PIX_FREQ_54000KHz}, // 25:  2880 x  576i
    { 26,{VNegHNeg,3456, 313,20000},{276,2880, 20, 288},{0x09, 44,252,  2,  3,1728},  0x20,  PIX_FREQ_54000KHz}, // 26:  2880 x  576i
    { 27,{VNegHNeg,3456, 313,20000},{276,2880, 20, 288},{0x00, 44,252,  3,  3,   0},  0x10,  PIX_FREQ_54000KHz}, // 27:  2880 x  288p
    { 28,{VNegHNeg,3456, 313,20000},{276,2880, 20, 288},{0x00, 44,252,  3,  3,   0},  0x20,  PIX_FREQ_54000KHz}, // 28:  2880 x  288p
    { 29,{VPosHNeg,1728, 625,20000},{136,1440, 40, 576},{0x00, 20,128,  5,  5,   0},  0x10,  PIX_FREQ_54000KHz}, // 29:  1440 x  576p
    { 30,{VPosHNeg,1728, 625,20000},{136,1440, 40, 576},{0x00, 20,128,  5,  5,   0},  0x20,  PIX_FREQ_54000KHz}, // 30:  1440 x  576p
    { 31,{VPosHPos,2640,1125,20000},{148,1920, 37,1080},{0x00,524, 44,  4,  5,   0},  0x20, PIX_FREQ_148500KHz}, // 31:  1920 x 1080p, 50 Hz
    { 32,{VPosHPos,2750,1125,41666},{148,1920, 37,1080},{0x00,634, 44,  4,  5,   0},  0x20,  PIX_FREQ_74176KHz}, // 32:  1920 x 1080p
    { 33,{VPosHPos,2640,1125,40000},{148,1920, 37,1080},{0x00,524, 44,  4,  5,   0},  0x20,  PIX_FREQ_74250KHz}, // 33:  1920 x 1080p, 25 Hz
    { 34,{VPosHPos,2200,1125,33333},{148,1920, 37,1080},{0x00, 84, 44,  4,  5,   0},  0x20,  PIX_FREQ_74176KHz}, // 34:  1920 x 1080p

    { 35,{VNegHNeg,3432, 525,16666},{240,2880, 31, 480},{0x00, 92,248,  9,  6,   0},  0x10, PIX_FREQ_108000KHz}, // 35:  2880 x  480p
    { 36,{VNegHNeg,3432, 525,16666},{240,2880, 31, 480},{0x00, 92,248,  9,  6,   0},  0x20, PIX_FREQ_108000KHz}, // 36:  2880 x  480p
    { 37,{VNegHNeg,3456, 625,20000},{272,2880, 40, 576},{0x00, 44,256,  5,  5,   0},  0x10, PIX_FREQ_108000KHz}, // 37:  2880 x  576p @ 50Hz
    { 38,{VNegHNeg,3456, 625,20000},{272,2880, 40, 576},{0x00, 44,256,  5,  5,   0},  0x20, PIX_FREQ_108000KHz}, // 38:  2880 x  576p @ 50Hz
    { 39,{VPosHNeg,2304, 625,20000},{184,1920, 58, 540},{0x09, 28,168,  2,  5,1152},  0x20,  PIX_FREQ_72000KHz}, // 39:  1920 x 1080i @ 50Hz
    { 40,{VPosHPos,2640, 563,10000},{148,1920, 16, 540},{0x09,524, 44,  2,  5,1320},  0x20, PIX_FREQ_148500KHz}, // 40:  1920 x 1080i @ 100Hz
    { 41,{VPosHPos,1980, 750,10000},{220,1280, 21, 720},{0x00,436, 40,  5,  5,   0},  0x20, PIX_FREQ_148500KHz}, // 41:  1280 x  720p @ 100Hz
    { 42,{VNegHNeg, 864, 625,10000},{ 68, 720, 40, 576},{0x00,  8, 64,  5,  5,   0},  0x10,  PIX_FREQ_54000KHz}, // 42:   720 x  576p @ 100Hz
    { 43,{VNegHNeg, 864, 625,10000},{ 68, 720, 40, 576},{0x00,  8, 64,  5,  5,   0},  0x20,  PIX_FREQ_54000KHz}, // 43:   720 x  576p @ 100Hz
    { 44,{VNegHNeg, 864, 313,10000},{ 69, 720, 20, 288},{0x09,  8, 63,  2,  3, 432},  0x15,  PIX_FREQ_54000KHz}, // 44:   720 x  576i @ 100Hz, pix repl
    { 45,{VNegHNeg, 864, 313,10000},{ 69, 720, 20, 288},{0x09,  8, 63,  2,  3, 432},  0x25,  PIX_FREQ_54000KHz}, // 45:   720 x  576i @ 100Hz, pix repl
    { 46,{VPosHPos,2200, 563, 8333},{148,1920, 16, 540},{0x09, 84, 44,  2,  5,2200},  0x20, PIX_FREQ_148352KHz}, // 46:  1920 x 1080i @ 119.88/120Hz
    { 47,{VPosHPos,1650, 750, 8333},{220,1280, 21, 720},{0x00,106, 40,  5,  5,   0},  0x20, PIX_FREQ_148352KHz}, // 47:  1280 x  720p @ 119.88/120Hz
    { 48,{VNegHNeg, 858, 525, 8333},{ 60, 720, 31, 480},{0x00, 12, 62,  9,  6,   0},  0x10,  PIX_FREQ_54000KHz}, // 48:   720 x  480p @ 119.88/120Hz
    { 49,{VNegHNeg, 858, 525, 8333},{ 60, 720, 31, 480},{0x00, 12, 62,  9,  6,   0},  0x20,  PIX_FREQ_54000KHz}, // 49:   720 x  480p @ 119.88/120Hz
    { 50,{VNegHNeg, 858, 262, 8333},{ 57, 720, 16, 240},{0x09, 15, 62,  4,  3, 429},  0x15,  PIX_FREQ_54000KHz}, // 50:   720 x  480i @ 119.88/120Hz, pix repl
    { 51,{VNegHNeg, 858, 262, 8333},{ 57, 720, 16, 240},{0x09, 15, 62,  4,  3, 429},  0x25,  PIX_FREQ_54000KHz}, // 51:   720 x  480i @ 119.88/120Hz, pix repl
    { 52,{VNegHNeg, 864, 625, 5000},{ 68, 720, 40, 576},{0x00,  8, 64,  5,  5,   0},  0x10, PIX_FREQ_108000KHz}, // 52:   720 x  576p @ 200Hz
    { 53,{VNegHNeg, 864, 625, 5000},{ 68, 720, 40, 576},{0x00,  8, 64,  5,  5,   0},  0x20, PIX_FREQ_108000KHz}, // 53:   720 x  576p @ 200Hz
    { 54,{VNegHNeg, 864, 313, 5000},{ 69, 720, 20, 288},{0x09,  8, 63,  2,  3, 432},  0x15, PIX_FREQ_108000KHz}, // 54:   720 x  576i @ 200Hz, pix repl
    { 55,{VNegHNeg, 864, 313, 5000},{ 69, 720, 20, 288},{0x09,  8, 63,  2,  3, 432},  0x25, PIX_FREQ_108000KHz}, // 55:   720 x  576i @ 200Hz, pix repl
    { 56,{VNegHNeg, 858, 525, 4166},{ 60, 720, 31, 480},{0x00, 12, 62,  9,  6,   0},  0x10, PIX_FREQ_108000KHz}, // 56:   720 x  480p @ 239.76/240Hz
    { 57,{VNegHNeg, 858, 525, 4166},{ 60, 720, 31, 480},{0x00, 12, 62,  9,  6,   0},  0x20, PIX_FREQ_108000KHz}, // 57:   720 x  480p @ 239.76/240Hz
    { 58,{VNegHNeg, 858, 263, 4166},{ 57, 720, 16, 240},{0x09, 15, 62,  4,  3, 429},  0x15, PIX_FREQ_108000KHz}, // 58:   720 x  480i @ 239.76/240Hz, pix repl
    { 59,{VNegHNeg, 858, 263, 4166},{ 57, 720, 16, 240},{0x09, 15, 62,  4,  3, 429},  0x25, PIX_FREQ_108000KHz}, // 59:   720 x  480i @ 239.76/240Hz, pix repl

    // Special
    {  6,{VNegHNeg,1716, 262,16666},{114,1440, 16, 240},{0x09, 30,124,  4,  3, 858},  0x14,  PIX_FREQ_27000KHz}, // 60:   720 x  480i, pix repl
    {  7,{VNegHNeg,1716, 262,16666},{114,1440, 16, 240},{0x09, 30,124,  4,  3, 858},  0x24,  PIX_FREQ_27000KHz}, // 61:   720 x  480i, pix repl
    {  8,{VNegHNeg,1716, 262,16666},{114,1440, 16, 240},{0x00, 30,124,  4,  3,   0},  0x14,  PIX_FREQ_27000KHz}, // 62:   720 x  240p, pix repl
    {  9,{VNegHNeg,1716, 262,16666},{114,1440, 16, 240},{0x00, 30,124,  4,  3,   0},  0x24,  PIX_FREQ_27000KHz}, // 63:   720 x  240p, pix repl

    { 21,{VNegHNeg,1728, 313,20000},{192,1440, 20, 288},{0x09, 20,128,  2,  3, 864},  0x14,  PIX_FREQ_27000KHz}, // 64:   720 x  576i, pix repl
    { 22,{VNegHNeg,1728, 313,20000},{192,1440, 20, 288},{0x09, 20,128,  2,  3, 864},  0x24,  PIX_FREQ_27000KHz}, // 65:   720 x  576i, pix repl
    { 23,{VNegHNeg,1728, 313,20000},{192,1440, 20, 288},{0x00, 20,128,  3,  3,   0},  0x14,  PIX_FREQ_27000KHz}, // 66:   720 x  288p, pix repl
    { 24,{VNegHNeg,1728, 313,20000},{192,1440, 20, 288},{0x00, 20,128,  3,  3,   0},  0x24,  PIX_FREQ_27000KHz}, // 67:   720 x  288p, pix repl

    { 44,{VNegHNeg,1728, 313,10000},{192,1440, 20, 288},{0x09, 20,128,  2,  3, 864},  0x14,  PIX_FREQ_54000KHz}, // 68:   720 x  576i @ 100Hz, pix repl
    { 45,{VNegHNeg,1728, 313,10000},{192,1440, 20, 288},{0x09, 20,128,  2,  3, 864},  0x24,  PIX_FREQ_54000KHz}, // 69:   720 x  576i @ 100Hz, pix repl

    { 50,{VNegHNeg,1716, 262, 8333},{114,1440, 16, 240},{0x09, 30,124,  4,  3, 858},  0x14,  PIX_FREQ_54000KHz}, // 70:   720 x  480i @ 119.88/120Hz, pix repl
    { 51,{VNegHNeg,1716, 262, 8333},{114,1440, 16, 240},{0x09, 30,124,  4,  3, 858},  0x24,  PIX_FREQ_54000KHz}, // 71:   720 x  480i @ 119.88/120Hz, pix repl

    { 54,{VNegHNeg,1728, 313, 5000},{192,1440, 20, 288},{0x09, 20,128,  2,  3, 864},  0x14, PIX_FREQ_108000KHz}, // 72:   720 x  576i @ 200Hz, pix repl
    { 55,{VNegHNeg,1728, 313, 5000},{192,1440, 20, 288},{0x09, 20,128,  2,  3, 864},  0x24, PIX_FREQ_108000KHz}, // 73:   720 x  576i @ 200Hz, pix repl

    { 58,{VNegHNeg,1716, 262, 4166},{114,1440, 16, 240},{0x09, 30,124,  4,  3, 858},  0x14, PIX_FREQ_108000KHz}, // 74:   720 x  480i @ 239.76/240Hz, pix repl
    { 59,{VNegHNeg,1716, 262, 4166},{114,1440, 16, 240},{0x09, 30,124,  4,  3, 858},  0x24, PIX_FREQ_108000KHz}, // 75:   720 x  480i @ 239.76/240Hz, pix repl

    // PC Mode (start form 76)
    {128,{VNegHPos, 832, 445,16683},{ 96, 640, 61, 350},{0x00, 28, 64, 32,  3,   0},  0x00,        PIX_FREQ_PC}, // 128:  640 x  350p @ 60Hz d
    {129,{VNegHPos, 832, 445,14285},{ 96, 640, 61, 350},{0x00, 28, 64, 32,  3,   0},  0x00,        PIX_FREQ_PC}, // 129:  640 x  350p @ 70Hz d
    {130,{VNegHPos, 832, 445,13333},{ 96, 640, 61, 350},{0x00, 28, 64, 32,  3,   0},  0x00,        PIX_FREQ_PC}, // 130:  640 x  350p @ 75Hz d
    {131,{VNegHPos, 832, 445,11753},{ 96, 640, 61, 350},{0x00, 28, 64, 32,  3,   0},  0x00,        PIX_FREQ_PC}, // 131:  640 x  350p @ 85Hz
    
    {132,{VPosHNeg, 832, 445,16683},{ 96, 640, 42, 400},{0x00, 28, 64,  1,  3,   0},  0x00,        PIX_FREQ_PC}, // 132:  640 x  400p @ 60Hz d
    {133,{VPosHNeg, 832, 445,14285},{ 96, 640, 42, 400},{0x00, 28, 64,  1,  3,   0},  0x00,        PIX_FREQ_PC}, // 133:  640 x  400p @ 70Hz d
    {134,{VPosHNeg, 832, 445,13333},{ 96, 640, 42, 400},{0x00, 28, 64,  1,  3,   0},  0x00,        PIX_FREQ_PC}, // 134:  640 x  400p @ 75Hz d
    {135,{VPosHNeg, 832, 445,11753},{ 96, 640, 42, 400},{0x00, 28, 64,  1,  3,   0},  0x00,        PIX_FREQ_PC}, // 135:  640 x  400p @ 85Hz

    {136,{VPosHNeg, 900, 449,16683},{108, 720, 43, 400},{0x00, 14,108, 13,  2,   0},  0x00,        PIX_FREQ_PC}, // 136:  720 x  400p @ 60Hz d
    {137,{VPosHNeg, 900, 449,14285},{108, 720, 43, 400},{0x00, 14,108, 13,  2,   0},  0x00,        PIX_FREQ_PC}, // 137:  720 x  400p @ 70Hz d
    {138,{VPosHNeg, 900, 449,13333},{108, 720, 43, 400},{0x00, 14,108, 13,  2,   0},  0x00,        PIX_FREQ_PC}, // 138:  720 x  400p @ 75Hz d
    {139,{VPosHNeg, 936, 446,11759},{108, 720, 43, 400},{0x00, 32, 72,  1,  3,   0},  0x00,        PIX_FREQ_PC}, // 139:  720 x  400p @ 85Hz

    // VGA
    {140,{VNegHNeg, 800, 525,16683},{ 48, 640, 34, 480},{0x00,  8,100,  8,  4,   0},  0x10,  PIX_FREQ_25175KHz}, // 140:  640 x  480p @ 60Hz
    {141,{VNegHNeg, 832, 520,13734},{128, 640, 29, 480},{0x00, 20, 40,  9,  3,   0},  0x10,        PIX_FREQ_PC}, // 141:  640 x  480p @ 72Hz
    {142,{VNegHNeg, 840, 500,13333},{120, 640, 17, 480},{0x00, 12, 64,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 142:  640 x  480p @ 75Hz
    {143,{VNegHNeg, 832, 509,11763},{ 80, 640, 26, 480},{0x00, 52, 56,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 143:  640 x  480p @ 85Hz
    
    // SVGA
    {144,{VPosHPos,1056, 628,16579},{ 88, 800, 24, 600},{0x00, 36,128,  1,  4,   0},  0x10,        PIX_FREQ_PC}, // 144:  800 x  600p @ 60Hz
    {145,{VPosHPos,1040, 666,13852},{ 64, 800, 24, 600},{0x00, 52,120, 37,  6,   0},  0x10,        PIX_FREQ_PC}, // 145:  800 x  600p @ 72Hz
    {146,{VPosHPos,1056, 625,13333},{160, 800, 22, 600},{0x00, 12, 80,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 146:  800 x  600p @ 75Hz
    {147,{VPosHPos,1048, 631,11756},{152, 800, 28, 600},{0x00, 28, 64,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 147:  800 x  600p @ 85Hz

    {148,{VPosHPos,1088, 517,16666},{112, 848, 24, 480},{0x00, 12,112,  6,  8,   0},  0x20,        PIX_FREQ_PC}, // 148:  848 x  480p @ 60Hz
    {149,{VPosHPos,1088, 517,14285},{112, 848, 24, 480},{0x00, 12,112,  6,  8,   0},  0x20,        PIX_FREQ_PC}, // 149:  848 x  480p @ 70Hz d
    {150,{VPosHPos,1088, 517,13333},{112, 848, 24, 480},{0x00, 12,112,  6,  8,   0},  0x20,        PIX_FREQ_PC}, // 150:  848 x  480p @ 75Hz d
    {151,{VPosHPos,1088, 517,11764},{112, 848, 24, 480},{0x00, 12,112,  6,  8,   0},  0x20,        PIX_FREQ_PC}, // 151:  848 x  480p @ 85Hz d

    // XGA
    {152,{VNegHNeg,1344, 806,16665},{160,1024, 30, 768},{0x00, 20,136,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 152: 1024 x  768p @ 60Hz
    {153,{VNegHNeg,1328, 806,14271},{144,1024, 30, 768},{0x00, 20,136,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 153: 1024 x  768p @ 70Hz
    {154,{VPosHPos,1312, 800,13328},{176,1024, 29, 768},{0x00, 12, 96,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 154: 1024 x  768p @ 75Hz
    {155,{VPosHPos,1376, 808,11765},{208,1024, 37, 768},{0x00, 44, 96,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 155: 1024 x  768p @ 85Hz

    {156,{VPosHPos,1600, 900,16666},{256,1152, 33, 864},{0x00, 60,128,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 156: 1152 x  864p @ 60Hz d
    {157,{VPosHPos,1600, 900,14285},{256,1152, 33, 864},{0x00, 60,128,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 157: 1152 x  864p @ 70Hz d
    {158,{VPosHPos,1600, 900,13333},{256,1152, 33, 864},{0x00, 60,128,  1,  3,   0},  0x10, PIX_FREQ_108000KHz}, // 158: 1152 x  864p @ 75Hz
    {159,{VPosHPos,1600, 900,11764},{256,1152, 33, 864},{0x00, 60,128,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 159: 1152 x  864p @ 85Hz d

    {160,{VPosHNeg,1664, 798,16702},{192,1280, 21, 768},{0x00, 60,128,  3,  7,   0},  0x20,        PIX_FREQ_PC}, // 160: 1280 x  768p @ 60Hz
    {161,{VPosHNeg,1696, 805,14285},{208,1280, 28, 768},{0x00, 76,128,  3,  7,   0},  0x20,        PIX_FREQ_PC}, // 161: 1280 x  768p @ 70Hz d
    {162,{VPosHNeg,1696, 805,13352},{208,1280, 28, 768},{0x00, 76,128,  3,  7,   0},  0x20,        PIX_FREQ_PC}, // 162: 1280 x  768p @ 75Hz
    {163,{VPosHNeg,1712, 809,11787},{216,1280, 32, 768},{0x00, 76,136,  3,  7,   0},  0x20,        PIX_FREQ_PC}, // 163: 1280 x  768p @ 85Hz

    {164,{VPosHPos,1800,1000,16666},{312,1280, 37, 960},{0x00, 92,112,  1,  3,   0},  0x10, PIX_FREQ_108000KHz}, // 164: 1280 x  960p @ 60Hz
    {165,{VPosHPos,1728,1011,14285},{224,1280, 48, 960},{0x00, 60,160,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 165: 1280 x  960p @ 70Hz d
    {166,{VPosHPos,1728,1011,13333},{224,1280, 48, 960},{0x00, 60,160,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 166: 1280 x  960p @ 75Hz d
    {167,{VPosHPos,1728,1011,11764},{224,1280, 48, 960},{0x00, 60,160,  1,  3,   0},  0x10, PIX_FREQ_148500KHz}, // 167: 1280 x  960p @ 85Hz

    // SXGA
    {168,{VPosHPos,1688,1066,16661},{248,1280, 39,1024},{0x00, 44,112,  1,  3,   0},  0x10, PIX_FREQ_108000KHz}, // 168: 1280 x 1024p @ 60Hz
    {169,{VPosHPos,1688,1066,14285},{248,1280, 39,1024},{0x00, 12,144,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 169: 1280 x 1024p @ 70Hz d
    {170,{VPosHPos,1688,1066,13328},{248,1280, 39,1024},{0x00, 12,144,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 170: 1280 x 1024p @ 75Hz
    {171,{VPosHPos,1728,1072,11761},{224,1280, 45,1024},{0x00, 60,160,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 171: 1280 x 1024p @ 85Hz

    {172,{VPosHPos,1792, 795,16662},{256,1360, 19, 768},{0x00, 60,112,  3,  6,   0},  0x20,        PIX_FREQ_PC}, // 172: 1360 x  768p @ 60Hz
    {173,{VPosHPos,1792, 795,14285},{256,1360, 19, 768},{0x00, 60,112,  3,  6,   0},  0x20,        PIX_FREQ_PC}, // 173: 1360 x  768p @ 70Hz d
    {174,{VPosHPos,1792, 795,13333},{256,1360, 19, 768},{0x00, 60,112,  3,  6,   0},  0x20,        PIX_FREQ_PC}, // 174: 1360 x  768p @ 75Hz d
    {175,{VPosHPos,1792, 795,11764},{256,1360, 19, 768},{0x00, 60,112,  3,  6,   0},  0x20,        PIX_FREQ_PC}, // 175: 1360 x  768p @ 85Hz d

    {176,{VPosHNeg,1864,1089,16672},{232,1400, 33,1050},{0x00, 84,144,  3,  4,   0},  0x10,        PIX_FREQ_PC}, // 176: 1400 x 1050p @ 60Hz
    {177,{VPosHNeg,1896,1099,14285},{248,1400, 43,1050},{0x00,100,144,  3,  4,   0},  0x10,        PIX_FREQ_PC}, // 177: 1400 x 1050p @ 70Hz d
    {178,{VPosHNeg,1896,1099,13357},{248,1400, 43,1050},{0x00,100,144,  3,  4,   0},  0x10,        PIX_FREQ_PC}, // 178: 1400 x 1050p @ 75Hz
    {179,{VPosHNeg,1912,1105,11770},{256,1400, 49,1050},{0x00,100,152,  3,  4,   0},  0x10,        PIX_FREQ_PC}, // 179: 1400 x 1050p @ 85Hz

    {180,{VPosHNeg,1904, 934,16698},{232,1440, 26, 900},{0x00, 76,152,  3,  6,   0},  0x00,        PIX_FREQ_PC}, // 180: 1440 x  900p @ 60Hz
    {181,{VPosHNeg,1936, 942,14285},{248,1440, 34, 900},{0x00, 92,152,  3,  6,   0},  0x00,        PIX_FREQ_PC}, // 181: 1440 x  900p @ 70Hz d
    {182,{VPosHNeg,1936, 942,13336},{248,1440, 34, 900},{0x00, 92,152,  3,  6,   0},  0x00,        PIX_FREQ_PC}, // 182: 1440 x  900p @ 75Hz
    {183,{VPosHNeg,1952, 948,11786},{256,1440, 40, 900},{0x00,100,152,  3,  6,   0},  0x00,        PIX_FREQ_PC}, // 183: 1440 x  900p @ 85Hz

    // UXGA
    {184,{VPosHPos,2160,1250,16666},{304,1600, 47,1200},{0x00, 60,192,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 184: 1600 x 1200p @ 60Hz
    {185,{VPosHPos,2160,1250,14285},{304,1600, 47,1200},{0x00, 60,192,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 185: 1600 x 1200p @ 70Hz
    {186,{VPosHPos,2160,1250,13333},{304,1600, 47,1200},{0x00, 60,192,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 186: 1600 x 1200p @ 75Hz
    {187,{VPosHPos,2160,1250,11764},{304,1600, 47,1200},{0x00, 60,192,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 186: 1600 x 1200p @ 85Hz
    
    {188,{VPosHNeg,2240,1089,16679},{280,1680, 31,1050},{0x00,100,176,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 188: 1680 x 1050p @ 60Hz
    {189,{VPosHNeg,2272,1099,14285},{296,1680, 41,1050},{0x00,116,176,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 189: 1680 x 1050p @ 70Hz d
    {190,{VPosHNeg,2272,1099,13352},{296,1680, 41,1050},{0x00,116,176,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 190: 1680 x 1050p @ 75Hz
    {191,{VPosHNeg,2288,1105,11772},{304,1680, 47,1050},{0x00,124,176,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 191: 1680 x 1050p @ 85Hz

    {192,{VPosHNeg,2448,1394,16666},{328,1792, 47,1344},{0x00,124,200,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 192: 1792 x 1344p @ 60Hz
    {193,{VPosHNeg,2456,1417,14285},{352,1792, 70,1344},{0x00, 92,216,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 193: 1792 x 1344p @ 70Hz d
    {194,{VPosHNeg,2456,1417,13333},{352,1792, 70,1344},{0x00, 92,216,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 194: 1792 x 1344p @ 75Hz
    {195,{VPosHNeg,2456,1417,11764},{352,1792, 70,1344},{0x00, 92,216,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 195: 1792 x 1344p @ 85Hz d

    {196,{VPosHNeg,2528,1439,16668},{352,1856, 44,1392},{0x00, 92,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 196: 1856 x 1392p @ 60Hz
    {197,{VPosHNeg,2560,1500,14285},{352,1856,105,1392},{0x00,124,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 197: 1856 x 1392p @ 70Hz d
    {198,{VPosHNeg,2560,1500,13333},{352,1856,105,1392},{0x00,124,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 198: 1856 x 1392p @ 75Hz
    {199,{VPosHNeg,2560,1500,11764},{352,1856,105,1392},{0x00,124,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 199: 1856 x 1392p @ 85Hz d

    {200,{VPosHNeg,2592,1245,16698},{336,1920, 37,1200},{0x00,132,200,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 200: 1920 x 1200p @ 60Hz
    {201,{VPosHNeg,2608,1255,14285},{344,1920, 47,1200},{0x00,132,208,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 201: 1920 x 1200p @ 70Hz d
    {202,{VPosHNeg,2608,1255,13345},{344,1920, 47,1200},{0x00,132,208,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 202: 1920 x 1200p @ 75Hz
    {203,{VPosHNeg,2624,1262,11774},{352,1920, 54,1200},{0x00,140,208,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 203: 1920 x 1200p @ 85Hz

    {204,{VPosHNeg,2600,1500,16666},{344,1920, 57,1440},{0x00,124,208,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 204: 1920 x 1440p @ 60Hz
    {205,{VPosHNeg,2640,1500,14285},{352,1920, 57,1440},{0x00,140,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 205: 1920 x 1440p @ 70Hz d
    {206,{VPosHNeg,2640,1500,13333},{352,1920, 57,1440},{0x00,140,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 206: 1920 x 1440p @ 75Hz
    {207,{VPosHNeg,2640,1500,11774},{352,1920, 57,1440},{0x00,140,224,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 207: 1920 x 1440p @ 85Hz d

    // Special
    {144,{VPosHPos,1024, 625,17777},{128, 800, 23, 600},{0x00, 20, 72,  1,  2,   0},  0x10,        PIX_FREQ_PC}, // 144:  800 x  600p @ 56Hz *
    {160,{VNegHPos,1440, 790,16668},{ 80,1280, 13, 768},{0x00, 44, 32,  3,  7,   0},  0x10,        PIX_FREQ_PC}, // 160: 1280 x  768p @ 60Hz * (Reduced Blanking)
    {176,{VNegHPos,1560,1080,16681},{ 80,1400, 24,1050},{0x00, 44, 32,  3,  4,   0},  0x10,        PIX_FREQ_PC}, // 176: 1400 x 1050p @ 60Hz * (Reduced Blanking)
    {180,{VNegHPos,1600, 926,16694},{ 80,1440, 18, 900},{0x00, 44, 32,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 180: 1440 x  900p @ 60Hz * (Reduced Blanking)
    {184,{VPosHPos,2160,1250,15484},{304,1600, 47,1200},{0x00, 60,192,  1,  3,   0},  0x10,        PIX_FREQ_PC}, // 184: 1600 x 1200p @ 65Hz *
    {188,{VNegHPos,1840,1080,16699},{ 80,1680, 22,1050},{0x00, 44, 32,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 188: 1680 x 1050p @ 60Hz * (Reduced Blanking)
    {200,{VNegHPos,2080,1235,16680},{ 80,1920, 27,1200},{0x00, 44, 32,  3,  6,   0},  0x10,        PIX_FREQ_PC}, // 200: 1920 x 1200p @ 60Hz * (Reduced Blanking)
};

unsigned char EP932_VDO_Settings_Max = (sizeof(EP932_VDO_Settings)/sizeof(EP932_VDO_Settings[0]));


