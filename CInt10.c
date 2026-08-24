/* 
 * Copyright (C) 2009 RDC Semiconductor Co.,Ltd
 *
 * This program is free software: you can r_EDIstribute it and/or modify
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

#include <linux/string.h>
#include <asm/io.h>

#include "typedef.h"
#include "CInt10.h"
#include "CInt10FunProto.h"
#include "CInt10Tbl.h"

#define I2C_ERROR    0
#define I2C_OK       1
#define I2CWriteCMD  0
#define I2CReadCMD   1

/* Global for related IO address */
USHORT Relocate_IOAddress;

/*--------------------------------------------------------------------------
;
;       IO port function replace
;
;---------------------------------------------------------------------------*/
__inline void OutPort(UCHAR Index,UCHAR Value)     
{              

    outb(Value, Relocate_IOAddress+Index);

    return;                          
}                                                                       

__inline UCHAR InPort(UCHAR Index)                        
{                                                                      
    UCHAR bInVal = 0x0;    

    bInVal = inb(Relocate_IOAddress+Index);
    
    return bInVal;                                                 
}

void CBIOSI2CWriteClock(UCHAR I2CPort, UCHAR data)
{
    ULONG i;
    UCHAR ucMaskData=1, ucTmpData;
    if(data)            /*low active*/
        ucMaskData &= 0;
    for (i=0;i<0x1000; i++)
    {
        SetCRReg(I2CPort, ucMaskData, 0x1);
        ucTmpData = GetCRReg(I2CPort) & 0x01;
        if (ucMaskData == ucTmpData) 
            break;
    }
}


void CBIOSI2CWrite(UCHAR I2CPort, UCHAR data)
{
    ULONG i;
    UCHAR ucMaskData=1, ucTmpData;
    if(data)            /*low active*/
        ucMaskData &= 0;
    for (i=0;i<0x1000; i++)
    {
        SetCRReg(I2CPort, ucMaskData, 0x1);
        ucTmpData = GetCRReg(I2CPort) & 0x01;
        if (ucMaskData == ucTmpData) 
            break;
    }
}

void CBIOSI2CDelay(UCHAR I2CPort)
{
    UCHAR     i,jtemp;
    
    for (i=0;i<100;i++)
        jtemp = GetCRReg(I2CPort);
}

void CBIOSI2CWriteData(UCHAR I2CPort, UCHAR data)
{

    ULONG i;
    UCHAR ucMaskData=0x4, ucTmpData;
    if(data)            /*low active*/
        ucMaskData &= 0;
    for (i=0;i<0x1000; i++)
    {
        SetCRReg(I2CPort, ucMaskData, 0x4);
        ucTmpData = GetCRReg(I2CPort) & 0x04;
        if (ucMaskData == ucTmpData) 
            break;
    }
}

void CBIOSI2CStart(UCHAR I2CPort)
{
    CBIOSI2CWriteClock(I2CPort, 0x00);               /* Set Clk Low */
    CBIOSI2CDelay(I2CPort);
    CBIOSI2CWriteData(I2CPort, 0x01);                /* Set Data High */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteClock(I2CPort, 0x01);               /* Set Clk High */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteData(I2CPort, 0x00);                /* Set Data Low */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteClock(I2CPort, 0x01);               /* Set Clk High */   
    CBIOSI2CDelay(I2CPort);                    
}

void CBIOSSendI2CDataByte(UCHAR I2CPort, UCHAR Data)
{
    char i;

    for (i=7;i>=0;i--)
    {
        CBIOSI2CWriteClock(I2CPort, 0x00);           /* Set Clk Low */
        CBIOSI2CDelay(I2CPort);         
        if((Data>>i)&0x1)
            CBIOSI2CWriteData(I2CPort, 0x1);           /* Set Data Low */
        else
            CBIOSI2CWriteData(I2CPort, 0x0);           /* Set Data Low */
        
        CBIOSI2CDelay(I2CPort);         
        
        CBIOSI2CWriteClock(I2CPort, 0x01);           /* Set Clk High */
        CBIOSI2CDelay(I2CPort);                           
    }                
}

UCHAR CBIOSCheckACK(UCHAR I2CPort)
{    
    CBIOSI2CWriteClock(I2CPort, 0x00);               /* Set Clk Low   */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteData(I2CPort, 0x01);                /* Set Data High */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteClock(I2CPort, 0x01);               /* Set Clk High  */
    CBIOSI2CDelay(I2CPort);             
    return ((GetCRReg(I2CPort) & 0x20) ? 0:1);                
}

UCHAR CBIOSReceiveI2CDataByte(UCHAR I2CPort, UCHAR I2CSlave)
{
    UCHAR jData=0, jTempData;
    char i;
    u32 j;

    for (i=7;i>=0;i--)
    {
        CBIOSI2CWriteClock(I2CPort, 0x00);                /* Set Clk Low */
        CBIOSI2CDelay(I2CPort);     
            
        CBIOSI2CWriteData(I2CPort, 0x01);                 /* Set Data High */
        CBIOSI2CDelay(I2CPort);         
        
        CBIOSI2CWriteClock(I2CPort, 0x01);                /* Set Clk High */
        CBIOSI2CDelay(I2CPort);           
        
        for (j=0; j<0x1000; j++)
        {   
            if (((GetCRReg(I2CPort) & 0x10) >> 4))
                break;
        }    
                    
        jTempData =  (GetCRReg(I2CPort) & 0x20) >> 5;
        jData |= ((jTempData & 0x01) << i); 
        
        CBIOSI2CWriteClock(I2CPort, 0x01);                /* Set Clk High */
        CBIOSI2CDelay(I2CPort);                           
    }    
    
    return (jData);                              
}

void CBIOSSendNACK(UCHAR I2CPort)
{
    CBIOSI2CWriteClock(I2CPort, 0x00);               /* Set Clk Low   */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteData(I2CPort, 0x01);                /* Set Data high */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteClock(I2CPort, 0x01);               /* Set Clk High  */
    CBIOSI2CDelay(I2CPort);    
}

void CBIOSI2CStop(UCHAR I2CPort)
{
    CBIOSI2CWriteClock(I2CPort, 0x00);               /* Set Clk Low   */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteData(I2CPort, 0x00);                /* Set Data Low  */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteClock(I2CPort, 0x01);               /* Set Clk High  */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteData(I2CPort, 0x01);                /* Set Data High */
    CBIOSI2CDelay(I2CPort);    
    CBIOSI2CWriteClock(I2CPort, 0x01);               /* Set Clk High  */ 
    CBIOSI2CDelay(I2CPort);                      
}


UCHAR CBIOSReadI2C(UCHAR I2CPort, UCHAR I2CSlave, UCHAR RegIdx, UCHAR* RegData)
{
    CBIOSI2CStart(I2CPort);

    /* Send I2C write command */
    CBIOSSendI2CDataByte(I2CPort, I2CSlave);
    
    if (!CBIOSCheckACK(I2CPort))
    {
        return CBIOSI2C_ERROR;
    }    

    /* write index to I2C device */
    CBIOSSendI2CDataByte(I2CPort, RegIdx);

    if (!CBIOSCheckACK(I2CPort))
    {
        return CBIOSI2C_ERROR;
    }    
    
    CBIOSI2CStart(I2CPort);
   
    /* Send I2C read command */
    CBIOSSendI2CDataByte(I2CPort, I2CSlave+1);
    
    if (!CBIOSCheckACK(I2CPort))
    {
        return CBIOSI2C_ERROR;
    }    
    /* Recieve data from I2C device */
    *RegData = CBIOSReceiveI2CDataByte(I2CPort, I2CSlave);

    CBIOSSendNACK(I2CPort);

    CBIOSI2CStop(I2CPort);

    return CBIOSI2C_OK;       
}

UCHAR CBIOSWriteI2C(UCHAR I2CPort, UCHAR I2CSlave, UCHAR RegIdx, UCHAR RegData)
{
    CBIOSI2CStart(I2CPort);

    /* Send I2C write command */
    CBIOSSendI2CDataByte(I2CPort, I2CSlave);
    if (!CBIOSCheckACK(I2CPort))
    {
        return CBIOSI2C_ERROR;
    }    

    /* Write Index to I2C device  */
    CBIOSSendI2CDataByte(I2CPort, RegIdx);
    if (!CBIOSCheckACK(I2CPort))
    {
        return CBIOSI2C_ERROR;
    }    

    /* Write Reg data to I2C device  */
    CBIOSSendI2CDataByte(I2CPort, RegData);
    if (!CBIOSCheckACK(I2CPort))
    {
        return CBIOSI2C_ERROR;
    }
    
    CBIOSSendNACK(I2CPort);
         
    CBIOSI2CStop(I2CPort);
    return CBIOSI2C_OK;       
}

void SetDPAReg(UCHAR ucDPADelay, UCHAR ucDeviceID)
{
    UCHAR bDigitalDevice = GetDevicePort(ucDeviceID);
    if(bDigitalDevice & DVP1)
    {          
        SetSRReg(0x21, ucDPADelay, 0x07);
    }else // DVP2
        SetSRReg(0x21, ucDPADelay, 0x38);
}

void SetDrivingReg(UCHAR ucDrivingStatus)
{
    SetSRReg(SR4A, ucDrivingStatus, BIT0+BIT1);
}

void SetGPIOResetReg(UCHAR bGPIOMask)
{
    UCHAR ucTmpData;
    u32 i;

    CPRINTK(KERN_INFO "==Set GPIO Reset ==\n");
    
    SetCRReg(0xDA,bGPIOMask,bGPIOMask);
    SetCRReg(0xDB,0,bGPIOMask);
    
    //RDCgStallExecution(200);
    for(i=0; i<300000; i++)
        ucTmpData = GetCRReg(0);
    SetCRReg(0xDB,bGPIOMask,bGPIOMask);
}


void SetTMDSDPAReg(u32 dwPixelClock, UCHAR ucDeviceID)
{
    // Declaring Parameters
    UCHAR ucI2CPort, ucAddr, i=0;
    // Get I2C port and address
    // Call CBIOSGetDeviceI2CInformation
    // Input: ucDeviceID, pointor of I2CPort, pointor of I2CSlaveAddress
    // Out  : Modify I2CPort and I2CSlaveAddress
    CBIOSGetDeviceI2CInformation(ucDeviceID, &ucI2CPort, &ucAddr);

    CPRINTK(KERN_INFO "== Set TMDS DPA Reg ==\n");
    CPRINTK(KERN_INFO "== DevID = 0x%x, I2C Port = 0x%x, I2C Addr = 0x%x ==\n",ucDeviceID, ucI2CPort, ucAddr);
    
    // Condition with TMDS transmitter
    if((TMDS_ID_EP932M == Get_TMDS_TX_ID()) || 
       (TMDS_ID_EP952 == Get_TMDS_TX_ID()))
    {
        // Reset EP932M transmitter 
        SetGPIOResetReg(GPIO2); // GPIO2 set bit2
        for(i=0; i<(sizeof(TMDS_EP932M)/sizeof(DVPDPA_TABLE)); i++)
        {
            // Get the correctly index i.
            if(dwPixelClock<TMDS_EP932M[i].Clock)
            {
                i--;
                break;
            }
        }
 
        // Set VGA hardware and Transmitters side
        // Step1. Setting Pad Driving
        if(i>0)
        {
            // if pixel clock is higher than 70M, enable PAD Driving 
            SetDrivingReg(DrivingData);
        }
        else
        {
            // if pixel clock is lower than 70M, disable PAD Driving 
            SetDrivingReg(0);
        }

        if (TMDS_ID_EP932M == Get_TMDS_TX_ID())
        {
            // Step2. Setting VGA pad side
            SetDPAReg(TMDS_EP932M[i].VGAValue, ucDeviceID);
            // Step3. Setting transmitter side
            CBIOSWriteI2C(ucI2CPort, ucAddr, TMDS_EP932M[i].TX_Index, TMDS_EP932M[i].TX_Data);
        }
    }

    if(TMDS_ID_EP952 == Get_TMDS_TX_ID())
    {
        SetDPAReg(0, ucDeviceID);
    }
}

/*----------------------------------------------------------------------------
;
;       SetVBERerurnStatus
;
;       in:
;           VBEReturnStatus = 
;               VBEFunctionCallSuccessful   0x004F
;               VBEFunctionCallFail         0x014F
;               VBEFunctionCallNotSupported 0x024F
;               VBEFunctionCallInvalid      0x034F
;       out:
;           pCBiosArguments->_EAX
;---------------------------------------------------------------------------*/
void SetVBERerurnStatus(USHORT VBEReturnStatus, CBIOS_ARGUMENTS *pCBiosArguments)
{
    pCBiosArguments->reg.x.AX = VBEReturnStatus;
}

/*----------------------------------------------------------------------------
;
;       SetTimingRegs
;
;       in: 
;           bDisplayPath = display path
;           pMODE_INFO = pointer to MODE_INFO
;           pRRATE_TABLE = pointer to RRATE_TABLE
;
;---------------------------------------------------------------------------*/
void SetTimingRegs(UCHAR ucDisplayPath, MODE_INFO *pModeInfo, RRATE_TABLE *pRRateTable)
{
    USHORT Attribute = pRRateTable->Attribute;    
    UCHAR  ucDeviceID = Get_DEV_ID(ucDisplayPath);
    UCHAR  ucDevicePort = GetDevicePort(ucDeviceID);
    
    CPRINTK(KERN_INFO "==Enter SetTimingRegs()==\n");

    SetHTotal(ucDisplayPath, pRRateTable->H_Total);

    SetHBlankingEnd(ucDisplayPath, (Attribute & HB) ? pRRateTable->H_Total-8 : pRRateTable->H_Total);

    SetHDisplayEnd(ucDisplayPath, pModeInfo->H_Size);

    SetHBlankingStart(ucDisplayPath, (Attribute & HB) ? pModeInfo->H_Size+8 : pModeInfo->H_Size);

    SetHSyncStart(ucDisplayPath, pRRateTable->H_Sync_Start);

    SetHSyncEnd(ucDisplayPath, pRRateTable->H_Sync_End);

    SetVTotal(ucDisplayPath, pRRateTable->V_Total);

    SetVBlankingEnd(ucDisplayPath, (Attribute & VB) ? pRRateTable->V_Total-8 : pRRateTable->V_Total);

    SetVDisplayEnd(ucDisplayPath, pModeInfo->V_Size);

    SetVBlankingStart(ucDisplayPath, (Attribute & VB) ? pModeInfo->V_Size+8 : pModeInfo->V_Size);

    SetVSyncStart(ucDisplayPath, pRRateTable->V_Sync_Start);

    SetVSyncEnd(ucDisplayPath, pRRateTable->V_Sync_End);
    
    SetPixelClock(ucDisplayPath, pRRateTable->Clock);

    if(ucDeviceID == DVI_ID || ucDeviceID == HDMI_ID)
        SetTMDSDPAReg(pRRateTable->Clock, ucDeviceID);
    SetPolarity(ucDevicePort, pRRateTable->Attribute);

    CPRINTK(KERN_INFO "==Exit SetTimingRegs()==\n");
}

/*-------------------------------------------------------------------
;
;       SetHTotal()
;
;       in:
;           DisplayPath = display path
;           Value = H total in pixel
;
;------------------------------------------------------------------*/
void SetHTotal(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 40 pixels for setting HW */
    Value -= 40;
    
    if(DisplayPath == DISP1)
    {
        WriteRegToHW(HTotal1, Value);
    }
    else
    {
        WriteRegToHW(HTotal2, Value);
    }

    return;
}

/*-------------------------------------------------------------------
;
;       SetHDisplayEnd()
;
;       in:
;           DisplayPath = display path
;           Value = H display end in pixel
;
;------------------------------------------------------------------*/
void SetHDisplayEnd(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 8 pixels for setting HW */
    Value -= 8;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(HDispEnd1, Value);
    }
    else
    {
        WriteRegToHW(HDispEnd2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetHBlankingStart()
;
;       in:
;           DisplayPath = display path
;           Value = H blanking start in pixel
;
;------------------------------------------------------------------*/
void SetHBlankingStart(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 8 pixels for setting HW */
    Value -= 8;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(HBnkSt1, Value);
    }
    else
    {
        WriteRegToHW(HBnkSt2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetHBlankingEnd()
;
;       in:
;           DisplayPath = display path
;           Value = H blanking end in pixel
;
;------------------------------------------------------------------*/
void SetHBlankingEnd(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 8 pixels for setting HW */
    Value -= 8;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(HBnkEnd1, Value);
    }
    else
    {
        WriteRegToHW(HBnkEnd2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetHSyncStart()
;
;       in:
;           DisplayPath = display path
;           Value = H Sync start in pixel
;
;------------------------------------------------------------------*/
void SetHSyncStart(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 0 pixels for setting HW */
    Value -= 0;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(HSyncSt1, Value);
    }
    else
    {
        WriteRegToHW(HSyncSt2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetHSyncEnd()
;
;       in:
;           DisplayPath = display path
;           Value = H Sync end in pixel
;
;------------------------------------------------------------------*/
void SetHSyncEnd(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 0 pixels for setting HW */
    Value -= 0;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(HSyncEnd1, Value);
    }
    else
    {
        WriteRegToHW(HSyncEnd2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetVTotal()
;
;       in:
;           DisplayPath = display path
;           Value = V total
;
;------------------------------------------------------------------*/
void SetVTotal(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 2 line for setting HW */
    Value -= 2;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(VTotal1, Value);
    }
    else
    {
        WriteRegToHW(VTotal2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetVDisplayEnd()
;
;       in:
;           DisplayPath = display path
;           Value = V display end
;
;------------------------------------------------------------------*/
void SetVDisplayEnd(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 1 line for setting HW */
    Value -= 1;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(VDispEnd1, Value);
    }
    else
    {
        WriteRegToHW(VDispEnd2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetVBlankingStart()
;
;       in:
;           DisplayPath = display path
;           Value = V blanking start
;
;------------------------------------------------------------------*/
void SetVBlankingStart(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 1 line for setting HW */
    Value -= 1;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(VBnkSt1, Value);
    }
    else
    {
        WriteRegToHW(VBnkSt2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetVBlankingEnd()
;
;       in:
;           DisplayPath = display path
;           Value = V blanking end
;
;------------------------------------------------------------------*/
void SetVBlankingEnd(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 1 line for setting HW */
    Value -= 1;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(VBnkEnd1, Value);
    }
    else
    {
        WriteRegToHW(VBnkEnd2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetVSyncStart()
;
;       in:
;           DisplayPath = display path
;           Value = V sync start
;
;------------------------------------------------------------------*/
void SetVSyncStart(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 1 line for setting HW */
    Value -= 1;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(VSyncSt1, Value);
    }
    else
    {
        WriteRegToHW(VSyncSt2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetVSyncEnd()
;
;       in:
;           DisplayPath = display path
;           Value = V sync end
;
;------------------------------------------------------------------*/
void SetVSyncEnd(UCHAR DisplayPath, USHORT Value)
{
    /* Subtract the 1 line for setting HW */
    Value -= 1;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(VSyncEnd1, Value);
    }
    else
    {
        WriteRegToHW(VSyncEnd2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       SetPixelClock()
;
;       in:
;           DisplayPath = display path
;           Clock = pixel clock in khz
;
;------------------------------------------------------------------*/

void SetPixelClock(UCHAR bDisplayPath, ULONG dwClock)
{
    UCHAR *pucPCIDataStruct = (UCHAR*)PCIDataStruct;
    PLL_Info PLLInfo;
    UCHAR bPLLDiv=0;
    if(dwClock<25000)
        bPLLDiv|=2;
    dwClock <<= bPLLDiv; // 0: divide 1 (default)
                         // 1: divide 2
                         // 2: divide 4
                         // 3: divide 8
                         
    if ((*(USHORT*)(pucPCIDataStruct + OFF_DID) == 0x2013) ||
        (*(USHORT*)(pucPCIDataStruct + OFF_DID) == 0x2014) ||
        (*(USHORT*)(pucPCIDataStruct + OFF_DID) == 0x2015)) //4002A case
    {
        PLLInfo = ClockToPLLF4002A(dwClock);
        SetF4002APLLReg(bDisplayPath, PLLInfo, bPLLDiv);
    }
    else //9003A case // M2010_A0, M2010, M2012
    {
        PLLInfo = ClockToPLLF9003A(dwClock);
        SetF9003APLLReg(bDisplayPath, PLLInfo, bPLLDiv);
    }
}


/*-------------------------------------------------------------------
;
;       ClockToPLLF9003A()
;
;       in:
;           Clock = pixel clock in khz
;       return:
;           PLL_Info = PLL value
;
;------------------------------------------------------------------*/
PLL_Info ClockToPLLF9003A(ULONG Clock)
{
    ULONG MSCount, NSCount, RSCount, FCKVCO, FCKOUT;    /*defined in PLL module */
    ULONG NearestClock = MAX_SUPPORT_CLOCK;
    PLL_Info PLLInfo = {0};
    
    for (MSCount = 3; MSCount < 6; MSCount++)
    {
        for (NSCount = 1; NSCount < 256; NSCount++)
        {
            FCKVCO = PLLReferenceClock * NSCount / MSCount;
            
            if ( (MaxFCKVCO9003A >= FCKVCO) && (FCKVCO >= MinFCKVCO9003A) )
            {
                for (RSCount = 1; RSCount < 6; RSCount++)
                {
                    FCKOUT = FCKVCO >> RSCount;
                    if ( Difference(FCKOUT, Clock) < Difference(NearestClock, Clock) )
                    {
                        NearestClock = FCKOUT;
                        if (MSCount == 3)
                            PLLInfo.MS = 0x00;
                        if (MSCount == 4)
                            PLLInfo.MS = BIT3;
                        if (MSCount == 5)
                            PLLInfo.MS = BIT4+BIT3;
                        PLLInfo.NS = (UCHAR)NSCount;
                        PLLInfo.RS = (UCHAR)RSCount-1;
                    }
                }
            }
        }

    }

    return PLLInfo;

}

/*-------------------------------------------------------------------
;
;       ClockToPLLF4002A()
;
;       in:
;           Clock = pixel clock in khz
;       return:
;           PLL_Info = PLL value
;
;------------------------------------------------------------------*/
PLL_Info ClockToPLLF4002A(ULONG Clock)
{
    ULONG MSCount, NSCount, RSCount, FCKVCO, FCKOUT;    //defined in PLL module
    ULONG dwDiff = Clock * 5 / 1000; // The diff is in 0.5%
    PLL_Info PLLInfo = {0,0,0};
    UCHAR bFound = 0;

    for (MSCount = 1; MSCount <= 7; MSCount++)
    {
        for (NSCount = 1; NSCount <= 255; NSCount++)
        {
            FCKVCO = PLLReferenceClock * NSCount / MSCount;
            
            if ((MaxFCKVCO4002A >= FCKVCO) && 
                (FCKVCO >= MinFCKVCO4002A) &&
                (bFound == 0))
            {
                for (RSCount = 0; RSCount <= 7; RSCount++)
                {
                    FCKOUT = FCKVCO >> RSCount;
                    if ((Difference(FCKOUT, Clock) <= dwDiff)&&
                        (bFound == 0))
                    {
                        bFound = 1;
                        PLLInfo.MS = (UCHAR)MSCount;
                        PLLInfo.NS = (UCHAR)NSCount;
                        PLLInfo.RS = (UCHAR)RSCount;
                    }
                }
            }
        }

        if (bFound)
            break;
    }

    // Shift for setting.
    PLLInfo.MS <<=3 ;

    return PLLInfo;

}

/*-------------------------------------------------------------------
;
;       SetF9003APLLReg() - set display PLL
;
;       in:
;           DisplayPath = display path
;           PLLInfo: PLL value
;
;------------------------------------------------------------------*/
void SetF9003APLLReg(UCHAR DisplayPath, PLL_Info PLLInfo, UCHAR bPLLDiv)
{
    UCHAR RetValue; 

    if (DisplayPath == DISP1)
    {
        SetCRReg(0xC1, PLLInfo.MS, BIT4+BIT3);
        SetCRReg(0xC0, PLLInfo.NS, 0xFF);
        SetCRReg(0xCF, PLLInfo.RS, BIT2+BIT1+BIT0);
    }
    else
    {
        SetCRReg(0xBF, PLLInfo.MS, BIT4+BIT3);
        SetCRReg(0xBE, PLLInfo.NS, 0xFF);
        SetCRReg(0xCE, PLLInfo.RS, BIT2+BIT1+BIT0);
    }

    // Fire the PLL setting
    RetValue = GetCRReg(0xBB);
    SetCRReg(0xBB, RetValue, 0xFF);

}

void WaitIODelay(UCHAR bWaitCount)
{
    UCHAR bData = 0;

    while (bWaitCount)
    {
        bData = GetCRReg(0x00);
        bWaitCount--;
    }
}

/*-------------------------------------------------------------------
;
;       SetF4002APLLReg() - set display PLL
;
;       in:
;           DisplayPath = display path
;           PLLInfo: PLL value
;
;------------------------------------------------------------------*/
void SetF4002APLLReg(UCHAR DisplayPath, PLL_Info PLLInfo, UCHAR bPLLDiv)
{
    if (DisplayPath == DISP1)
    {
        SetCRReg(0xC1, PLLInfo.MS, BIT5+BIT4+BIT3);
        SetCRReg(0xC0, PLLInfo.NS, 0xFF);
        SetCRReg(0xCF, PLLInfo.RS, BIT2+BIT1+BIT0);
        if(bPLLDiv == 0x2)
        {            
            SetCRReg(0xBB, BIT0, 0xFC);
        }
        else
        {
            SetCRReg(0xBB, 0x0, 0xFC);
        }
    }
    else
    {
        SetCRReg(0xBF, PLLInfo.MS, BIT5+BIT4+BIT3);
        SetCRReg(0xBE, PLLInfo.NS, 0xFF);
        SetCRReg(0xCE, PLLInfo.RS, BIT2+BIT1+BIT0);
        if(bPLLDiv == 0x2)
        {            
            SetCRReg(0xBB, BIT2, 0xF3);
        }
        else
        {
            SetCRReg(0xBB, 0x0, 0xF3);
        }
    }

    WaitIODelay(10);
}


/*-------------------------------------------------------------------
;
;       SetPolarity()
;
;       in:
;           DisplayPath = display path
;           Value: bit1 = 1 for positive H sync
;                       = 0 for negative H sync
;                  bit2 = 1 for positive V sync
;                       = 0 for negative V sync
;------------------------------------------------------------------*/
void SetPolarity(UCHAR DevicePort, UCHAR Value)
{
    Value ^= BIT2+BIT1; /* invert Bit[2:1] */
    
    switch (DevicePort)
    {
        case CRT_PORT:
            OutPort(MISC_WRITE, ((Value<<5) & 0xC0) | (InPort(MISC_READ) & 0x3F));
            break;
        
        case DVP1:
        case DVP12:
            SetSRReg(0x20, Value>>1, BIT1+BIT0);
            break;

        case DVP2:
            SetSRReg(0x20, Value<<2, BIT4+BIT3);
            break;
    }
}

/*-------------------------------------------------------------------
;
;       SetFIFO()
;
;       in:
;           DisplayPath = display path
;       out:
;           none
;------------------------------------------------------------------*/
void SetFIFO(UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
    {
        SetCRReg(0xA7, 0x5F, 0xFF);
        SetCRReg(0xA6, 0x3F, 0xFF);
    }
    else if (DisplayPath == DISP2)
    {
        SetCRReg(0x35, 0x3F, 0xFF);
        SetCRReg(0x34, 0x3F, 0xFF);
    }
}

/*-------------------------------------------------------------------
;
;       SetPitch()
;
;       in:
;           DisplayPath = display path
;           Value = Pitch in byte
;
;------------------------------------------------------------------*/
void SetPitch(UCHAR DisplayPath, USHORT Value)
{
    /* adjust pitch in 8 byte alignment */
    Value += 7;
    Value >>= 3;

    if(DisplayPath == DISP1)
    {
        WriteRegToHW(Pitch1, Value);
    }
    else
    {
        WriteRegToHW(Pitch2, Value);
    }

    return;
    
}

/*-------------------------------------------------------------------
;
;       GetPitch()
;
;       in:
;           DisplayPath = display path
;       out:
;           return pitch in byte
;
;------------------------------------------------------------------*/
USHORT GetPitch(UCHAR DisplayPath)
{
    USHORT wPitch;
    
    if(DisplayPath == DISP1)
    {
        wPitch = ReadRegFromHW(Pitch1);
    }
    else
    {
        wPitch = ReadRegFromHW(Pitch2);
    }

    wPitch <<= 3;

    return wPitch;
}

/*-------------------------------------------------------------------
;
;       GetVDisplayEnd()
;
;       in:
;           DisplayPath = display path
;       out:
;           return V disp end
;
;------------------------------------------------------------------*/
USHORT GetVDisplayEnd(UCHAR DisplayPath)
{
    USHORT  wDisplayEnd = 0x0;
    
    if(DisplayPath == DISP1)
    {
        wDisplayEnd = ReadRegFromHW(VDispEnd1);
    }
    else
    {
        wDisplayEnd = ReadRegFromHW(VDispEnd2);
    }
    
    /* Add 1 for query value. */
    wDisplayEnd += 1;

    return  wDisplayEnd;
}

/*-------------------------------------------------------------------
;
;       SetColorDepth()
;
;       in:
;           DisplayPath = display path
;           Value = color depth (8/16/32)
;
;------------------------------------------------------------------*/
void SetColorDepth(UCHAR DisplayPath, UCHAR Value)
{
    UCHAR bSetBit = 0x0;

    switch(Value)
    {
        case 8:
            bSetBit = (UCHAR)BIT0;
            break;
        case 16:
            bSetBit = (UCHAR)BIT2;
            break;
        case 32:
            bSetBit = (UCHAR)BIT3;
            break;
        default:
            return;
    }

    if(DisplayPath == DISP1)
    {
        SetCRReg(0xA3, bSetBit, 0x0F);
    }
    else
    {
        /* Display2 would not support 8bit color depth */
        if(Value == 8)
            return;
        
        SetCRReg(0x33, bSetBit, 0x0F);
    }
    
}

/*-------------------------------------------------------------------
;
;       ConfigDigitalPort()
;
;       in:
;           bDisplayPath = display path
;
;------------------------------------------------------------------*/
void ConfigDigitalPort(UCHAR bDisplayPath)
{
    UCHAR bDeviceIndex;
    UCHAR bRegValue;

    bDeviceIndex = Get_DEV_ID(bDisplayPath);

    if(bDisplayPath == DISP1)
    {
        bRegValue = 0x3;
    }
    else
    {
        bRegValue = 0x4;
    }

    if (GetDevicePortConfig(bDeviceIndex))
    {
        UCHAR PortID = 0;

        PortID = GetDevicePort(bDeviceIndex);
    
        switch(PortID)
        {
            case CRT_PORT:
                SetSRReg(0x1F, bRegValue, BIT2);
                break;
                
            case DVP1:
                Set12BitDVP();
                SetSRReg(0x1F, bRegValue, BIT0);
                break;
                
            case DVP2:
                Set12BitDVP();
                SetSRReg(0x1F, bRegValue, BIT1);
                break;
                
            case DVP12:
                Set24BitDVP();
                SetSRReg(0x1F, bRegValue, BIT0);
                break;
        }
    }
    else
        CPRINTK(KERN_INFO "Fail Config Digital Port!!!!!\n");
}


void UnLockTiming(UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
        SetSRReg(0x65, 0, 0xFF);
    else
        SetSRReg(0x68, 0, 0xFF);
}

void LockTiming(UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
        SetSRReg(0x65, 0xFF, 0xFF);
    else
        SetSRReg(0x68, 0xFF, 0xFF);
}

/*----------------------------------------------------------------------------
;
;       LoadTiming
;
;       in: 
;           bDisplayPath = display path
;           wModeNum = mode no.
;
;---------------------------------------------------------------------------*/
void LoadTiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath, USHORT wModeNum)
{
    UCHAR bDeviceIndex = Get_DEV_ID(bDisplayPath);
    UnLockTiming(bDisplayPath); 
    
    switch(bDeviceIndex)
    {
       case CRT_ID:
       case DVI_ID:
            LoadVESATiming(pCBIOSExtension, bDisplayPath, wModeNum);
            break;
       case LCD_ID:
            LoadLCDTiming(pCBIOSExtension, bDisplayPath, wModeNum);            
            LockTiming(bDisplayPath);
            break;
       case HDMI_ID:
            LoadHDMITiming(pCBIOSExtension, bDisplayPath, wModeNum);            
            LockTiming(bDisplayPath);
            break;
       default:
           CPRINTK(KERN_INFO "Fail Config Digital Port!!!!!\n");        
           break;
    }

}

/*----------------------------------------------------------------------------
;
;       LoadVESATiming
;
;       in: 
;           bDisplayPath = display path
;           wModeNum = mode no.
;
;---------------------------------------------------------------------------*/
void LoadVESATiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath, USHORT wModeNum)
{
    UCHAR bR_Rate_value = 0x0;
    MODE_INFO *pModeInfo = NULL;
    RRATE_TABLE *pRRateTable = NULL;
    CPRINTK(KERN_INFO "==Enter LoadVESATiming()==\n");
    bR_Rate_value = Get_RRATE_ID(bDisplayPath);
    
    if(GetModePointerFromVESATable(wModeNum, bR_Rate_value, &pModeInfo, &pRRateTable))
    {
        SetTimingRegs(bDisplayPath, pModeInfo, pRRateTable);
    }
    else
    {
        CPRINTK(KERN_INFO "Mode not found!!\n");
        /*ASSERT(ci_true); */
    }
    
    // Record real timing size
    pCBIOSExtension->wScrTimingWidth  = pModeInfo->H_Size;    
    pCBIOSExtension->wScrTimingHeight = pModeInfo->V_Size;
}


/*----------------------------------------------------------------------------
;
;       GetModePointerFromHDMITable
;
;       in: 
;           ModeNum = mode no.
;           RRIndex = refresh rate index
;       out:
;           return = true, pModeInfo = pointer to MODE_INFO
;                          pRRateTable = pointer to RRATE_TABLE
;                  = false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS GetModePointerFromHDMITable(USHORT ModeNum, UCHAR RRIndex, MODE_INFO **ppModeInfo, RRATE_TABLE **ppRRateTable)
{
    RRATE_TABLE* pRRateTable_temp = NULL;
    MODE_INFO *pModeInfo_temp = NULL;

    CPRINTK(KERN_INFO "Get ModePointer From HDMI Table\n");
    
    // Don't find out any fit mode table in the vesa table
    if(!Get_MODE_INFO_From_HDMI_Table(ModeNum,&pModeInfo_temp))
    {
    
        CPRINTK(KERN_INFO "Fail Get ModePointer From HDMI Table\n");
        return ci_false;
    }
    else
    {
        // Obtain the frequence table.
        pRRateTable_temp = pModeInfo_temp->pRRTable;
         
        do
        {   
            if(pRRateTable_temp->RRate_ID == RRIndex)
            {
                (*ppRRateTable) = pRRateTable_temp;
                (*ppModeInfo) = pModeInfo_temp;
                return ci_true;
            }
            else
            {
                pRRateTable_temp++;
            }

        }while(pRRateTable_temp!=NULL);

    }

    // Can't find any fresh rate be conformed
    CPRINTK(KERN_INFO "Fail Get ModePointer From HDMI Table\n");
    return ci_false;
}

CI_STATUS bHDMIUnscan(UCHAR ucHDMIType)
{
    USHORT wHSize, wVSize;

    switch (ucHDMIType)
    {
        case HDMI1080P:
            wHSize = 1920;
            wVSize = 1080;
        break;
        case HDMI720P:
            wHSize = 1280;
            wVSize = 720;
        break;
        case HDMI640:
            wHSize = 640;
            wVSize = 480;
        break;
        default:
            CPRINTK(KERN_INFO "==Unknown HDMI Type ==\n");
            wHSize = 0;
            wVSize = 0;
        break;
    }
    
    if(wHSize>HDMITable[ucHDMIType].H_Size || 
       wVSize>HDMITable[ucHDMIType].V_Size)
        return ci_true;
    else
        return ci_false;
}

void SetDisplay1UpScalingFactor(MODE_INFO *pModeInfo, MODE_INFO *pPanelInfo)
{
    USHORT wScalingVector=0;
    UCHAR  ucScalingCTLReg = (GetSRReg(0x58)&0xF8);
    
    if((pModeInfo->H_Size <  pPanelInfo->H_Size) || 
       (pModeInfo->V_Size <  pPanelInfo->V_Size))
    {
        //Set H Size into Scaler register
        SetSRReg(0x4B,(UCHAR)(pModeInfo->H_Size-1) ,0xFF);
        SetSRReg(0x4C,(UCHAR)(pModeInfo->H_Size>>8),0x0F);
        // Calculate H scaling vector then Set into register
        // Algorithn : ((Mode H size) x 4096) / (LCD panel H size);
        if((pModeInfo->H_Size < pPanelInfo->H_Size))
        {
            wScalingVector = (USHORT)(((u32)(pModeInfo->H_Size << 12)) / pPanelInfo->H_Size);
            SetSRReg(0x59,(UCHAR)wScalingVector ,0xFF);
            SetSRReg(0x5B,(UCHAR)(wScalingVector>>8) ,0x0F);
            ucScalingCTLReg |= BIT2; //Enable H up scaler function
        }
        //Calculate V scaling vector then Set into register
        // Algorithn : ((Mode V size) x 2048) / (LCD panel V size);
        if((pModeInfo->V_Size < pPanelInfo->V_Size))
        {
            wScalingVector = (USHORT)(((u32)(pModeInfo->V_Size << 11)) / pPanelInfo->V_Size);
            SetSRReg(0x5A,(UCHAR)wScalingVector ,0xFF);
            SetSRReg(0x5B,(UCHAR)(wScalingVector>>4) ,0x70); //Ex.0x666 ==> 0x66 due to mask is 0xF0 so shift 4 bit
            ucScalingCTLReg |= BIT1; //Enable H up scaler function
        }
        //Set Scaling Enable
        if(ucScalingCTLReg&0x6) // BIT1+BIT2
            ucScalingCTLReg |= BIT0; //Enable up scaler function 
        SetSRReg(0x58, ucScalingCTLReg, 0xFF); // Set into HW
    }
}


void SetDisplay2UpScalingFactor(MODE_INFO *pModeInfo, MODE_INFO *pPanelInfo)
{
    USHORT  wScalingVector=0;
    UCHAR  ucScalingCTLReg = (GetSRReg(0x50)&0xF8);
    
    if((pModeInfo->H_Size <  pPanelInfo->H_Size) || 
       (pModeInfo->V_Size <  pPanelInfo->V_Size))
    {
        //Set H Size into Scaler register
        SetSRReg(0x4D,(UCHAR)(pModeInfo->H_Size-1) ,0xFF);
        SetSRReg(0x4E,(UCHAR)(pModeInfo->H_Size>>8),0x0F);
        // Calculate H scaling vector then Set into register
        // Algorithn : ((Mode H size) x 4096) / (LCD panel H size);
        if((pModeInfo->H_Size < pPanelInfo->H_Size))
        {
            wScalingVector = (USHORT)(((u32)(pModeInfo->H_Size << 12)) / pPanelInfo->H_Size);
            SetSRReg(0x51,(UCHAR)wScalingVector ,0xFF);
            SetSRReg(0x53,(UCHAR)(wScalingVector>>8) ,0x0F);
            ucScalingCTLReg |= BIT2; //Enable H up scaler function
        }
        //Calculate V scaling vector then Set into register
        // Algorithn : ((Mode V size) x 2048) / (LCD panel V size);
        if((pModeInfo->V_Size < pPanelInfo->V_Size))
        {
            wScalingVector = (USHORT)(((u32)(pModeInfo->V_Size << 11)) / pPanelInfo->V_Size);
            SetSRReg(0x52,(UCHAR)wScalingVector ,0xFF);
            SetSRReg(0x53,(UCHAR)(wScalingVector>>4) ,0x70); //Ex.0x666 ==> 0x66 due to mask is 0xF0 so shift 4 bit
            ucScalingCTLReg |= BIT1; //Enable H up scaler function
        }
        //Set Scaling Enable
        if(ucScalingCTLReg&0x6) // BIT1+BIT2
            ucScalingCTLReg |= BIT0; //Enable up scaler function 
        SetSRReg(0x50, ucScalingCTLReg, 0xFF); // Set into HW
    }
}

/*----------------------------------------------------------------------------
;
;       LoadHDMITiming
;
;       in: 
;           DisplayPath = display path
;           ModeNum = mode no.
;
;---------------------------------------------------------------------------*/
void LoadHDMITiming(CBIOS_Extension *pCBIOSExtension, UCHAR DisplayPath, USHORT ModeNum)
{
    UCHAR bR_Rate_value = 0x0, bType= 0;
    MODE_INFO *pModeInfo = NULL, *pMode = NULL;
    RRATE_TABLE *pRRateTable = NULL;
        
    if(DisplayPath == DISP1)
    {
        // Read Display1 refresh rate from table
        bR_Rate_value = Get_RRATE_ID(DISP1);
    }
    else
    {
        // Read Display2 refresh rate from table
        bR_Rate_value = Get_RRATE_ID(DISP2);
    }
    
    bType = Get_HDMI_TYPE();
    
    if(GetModePointerFromHDMITable(HDMITable[bType].Mode_ID_32bpp,bR_Rate_value,&pModeInfo,&pRRateTable)) //Refind HDMI native mode again
    {    
        if(bHDMIUnscan(bType))
        {
            SetTimingCentering(DisplayPath,pModeInfo,pRRateTable);
            CPRINTK(KERN_INFO "HDMI: Runs Unscan mode \n");            
        }
        else
            SetTimingRegs(DisplayPath,pModeInfo,pRRateTable);

        if(Get_MODE_INFO_From_VESA_Table(ModeNum, &pMode))
        {        
            if(DisplayPath == DISP1)
                SetDisplay1UpScalingFactor(pMode, pModeInfo);
            else
                SetDisplay2UpScalingFactor(pMode, pModeInfo);
        }
        else
            CPRINTK(KERN_INFO "HDMI: Get VESA mode error \n");
    }
    else        
        CPRINTK(KERN_INFO "HDMI: Get native mode error \n");

    // Record real timing size
    pCBIOSExtension->wScrTimingWidth  = pModeInfo->H_Size;    
    pCBIOSExtension->wScrTimingHeight = pModeInfo->V_Size;

    return;
}

/*----------------------------------------------------------------------------
;
;       LoadLCDTiming
;
;       in: 
;           bDisplayPath = display path
;           wModeNum = mode no.
;
;---------------------------------------------------------------------------*/
void LoadLCDTiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath, USHORT wModeNum)
{
    MODE_INFO ModeInfo;
    MODE_INFO *pMode = NULL;
    // First set LCD mode timing
    ModeInfo.H_Size = LCDTable[0].H_Size;
    ModeInfo.V_Size = LCDTable[0].V_Size;

    CPRINTK(KERN_INFO "==Entry Load LCD Timing()==\n");
    
    SetTimingRegs(bDisplayPath, &ModeInfo, &(LCDTable[0].pPanelTable.Timing));

    // Check mode is available to set scaling vector
    if((!Get_MODE_INFO_From_LCD_Table(wModeNum, &pMode)) &&
        Get_MODE_INFO_From_VESA_Table(wModeNum, &pMode))
    {
        // Second, check current need turn on up /down scaler
        if(bDisplayPath==DISP1)
            SetDisplay1UpScalingFactor(pMode, &ModeInfo);
        else
            SetDisplay2UpScalingFactor(pMode, &ModeInfo);        
    }

    // Record real timing size
    pCBIOSExtension->wScrTimingWidth  = ModeInfo.H_Size;    
    pCBIOSExtension->wScrTimingHeight = ModeInfo.V_Size;
    
    CPRINTK(KERN_INFO "==Exit Load LCD Timing()==\n");
    
}

void SetTimingCentering(UCHAR DisplayPath, MODE_INFO *pModeInfo, RRATE_TABLE *pRRateTable)
{
    USHORT  wHDMITypeHSize =1280, wHDMITypeVSize =720;
    USHORT  wHDiff=0, wVDiff=0;
    UCHAR ucDeviceID   = Get_DEV_ID(DisplayPath);
    UCHAR ucDevPort = GetDevicePort(ucDeviceID);
    
    CPRINTK(KERN_INFO "==Enter Set Timing Centering()==\n");

    if(ucDeviceID == HDMI_ID)
    {
        if(Get_HDMI_TYPE()==HDMI1080P)
        {
            wHDMITypeHSize = 1920;
            wHDMITypeVSize = 1080;
        }
        wHDiff = (wHDMITypeHSize - pModeInfo->H_Size)>>1;
        wVDiff = (wHDMITypeVSize - pModeInfo->V_Size)>>1;
        SetHTotal(DisplayPath, pRRateTable->H_Total);

        SetHBlankingEnd(DisplayPath, pRRateTable->H_Total-wHDiff);

        SetHDisplayEnd(DisplayPath, pModeInfo->H_Size);

        SetHBlankingStart(DisplayPath, pModeInfo->H_Size+wHDiff);

        SetHSyncStart(DisplayPath, pRRateTable->H_Sync_Start-wHDiff);

        SetHSyncEnd(DisplayPath, pRRateTable->H_Sync_End-wHDiff);

        SetVTotal(DisplayPath, pRRateTable->V_Total);

        SetVBlankingEnd(DisplayPath, pRRateTable->V_Total-wVDiff);

        SetVDisplayEnd(DisplayPath, pModeInfo->V_Size);

        SetVBlankingStart(DisplayPath, pModeInfo->V_Size+wVDiff);

        SetVSyncStart(DisplayPath, pRRateTable->V_Sync_Start-wVDiff);

        SetVSyncEnd(DisplayPath, pRRateTable->V_Sync_End-wVDiff);
        
        SetPixelClock(DisplayPath, pRRateTable->Clock);
        
        if(ucDeviceID == DVI_ID || ucDeviceID == HDMI_ID)
            SetTMDSDPAReg(pRRateTable->Clock, ucDeviceID);

        SetPolarity(ucDevPort, pRRateTable->Attribute);
    }
    
}

/*-------------------------------------------------------------------
;
;       isLCDFitMode() -
;
;   Input:
;       bDeviceIndex = LCD/LCD2
;       wModeNom = mode number
;   return:
;       ci_true if wModeNom is LCD fit mode
;
;------------------------------------------------------------------*/
CI_STATUS isLCDFitMode(UCHAR bDeviceIndex, USHORT wModeNum)
{
    MODE_INFO *pModeInfo;
    
    if (Get_MODE_INFO_From_LCD_Table(wModeNum, &pModeInfo))
    {
        if ((wModeNum == pModeInfo->Mode_ID_8bpp) ||
            (wModeNum == pModeInfo->Mode_ID_16bpp) ||
            (wModeNum == pModeInfo->Mode_ID_32bpp))
        {
            return ci_true;
        }
        else
        {
            return ci_false;
        }
    }
    else
    {
        return ci_false;
    }
}
/*----------------------------------------------------------------------------
;
;       GetModePointerFromVESATable
;
;       in: 
;           wModeNum = mode no.
;           bRRIndex = refresh rate index
;       out:
;           return = ci_true, pModeInfo = pointer to MODE_INFO
;                          pRRateTable = pointer to RRATE_TABLE
;                  = ci_false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS GetModePointerFromVESATable(USHORT wModeNum, UCHAR ucRRIndex, MODE_INFO **ppModeInfo, RRATE_TABLE **ppRRateTable)
{
    RRATE_TABLE* pRRateTable_temp = NULL;
    MODE_INFO *pModeInfo_temp = NULL;

    CPRINTK(KERN_INFO "==Enter GetModePointerFromCESATable()==\n");
    
    // Don't find out any fit mode table in the vesa table
    if(!Get_MODE_INFO_From_VESA_Table(wModeNum,&pModeInfo_temp))
    {
        return ci_false;
    }
    else
    {
        // Obtain the frequence table.

        pRRateTable_temp = pModeInfo_temp->pRRTable;
         
        do
        {   
            if(pRRateTable_temp->RRate_ID == ucRRIndex)
            {
                (*ppRRateTable) = pRRateTable_temp;
                (*ppModeInfo) = pModeInfo_temp;
                return ci_true;
            }
            else
            {
                pRRateTable_temp++;
            }

        }while(pRRateTable_temp!=NULL);

    }

    CPRINTK(KERN_INFO "==Get ModePointer From VESA Table Fail ==\n");

    // Can't find any fresh rate be conformed
    return ci_false;
}


/*----------------------------------------------------------------------------
;
;       Get_MODE_INFO
;
;       in: 
;           wModeNum = mode no.
;       out:
;           return = ci_true, pModeInfo = pointer to MODE_INFO
;                  = ci_false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS Get_MODE_INFO(USHORT wModeNum, MODE_INFO **ppModeInfo)
{
    CI_STATUS ret = ci_false;
    
    if (Get_MODE_INFO_From_VESA_Table(wModeNum, ppModeInfo))
    {
        ret = ci_true;
    }
    else if(isLCDFitMode(LCD_ID, wModeNum))
    {
        Get_MODE_INFO_From_LCD_Table(wModeNum, ppModeInfo);
        ret = ci_true;
    }
    else if (Get_MODE_INFO_From_HDMI_Table(wModeNum, ppModeInfo))
    {
        ret = ci_true;
    }
    else
    {
        CPRINTK(KERN_INFO "==Get Mode Info Fail ==\n");
    
        ret = ci_false;
    }

    return ret;
}

CI_STATUS Get_MODE_INFO_From_HDMI_Table(USHORT wModeNum, MODE_INFO **ppModeInfo)
{
    MODE_INFO *pModeTemp = HDMITable;
    CI_STATUS    bCheck = ci_false;
    
    do
    {
        if(((pModeTemp->Mode_ID_8bpp) == wModeNum)||
           ((pModeTemp->Mode_ID_16bpp) == wModeNum)||
           ((pModeTemp->Mode_ID_32bpp) == wModeNum)
          )
        {
            bCheck = ci_true;
            (*ppModeInfo) = pModeTemp;
        }
        
        pModeTemp++;
        
    }while((pModeTemp->pRRTable) !=NULL);
    
    return bCheck;
}

/*----------------------------------------------------------------------------
;
;       Get_MODE_INFO_From_LCD_Table
;
;       in: 
;           bDeviceIndex = device index.
;       out:
;           return = ci_true, pModeInfo = pointer to PANEL_INFO
;                  = ci_false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS Get_MODE_INFO_From_LCD_Table(USHORT wModeNum, MODE_INFO **ppModeInfo)
{
    *ppModeInfo = (MODE_INFO *)LCDTable;   
    if((((*ppModeInfo)->Mode_ID_8bpp) == wModeNum)||
       (((*ppModeInfo)->Mode_ID_16bpp) == wModeNum)||
       (((*ppModeInfo)->Mode_ID_32bpp) == wModeNum))
        return ci_true;
    else
        return ci_false;
}
/*----------------------------------------------------------------------------
;
;       Get_MODE_INFO_From_VESA_Table
;
;       in: 
;           wModeNum = mode no.
;       out:
;           return = ci_true, pModeInfo = pointer to MODE_INFO
;                  = ci_false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS Get_MODE_INFO_From_VESA_Table(USHORT wModeNum, MODE_INFO **ppModeInfo)
{
    MODE_INFO *pModeTemp = VESATable;
    CI_STATUS bCheck = ci_false;

    do
    {
        if(((pModeTemp->Mode_ID_8bpp) == wModeNum)||
           ((pModeTemp->Mode_ID_16bpp) == wModeNum)||
           ((pModeTemp->Mode_ID_32bpp) == wModeNum)
          )
        {
            bCheck = ci_true;
            (*ppModeInfo) = pModeTemp;
        }
        
        pModeTemp++;
        
    }while((pModeTemp->pRRTable) !=NULL);
    
    return bCheck;
}

/*----------------------------------------------------------------------------
;
;       GetModeColorDepth
;
;       in: 
;           wModeNum = mode no.
;           pMODE_INFO = pointer to MODE_INFO
;       out:
;           return = ci_true, *pbColorDepth = color depth
;                  = ci_false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS GetModeColorDepth(USHORT wModeNum, MODE_INFO *pModeInfo, UCHAR *pucColorDepth)
{    
    if(pModeInfo->Mode_ID_8bpp == wModeNum)
    {
        *pucColorDepth = 8;
        return ci_true;
    }
    else if(pModeInfo->Mode_ID_16bpp == wModeNum)
    {
        *pucColorDepth = 16;

        return ci_true;
    }
    else if(pModeInfo->Mode_ID_32bpp == wModeNum)
    {
        *pucColorDepth = 32;
        return ci_true;
    }
    else
    {
        *pucColorDepth = 0;
        CPRINTK(KERN_INFO "==Exit4 GetModeColorDepth()== *pucColorDepth = %d\n", *pucColorDepth);
        return ci_false;
    }    
}
/*----------------------------------------------------------------------------
;
;       GetModePitch()
;
;       In:
;           ModeNum = mode no
;       Out:
;           return = ci_true, *pPitch = pitch in byte
;                  = ci_false, fail
;
;---------------------------------------------------------------------------*/
CI_STATUS GetModePitch(USHORT ModeNum, USHORT *pPitch)
{
    MODE_INFO *pModeInfo = NULL;
    UCHAR ucColorDepth = 0;
    
    /* Don't find out any fit mode table in the vesa table */
    if(!Get_MODE_INFO(ModeNum, &pModeInfo))
    {
        return ci_false;
    }
    else
    {
        if(!GetModeColorDepth(ModeNum, pModeInfo, &ucColorDepth))
        {
            return ci_false;
        }
        else
        {
            ucColorDepth = ucColorDepth >> 4;
            *pPitch = ((pModeInfo->H_Size << ucColorDepth)+0x7)&0xFFF8;
        }
    }

    return ci_true;
}
/*----------------------------------------------------------------------------
;
;       ReadRegFromHW
;
;       in: 
;           pRegOp = pointer to REG_OP table
;       out:
;           return = register value
;
;---------------------------------------------------------------------------*/
USHORT ReadRegFromHW(REG_OP *pRegOp)
{
    USHORT wValue = 0x0;
    UCHAR    btemp = 0x0, bMasktemp = 0x0;

    while((pRegOp->RegGroup)!= NR)
    {        
        if(pRegOp->RegGroup == CR)
        {
            /*CR */
            OutPort(COLOR_CRTC_INDEX,(pRegOp->RegIndex));
            btemp = (UCHAR)InPort(COLOR_CRTC_DATA);
        }
        else
        {
            /*SR */
            OutPort(SEQ_INDEX,(pRegOp->RegIndex));
            btemp = (UCHAR)InPort(SEQ_DATA);
        }
        
        bMasktemp = (pRegOp->RegMask);

        /* Mask the bit that we need. */
        btemp &= bMasktemp;

        /* Shift all register into LSB. */
        while(!(bMasktemp & BIT0))
        {
            bMasktemp = bMasktemp >> 1;
            btemp = btemp >> 1;
        }

        /* Shift the register and add in the value. */
        wValue |= (((USHORT)btemp) << (pRegOp->RegShiftBit));
        
        /* Next register. */
        pRegOp++;

    }

    return wValue;
}

/*----------------------------------------------------------------------------
;
;       WriteRegToHW
;
;       in: 
;           pRegOp = pointer to REG_OP table
;           value = value to be written
;
;---------------------------------------------------------------------------*/
void WriteRegToHW(REG_OP *pRegOp, USHORT value)
{
    UCHAR btemp, btemp1;
    UCHAR bCount;
    UCHAR bMasktemp;

    while((pRegOp->RegGroup)!= NR)
    {
        btemp = 0x0; btemp1 = 0x0;
        bCount = 0x0; bMasktemp = 0x0;
    
        bMasktemp = (pRegOp->RegMask);

        /* Shift all register into LSB. */
        while(!(bMasktemp & BIT0))
        {
            bMasktemp = bMasktemp >> 1;
            bCount ++;
        }
    
        /* Calculate the value that we need to set into register. */
        btemp = value >> (pRegOp->RegShiftBit);
        btemp &= (bMasktemp);

        /* Shift the data bit into right position. */
        if(!(pRegOp->RegMask & BIT0))
        {
            btemp = btemp << bCount;
        }
            
        if(pRegOp->RegGroup == CR)
        {
            /*CR */
            OutPort(COLOR_CRTC_INDEX,(pRegOp->RegIndex));
            btemp1 = (UCHAR)InPort(COLOR_CRTC_DATA);
            btemp1 &= ~(pRegOp->RegMask);
            btemp1 |= btemp;
            OutPort(COLOR_CRTC_DATA,btemp1);
        }
        else
        {
            /*SR */
            OutPort(SEQ_INDEX,(pRegOp->RegIndex));
            btemp1 = (UCHAR)InPort(SEQ_DATA);
            btemp1 &= ~(pRegOp->RegMask);
            btemp1 |= btemp;
            OutPort(SEQ_DATA,btemp1);            
        }

        pRegOp++;
        
    }
 
}

/*----------------------------------------------------------------------------
;
;       UnLockCR0ToCR7
;
;       in: 
;           none
;       out:
;           none
;
;---------------------------------------------------------------------------*/
void UnLockCR0ToCR7()
{
    /* CR11[7] = 0 */
    SetCRReg(0x11, 0x00, BIT7);
}

/*----------------------------------------------------------------------------
;
;       LockCR0ToCR7
;
;       in: 
;           none
;       out:
;           none
;
;---------------------------------------------------------------------------*/
void LockCR0ToCR7()
{
    /* CR11[7] = 1 */
    SetCRReg(0x11, 0x80, BIT7);
}

/*----------------------------------------------------------------------------
;
;       CheckForModeAvailable
;
;       in: 
;           ModeNum = mode no.
;       out:
;           return = ci_true, if mode is available. Else, return ci_false
;
;---------------------------------------------------------------------------*/
CI_STATUS CheckForModeAvailable(USHORT ModeNum)
{
    MODE_INFO *pModeInfo = NULL;
    return Get_MODE_INFO_From_VESA_Table(ModeNum, &pModeInfo);
}
/*--------------------------------------------------------------------
;
;       CheckForNewDeviceAvailable() - 
;
;     Input:
;           bDeviceIndex = device index
;    return:
;           ci_true if device is supported
;--------------------------------------------------------------------*/
CI_STATUS CheckForNewDeviceAvailable(UCHAR bDeviceIndex)
{
    CI_STATUS ret = ci_false;
    
    ret = GetDevicePortConfig(bDeviceIndex);

    return ret;
}


void CBIOSGetDeviceI2CInformation(UCHAR ucDevice, UCHAR* ucI2Cport, UCHAR* ucI2CAddress)
{
    UCHAR i;

    HandleShareConnector(&ucDevice);
    
    CPRINTK(KERN_INFO "CBios Get Device=0x%x I2C Information\n",ucDevice);

    *ucI2Cport    = 0;
    *ucI2CAddress = 0;
    
    //Update Port Config table
    for(i=0;i<(sizeof(PortConfig)/sizeof(PORT_CONFIG));i++)
    {
        if(PortConfig[i].DevID == ucDevice)
        {
            *ucI2Cport    = (UCHAR)(PortConfig[i].TX_I2C_Port);
            *ucI2CAddress = (UCHAR)(PortConfig[i].TX_I2C_Addr>>8);        
            break;
        }
    }
    
    // update TMDS transmitter alave address
    if(ucDevice == HDMI_ID || 
       ucDevice == DVI_ID)
    {
        switch(Get_TMDS_TX_ID())
        {
        case TMDS_ID_EP932M:
            *ucI2CAddress = 0x70;
            break;
        case TMDS_ID_EP952:
            *ucI2CAddress = 0x52;
            break;
        case NONE:
            default:
            break;
        }
    }
}


void ResetLVDSChannelOutPut()
{
    SetSRReg(0x1E, 0, BIT0+BIT2);
}

void DisableLCDDither()
{
    SetSRReg(0x22, 0, BIT0);
}

void EnableSWPSByPass()
{
    SetSRReg(0x32, BIT0, BIT0);
}

void DisableSWPSByPass()
{
    SetSRReg(0x32, 0, BIT0);
}

void GetHDMIVideoCodeID(UCHAR ucHDMIType, UCHAR* ucHDMIVCID)
{
    // HDMI video code is define by HDMI spec, but we just use some of then.
    // In this way, we used one to one transforn.
    switch(ucHDMIType)
    {
        case HDMI640:
            *ucHDMIVCID = 1;  // 640x480
            CPRINTK(KERN_INFO "CBIOS : HDMI 480P Type\n");            
        break;
        case HDMI720P:
            *ucHDMIVCID = 4;  // 1280x720
            CPRINTK(KERN_INFO "CBIOS : HDMI 720P Type\n");            
        break;
        case HDMI1080I:
            *ucHDMIVCID = 5;  // 1920x1080i 60Hz
        break;
        case HDMI480P:        // 720x480
            *ucHDMIVCID = 2; // 4:3
          //*ucHDMIVCID = 3; // 16:9
        break;
        case HDMI1080P:
            *ucHDMIVCID = 16; // 1920x1080p 60Hz
            CPRINTK(KERN_INFO "CBIOS : HDMI 1080P Type\n");            
        break;
        default:
            *ucHDMIVCID = 16; // 1920x1080p 60Hz
            CPRINTK(KERN_INFO "VGA HDMI Type Error, Can not find HDMI Video Code ID !!==\n");            
        break;
    }
}


void SetEP932MInitReg(UCHAR ucDeviceID)
{
    HDMI_I2C_REG *pInitEP932MReg = (HDMI_I2C_REG*)(&EP932M_INIT_Reg);
    UCHAR ucI2CPort, ucAddr;

    CPRINTK(KERN_INFO "== Set EP HDMI Tx series registers  ==\n");            

    
    CBIOSGetDeviceI2CInformation(ucDeviceID, &ucI2CPort, &ucAddr);
    if(ucDeviceID == DVI_ID)
    {
        CBIOSWriteI2C(ucI2CPort, ucAddr, pInitEP932MReg->ucIndex,pInitEP932MReg->ucData);
        pInitEP932MReg = (HDMI_I2C_REG*)((int)pInitEP932MReg + sizeof(HDMI_I2C_REG));
        CBIOSWriteI2C(ucI2CPort, ucAddr, pInitEP932MReg->ucIndex,pInitEP932MReg->ucData);
    }
    else //HDMI
    {
        UCHAR RegData = 0;
        UCHAR ucIndex = 0x08;
            
        do{
            CBIOSWriteI2C(ucI2CPort, ucAddr, pInitEP932MReg->ucIndex,pInitEP932MReg->ucData);
            pInitEP932MReg = (HDMI_I2C_REG*)((int)pInitEP932MReg + sizeof(HDMI_I2C_REG));
        }while(pInitEP932MReg->ucIndex!=0xFF);

        CBIOSReadI2C(ucI2CPort,ucAddr,ucIndex, &RegData);
        CPRINTK(KERN_INFO "==Index = 0x%x, Data = 0x%x==\n",ucIndex, RegData);     
        
        if (Get_TMDS_TX_ID()== TMDS_ID_EP952)
        {
            RegData |= BIT2;
            RegData &= ~(BIT1 | BIT3);
            RegData = CBIOSWriteI2C(ucI2CPort,ucAddr,ucIndex,RegData);        
        }        
    }
    
    CPRINTK(KERN_INFO "== Seting EP HDMI Tx Done  ==\n");            
}

void SetHDMIInfoframe(UCHAR ucHDMIType)
{
    UCHAR ucI2CPort, ucAddr, i, ucHDMIVCID;
    UCHAR Temp_Data[15];
    CBIOSGetDeviceI2CInformation(HDMI_ID, &ucI2CPort, &ucAddr);
    GetHDMIVideoCodeID(ucHDMIType, &ucHDMIVCID);
    
    //Temp[x]:  bit  :  Define       data
    //Temp[0]: [7:0] : CheckSum       xx
    //Temp[1]:  [7]  : Reserved       0
    //         [6:5] :  Y1,Y0         0 (0:RGB, 1:YCBCR422, 2:YCBCR444)
    //          [4]  :    A0          1 (0:Nodata, 1:Active Format information valid)
    //         [3:2] :  B1, B0        0 (Ignore...)
    //         [1:0] :  S1, S0        0 (Ignore...)
    //Temp[2]: [7:6] :  C1, C0        2 (1:ITU601, 02:ITU709)
    //         [5:4] :  M1, M0        2 (Picture Aspect Ratio,01:4:3, 02:16:9)
    //         [3:0] :  R3~ R0        8 (Active format Aspect Ratio, 1000b : same as picture, 
    //                                                               1001b : 4:3 center
    //                                                               1010b :16:9 center
    //                                                               1011b :14:9 center
    //                                                                Other values
    //Temp[3]: [7:2] : Reserved       0
    //         [1:0] : SC1, SC0       0 (no scaler)
    //Temp[4]:  [7]  : Reserved       0
    //         [6:0] : VIC6~VIC0      HDMI format(see EP932SettingData.c, ex.4:1280x720@60Hz,1:640x480@60Hz)
    //Temp[5]: [7:4] : Reserved       0
    //         [6:0] : PR3~PR0        Pixel Repetition Factor(see EP932SettingData.c, ex.0:no repeat,1:repeat 2times)
    //Temp[6]~Temp[13] : Not be used , set data to  "0" 

    for(i=0;i<15;i++)
        Temp_Data[i]=0;
        // Set AVI Info Frame to RGB
    Temp_Data[1] |= 0x00; // RGB
    Temp_Data[1] |= 0x10; // Active Format Information

        
    Temp_Data[1] |= 0x00; // 1 : Overscan
                          // 2 : Overscan
                          // 0 : Do not care
    
    // Set AVI Info Frame to 601
    switch(ucHDMIVCID)
    {
        case  4: case  5: case 16: case 19: case 20: case 31: case 32: 
        case 33: case 34: case 39: case 40: case 41: case 46: case 47:      
            // HD Timing use ITU-R709
            // 4:   1280 x  720p  
            // 5:   1920 x 1080i  
            // 16:  1920 x 1080p
            // 19:  1280 x  720p, 50 Hz
            // 20:  1920 x 1080i, 50 Hz
            // 31:  1920 x 1080p, 50 Hz
            // 32:  1920 x 1080p
            // 33:  1920 x 1080p, 25 Hz
            // 34:  1920 x 1080p
            // 39:  1920 x 1080i @ 50Hz
            // 40:  1920 x 1080i @ 100Hz
            // 41:  1280 x  720p @ 100Hz
            // 46:  1920 x 1080i @ 119.88/120Hz
            // 47:  1280 x  720p @ 119.88/120Hz
            Temp_Data[2] |= 0x80;
            break;
        default:                                                            // None HD timing use ITU-R601
            if(ucHDMIVCID<76)                                               // Max support format
                Temp_Data[2] |= 0x40;
            else
                Temp_Data[2] |= 0x80;
            break;

    }
    
    Temp_Data[2] |= 0x08; // force same as picture aspect ratio not center
    if(ucHDMIVCID < EP932_VDO_Settings_Max) 
        Temp_Data[2] |= EP932_VDO_Settings[ucHDMIVCID].AR_PR & 0x30;// AVI Info Frame : Picture Aspect Ratio
    Temp_Data[2] |= 0x0;// AVI Info Frame : Active format Aspect Ratio //4:3-->1, 16:9-->2, none for 0
    if(ucHDMIVCID < EP932_VDO_Settings_IT_Start)
        Temp_Data[4] |= EP932_VDO_Settings[ucHDMIVCID].VideoCode;// AVI Info Frame : Vedio Identification code
    if(ucHDMIVCID < EP932_VDO_Settings_Max)
        Temp_Data[5] |= (EP932_VDO_Settings[ucHDMIVCID].AR_PR & 0x0C) >> 2;// AVI Info Frame : Pixel Repetition

    // Write AVI Info Frame
    Temp_Data[0] = 0x91; // 0x82+2+13
                         // 0x82 : InfoFrame Type Code
                         // 2  : InfoFrame Version Number
                         // 13   : Length of AVI InfoFrame
    for(i=1; i<6; ++i) {
        Temp_Data[0] += Temp_Data[i];
    }
    Temp_Data[0] = ~(Temp_Data[0] - 1); // checksum
    // Write into HDMI chip
    for(i=0; i<14; i++)
        CBIOSWriteI2C(ucI2CPort, ucAddr, Addr_EP932M_AVI_Start+i, Temp_Data[i]);

    // Set Audio infoframe
    //Temp[x]:  bit  :  Define       data
    //Temp[0]: [7:0] : CheckSum       xx
    //Temp[1]: [7:4] : CT3~CT0        0 (0:Refer to Stream Header)
    //          [3]  : Reserved       0
    //         [2:0] : CC2~CC0        1 (0:Refer to Stream Header, 1:2 ch)
    
    //Temp[2]: [7:5] : Reserved       0
    //         [4:2] : SF2~ SF0       0 (0:Refer to Stream Header,010b: 44.1k, 011b:48k)
    //         [1:0] : SS1, SS0       0 (0:Refer to Stream Header,01b:16bit,11b: 24bit)
    //Temp[3]~Temp[4] : if 2-channel, Not be used , set data to  "0" 

    for(i=0;i<15;i++)
        Temp_Data[i]=0;
    // Overwrite ADO Info Frame
    Temp_Data[1] = 0x1;  // 1: 2 channel
                         // 2: 3 channel
                         // 3: 4 channel
                         // 4: 5 channel
                         // 5: 5.1 channel
                         // 7: 7.1 channel
    Temp_Data[2] = 0xF;  //Force 48K,24bit
    //Temp_Data[2] = 0xB; //Force 44.1K,24bit
    //Temp_Data[4] = EP932_ADO_Settings[Params->ChannelNumber].SpeakerMapping;
    Temp_Data[4] = 0x0;
    // Write ADO Info Frame back
    Temp_Data[0] = 0x8F; // 0x84+1+10
                         // 0x84 : InfoFrame Type Code
                         //  0   : InfoFrame Version Number
                         // 10   : Length of Audio InfoFrame
    for(i=1; i<6; ++i)
        Temp_Data[0] += Temp_Data[i];
    Temp_Data[0] = ~(Temp_Data[0] - 1);
    for(i=0; i<6; i++)
        CBIOSWriteI2C(ucI2CPort, ucAddr, Addr_EP932M_ADO_Start+i ,Temp_Data[i]);
    //Finally, Fire all of infoframe packets
    CBIOSWriteI2C(ucI2CPort, ucAddr, Addr_EP932M_Fire_All ,0xF8);
}


void DisableTMDSReg()
{
    UCHAR ucI2CPort, ucAddr;
    CBIOSGetDeviceI2CInformation(DVI_ID, &ucI2CPort, &ucAddr);
    
    CPRINTK(KERN_INFO "== Disable TMDS I2CPort=0x%x,I2CAddr=0x%x  ==\n",ucI2CPort, ucAddr);            

    switch(Get_TMDS_TX_ID())
    {
        case TMDS_ID_EP932M:
        case TMDS_ID_EP952:
            CPRINTK(KERN_INFO "== EP series HDMI Tx ==\n");            
            CBIOSWriteI2C(ucI2CPort, ucAddr, TMDS_Power, 0x34); //Set Power off
            break;
        case NONE:
            CPRINTK(KERN_INFO "== No Set Tx ==\n");            
            break;
        default:
            CPRINTK(KERN_INFO "== Unknown Tx Information ==\n");            
            break;
    }
}

void EnableTMDSReg(UCHAR ucDeviceID, UCHAR ucHDMIType)
{
    // Declaring Parameters 
    UCHAR ucI2CPort, ucAddr;
    // Get I2C port and address
        // Call CBIOSGetDeviceI2CInformation
        // Input: ucDeviceID, pointor of I2CPort, pointor of I2CSlaveAddress
        // Out  : Modify I2CPort and I2CSlaveAddress
    CBIOSGetDeviceI2CInformation(ucDeviceID, &ucI2CPort, &ucAddr);

    CPRINTK(KERN_INFO "== Enable TMDS Reg  ==\n");            
    CPRINTK(KERN_INFO "==DevID=0x%x, I2C Port=0x%x,I2C Addr=0x%x==\n",ucDeviceID, ucI2CPort, ucAddr);   
    
    // Condition with TMDS transmitter
    switch(Get_TMDS_TX_ID())
    {
        case TMDS_ID_EP932M:
        case TMDS_ID_EP952:
            // Initial EP932M initial table
            SetEP932MInitReg(ucDeviceID);
            // If HDMI device
            if(ucDeviceID == HDMI_ID)
            {
                // Set HDMI AVIInfoframe and ADOInfoframe
                SetHDMIInfoframe(ucHDMIType);
            }
            break;
        // The others for default
        case NONE:
            CPRINTK(KERN_INFO "== No Set Tx ==\n");
            break;            
        default:            
            CPRINTK(KERN_INFO "== Unknown Tx Information ==\n");
            break;
    }

    /*
    // Only for debug
    {
        UCHAR RegIdx = 8;
        UCHAR RegData;
        
        CBIOSReadI2C(ucI2CPort,ucAddr,RegIdx,&RegData);
        CPRINTK(KERN_INFO "==Reg 0x%x, Data=0x%x==\n",RegIdx,RegData);

        for (RegIdx=0; RegIdx< 0x40; RegIdx++)
        {
            RegData = GetCRReg(RegIdx);
            CPRINTK(KERN_INFO "==CR%x, Data=0x%x==\n",RegIdx,RegData);
        }

        
        for (RegIdx=0x11; RegIdx< 0x60; RegIdx++)
        {
            RegData = GetSRReg(RegIdx);
            CPRINTK(KERN_INFO "==SR%x, Data=0x%x==\n",RegIdx,RegData);
        }
    }
    */
}

void TurnOffTxEncReg(UCHAR DisplayPath, UCHAR bDigitalDevice)
{
    UCHAR ucDeviceID = 0;
    UCHAR bDVP1 = (bDigitalDevice & DVP1);
    ucDeviceID = Get_DEV_ID(DisplayPath);
    
    switch(ucDeviceID)
    {
        case LCD_ID:
            if(bDVP1)// DVP1, DVP12
                PowerSequenceOff();
            break;
                        
        case HDMI_ID:
        case DVI_ID:    
            // Disable TMDS reg, due to EP932M will be reset, we can ignore this step
            DisableTMDSReg();
            // but need disable SWPSByPass
            if(bDVP1)// DVP1, DVP12
                DisableSWPSByPass();
            break;
    }
    
}


void TurnOnTxEncReg(UCHAR DisplayPath ,UCHAR bDigitalDevice)
{
    UCHAR ucDeviceID = Get_DEV_ID(DisplayPath);
    UCHAR bDVP1 = (bDigitalDevice & DVP1);

    switch(ucDeviceID)
    {
        case LCD_ID:
            PowerSequenceOn();
            break;
                
        case HDMI_ID:
        case DVI_ID:    
            if(bDVP1)// DVP1, DVP12
            {
                ResetLVDSChannelOutPut();
                DisableLCDDither();        
                EnableSWPSByPass();
            }
            
            EnableTMDSReg(ucDeviceID, Get_HDMI_TYPE());
            break;
    }
}

/*----------------------------------------------------------------------------
;
;       TurnOnDigitalPort
;
;       in: 
;           DisplayPath = device index
;
;---------------------------------------------------------------------------*/
void TurnOnDigitalPort(UCHAR bDispPath)
{
    UCHAR PortID = 0;
    UCHAR DevID = Get_DEV_ID(bDispPath);

    if (DevID)
    {
        PortID = GetDevicePort(DevID);
    
        switch(PortID)
        {
            case CRT_PORT:
                TurnOnDAC();
                TurnOnCRTPad();
                break;
                
            case DVP1:
                TurnOnDVP1Pad();
                break;
                
            case DVP2:
                TurnOnDVP2Pad();
                break;
                
            case DVP12:
                TurnOnDVP12Pad();
                break;
        }

        if (Get_CRT_SYNC())
            TurnOnCRTPad();
    }
}       
/*----------------------------------------------------------------------------
;
;       TurnOffDigitalPort
;
;       in: 
;           bDeviceIndex = device index
;
;---------------------------------------------------------------------------*/
void TurnOffDigitalPort(UCHAR bDeviceIndex)
{
    UCHAR PortID = 0;
    
    if (GetDevicePortConfig(bDeviceIndex))
    {
        PortID = GetDevicePort(bDeviceIndex);

        switch(PortID)
        {
            case CRT_PORT:
                TurnOffCRTPad();
                break;
                
            case DVP1:
                TurnOffDVP1Pad();
                break;
                
            case DVP2:
                TurnOffDVP2Pad();
                break;
                
            case DVP12:
                TurnOffDVP12Pad();
                break;
        }
     }
}       


UCHAR Get_CRT_SYNC()
{
    return ReadScratch(IDX_CRT_PAD_ON);
}

void TurnOnCRTMask()
{
    SetSRReg(0x31, BIT4, BIT4);
}

void TurnOffCRTMask()
{
    SetSRReg(0x31, 0, BIT4);
}

void TurnOnDVP1Mask()
{
    SetSRReg(0x31, 3, 3);
}

void TurnOffDVP1Mask()
{
    SetSRReg(0x31, 0, 3);
}

void TurnOnDVP2Mask()
{
    SetSRReg(0x31, 0xc, 0xc);
}

void TurnOffDVP2Mask()
{
    SetSRReg(0x31, 0, 0xc);
}

void TurnOnDVPMask(UCHAR bDigitalDevice)
{    
    switch (bDigitalDevice)
    {
        case CRT_PORT:
            TurnOnCRTMask();
            break;
        
        case DVP1:
            TurnOnDVP1Mask();
            break;

        case DVP2:
            TurnOnDVP2Mask();
            break;
            
        case DVP12:
            TurnOnDVP1Mask();
            TurnOnDVP2Mask();
            break;
    }
}

void TurnOffDVPMask(UCHAR bDigitalDevice)
{
    switch (bDigitalDevice)
    {
        case CRT_PORT:
            TurnOffCRTMask();
            break;
        
        case DVP1:
            TurnOffDVP1Mask();
            break;

        case DVP2:
            TurnOffDVP2Mask();
            break;
            
        case DVP12:
            TurnOffDVP1Mask();
            TurnOffDVP2Mask();
            break;
    }
    // Turn on CRT pad, if we need always turn on it.
    if(Get_CRT_SYNC())
        TurnOffCRTMask();

}

/*-----------------------------------------------------------------------------
;
;       GetPortConnectPath
;
;       in: 
;           PortType = 0: CRT port, 1: DVP1, 2: DVP2, 3: 24-bit DVP1+2
;       out:
;           return = 0 if port connecting on display1
;                  = 1 if port connecting on display2
;
;-----------------------------------------------------------------------------*/
UCHAR GetPortConnectPath(UCHAR PortType)
{
    UCHAR SR1F, PortMask = 0;

    SR1F = GetSRReg(0x1F);
    SR1F ^= 0x03;
    
    switch(PortType)
    {
        case CRT_PORT:
            PortMask = BIT2;
            break;
            
        case DVP1:
        case DVP12:
            PortMask = BIT0;
            break;
            
        case DVP2:
            PortMask = BIT1;
            break;
    }
    
    return ((SR1F & PortMask) ? 1 : 0);

}

/*----------------------------------------------------------------------------
;
;       TransDevIDtoBit
;
;       in: 
;           DeviceIndex = device index
;       out:
;           return device bit
;
;---------------------------------------------------------------------------*/
USHORT TransDevIDtoBit(UCHAR DeviceIndex)
{
    return (1 << (DeviceIndex - 1));
}

void TurnOnCRTPad()
{
    SetCRReg(0xA8, 0x00, BIT7);
}

void TurnOffCRTPad()
{
    SetCRReg(0xA8, 0x80, BIT7);
}

void TurnOnDVP1Pad()
{
    SetCRReg(0xA3, 0x80, BIT7);
}

void TurnOffDVP1Pad()
{
    SetCRReg(0xA3, 0x00, BIT7);
}

void TurnOnDVP2Pad()
{
    SetCRReg(0xA3, 0x40, BIT6);
}

void TurnOffDVP2Pad()
{
    SetCRReg(0xA3, 0x00, BIT6);
}

void TurnOnDVP12Pad()
{
    TurnOnDVP1Pad();
    TurnOnDVP2Pad();
}

void TurnOffDVP12Pad()
{
    TurnOffDVP1Pad();
    TurnOffDVP2Pad();
}


void TurnOffScaler(UCHAR bDisplayPath)
{
    if (bDisplayPath == DISP1)
        SetSRReg(0x58, 0, BIT0);
    else
        SetSRReg(0x50, 0, BIT0);
}

void Set12BitDVP()
{
    SetSRReg(0x1E, 0x00, BIT3);
}

void Set24BitDVP()
{
    SetSRReg(0x1E, 0x08, BIT3);
}

void TurnOnDAC()
{
    SetCRReg(0xDF, 0x00, BIT2);
}
void TurnOffDAC()
{
    SetCRReg(0xDF, 0x04, BIT2);
}


void SerialLoadTable(REG_PACKAGE *pREG_PACKAGE_Table)
{
    REG_PACKAGE *pTemp_Reg = pREG_PACKAGE_Table;
    
    do{
        
         switch(pTemp_Reg->RegGroup)
        {
            case SR:
                SetSRReg(pTemp_Reg->RegIndex, pTemp_Reg->RegValue, pTemp_Reg->RegMask);
                break;
            case CR:
                SetCRReg(pTemp_Reg->RegIndex, pTemp_Reg->RegValue, pTemp_Reg->RegMask);
                break;
            case GR:
                SetGRReg(pTemp_Reg->RegIndex, pTemp_Reg->RegValue, pTemp_Reg->RegMask);                
                break;
            case MR:
                SetMSReg(pTemp_Reg->RegValue);
                break;
            case AR:
                SetARReg(pTemp_Reg->RegIndex, pTemp_Reg->RegValue);                
                break;
            default:
                break;
        }
        pTemp_Reg++;
    }while(pTemp_Reg->RegGroup!=NR);

}



void LoadDisplay1VESAModeInitRegs()
{
    OutPort(MISC_WRITE, 0x2F);

    UnLockCR0ToCR7();
    
    SerialLoadTable(Disp1VESAModeInitRegs);

    ResetATTR();

    SetARReg(0x10, 0x01);
    SetARReg(0x11, 0x00);
    SetARReg(0x12, 0x00);
    SetARReg(0x13, 0x00);
    SetARReg(0x14, 0x00);

    EnableATTR();
}

void VESASetBIOSData(USHORT ModeNum)
{
    /* no need to implement */
}

/*----------------------------------------------------------------------------
;
;       Disabl_EDIsplayPathAndDevice
;
;       in: 
;           bDisplayPath = display path
;
;---------------------------------------------------------------------------*/
void DisableDisplayPathAndDevice(UCHAR bDisplayPath)
{
    UCHAR bDeviceIndex = Get_DEV_ID(bDisplayPath);

    /* disable device */
    ControlPwrSeqOff(bDeviceIndex);

    /* turn off TX */

    /* disable port */
    TurnOffDigitalPort(bDeviceIndex);
    
    /* disable display path */
    SequencerOff(bDisplayPath);
}

void HandleShareConnector(UCHAR *pDeviceIndex)
{
    //HDMI/DVI case
    if(*pDeviceIndex == DVI_ID)
    {
        *pDeviceIndex = HDMI_ID;
    }
}


UCHAR GetDevicePort(UCHAR bDeviceIndex)
{
    UCHAR i;
    HandleShareConnector(&bDeviceIndex);
    for(i=0;i<(sizeof(PortConfig)/sizeof(PORT_CONFIG));i++)
    {
        if(PortConfig[i].DevID == bDeviceIndex)
            return PortConfig[i].PortID;
    }

    CPRINTK(KERN_INFO "== Fail Get Devie Port ==\n");
    
    return 0;
}


CI_STATUS GetSupportDevice(UCHAR bDeviceIndex)
{
    UCHAR i = 0;
    CI_STATUS Result = ci_false;
    
    for(i=0;i<(sizeof(PortConfig)/sizeof(PORT_CONFIG));i++)
    {
        if(PortConfig[i].DevID == bDeviceIndex)
        {
            if (PortConfig[i].Attribute & Dev_SUPPORT)
                Result = ci_true;
        }
        else
        {
            Result = ci_false;
        }
    }

    return Result;
}

CI_STATUS GetDevicePortConfig(UCHAR bDeviceIndex)
{
    UCHAR i;
    UCHAR Result = 0;
    
    CPRINTK(KERN_INFO "==Enter GetDevicePortConfig()==\n");

    HandleShareConnector(&bDeviceIndex);

    for(i=0;i<(sizeof(PortConfig)/sizeof(PORT_CONFIG));i++)
    {
        if(PortConfig[i].DevID == bDeviceIndex)
        {
            Result = i;
            break;
        }
        else
        {
            Result = BIT7;
        }
    }

    if (Result & BIT7)
    {
        CPRINTK(KERN_INFO "==GetDevicePortConfig() Fail ==\n");
        return ci_false;
    }    
    else
    {        
        return ci_true;
    }
}


void PowerSequenceOn()
{
    /* check if power sequence already on */
    if (!(GetSRReg(0x11) & BIT0))
    {
        /* Power Sequence Control Pad Output Enable */
        SetSRReg(0x32, BIT1, BIT1);
        
        /* panel on */
        SetSRReg(0x11, BIT0, BIT0);
        
        /* delay for power sequence done */
        WaitPowerSequenceDone();
    }
}

void PowerSequenceOff()
{
    /* check if power sequence already off */
    if (GetSRReg(0x11) & BIT0)
    {
        /* panel off */
        SetSRReg(0x11, 0, BIT0);
        
        /* wait power sequence done */
        WaitPowerSequenceDone();
        
        /* Power Sequence Control Pad Output Disable */
        SetSRReg(0x32, 0, BIT1);
    }
}

void SequencerOn(UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
        SetSRReg(0x01, 0, BIT5);
    else
        SetCRReg(0x33, 0, BIT0);
}

void SequencerOff(UCHAR bDisplayPath)
{
    if (bDisplayPath == DISP1)
    {
        if (!(GetSRReg(0x01) & BIT5))
        {
            WaitLong(1);
        }
        SetSRReg(0x01, BIT5, BIT5);
    }
    else
        SetCRReg(0x33, BIT0, BIT0);
}

void ControlPwrSeqOn(UCHAR bDeviceIndex)
{
    /* check if LCD or LCD2 */
    if (TransDevIDtoBit(bDeviceIndex) & (B_LCD+B_LCD2))
    {
        PowerSequenceOn();
    }    
}

void ControlPwrSeqOff(UCHAR bDeviceIndex)
{
    UCHAR PortID = 0;
    /* check if LCD or LCD2 */
    if (TransDevIDtoBit(bDeviceIndex) & (B_LCD+B_LCD2))
    {
        PortID = GetDevicePort(bDeviceIndex);
        if ((PortID == DVP1) || (PortID == DVP12))
        {
            PowerSequenceOff();
        }
    }    
}

/*----------------------------------------------------------------------------
;   WaitLong
;   Wait some Vertical Sync by bWaitVsyncCount
;----------------------------------------------------------------------------*/
void WaitLong(UCHAR ucWaitVsyncCount)
{
    while (ucWaitVsyncCount != 0)
    {
        while(!(InPort(COLOR_INPUT_STATUS1_READ) & BIT3));
        while(InPort(COLOR_INPUT_STATUS1_READ) & BIT3);
        while(!(InPort(COLOR_INPUT_STATUS1_READ) & BIT3));

        ucWaitVsyncCount--;
    }
}


UCHAR Get_DEV_ID(UCHAR DisplayPath)
{
    return ((DisplayPath == DISP1) ? ReadScratch(IDX_IGA1_DEV_ID) : ReadScratch(IDX_IGA2_DEV_ID));
}


void Set_DEV_ID(UCHAR DeviceID, UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
        WriteScratch(IDX_IGA1_DEV_ID, DeviceID);
    else
        WriteScratch(IDX_IGA2_DEV_ID, DeviceID);
}


UCHAR Get_NEW_DEV_ID(UCHAR DisplayPath)
{
    return ((DisplayPath == DISP1) ? ReadScratch(IDX_NEW_IGA1_DEV_ID) : ReadScratch(IDX_NEW_IGA2_DEV_ID));
}

void Set_NEW_DEV_ID(UCHAR DeviceID, UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
        WriteScratch(IDX_NEW_IGA1_DEV_ID, DeviceID);
    else
        WriteScratch(IDX_NEW_IGA2_DEV_ID, DeviceID);
}

USHORT Get_LCD_H_SIZE()
{
    USHORT wValue;

    wValue = (USHORT)ReadScratch(IDX_LCD_H_SIZE_OVERFLOW);
    wValue <<= 8;
    wValue |= (USHORT)ReadScratch(IDX_LCD_H_SIZE);
    
    return wValue;
}

USHORT Get_LCD_V_SIZE()
{
    USHORT wValue;

    wValue = (USHORT)ReadScratch(IDX_LCD_V_SIZE_OVERFLOW);
    wValue <<= 8;
    wValue |= (USHORT)ReadScratch(IDX_LCD_V_SIZE);
    
    return wValue;
}

ULONG Get_LCD_SIZE()
{
    ULONG dwValue;

    dwValue = (ULONG)Get_LCD_V_SIZE();
    dwValue <<= 16;
    dwValue |= (ULONG)Get_LCD_H_SIZE();
    
    return dwValue;
}

USHORT Get_LCD2_H_SIZE()
{
    USHORT wValue;

    wValue = (USHORT)ReadScratch(IDX_LCD2_H_SIZE_OVERFLOW);
    wValue <<= 8;
    wValue |= (USHORT)ReadScratch(IDX_LCD2_H_SIZE);
    
    return wValue;
}

USHORT Get_LCD2_V_SIZE()
{
    USHORT wValue;

    wValue = (USHORT)ReadScratch(IDX_LCD2_V_SIZE_OVERFLOW);
    wValue <<= 8;
    wValue |= (USHORT)ReadScratch(IDX_LCD2_V_SIZE);
    
    return wValue;
}

ULONG Get_LCD2_SIZE()
{
    ULONG dwValue;

    dwValue = (ULONG)Get_LCD2_V_SIZE();
    dwValue <<= 16;
    dwValue |= (ULONG)Get_LCD2_H_SIZE();
    
    return dwValue;
}

UCHAR Get_RRATE_ID(UCHAR DisplayPath)
{
    return ((DisplayPath == DISP1) ? ReadScratch(IDX_IGA1_RRATE_ID) : ReadScratch(IDX_IGA2_RRATE_ID));
}

void Set_RRATE_ID(UCHAR RRateID, UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
        WriteScratch(IDX_IGA1_RRATE_ID, RRateID);
    else
        WriteScratch(IDX_IGA2_RRATE_ID, RRateID);
}

UCHAR Get_LCD_TABLE_INDEX(void)
{
    return ReadScratch(IDX_LCD1_TABLE_INDEX);
}

UCHAR Get_LCD2_TABLE_INDEX(void)
{
    return ReadScratch(IDX_LCD2_TABLE_INDEX);
}

void Set_LCD_TABLE_INDEX(UCHAR bLCDIndex)
{
    WriteScratch(IDX_LCD1_TABLE_INDEX, bLCDIndex);
}


USHORT Get_VESA_MODE(UCHAR DisplayPath)
{
    UCHAR VESAMode, VESAModeOver;

    if (DisplayPath == DISP1)
    {
        VESAMode = ReadScratch(IDX_IGA1_VESA_MODE);
        VESAModeOver = ReadScratch(IDX_IGA1_VESA_MODE_OVERFLOW);
    }
    else
    {
        VESAMode = ReadScratch(IDX_IGA2_VESA_MODE);
        VESAModeOver = ReadScratch(IDX_IGA2_VESA_MODE_OVERFLOW);
    }
    
    return  ((USHORT)VESAModeOver) << 8 | (USHORT)VESAMode;
}

void Set_VESA_MODE(USHORT ModeNum, UCHAR DisplayPath)
{
    if (DisplayPath == DISP1)
    {
        WriteScratch(IDX_IGA1_VESA_MODE, (UCHAR)ModeNum);
        WriteScratch(IDX_IGA1_VESA_MODE_OVERFLOW, (UCHAR)(ModeNum >> 8));
    }
    else
    {
        WriteScratch(IDX_IGA2_VESA_MODE, (UCHAR)ModeNum);
        WriteScratch(IDX_IGA2_VESA_MODE_OVERFLOW, (UCHAR)(ModeNum >> 8));
    }
}

UCHAR Get_TMDS_TX_ID()
{
    return ReadScratch(IDX_TMDS1_TX_ID);
}

UCHAR Get_HDMI_TYPE()
{
    return ReadScratch(IDX_HDMI1_TYPE);
}

void Set_HDMI_TYPE(UCHAR ucHDMIType)
{
    WriteScratch(IDX_HDMI1_TYPE, ucHDMIType);
}

UCHAR Get_HDMI_Output_Signal(UCHAR DisplayPath)
{
    return ReadScratch(IDX_HDMI1_CONNECTION_TYPE);
}

void Set_HDMI_Output_Signal(UCHAR ucOutputSignal)
{
    WriteScratch(IDX_HDMI1_CONNECTION_TYPE, ucOutputSignal);
}

void ResetATTR()
{
    InPort(COLOR_INPUT_STATUS1_READ);
    InPort(MONO_INPUT_STATUS1_READ);
}

void EnableATTR()
{
    ResetATTR();
    OutPort(ATTR_DATA_WRITE, 0x20);
}

/* Set Cr register value with Mask */
void SetCRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask)
{
    UCHAR btemp = 0x0;
    
    if(bMask != 0xFF)
    {
        OutPort(COLOR_CRTC_INDEX,bRegIndex);
        btemp = (UCHAR)InPort(COLOR_CRTC_DATA);
        bRegValue &= bMask;
        btemp &=~(bMask);
        btemp |= bRegValue;
        OutPort(COLOR_CRTC_DATA,btemp);
    }
    else
    {
        OutPort(COLOR_CRTC_INDEX,bRegIndex);
        OutPort(COLOR_CRTC_DATA,bRegValue);
    }

    return;
}

/* Get Cr register value */
UCHAR GetCRReg(UCHAR bRegIndex)
{
    UCHAR btemp = 0x0;
    
    OutPort(COLOR_CRTC_INDEX,bRegIndex);
    btemp = (UCHAR)InPort(COLOR_CRTC_DATA);
        
    return btemp;
}

/* Set Sr register value with Mask */
void SetSRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask)
{
    UCHAR btemp = 0x0;
    
    if(bMask != 0xFF)
    {
        OutPort(SEQ_INDEX,bRegIndex);
        btemp = (UCHAR)InPort(SEQ_DATA);
        bRegValue &= bMask;
        btemp &=~(bMask);
        btemp |= bRegValue;
        OutPort(SEQ_DATA,btemp);
    }
    else
    {
        OutPort(SEQ_INDEX,bRegIndex);
        OutPort(SEQ_DATA,bRegValue);
    }

    return;
}

/* Get Sr register value */
UCHAR GetSRReg(UCHAR bRegIndex)
{
    UCHAR btemp = 0x0;
    
    OutPort(SEQ_INDEX,bRegIndex);
    btemp = (UCHAR)InPort(SEQ_DATA);
        
    return btemp;
}

void SetARReg(UCHAR index,UCHAR value)
{
    OutPort(ATTR_DATA_WRITE,index);
    OutPort(ATTR_DATA_WRITE,value);
}

UCHAR GetARReg(UCHAR index)
{
    UCHAR bTmp;
    InPort(COLOR_INPUT_STATUS1_READ);
    OutPort(ATTR_DATA_WRITE,index);
    bTmp = (UCHAR)InPort(ATTR_DATA_READ);
    InPort(COLOR_INPUT_STATUS1_READ);
    OutPort(ATTR_DATA_WRITE,BIT5);
    return bTmp;
}

/* Set Gr register value with Mask */
void SetGRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask)
{
    UCHAR btemp = 0x0;
    
    if(bMask != 0xFF)
    {
        OutPort(GRAPH_INDEX,bRegIndex);
        btemp = (UCHAR)InPort(GRAPH_DATA);
        bRegValue &= bMask;
        btemp &=~(bMask);
        btemp |= bRegValue;
        OutPort(GRAPH_DATA,btemp);
    }
    else
    {
        OutPort(GRAPH_INDEX,bRegIndex);
        OutPort(GRAPH_DATA,bRegValue);
    }

    return;
}

void SetMSReg(UCHAR bRegValue)
{
    OutPort(MISC_WRITE,bRegValue);
}

UCHAR GetIS1Reg()
{
    return InPort(COLOR_INPUT_STATUS1_READ);
}

/* Clear frame buffer */
void ClearFrameBuffer(UCHAR DisplayPath,ULONG *pFrameBufferBase, MODE_INFO *pModeInfo, UCHAR ucColorDepth)
{
    ULONG dwWidth = (ULONG)pModeInfo->H_Size, dwHeight = (ULONG)pModeInfo->V_Size, dwFactor  = 0;
    ULONG i = 0;

    CPRINTK(KERN_INFO "==Enter ClearFrameBuffer()==\n");
    /* get display1/2 starting address */
    
    /* Check the color depth */
    switch(ucColorDepth)
    {
        case 8:
        case 16:
        case 32:    
          dwFactor = 32 / ucColorDepth;
          break;
          
        default:
            return;
    }

    /* Clear */
    for(i = 0;i<((dwWidth*dwHeight)/dwFactor);i++)
    {
        *(pFrameBufferBase+i) = 0x00000000;
    }    
}

ULONG Difference(ULONG Value1, ULONG Value2)
{
    if (Value1 > Value2)
        return (Value1 - Value2);
    else
        return (Value2 - Value1);
}

/*----------------------------------------------------------------------------
;
;       ReadScratch()
;
;        in: 
;           Index = scratch index
;       out:
;           return = scratch data aligned to LSB
;       
;---------------------------------------------------------------------------*/
UCHAR ReadScratch(USHORT IndexMask)
{
    UCHAR Index = (UCHAR)(IndexMask >> 8);
    UCHAR Mask = (UCHAR)IndexMask;
    UCHAR RetValue;

    RetValue = GetCRReg(Index);
    RetValue &= Mask;
    
    RetValue = AlignDataToLSB(RetValue, Mask);

    return RetValue;
}

/*----------------------------------------------------------------------------
;
;       WriteScratch()
;
;        in: 
;           Index = scratch index
;           Data = data to be written
;       out:
;           none
;---------------------------------------------------------------------------*/
void WriteScratch(USHORT IndexMask, UCHAR Data)
{
    UCHAR Index = (UCHAR)(IndexMask >> 8);
    UCHAR Mask = (UCHAR)IndexMask;

    Data = AlignDataToMask(Data, Mask);
    Data &= Mask;
    SetCRReg(Index, Data, Mask);
}

/*----------------------------------------------------------------------------
;
;       AlignDataToLSB()
;
;        in: 
;           Data = data to be aligned
;           Mask = mask of data
;       out:
;           return = aligned data
;       
;---------------------------------------------------------------------------*/
UCHAR AlignDataToLSB(UCHAR bData, UCHAR bMask)
{
    bData &= bMask;
    
    while ((bMask & BIT0) == 0)
    {
        bData >>= 1;
        bMask >>= 1;
    }
    
    return bData;
}

/*----------------------------------------------------------------------------
;
;       AlignDataToMask()
;
;        in: 
;           Data = data to be aligned
;           Mask = mask of data
;       out:
;           return = aligned data
;       
;---------------------------------------------------------------------------*/
UCHAR AlignDataToMask(UCHAR bData, UCHAR bMask)
{
    while ((bMask & BIT0) == 0)
    {
        bData <<= 1;
        bMask >>= 1;
    }
    
    return bData;
}

/*----------------------------------------------------------------------------
;
;       SetDPMS -
;       Input:
;           DPMSState =  DPMS_ON, DPMS_STANDBY, DPMS_SUSPEND, DPMS_OFF
;           DisplayPath
;       Output:
;           none
;
;---------------------------------------------------------------------------*/
void SetDPMS(UCHAR DPMSState, UCHAR DisplayPath)
{
    UCHAR RegValue = 0;

    if (DPMSState > DPMS__OFF)
        RegValue = 3;
    else if (DPMSState <= DPMS__SUSPEND)
        RegValue = DPMSState;
        
    if (DisplayPath == DISP1)
        SetCRReg(0xB6, RegValue, BIT1+BIT0);
    else if (DisplayPath == DISP2)
        SetCRReg(0x3E, RegValue, BIT1+BIT0);

}
/*----------------------------------------------------------------------------
;
;       DetectMonitor()
;
;        in: 
;           none
;       out:
;           return = ci_true if CRT connected
;       
;---------------------------------------------------------------------------*/
CI_STATUS DetectMonitor()
{
    CI_STATUS ConnectStatus;

    /* CRA9 = sense data = 0x80 */
    SetCRReg(0xA9, 0x80, 0xFF);

    /* CRA8[6] = 1, start DAC sense */
    SetCRReg(0xA8, BIT6, BIT6);

    /* wait H sync */
    WaitDisplayPeriod();

    /* ISR0[4] = 1, CRT attached */
    ConnectStatus = ((InPort(INPUT_STATUS_0_READ) & BIT4) ? ci_true : ci_false);

    SetCRReg(0xA8, 0x00, BIT6);

    return ConnectStatus;
}
/*----------------------------------------------------------------------------
;
;       WaitDisplayPeriod() - wait H sync of display1
;
;        in: 
;           none
;       out:
;           none
;       
;---------------------------------------------------------------------------*/
void WaitDisplayPeriod()
{
     while ((InPort(COLOR_INPUT_STATUS1_READ)&BIT0) == 1);
     
     while ((InPort(COLOR_INPUT_STATUS1_READ)&BIT0) == 0);
}

/*----------------------------------------------------------------------------
;
;       WaitPowerSequenceDone() - SR32[2] = 1, power sequence on complete
;                                         = 0, power sequence off complete
;
;       Input:
;           none
;       Output:
;           none
;
;---------------------------------------------------------------------------*/
void WaitPowerSequenceDone()
{
    UCHAR SR32;
     
    SR32 = GetSRReg(0x32);

    /* loop while power sequence status not changed */
    while(SR32 == GetSRReg(0x32));
}


/*-------------------------------------------------------------------
;
;       GetVESAMEMSize()
;   Input:
;       none
;   Output:
;       return VESA Memory Size (Unit: MB)
;
;------------------------------------------------------------------*/
USHORT GetVESAMEMSize()
{
    UCHAR bHWStrapping;
    bHWStrapping = (GetCRReg(0xAA) & (BIT2+BIT1+BIT0));
    
    return (2 << (bHWStrapping+3));
}

void SetDeviceSupport()
{    
    if (GetSupportDevice(CRT_ID))
    {
        CPRINTK(KERN_INFO "CRT supported\n");
        bCRTSUPPORT = ci_true;
    }
    
    if (GetSupportDevice(LCD_ID))
    {
        CPRINTK(KERN_INFO "LCD supported\n");
        bLCDSUPPORT = ci_true;
    }

    if (GetSupportDevice(DVI_ID))
    {
        CPRINTK(KERN_INFO "DVI supported\n");
        bDVISUPPORT = ci_true;
    }
    
    if (GetSupportDevice(TV_ID))
    {
        CPRINTK(KERN_INFO "TV supported\n");
        bTVSUPPORT = ci_true;
    }

    if (GetSupportDevice(HDMI_ID))
    {
        CPRINTK(KERN_INFO "HDMI supported\n");
        bHDMISUPPORT = ci_true;
        bDVISUPPORT = ci_true;
    }
}

CI_STATUS VBE_SetMode(CBIOS_Extension *pCBIOSExtension)
{
    USHORT    wModeNum = pCBIOSExtension->CBiosArguments.reg.x.BX & 0x01FF;
    USHORT    wPitch = 0;
    MODE_INFO   *pModeInfo = NULL;
    UCHAR    bColorDepth = 0;
    UCHAR    bTurnOffCRTSync = 1;
    UCHAR    ucDevicePort = 0;
    UCHAR    bCurDeviceID, bNewDeviceID;

    CPRINTK(KERN_INFO "==Entry VBE_SetMode Mode number 0x%x== \n",wModeNum);

    if (wModeNum < 0x100)
    {
        SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);
        return ci_true;
    }

    bCurDeviceID = Get_DEV_ID(DISP1);
    bNewDeviceID = Get_NEW_DEV_ID(DISP1);

    if (bNewDeviceID == HDMI_ID)
        Set_HDMI_TYPE(HDMI1080P);
    
    if(!Get_MODE_INFO(wModeNum, &pModeInfo))
    {
        SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);
        CPRINTK(KERN_INFO "==Exit1 VBE_SetMode return 0x%x== \n",VBEFunctionCallFail);
        return ci_true;
    }
    /* update mode no */
    Set_VESA_MODE(wModeNum, DISP1);
    
    /* cut data */
    SequencerOff(DISP1);

    /* disable scaler */
    TurnOffScaler(DISP1);

    if (bCurDeviceID != bNewDeviceID)
    {
        // control power sequence off
        TurnOffTxEncReg(DISP1, bCurDeviceID);

        /* turn off TX if necessary */

        /* turn off digital port */
        TurnOffDigitalPort(bCurDeviceID);

        /* update scratch IDX_IGA1_DEV_ID */
        Set_DEV_ID(bNewDeviceID, DISP1);        
    }

    ucDevicePort = GetDevicePort(bCurDeviceID);
    CPRINTK(KERN_INFO "/* VBE Set mode:Get Device Port=0x%x */\n",ucDevicePort);
    
    /* update BDA? */

    /* load Display1 VESA Mode init registers */
    LoadDisplay1VESAModeInitRegs();

    /* load timing on display1 */
    LoadTiming(pCBIOSExtension, DISP1, wModeNum);

    /* set pitch */
    GetModePitch(wModeNum, &wPitch);
    SetPitch(DISP1, wPitch);
    CPRINTK(KERN_INFO "/* VBE SetMode:set pitch */\n");
    
    /* set color depth */
    CPRINTK(KERN_INFO "/* VBE Set mode:set color depth */\n");
    Get_MODE_INFO(wModeNum, &pModeInfo);
    GetModeColorDepth(wModeNum, pModeInfo, &bColorDepth);
    SetColorDepth(DISP1, bColorDepth);

    /* load font */

    /* load LUT */

    /* clear FB */
    CPRINTK(KERN_INFO " /* clear FB */\n");
    if(!(pCBIOSExtension->CBiosArguments.reg.x.BX & BIT15))
    {
        ClearFrameBuffer(DISP1,(ULONG*)(pCBIOSExtension->VideoVirtualAddress),pModeInfo,bColorDepth);
    }

    /* set FIFO */
    CPRINTK(KERN_INFO " /* set FIFO */\n");
    SetFIFO(DISP1);

    /* config digital port */
    CPRINTK(KERN_INFO " /* config difital port */\n");
    ConfigDigitalPort(DISP1);

    /* turn on sequencer */
    CPRINTK(KERN_INFO " /* turn on sequencer */\n");
    SequencerOn(DISP1);

    // For protect LCD-CRT monitor,
    if ((bCurDeviceID == CRT_ID) &&
        (bTurnOffCRTSync == 1))
    {
        WaitLong(1);
        TurnOnDigitalPort(DISP1);
    
        while(InPort(COLOR_INPUT_STATUS1_READ) & BIT3);
        TurnOffDVPMask(ucDevicePort);
    }
    else
    {
        // To guarantee display FIFO is fresh frame data
        WaitLong(1);
        TurnOnDigitalPort(DISP1);
            
        TurnOffDVPMask(ucDevicePort);
    }

    /* Turu on TX */
    TurnOnTxEncReg(DISP1,ucDevicePort);
    CPRINTK(KERN_INFO " /* turn on TX */\n");
    
    SetVBERerurnStatus(VBEFunctionCallSuccessful, &pCBIOSExtension->CBiosArguments);
    
    CPRINTK(KERN_INFO "==Exit2 VBE_SetMode return 0x%x== \n",VBEFunctionCallSuccessful);

    return ci_true;
}
/*-------------------------------------------------------------------
;
;       VBE_SetGetScanLineLength()
;
;   Input1: set/get display2 pitch
;       pCBiosArguments->AX = 0x4F06
;                        BL = 0x00: Set Scan Line Length in Pixels
;                             0x01: Get Scan Line Length
;                             0x02: Set Scan Line Length in Bytes
;                             0x03: Get Maximum Scan Line Length
;                        CX = D_ESIred Width in Pixels if BL = 00
;                             D_ESIred Width in Bytes if BL = 02
;
;   Input2: set/get display2 pitch
;       pCBiosArguments->AX = 0x4F14
;                        BL = 0x00: Set Scan Line Length in Pixels
;                             0x01: Get Scan Line Length
;                             0x02: Set Scan Line in Bytes
;                             0x03: Get Maximum Scan Line Length
;                        CX = D_ESIred Width in Pixels if BL = 00
;                             D_ESIred Width in Bytes if BL = 02
;
;   Output:
;       pCBiosArguments->AX = VBE Return Status 
;                        BX = Bytes Per Scan Line
;                        CX = Actual Pixels Pet Scan Line (truncated to nearest complete pixel)
;                        DX = Maximum Number of Scan Lines 
;
;------------------------------------------------------------------*/
CI_STATUS VBE_SetGetScanLineLength (CBIOS_ARGUMENTS *pCBiosArguments)
{
    USHORT    wModeNum;
    MODE_INFO   *pModeInfo = NULL;
    UCHAR    bColorDepth;
    UCHAR    bDispalyPath;
    ULONG   dwVESAMemSizeInBytes;
    USHORT    wMaxPitchInBytes, wCurrentVDispEnd;
    USHORT    VBEReturnStatus = VBEFunctionCallFail;
    USHORT    wPitchToBeSet = pCBiosArguments->reg.x.CX; /* maybe in pixel or in byte */
    

    CPRINTK(KERN_INFO "==Entry VBE_SetGetScanLineLength== \n");

    if (pCBiosArguments->reg.x.AX == 0x4f06)
    {
        bDispalyPath = DISP1;
    }
    else if ((pCBiosArguments->reg.x.AX == 0x4f14) && ((pCBiosArguments->reg.lh.BH == 0x87)||(pCBiosArguments->reg.lh.BH == 0x08)))
    {
        bDispalyPath = DISP2;
    }
    else
    {
        SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);

        CPRINTK(KERN_INFO "==Exit1 VBE_SetGetScanLineLength return 0x%x== \n",VBEFunctionCallFail);

        return ci_true;
    }
    
    if (pCBiosArguments->reg.lh.BL <=3)
    {
        wModeNum = Get_VESA_MODE(bDispalyPath);
        
        Get_MODE_INFO(wModeNum, &pModeInfo);
        
        if (GetModeColorDepth(wModeNum, pModeInfo, &bColorDepth))
        {
            VBEReturnStatus = VBEFunctionCallNotSupported;

            dwVESAMemSizeInBytes = ((ULONG)GetVESAMEMSize()) << 20;
            
            wCurrentVDispEnd = GetVDisplayEnd(bDispalyPath);
            
            /* align pitch to 8-byte */
            if (((ULONG)(dwVESAMemSizeInBytes / (ULONG)wCurrentVDispEnd) & 0xFFFF0000) == 0)
            {
                wMaxPitchInBytes = (USHORT)(dwVESAMemSizeInBytes / (ULONG)wCurrentVDispEnd) & 0xFFF8;
            }
            else
            {
                wMaxPitchInBytes = 0xFFF8;
            }

            CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Color Depth = 0x%x== \n",bColorDepth);
            CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Mem Size = 0x%x== \n",(u32)dwVESAMemSizeInBytes);
            CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Current Disp End = 0x%x== \n",wCurrentVDispEnd);
            CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Max Pitch = 0x%x== \n",wMaxPitchInBytes);

            if ((pCBiosArguments->reg.lh.BL == 0) || (pCBiosArguments->reg.lh.BL == 2))
            {
                if (pCBiosArguments->reg.lh.BL == 0)
                {
                    /* transform pitch size from pixels to bytes */
                    wPitchToBeSet <<= (bColorDepth >> 4);
                }
                
                if (wPitchToBeSet <= wMaxPitchInBytes)
                {
                    SetPitch(bDispalyPath, wPitchToBeSet);
                }
                else
                {
                    SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
                    return ci_true;
                }
            }

            if (pCBiosArguments->reg.lh.BL == 3)
            {
                /* get maximum pitch in bytes */
                pCBiosArguments->reg.x.BX = wMaxPitchInBytes;
            }
            else
            {
                /* get current pitch in bytes */
                pCBiosArguments->reg.x.BX =GetPitch(bDispalyPath);
            }

            /* get current pitch in pixels */
            
            pCBiosArguments->reg.x.CX = pCBiosArguments->reg.x.BX >> (bColorDepth >> 4);
            pCBiosArguments->reg.x.DX = (dwVESAMemSizeInBytes / (USHORT)pCBiosArguments->reg.x.BX);
        }
    }

    CPRINTK(KERN_INFO "==Exit2 VBE_SetGetScanLineLength return 0x%x== \n",VBEReturnStatus);

    SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
    return ci_true;
}

/*-------------------------------------------------------------------
;
;       VBE_SetGetDACPaletteFormat()
;
;   Input: 
;       pCBiosArguments->AX = 0x4F08
;                        BL = 0x00: Set DAC Palette Format
;                             0x01: Get DAC Palette Format
;                        BH = D_ESIred bits of color per primary
;                             (Set DAC Palette Format only)
;   Output:
;       pCBiosArguments->AX = VBE Return Status 
;                        BH = Current number of bits of color per primary 
;
;------------------------------------------------------------------*/
CI_STATUS VBE_SetGetDACPaletteFormat (CBIOS_ARGUMENTS *pCBiosArguments)
{
    USHORT  usModeNum;
    UCHAR   ucColorDepth;
    MODE_INFO *pModeInfo;

    CPRINTK(KERN_INFO " VBE_SetGetDACPaletteFormat() \n");    

    if (pCBiosArguments->reg.lh.BL > 1)
    {
        SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
        return ci_true;
    }

    SetVBERerurnStatus(VBEFunctionCallInvalid, pCBiosArguments);

    usModeNum = Get_VESA_MODE(DISP1);
    Get_MODE_INFO(usModeNum, &pModeInfo);

    GetModeColorDepth(usModeNum, pModeInfo, &ucColorDepth);

    if (pCBiosArguments->reg.lh.BL == 0)
    {
        /* set RAMDAC */
        if (pCBiosArguments->reg.lh.BL == 6)
        {
            SetCRReg(0xA8, 0, BIT1);
            CPRINTK(KERN_INFO "SetCRReg(0xA8, 0, BIT1);\n");
        }
        else
        {
            /* if BL == 8 */
            SetCRReg(0xA8, 1, BIT1);
            CPRINTK(KERN_INFO "SetCRReg(0xA8, 1, BIT1);\n");
        }
    }
    else
    {
        if (GetCRReg(0xA8) & BIT1)
            pCBiosArguments->reg.lh.BH = 8;
        else
            pCBiosArguments->reg.lh.BH = 6;
    }
    
    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    return ci_true;
}

/*-------------------------------------------------------------------
;
;       VBE_LoadUnloadPaletteData()
;
;   Input: 
;       pCBiosArguments->AX = 0x4F09
;                        BL = 0x00: Set Palette Data
;                             0x01: Get Palette Data
;                             0x02: Set Secondary Palette Data
;                             0x03: Get Secondary Palette Data
;                             0x80: Set Palette Data during Vertical Retrace
;                        CX = Number of palette registers to update (to a
;                             maximum of 256)
;                        DX = First of the palette registers to update (start)
;                       _EDI = Table of palette values
;   Output:
;       pCBiosArguments->AX = VBE Return Status 
;                        BX = Current number of bits of color per primary 
;
;------------------------------------------------------------------*/
CI_STATUS VBE_LoadUnloadPaletteData (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR   ucStartIndex;
    rdcbool bWaitVSync = rdc_false;
    ULONG   *pulARGBData;
    short   sNumOfData;

    CPRINTK(KERN_INFO " VBE_LoadUnloadPaletteData()\n");

    SetVBERerurnStatus(VBEFunctionCallNotSupported, pCBiosArguments);

    if (pCBiosArguments->reg.lh.BL & ~0x81)
        return ci_true;

    if (pCBiosArguments->reg.x.CX > 256)
        return ci_true;
        
    ucStartIndex = pCBiosArguments->reg.lh.DL;
    bWaitVSync = (pCBiosArguments->reg.lh.BL & 0x80) ? rdc_true : rdc_false;
    pulARGBData = (ULONG*)pCBiosArguments->reg.ex._EDI;
    sNumOfData = pCBiosArguments->reg.x.CX;
    
    if (pCBiosArguments->reg.lh.BL & 0x01)
    {
        /* get RAMDAC data */
        OutPort(DAC_INDEX_READ, ucStartIndex);

        for ( ; sNumOfData > 0; sNumOfData--, pulARGBData++)
        {
            *pulARGBData = 0;
            *pulARGBData = InPort(DAC_DATA);
            *pulARGBData <<= 8;
            *pulARGBData |= InPort(DAC_DATA);
            *pulARGBData <<= 8;
            *pulARGBData |= InPort(DAC_DATA);
        }        
    }
    else
    {
        /* set RAMDAC data */
        OutPort(DAC_INDEX_WRITE, ucStartIndex);
        CPRINTK(KERN_INFO "  OutPort(0x%x, 0x%x);\n", DAC_INDEX_WRITE, ucStartIndex);        

        if (bWaitVSync)
            WaitLong(1);

        for ( ; sNumOfData > 0; sNumOfData--, pulARGBData++)
        {
            OutPort(DAC_DATA, (UCHAR)(*pulARGBData >> 16));
            CPRINTK(KERN_INFO "  OutPort(0x%x, 0x%x);\n", DAC_DATA, (UCHAR)(*pulARGBData >> 16));
            OutPort(DAC_DATA, (UCHAR)(*pulARGBData >> 8));
            CPRINTK(KERN_INFO "  OutPort(0x%x, 0x%x);\n", DAC_DATA, (UCHAR)(*pulARGBData >> 8));
            OutPort(DAC_DATA, (UCHAR)*pulARGBData);
            CPRINTK(KERN_INFO "  OutPort(0x%x, 0x%x);\n", DAC_DATA, (UCHAR)*pulARGBData);
        }        
    }

    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    CPRINTK(KERN_INFO "  VBE_LoadUnloadPaletteData() return\n");
    return ci_true;
}


CI_STATUS OEM_QueryBiosInfo (CBIOS_ARGUMENTS *pCBiosArguments)
{
    USHORT    VBEReturnStatus = VBEFunctionCallFail;

    CPRINTK(KERN_INFO "==Entry OEM_QueryBiosInfo()== \n");

    /* bx[15:0] = version number */

    /*-------------------_EBX PART--------------------;
    ;                                                ;
    ;[31:24] : Branch version number
    ;[23:8]  : Customer Index
    ;[7:0]   : Release version number
    */


    /*-------------------_ECX PART--------------------;
    ;                                                ;
    ; [31:18] : Reserved
    ; [17:16] : DRAM bus width
    ;           00 : 16bit
    ;           01 : 32bit
    ;           10 : 64bit
    ;           11 : reserved
    ; [15:4]  : memory size in 256k unit
    ; [3:0]   : Memory data rate
    ;          000 : DDR333
    ;          001 : DDR400
    ;          010 : DDR533
    ;          011 : DDR667
    ;          100 : DDR800
    ;          xxx : Reserved
    */


    /*-------------------_EDX PART--------------------;
    ;                                                ;
    ;        VGA BIOS Build TIME                     ;
    ;[31:16] : Year
    ;[15: 8] : Month
    ;[ 7: 0] : Day
    */



    /*-------------------SI PART--------------------;
    ;                                               ;
    ; SI = supported device
    */
    pCBiosArguments->reg.x.SI = 0;
    if(bCRTSUPPORT)
    {
        pCBiosArguments->reg.x.SI |= B_CRT;
    }
    if(bLCDSUPPORT)
    {
        pCBiosArguments->reg.x.SI |= B_LCD;
    }
    if(bTVSUPPORT)
    {
        pCBiosArguments->reg.x.SI |= B_TV;
    }
    if(bDVISUPPORT)
    {
        pCBiosArguments->reg.x.SI |= B_DVI;
    }
    
    /*-------------------_EAX PART--------------------;
    ;                                                ;
    */

    VBEReturnStatus = VBEFunctionCallSuccessful;
    SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);

    CPRINTK(KERN_INFO "==Exit OEM_QueryBiosInfo()== \n");

    return ci_true;
}
CI_STATUS OEM_QueryBiosCaps (CBIOS_ARGUMENTS *pCBiosArguments)
{
    /* VBIOS not implemented */

    CPRINTK(KERN_INFO "==Entry OEM_QueryBiosCaps()== \n");
    CPRINTK(KERN_INFO "==Exit OEM_QueryBiosCaps()== \n");

    return ci_true;
}

CI_STATUS OEM_QueryExternalDeviceInfo (CBIOS_ARGUMENTS *pCBiosArguments)
{
    CPRINTK(KERN_INFO "==Entry OEM_QueryExternalDeviceInfo()== \n");

    pCBiosArguments->reg.lh.BL = ReadScratch(IDX_SCRATCH_20);
    pCBiosArguments->reg.ex._EBX <<= 16;

    pCBiosArguments->reg.lh.BH = ReadScratch(IDX_SCRATCH_21);

    pCBiosArguments->reg.lh.BL = ReadScratch(IDX_SCRATCH_22);

    pCBiosArguments->reg.ex._ECX = BIT16;

    pCBiosArguments->reg.x.DX = 0xFFFF;

    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);

    CPRINTK(KERN_INFO "==Exit OEM_QueryExternalDeviceInfo()== \n");

    return ci_true;
}

CI_STATUS OEM_QueryDisplayPathInfo (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR ScratchTempData;

    CPRINTK(KERN_INFO "==Entry OEM_QueryDisplayPathInfo()== \n");

    pCBiosArguments->reg.ex._EBX = 0;

    pCBiosArguments->reg.lh.BL |= Get_NEW_DEV_ID(DISP1);

    pCBiosArguments->reg.ex._EBX <<= 2;
    ScratchTempData = GetSRReg(0x58);               /* First Display scaling control */
    if (ScratchTempData & BIT0)
    {
        ScratchTempData &= (BIT2 + BIT1);             /* reserve H and V scaling control bits */
        ScratchTempData >>= 1;
        pCBiosArguments->reg.lh.BL |= ScratchTempData;
    }
    
    pCBiosArguments->reg.ex._EBX <<= 4;
    pCBiosArguments->reg.lh.BL |= Get_DEV_ID(DISP1);

    pCBiosArguments->reg.ex._EBX <<= 7;
    pCBiosArguments->reg.lh.BL |= Get_RRATE_ID(DISP1);
    
    pCBiosArguments->reg.ex._EBX <<= 9;   
    pCBiosArguments->reg.x.BX |= Get_VESA_MODE(DISP1);
    

    pCBiosArguments->reg.ex._ECX = 0;

    pCBiosArguments->reg.lh.CL |= Get_NEW_DEV_ID(DISP1);

    pCBiosArguments->reg.ex._ECX <<= 2;
    ScratchTempData = GetSRReg(0x50);               /* Second Display scaling control */
    if (ScratchTempData & BIT0)
    {
        ScratchTempData &= (BIT2 + BIT1);             /* reserve H and V scaling control bits */
        ScratchTempData >>= 1;
        pCBiosArguments->reg.lh.BL |= ScratchTempData;
    }
    
    pCBiosArguments->reg.ex._ECX <<= 4;
    pCBiosArguments->reg.lh.CL |= Get_DEV_ID(DISP2);

    pCBiosArguments->reg.ex._ECX <<= 7;
    pCBiosArguments->reg.lh.CL |= Get_RRATE_ID(DISP2);
    
    pCBiosArguments->reg.ex._ECX <<= 9;   
    pCBiosArguments->reg.x.CX |= Get_VESA_MODE(DISP2);
    
    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    return ci_true;
}

CI_STATUS OEM_QueryDeviceConnectStatus (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR *pucPCIDataStruct = (UCHAR*)PCIDataStruct;
    
    CPRINTK(KERN_INFO "==Entry OEM_QueryDeviceConnectStatus()== \n");

    pCBiosArguments->reg.x.BX = 0;
    
    if (*(USHORT*)(pucPCIDataStruct + OFF_DID) == 0x2010)
    {
        if (GetSRReg(0x3c) & BIT0)
        {
            pCBiosArguments->reg.x.BX |= B_CRT;   
        }
    }
    else
    {
        /* Detect Monitor From _EDID */
    }
    
    if (bLCDSUPPORT)
    {
        pCBiosArguments->reg.x.BX |= B_LCD;   
    }

    if (bDVISUPPORT)
    {
        if (*(USHORT*)(((UCHAR*)PCIDataStruct) + OFF_DID) == 0x2010)
        {
            if (GetSRReg(0x3c) & BIT1)
            {
                pCBiosArguments->reg.x.BX |= B_DVI;   
            }
        }
        else
        {
            /* Query DVI Connect Status */
        }
    }

    if (bTVSUPPORT)
    {
        /* TV DAC Sense */
    }
    
    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    return ci_true;
}

CI_STATUS OEM_QuerySupportedMode (CBIOS_ARGUMENTS *pCBiosArguments)
{
    int VESATableIndex = 0, VESATableSIZE = sizeof(VESATable)/sizeof(MODE_INFO);
    int RRateTableIndex = 0, RRateTableSize;
    int ModeNumIndex;
    USHORT ModeNum, SerialNumber;
    
    SerialNumber = pCBiosArguments->reg.x.CX;

    //CPRINTK(KERN_INFO "==Entry Query Support Mode serial no. = %u == \n", SerialNumber);
    
    for (VESATableIndex = 0; VESATableIndex < VESATableSIZE; VESATableIndex++)
    {
    
        RRateTableSize = VESATable[VESATableIndex].RRTableCount;
        
        for (ModeNumIndex = 0; ModeNumIndex < 3; ModeNumIndex++)
        {
            switch (ModeNumIndex)
            {
                case 0:
                    ModeNum = VESATable[VESATableIndex].Mode_ID_8bpp;
                    break;
                case 1:
                    ModeNum = VESATable[VESATableIndex].Mode_ID_16bpp;
                    break;
                case 2:
                    ModeNum = VESATable[VESATableIndex].Mode_ID_32bpp;
                    break;
            }
            
            for (RRateTableIndex = 0; RRateTableIndex < RRateTableSize; RRateTableIndex++)
            {
                if ( !(VESATable[VESATableIndex].pRRTable[RRateTableIndex].Attribute & DISABLE) )
                {
                    if (SerialNumber == 0)
                    {
                        // BX = VESA mode number
                        pCBiosArguments->reg.x.BX = ModeNum;
                        
                        // CL = Color depth
                        GetModeColorDepth(ModeNum, &VESATable[VESATableIndex], &pCBiosArguments->reg.lh.CL);
                        
                        // CH = Refresh rate index
                        pCBiosArguments->reg.lh.CH = VESATable[VESATableIndex].pRRTable[RRateTableIndex].RRate_ID;
                        
                        // EDX = mode resolution
                        pCBiosArguments->reg.ex._EDX = VESATable[VESATableIndex].V_Size << 16 | VESATable[VESATableIndex].H_Size;
                        
                        SetVBERerurnStatus (VBEFunctionCallSuccessful, pCBiosArguments);

                        return ci_true;
                    }
                    else
                    {
                        SerialNumber--;
                    }
                }
            }
        }
    }

    CPRINTK(KERN_INFO "==Query Support Mode Fail == \n");
    SetVBERerurnStatus (VBEFunctionCallFail, pCBiosArguments);
    return ci_true;
    
}


ULONG Get_LCD_Panel_Size(void)
{
    ULONG dwLCDPanelSize = 0;
    UCHAR  ucHigh,ucLow;
    ucLow = ReadScratch(IDX_LCD_V_SIZE);
    ucHigh= ReadScratch(IDX_LCD_V_SIZE_OVERFLOW);
    dwLCDPanelSize = ((ucHigh << 8) | ucLow) << 16;
    ucLow = ReadScratch(IDX_LCD_H_SIZE);
    ucHigh= ReadScratch(IDX_LCD_H_SIZE_OVERFLOW);
    dwLCDPanelSize |= ((ucHigh << 8) | ucLow);
    return dwLCDPanelSize;
}


CI_STATUS OEM_QueryLCDPanelSizeMode (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR ucInData = pCBiosArguments->reg.lh.CL;
    CI_STATUS ret = ci_false;

    CPRINTK(KERN_INFO "==Entry OEM_QueryLCDPanelSizeMode == \n");
    
    if(ucInData < 3)
    {
        if(ucInData == 2)       // 32bit mode number
        {
            pCBiosArguments->reg.x.BX = LCDTable[0].Mode_ID_32bpp;
            pCBiosArguments->reg.lh.CL = 32;
        }
        else if(ucInData == 1)  // 16bit mode number
        {
            pCBiosArguments->reg.x.BX = LCDTable[0].Mode_ID_16bpp;
            pCBiosArguments->reg.lh.CL = 16;
        }
        else                    // 8-bit mode number
        {
            pCBiosArguments->reg.x.BX = LCDTable[0].Mode_ID_8bpp;
            pCBiosArguments->reg.lh.CL = 8;
        }
        pCBiosArguments->reg.lh.CH  = LCDTable[0].pPanelTable.Timing.RRate_ID;
        pCBiosArguments->reg.ex._EDX = Get_LCD_Panel_Size();
        SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
        ret = ci_true;
    }
    else
    {
        SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);        
        ret = ci_false;
        CPRINTK(KERN_INFO "==Fail OEM_QueryLCDPanelSizeMode == \n");
        
    }
    
    return ret;
}


CI_STATUS OEM_QueryLCDPWMLevel(CBIOS_ARGUMENTS *pCBiosArguments)
{
    CPRINTK(KERN_INFO "==Entry OEM_QueryLCDPWMLevel()== \n");

    SetVBERerurnStatus (VBEFunctionCallFail, pCBiosArguments);
    
    if (!bLCDSUPPORT)
        return ci_true;

    if ((GetSRReg(0x30)&0x03) == 0x03 )
        pCBiosArguments->reg.lh.BL = GetSRReg(0x30);
    else
        pCBiosArguments->reg.lh.BL = 0;
        
    SetVBERerurnStatus (VBEFunctionCallSuccessful, pCBiosArguments);
    
    return ci_true;
}

CI_STATUS OEM_SetActive_DisplayDevice (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR bDeviceIndex1 = Get_DEV_ID(DISP1);
    UCHAR bDeviceIndex2 = Get_DEV_ID(DISP2);
    UCHAR bNewDeviceIndex1 = pCBiosArguments->reg.lh.CL & 0x0F;
    UCHAR bNewDeviceIndex2 = (pCBiosArguments->reg.lh.CL >> 4) & 0x0F;
    
    CPRINTK(KERN_INFO "==Entry OEM_SetActive_DisplayDevice()== \n");

    /* check if new device is available */
    if ((!CheckForNewDeviceAvailable(bNewDeviceIndex1)&& (bNewDeviceIndex1!=0)) || (!CheckForNewDeviceAvailable(bNewDeviceIndex2)&& (bNewDeviceIndex2!=0)))
    {
        SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);

        CPRINTK(KERN_INFO "==Exit1 OEM_SetActive_DisplayDevice() return 0x%x== \n", VBEFunctionCallFail);

        return ci_true;
    }
    
    if (bDeviceIndex1 != bNewDeviceIndex1)
    {
        if (bNewDeviceIndex1 == 0)
        {
            DisableDisplayPathAndDevice(DISP1);
            Set_DEV_ID(bNewDeviceIndex1, DISP1);
        }
        Set_NEW_DEV_ID(bNewDeviceIndex1, DISP1);
    }

    if (bDeviceIndex2 != bNewDeviceIndex2)
    {
        if (bNewDeviceIndex2 == 0)
        {
            DisableDisplayPathAndDevice(DISP2);
            Set_DEV_ID(bNewDeviceIndex2, DISP2);
        }
        Set_NEW_DEV_ID(bNewDeviceIndex2, DISP2);
    }

    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);

    CPRINTK(KERN_INFO "==Exit2 OEM_SetActive_DisplayDevice() return 0x%x== \n", VBEFunctionCallSuccessful);

    return ci_true;
}

CI_STATUS OEM_SetVESAModeForDisplay2 (CBIOS_Extension *pCBIOSExtension)
{
    USHORT    wModeNum = pCBIOSExtension->CBiosArguments.reg.x.CX & 0x01FF;
    USHORT    wPitch = 0;
    MODE_INFO   *pModeInfo = NULL;
    UCHAR    bColorDepth = 0;
    UCHAR    bCurDeviceID, bNewDeviceID;

    CPRINTK(KERN_INFO "==Entry OEM_SetVESAModeForDisplay2()== \n");

    if (wModeNum < 0x100)
    {
        SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);

        CPRINTK(KERN_INFO "==Exit1 OEM_SetVESAModeForDisplay2() return 0x%x== \n", VBEFunctionCallFail);

        return ci_true;
    }
    
    bCurDeviceID = Get_DEV_ID(DISP2);
    bNewDeviceID = Get_NEW_DEV_ID(DISP2);

    /* check if mode is supported no matter which device is preferred */
    if(!Get_MODE_INFO(wModeNum, &pModeInfo))
    {
        SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);

        CPRINTK(KERN_INFO "==Exit2 OEM_SetVESAModeForDisplay2() return 0x%x== \n", VBEFunctionCallFail);

        return ci_true;
    }
    /* update mode no */
    Set_VESA_MODE(wModeNum, DISP2);
    
    /* cut data */
    SequencerOff(DISP2);

    /* disable scaler */
    TurnOffScaler(DISP2);

    if (bCurDeviceID != bNewDeviceID)
    {
        /* control power sequence off */
        ControlPwrSeqOff(bCurDeviceID);

        /* turn off TX if necessary */

        /* turn off digital port */
        TurnOffDigitalPort(bCurDeviceID);

        /* update scratch IDX_IGA2_DEV_ID */
        Set_DEV_ID(bNewDeviceID, DISP2);
    }
    
    /* load Display2 VESA Mode init registers??*/
    
    /* load timing on display2 */
    LoadTiming(pCBIOSExtension, DISP2, wModeNum);

    /* set pitch */
    GetModePitch(wModeNum, &wPitch);
    SetPitch(DISP2, wPitch);

    /* set color depth */
    Get_MODE_INFO(wModeNum, &pModeInfo);
    GetModeColorDepth(wModeNum, pModeInfo, &bColorDepth);
    SetColorDepth(DISP2, bColorDepth);

    /* load font */

    /* load LUT */

    /* clear FB */
    if(!(pCBIOSExtension->CBiosArguments.reg.x.CX & BIT15))
    {
        ClearFrameBuffer(DISP2,(ULONG*)(pCBIOSExtension->VideoVirtualAddress),pModeInfo,bColorDepth);
    }

    /* set FIFO */
    SetFIFO(DISP2);

    /* config digital port */
    ConfigDigitalPort(DISP2);

    TurnOnDigitalPort(bNewDeviceID);

    /* Turu on TX */

    /* turn on power sequence if necessary */
    ControlPwrSeqOn(bNewDeviceID);
    
    SequencerOn(DISP2);
    
    SetVBERerurnStatus(VBEFunctionCallSuccessful, &pCBIOSExtension->CBiosArguments);
    
    CPRINTK(KERN_INFO "==Exit3 OEM_SetVESAModeForDisplay2() return 0x%x== \n", VBEFunctionCallSuccessful);

    return ci_true;
}

CI_STATUS OEM_SetDevicePowerState (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR display1DeviceID, display2DeviceID, TargetDevice, DMPSState;
    USHORT VBEReturnStatus = VBEFunctionCallFail;
    
    CPRINTK(KERN_INFO "==Entry OEM_SetDevicePowerState()== \n");

    TargetDevice = pCBiosArguments->reg.lh.CL & 0x0F;
    DMPSState = pCBiosArguments->reg.lh.DL & (BIT1+BIT0);
    display1DeviceID = Get_DEV_ID(DISP1);
    display2DeviceID = Get_DEV_ID(DISP2);

    if (display1DeviceID == TargetDevice)
    {
        SetDPMS(DMPSState, DISP1);
        // Condition with Display 1 device index
        switch(display1DeviceID)
        {
        //if LCD Index
        case LCD_ID:
            // if Power off state
                // DeviceStandBy               1
                // DeviceSuspend               2
                // DeviceOFF                   3
            if(DMPSState)
                PowerSequenceOff();
            else
                // DeviceON                    0
                PowerSequenceOn();
            break;
        //if TV Index
        case TV_ID:
            // Set display power management state
                // Calling function SetTVDACPower
                // In: display power management state
                //   Control: TV DAC power
                    // Focus  : all DAC(2 DACs) on/off
                    // SAA7105: Check connector(3 DACs) on/off
            //SetTVDACPower(DMPSState);
            break;
        //if HDMI/DVI Index
        case DVI_ID:
        case HDMI_ID:
            // We only turn on/off digital pad
            // if Power off state
                // DeviceStandBy               1
                // DeviceSuspend               2
                // DeviceOFF                   3
            if(DMPSState)
                TurnOffDigitalPort(DISP1);
            else
                // DeviceON                    0
                TurnOnDigitalPort(DISP1);
            //SetTMDSTxPW(DMPSState);        // control TMDX Tx power
            break;
        default:
            break;
        }
        VBEReturnStatus = VBEFunctionCallSuccessful;
    }
    else if (display2DeviceID == TargetDevice)
    {
        SetDPMS(DMPSState, DISP2);
        // Condition with Display 1 device index
        switch(display1DeviceID)
        {
        //if LCD Index
        case LCD_ID:
            // if Power off state
                // DeviceStandBy               1
                // DeviceSuspend               2
                // DeviceOFF                   3
            if(DMPSState)
                PowerSequenceOff();
            else
                // DeviceON                    0
                PowerSequenceOn();
            break;
        //if TV Index
        case TV_ID:
            // Set display power management state
                // Calling function SetTVDACPower
                // In: display power management state
                //   Control: TV DAC power
                    // Focus  : all DAC(2 DACs) on/off
                    // SAA7105: Check connector(3 DACs) on/off
            //SetTVDACPower(DMPSState);
            break;
        //if HDMI/DVI Index
        case DVI_ID:
        case HDMI_ID:
            // We only turn on/off digital pad
            // if Power off state
                // DeviceStandBy               1
                // DeviceSuspend               2
                // DeviceOFF                   3
            if(DMPSState)
                TurnOffDigitalPort(DISP2);
            else
                // DeviceON                    0
                TurnOnDigitalPort(DISP2);
            //SetTMDSTxPW(DMPSState);        // control TMDX Tx power
            break;
        default:
            break;
        }
        VBEReturnStatus = VBEFunctionCallSuccessful;
    }

    SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
    
    CPRINTK(KERN_INFO "==Exit OEM_SetDevicePowerState() return 0x%x== \n", VBEFunctionCallSuccessful);

    return ci_true;
}

CI_STATUS OEM_SetRefreshRate (CBIOS_ARGUMENTS *pCBiosArguments)
{
    UCHAR bRRateID, bDisplayPath;
    bRRateID = pCBiosArguments->reg.lh.CL & 0x7F;
    
    CPRINTK(KERN_INFO "==Entry OEM_SetRefreshRate()== \n");

    if ( pCBiosArguments->reg.x.BX == SetDisplay1RefreshRate)
        bDisplayPath = DISP1;
    else
        bDisplayPath = DISP2;

    Set_RRATE_ID(bRRateID, bDisplayPath);

    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    
    CPRINTK(KERN_INFO "==Exit OEM_SetRefreshRate() return 0x%x== \n", VBEFunctionCallSuccessful);

    return ci_true;
}

CI_STATUS OEM_SetLCDPWMLevel (CBIOS_ARGUMENTS *pCBiosArguments)
{
    SetSRReg(0x2F,7,0xFF);
    SetSRReg(0x30,pCBiosArguments->reg.lh.CL,0xFF);            
    return ci_true;
}

CI_STATUS OEM_SetHDMIType (CBIOS_ARGUMENTS *pCBiosArguments)
{
    return ci_true;
}
CI_STATUS OEM_SetHDMIOutputSignal (CBIOS_ARGUMENTS *pCBiosArguments)
{
    return ci_true;
}

void* SearchString(char *pcKeyWord, UCHAR *from)
{
    int i, lenKeyWord;

    lenKeyWord = strlen(pcKeyWord);
    for(i = 0; i < BIOS_ROM_SIZE; i++)
    {
        if ((*pcKeyWord == *(from+i)) && !memcmp(pcKeyWord, from+i, lenKeyWord))
        {
            return from+i;
        }
    }

    return NULL;
}

void ParseTable(char* pcKeyWord, UCHAR *from, UCHAR **pointer)
{
    *pointer = (UCHAR*)SearchString(pcKeyWord, from);
    *pointer += strlen(pcKeyWord);
}


void CBIOSInitLCDTable(UCHAR* pjROMLinearAddr)
{
    USHORT  wVGAROMSIZE=0, wDevAddress=0;
    UCHAR *ucTmpData = (UCHAR*)(LCDTable);
    for(wVGAROMSIZE=0; wVGAROMSIZE<0x8000; wVGAROMSIZE++)
    {
        if(*(pjROMLinearAddr + wVGAROMSIZE)     =='L' &&
           *(pjROMLinearAddr + wVGAROMSIZE + 1) =='C' &&
           *(pjROMLinearAddr + wVGAROMSIZE + 2) =='D' &&
           *(pjROMLinearAddr + wVGAROMSIZE + 3) =='T' &&
           *(pjROMLinearAddr + wVGAROMSIZE + 4) =='B' &&
           *(pjROMLinearAddr + wVGAROMSIZE + 5) =='L')
        {
            break;
        }
    }
    
    if(wVGAROMSIZE!=0x8000)
    {
        wDevAddress = ReadScratch(IDX_LCD1_TABLE_INDEX);
        if(!wDevAddress) //Check this index has been assigned, if no, set vbios default
        {
            wDevAddress = *(pjROMLinearAddr + // Current VBIOS rom address
                                wVGAROMSIZE + // Current Address by search
                                          6 + // character length of LCDTBL
                       5*sizeof(PANEL_INFO) + // 5 LCD mode table
                                          2 + // End length of LCD table (dw 0FFFFh)
                                          5); // character length of "L"C"D"D"S"
        }
        // Update new rom address for assign data
        
        pjROMLinearAddr = (UCHAR*)((unsigned int)(pjROMLinearAddr) +// Current VBIOS rom address
                                                       wVGAROMSIZE +  // Current Address
                                                                 6 +  // character length of LCDTBL
                                (wDevAddress-1)*sizeof(PANEL_INFO));// 5 LCD mode table
        // Assigned Data
        memcpy(ucTmpData, pjROMLinearAddr, sizeof(PANEL_INFO));
        //VBIOS recode Blank Time, CBIOS record Total time, so need to be modified
        LCDTable[0].pPanelTable.Timing.H_Total+=LCDTable[0].H_Size;
        LCDTable[0].pPanelTable.Timing.H_Sync_End+=LCDTable[0].pPanelTable.Timing.H_Sync_Start;
        LCDTable[0].pPanelTable.Timing.V_Total+=LCDTable[0].V_Size;
        LCDTable[0].pPanelTable.Timing.V_Sync_End+=LCDTable[0].pPanelTable.Timing.V_Sync_Start;
    }
}

void CBIOSInitPortConfig(UCHAR* pjROMLinearAddr)
{
    UCHAR i;
    UCHAR *ucTmpData = (UCHAR*)(PortConfig);
    USHORT wVGAROMSIZE = 0;

    //Update Port Config table
    if (pjROMLinearAddr != NULL) //Update by VGA ROM
    {
        for(wVGAROMSIZE=0; wVGAROMSIZE<0x8000; wVGAROMSIZE++)
        {
            if(*(pjROMLinearAddr + wVGAROMSIZE) =='P' &&
               *(pjROMLinearAddr + wVGAROMSIZE + 1) =='C' &&
               *(pjROMLinearAddr + wVGAROMSIZE + 2) =='F' &&
               *(pjROMLinearAddr + wVGAROMSIZE + 3) =='G')
                break;
        }
        if(wVGAROMSIZE==0x8000)
            wVGAROMSIZE &=0;         // find not found
    }
    if(wVGAROMSIZE) //Update by VGA ROM
    {
        pjROMLinearAddr = (UCHAR*)((int)(pjROMLinearAddr) + wVGAROMSIZE + 4); // Point to Port Config structure at VBIOS rom
                                           
        for(i=0;i<(sizeof(PortConfig)/sizeof(PORT_CONFIG));i++)
        {
            if(*(pjROMLinearAddr + i*sizeof(PORT_CONFIG)) == 0xFF)
                break;
        }
        // Assigned Data
        memcpy(ucTmpData, pjROMLinearAddr, i*sizeof(PORT_CONFIG));
    }
}


CI_STATUS OEM_CINT10DataInit (CBIOS_ARGUMENTS *pCBiosArguments)
{
    CPRINTK(KERN_INFO "BIOS virtual = 0x%x\n", (u32)pCBiosArguments->reg.ex._ECX);
    
    //ParseTable("PCFG", (UCHAR*)pCBiosArguments->reg.ex._ECX, (UCHAR**)(&pPortConfig));
    //CPRINTK(KERN_INFO "Port Config = 0x%x\n", (u32)pPortConfig);
    CBIOSInitPortConfig((UCHAR*)pCBiosArguments->reg.ex._ECX);
    CPRINTK(KERN_INFO "Port Config = 0x%x\n", PortConfig[0].DevID);
    CPRINTK(KERN_INFO "Port Config = 0x%x\n", PortConfig[0].Attribute);
    
    //ParseTable("LCDTBL", (UCHAR*)pCBiosArguments->reg.ex._ECX, (UCHAR**)(&pLCDTable));
    CBIOSInitLCDTable((UCHAR*)pCBiosArguments->reg.ex._ECX);
    CPRINTK(KERN_INFO "LCD H size = %u\n", LCDTable[0].H_Size);
    CPRINTK(KERN_INFO "LCD V size = %u\n", LCDTable[0].V_Size);

    ParseTable("PCIR", (UCHAR*)pCBiosArguments->reg.ex._ECX, (UCHAR**)(&PCIDataStruct));
    CPRINTK(KERN_INFO "PCI Data Struct = 0x%x\n", (u32)PCIDataStruct);

    ParseTable("D1INIT", (UCHAR*)pCBiosArguments->reg.ex._ECX, (UCHAR**)(&Display1VESAModeInitRegs));
    CPRINTK(KERN_INFO "Display1 VESA Mode Init Regs = 0x%x\n", (u32)Display1VESAModeInitRegs);

    SetDeviceSupport();
    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    return ci_true;
}

CI_STATUS CInt10(CBIOS_Extension *pCBIOSExtension)
{
    CI_STATUS CInt10_Status = ci_false;

    /*
    CPRINTK(KERN_INFO "==Enter CInt10(_EAX = 0x%lx, _EBX = 0x%lx, _ECX = 0x%lx, _EDX = 0x%lx, _ESI = 0x%lx, _EDI = 0x%lx)==\n",
                   pCBIOSExtension->CBiosArguments.reg.ex._EAX, pCBIOSExtension->CBiosArguments.reg.ex._EBX,
                   pCBIOSExtension->CBiosArguments.reg.ex._ECX, pCBIOSExtension->CBiosArguments.reg.ex._EDX,
                   pCBIOSExtension->CBiosArguments.reg.ex._ESI, pCBIOSExtension->CBiosArguments.reg.ex._EDI);
    */
    /* Fill related IO address */
    Relocate_IOAddress = pCBIOSExtension->IOAddress;

    switch(pCBIOSExtension->CBiosArguments.reg.x.AX)
    {
        case VBESetMode: /* 4F02 */
            CInt10_Status = VBE_SetMode(pCBIOSExtension);
            break;

        case VBESetGetScanLineLength: /* 4F06 */
            CInt10_Status = VBE_SetGetScanLineLength(&pCBIOSExtension->CBiosArguments);
            break;

        case VBESetGetDACPaletteFormat: /* 4F08 */
            CInt10_Status = VBE_SetGetDACPaletteFormat(&pCBIOSExtension->CBiosArguments);
            break;

        case VBELoadUnloadPaletteData: /* 4F09 */
            CInt10_Status = VBE_LoadUnloadPaletteData(&pCBIOSExtension->CBiosArguments);
            break;

            
        case OEMFunction:
            switch(pCBIOSExtension->CBiosArguments.reg.x.BX)
            {
                case QueryBiosInfo:             /* 0000 */
                    CInt10_Status = OEM_QueryBiosInfo(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryBiosCaps:             /* 0001 */
                    CInt10_Status = OEM_QueryBiosCaps(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryExternalDeviceInfo:   /* 0100 */
                    CInt10_Status = OEM_QueryExternalDeviceInfo(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryDisplayPathInfo:      /* 0200 */
                    CInt10_Status = OEM_QueryDisplayPathInfo(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryDeviceConnectStatus:  /* 0201 */
                    CInt10_Status = OEM_QueryDeviceConnectStatus(&pCBIOSExtension->CBiosArguments);
                    break;
                case QuerySupportedMode:        /* 0202 */
                    CInt10_Status = OEM_QuerySupportedMode(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryLCDPanelSizeMode:        /* 0203 */
                    CInt10_Status = OEM_QueryLCDPanelSizeMode(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryLCDPWMLevel:          /* 0301 */
                    CInt10_Status = OEM_QueryLCDPWMLevel(&pCBIOSExtension->CBiosArguments);
                    break;
                case QueryTVConfiguration:
                    break;
                case QueryTV2Configuration:
                    break;
                case QueryHDTVConfiguration:
                    break;
                case QueryHDTV2Configuration:
                    break;
                case QueryHDMIConfiguration:
                    break;
                case QueryHDMI2Configuration:
                    break;
                case QueryDisplay2Pitch:
                case GetDisplay2MaxPitch:
                    CInt10_Status = VBE_SetGetScanLineLength(&pCBIOSExtension->CBiosArguments);
                    break;

                case SetActiveDisplayDevice:    /* 8200 */
                    CInt10_Status = OEM_SetActive_DisplayDevice(&pCBIOSExtension->CBiosArguments);
                    break;
                case SetVESAModeForDisplay2:
                    CInt10_Status = OEM_SetVESAModeForDisplay2(pCBIOSExtension);
                    break;
                case SetDevicePowerState:       /* 8203 */
                    CInt10_Status = OEM_SetDevicePowerState(&pCBIOSExtension->CBiosArguments);
                    break;
                case SetDisplay1RefreshRate:    /* 8301 */
                case SetDisplay2RefreshRate:    /* 8381 */
                    CInt10_Status = OEM_SetRefreshRate(&pCBIOSExtension->CBiosArguments);
                    break;
                case SetLCDPWMLevel:            /* 8302 */
                    CInt10_Status = OEM_SetLCDPWMLevel(&pCBIOSExtension->CBiosArguments);
                    break;
                case SetTVType:
                    break;
                case SetTV2Type:
                    break;
                case SetTVConnectType:
                    break;
                case SetTV2ConnectType:
                    break;
                case SetHDTVConnectType:
                    break;
                case SetHDTV2ConnectType:
                    break;
                case SetHDMIType:
                    break;
                case SetHDMI2Type:
                    break;
                case SetHDMIOutputSignal:
                    break;
                case SetHDMI2OutputSignal:
                    break;
                case SetDisplay2PitchInPixels:
                case SetDisplay2PitchInBytes:
                    CInt10_Status = VBE_SetGetScanLineLength(&pCBIOSExtension->CBiosArguments);
                    break;   
                case CINT10DataInit:
                    CInt10_Status = OEM_CINT10DataInit(&pCBIOSExtension->CBiosArguments);
                    break;
                default:
                    pCBIOSExtension->CBiosArguments.reg.x.AX = 0x014F;
                    break;
            }
            break;

        default:
            break;
    }

    /*
    CPRINTK(KERN_INFO "==Exit CInt10(_EAX = 0x%lx, _EBX = 0x%lx, _ECX = 0x%lx, _EDX = 0x%lx, _ESI = 0x%lx, _EDI = 0x%lx)== \n",
                   pCBIOSExtension->CBiosArguments.reg.ex._EAX, pCBIOSExtension->CBiosArguments.reg.ex._EBX,
                   pCBIOSExtension->CBiosArguments.reg.ex._ECX, pCBIOSExtension->CBiosArguments.reg.ex._EDX,
                   pCBIOSExtension->CBiosArguments.reg.ex._ESI, pCBIOSExtension->CBiosArguments.reg.ex._EDI);
    */
    return CInt10_Status;
} /* end CInt10() */

