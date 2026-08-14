
#include <linux/string.h>
#include <asm/io.h>
#include "typedef.h"
#include "CInt10.h"
#include "CInt10FunProto.h"
#include "CInt10Tbl.h"
#define I2C_ERROR 0
#define I2C_OK 1
#define I2CWriteCMD 0
#define I2CReadCMD 1
USHORT Relocate_IOAddress;
__inline__ void OutPort(UCHAR Index, UCHAR Value) {
  outb(Value, Relocate_IOAddress + Index);
  return;
}
__inline__ UCHAR InPort(UCHAR Index) {
  UCHAR bInVal = 0x0;
  bInVal = inb(Relocate_IOAddress + Index);
  return bInVal;
}
void CBIOSI2CWriteClock(UCHAR I2CPort, UCHAR data) {
  ULONG i;
  UCHAR ucMaskData = 1, ucTmpData;
  if (data)
    ucMaskData &= 0;
  for (i = 0; i < 0x1000; i++) {
    SetCRReg(I2CPort, ucMaskData, 0x1);
    ucTmpData = GetCRReg(I2CPort) & 0x01;
    if (ucMaskData == ucTmpData)
      break;
  }
}
void CBIOSI2CWrite(UCHAR I2CPort, UCHAR data) {
  ULONG i;
  UCHAR ucMaskData = 1, ucTmpData;
  if (data)
    ucMaskData &= 0;
  for (i = 0; i < 0x1000; i++) {
    SetCRReg(I2CPort, ucMaskData, 0x1);
    ucTmpData = GetCRReg(I2CPort) & 0x01;
    if (ucMaskData == ucTmpData)
      break;
  }
}
void CBIOSI2CDelay(UCHAR I2CPort) {
  UCHAR i, jtemp;
  for (i = 0; i < 100; i++)
    jtemp = GetCRReg(I2CPort);
}
void CBIOSI2CWriteData(UCHAR I2CPort, UCHAR data) {
  ULONG i;
  UCHAR ucMaskData = 0x4, ucTmpData;
  if (data)
    ucMaskData &= 0;
  for (i = 0; i < 0x1000; i++) {
    SetCRReg(I2CPort, ucMaskData, 0x4);
    ucTmpData = GetCRReg(I2CPort) & 0x04;
    if (ucMaskData == ucTmpData)
      break;
  }
}
void CBIOSI2CStart(UCHAR I2CPort) {
  CBIOSI2CWriteClock(I2CPort, 0x00);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteData(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteClock(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteData(I2CPort, 0x00);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteClock(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
}
void CBIOSSendI2CDataByte(UCHAR I2CPort, UCHAR Data) {
  char i;
  for (i = 7; i >= 0; i--) {
    CBIOSI2CWriteClock(I2CPort, 0x00);
    CBIOSI2CDelay(I2CPort);
    if ((Data >> i) & 0x1)
      CBIOSI2CWriteData(I2CPort, 0x1);
    else
      CBIOSI2CWriteData(I2CPort, 0x0);
    CBIOSI2CDelay(I2CPort);
    CBIOSI2CWriteClock(I2CPort, 0x01);
    CBIOSI2CDelay(I2CPort);
  }
}
UCHAR CBIOSCheckACK(UCHAR I2CPort) {
  CBIOSI2CWriteClock(I2CPort, 0x00);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteData(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteClock(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  return ((GetCRReg(I2CPort) & 0x20) ? 0 : 1);
}
UCHAR CBIOSReceiveI2CDataByte(UCHAR I2CPort, UCHAR I2CSlave) {
  UCHAR jData = 0, jTempData;
  char i;
  u32 j;
  for (i = 7; i >= 0; i--) {
    CBIOSI2CWriteClock(I2CPort, 0x00);
    CBIOSI2CDelay(I2CPort);
    CBIOSI2CWriteData(I2CPort, 0x01);
    CBIOSI2CDelay(I2CPort);
    CBIOSI2CWriteClock(I2CPort, 0x01);
    CBIOSI2CDelay(I2CPort);
    for (j = 0; j < 0x1000; j++) {
      if (((GetCRReg(I2CPort) & 0x10) >> 4))
        break;
    }
    jTempData = (GetCRReg(I2CPort) & 0x20) >> 5;
    jData |= ((jTempData & 0x01) << i);
    CBIOSI2CWriteClock(I2CPort, 0x01);
    CBIOSI2CDelay(I2CPort);
  }
  return (jData);
}
void CBIOSSendNACK(UCHAR I2CPort) {
  CBIOSI2CWriteClock(I2CPort, 0x00);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteData(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteClock(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
}
void CBIOSI2CStop(UCHAR I2CPort) {
  CBIOSI2CWriteClock(I2CPort, 0x00);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteData(I2CPort, 0x00);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteClock(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteData(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
  CBIOSI2CWriteClock(I2CPort, 0x01);
  CBIOSI2CDelay(I2CPort);
}
UCHAR CBIOSReadI2C(UCHAR I2CPort, UCHAR I2CSlave, UCHAR RegIdx,
                   UCHAR *RegData) {
  CBIOSI2CStart(I2CPort);
  CBIOSSendI2CDataByte(I2CPort, I2CSlave);
  if (!CBIOSCheckACK(I2CPort)) {
    return CBIOSI2C_ERROR;
  }
  CBIOSSendI2CDataByte(I2CPort, RegIdx);
  if (!CBIOSCheckACK(I2CPort)) {
    return CBIOSI2C_ERROR;
  }
  CBIOSI2CStart(I2CPort);
  CBIOSSendI2CDataByte(I2CPort, I2CSlave + 1);
  if (!CBIOSCheckACK(I2CPort)) {
    return CBIOSI2C_ERROR;
  }
  *RegData = CBIOSReceiveI2CDataByte(I2CPort, I2CSlave);
  CBIOSSendNACK(I2CPort);
  CBIOSI2CStop(I2CPort);
  return CBIOSI2C_OK;
}
UCHAR CBIOSWriteI2C(UCHAR I2CPort, UCHAR I2CSlave, UCHAR RegIdx,
                    UCHAR RegData) {
  CBIOSI2CStart(I2CPort);
  CBIOSSendI2CDataByte(I2CPort, I2CSlave);
  if (!CBIOSCheckACK(I2CPort)) {
    return CBIOSI2C_ERROR;
  }
  CBIOSSendI2CDataByte(I2CPort, RegIdx);
  if (!CBIOSCheckACK(I2CPort)) {
    return CBIOSI2C_ERROR;
  }
  CBIOSSendI2CDataByte(I2CPort, RegData);
  if (!CBIOSCheckACK(I2CPort)) {
    return CBIOSI2C_ERROR;
  }
  CBIOSSendNACK(I2CPort);
  CBIOSI2CStop(I2CPort);
  return CBIOSI2C_OK;
}
void SetDPAReg(UCHAR ucDPADelay, UCHAR ucDeviceID) {
  UCHAR bDigitalDevice = GetDevicePort(ucDeviceID);
  if (bDigitalDevice & DVP1) {
    SetSRReg(0x21, ucDPADelay, 0x07);
  } else
    SetSRReg(0x21, ucDPADelay, 0x38);
}
void SetDrivingReg(UCHAR ucDrivingStatus) {
  SetSRReg(SR4A, ucDrivingStatus, BIT0 + BIT1);
}
void SetGPIOResetReg(UCHAR bGPIOMask) {
  UCHAR ucTmpData;
  u32 i;
  CPRINTK(KERN_INFO "==Set GPIO Reset ==\n");
  SetCRReg(0xDA, bGPIOMask, bGPIOMask);
  SetCRReg(0xDB, 0, bGPIOMask);
  for (i = 0; i < 300000; i++)
    ucTmpData = GetCRReg(0);
  SetCRReg(0xDB, bGPIOMask, bGPIOMask);
}
void SetTMDSDPAReg(u32 dwPixelClock, UCHAR ucDeviceID) {
  UCHAR ucI2CPort, ucAddr, i = 0;
  CBIOSGetDeviceI2CInformation(ucDeviceID, &ucI2CPort, &ucAddr);
  CPRINTK(KERN_INFO "== Set TMDS DPA Reg ==\n");
  CPRINTK(KERN_INFO "== DevID = 0x%x, I2C Port = 0x%x, I2C Addr = 0x%x ==\n",
          ucDeviceID, ucI2CPort, ucAddr);
  if ((TMDS_ID_EP932M == Get_TMDS_TX_ID()) ||
      (TMDS_ID_EP952 == Get_TMDS_TX_ID())) {
    SetGPIOResetReg(GPIO2);
    for (i = 0; i < (sizeof(TMDS_EP932M) / sizeof(DVPDPA_TABLE)); i++) {
      if (dwPixelClock < TMDS_EP932M[i].Clock) {
        i--;
        break;
      }
    }
    if (i > 0) {
      SetDrivingReg(DrivingData);
    } else {
      SetDrivingReg(0);
    }
    if (TMDS_ID_EP932M == Get_TMDS_TX_ID()) {
      SetDPAReg(TMDS_EP932M[i].VGAValue, ucDeviceID);
      CBIOSWriteI2C(ucI2CPort, ucAddr, TMDS_EP932M[i].TX_Index,
                    TMDS_EP932M[i].TX_Data);
    }
  }
  if (TMDS_ID_EP952 == Get_TMDS_TX_ID()) {
    SetDPAReg(0, ucDeviceID);
  }
}
void SetVBERerurnStatus(USHORT VBEReturnStatus,
                        CBIOS_ARGUMENTS *pCBiosArguments) {
  pCBiosArguments->reg.x.AX = VBEReturnStatus;
}
void SetTimingRegs(UCHAR ucDisplayPath, MODE_INFO *pModeInfo,
                   RRATE_TABLE *pRRateTable) {
  USHORT Attribute = pRRateTable->Attribute;
  UCHAR ucDeviceID = Get_DEV_ID(ucDisplayPath);
  UCHAR ucDevicePort = GetDevicePort(ucDeviceID);
  CPRINTK(KERN_INFO "==Enter SetTimingRegs()==\n");
  SetHTotal(ucDisplayPath, pRRateTable->H_Total);
  SetHBlankingEnd(ucDisplayPath, (Attribute & HB) ? pRRateTable->H_Total - 8
                                                  : pRRateTable->H_Total);
  SetHDisplayEnd(ucDisplayPath, pModeInfo->H_Size);
  SetHBlankingStart(ucDisplayPath, (Attribute & HB) ? pModeInfo->H_Size + 8
                                                    : pModeInfo->H_Size);
  SetHSyncStart(ucDisplayPath, pRRateTable->H_Sync_Start);
  SetHSyncEnd(ucDisplayPath, pRRateTable->H_Sync_End);
  SetVTotal(ucDisplayPath, pRRateTable->V_Total);
  SetVBlankingEnd(ucDisplayPath, (Attribute & VB) ? pRRateTable->V_Total - 8
                                                  : pRRateTable->V_Total);
  SetVDisplayEnd(ucDisplayPath, pModeInfo->V_Size);
  SetVBlankingStart(ucDisplayPath, (Attribute & VB) ? pModeInfo->V_Size + 8
                                                    : pModeInfo->V_Size);
  SetVSyncStart(ucDisplayPath, pRRateTable->V_Sync_Start);
  SetVSyncEnd(ucDisplayPath, pRRateTable->V_Sync_End);
  SetPixelClock(ucDisplayPath, pRRateTable->Clock);
  if (ucDeviceID == DVI_ID || ucDeviceID == HDMI_ID)
    SetTMDSDPAReg(pRRateTable->Clock, ucDeviceID);
  SetPolarity(ucDevicePort, pRRateTable->Attribute);
  CPRINTK(KERN_INFO "==Exit SetTimingRegs()==\n");
}
void SetHTotal(UCHAR DisplayPath, USHORT Value) {
  Value -= 40;
  if (DisplayPath == DISP1) {
    WriteRegToHW(HTotal1, Value);
  } else {
    WriteRegToHW(HTotal2, Value);
  }
  return;
}
void SetHDisplayEnd(UCHAR DisplayPath, USHORT Value) {
  Value -= 8;
  if (DisplayPath == DISP1) {
    WriteRegToHW(HDispEnd1, Value);
  } else {
    WriteRegToHW(HDispEnd2, Value);
  }
  return;
}
void SetHBlankingStart(UCHAR DisplayPath, USHORT Value) {
  Value -= 8;
  if (DisplayPath == DISP1) {
    WriteRegToHW(HBnkSt1, Value);
  } else {
    WriteRegToHW(HBnkSt2, Value);
  }
  return;
}
void SetHBlankingEnd(UCHAR DisplayPath, USHORT Value) {
  Value -= 8;
  if (DisplayPath == DISP1) {
    WriteRegToHW(HBnkEnd1, Value);
  } else {
    WriteRegToHW(HBnkEnd2, Value);
  }
  return;
}
void SetHSyncStart(UCHAR DisplayPath, USHORT Value) {
  Value -= 0;
  if (DisplayPath == DISP1) {
    WriteRegToHW(HSyncSt1, Value);
  } else {
    WriteRegToHW(HSyncSt2, Value);
  }
  return;
}
void SetHSyncEnd(UCHAR DisplayPath, USHORT Value) {
  Value -= 0;
  if (DisplayPath == DISP1) {
    WriteRegToHW(HSyncEnd1, Value);
  } else {
    WriteRegToHW(HSyncEnd2, Value);
  }
  return;
}
void SetVTotal(UCHAR DisplayPath, USHORT Value) {
  Value -= 2;
  if (DisplayPath == DISP1) {
    WriteRegToHW(VTotal1, Value);
  } else {
    WriteRegToHW(VTotal2, Value);
  }
  return;
}
void SetVDisplayEnd(UCHAR DisplayPath, USHORT Value) {
  Value -= 1;
  if (DisplayPath == DISP1) {
    WriteRegToHW(VDispEnd1, Value);
  } else {
    WriteRegToHW(VDispEnd2, Value);
  }
  return;
}
void SetVBlankingStart(UCHAR DisplayPath, USHORT Value) {
  Value -= 1;
  if (DisplayPath == DISP1) {
    WriteRegToHW(VBnkSt1, Value);
  } else {
    WriteRegToHW(VBnkSt2, Value);
  }
  return;
}
void SetVBlankingEnd(UCHAR DisplayPath, USHORT Value) {
  Value -= 1;
  if (DisplayPath == DISP1) {
    WriteRegToHW(VBnkEnd1, Value);
  } else {
    WriteRegToHW(VBnkEnd2, Value);
  }
  return;
}
void SetVSyncStart(UCHAR DisplayPath, USHORT Value) {
  Value -= 1;
  if (DisplayPath == DISP1) {
    WriteRegToHW(VSyncSt1, Value);
  } else {
    WriteRegToHW(VSyncSt2, Value);
  }
  return;
}
void SetVSyncEnd(UCHAR DisplayPath, USHORT Value) {
  Value -= 1;
  if (DisplayPath == DISP1) {
    WriteRegToHW(VSyncEnd1, Value);
  } else {
    WriteRegToHW(VSyncEnd2, Value);
  }
  return;
}
void SetPixelClock(UCHAR bDisplayPath, ULONG dwClock) {
  UCHAR *pucPCIDataStruct = (UCHAR *)PCIDataStruct;
  PLL_Info PLLInfo;
  UCHAR bPLLDiv = 0;
  if (dwClock < 25000)
    bPLLDiv |= 2;
  dwClock <<= bPLLDiv;
  if ((*(USHORT *)(pucPCIDataStruct + OFF_DID) == 0x2013) ||
      (*(USHORT *)(pucPCIDataStruct + OFF_DID) == 0x2014) ||
      (*(USHORT *)(pucPCIDataStruct + OFF_DID) == 0x2015)) {
    PLLInfo = ClockToPLLF4002A(dwClock);
    SetF4002APLLReg(bDisplayPath, PLLInfo, bPLLDiv);
  } else {
    PLLInfo = ClockToPLLF9003A(dwClock);
    SetF9003APLLReg(bDisplayPath, PLLInfo, bPLLDiv);
  }
}
PLL_Info ClockToPLLF9003A(ULONG Clock) {
  ULONG MSCount, NSCount, RSCount, FCKVCO, FCKOUT;
  ULONG NearestClock = MAX_SUPPORT_CLOCK;
  PLL_Info PLLInfo = {0};
  for (MSCount = 3; MSCount < 6; MSCount++) {
    for (NSCount = 1; NSCount < 256; NSCount++) {
      FCKVCO = PLLReferenceClock * NSCount / MSCount;
      if ((MaxFCKVCO9003A >= FCKVCO) && (FCKVCO >= MinFCKVCO9003A)) {
        for (RSCount = 1; RSCount < 6; RSCount++) {
          FCKOUT = FCKVCO >> RSCount;
          if (Difference(FCKOUT, Clock) < Difference(NearestClock, Clock)) {
            NearestClock = FCKOUT;
            if (MSCount == 3)
              PLLInfo.MS = 0x00;
            if (MSCount == 4)
              PLLInfo.MS = BIT3;
            if (MSCount == 5)
              PLLInfo.MS = BIT4 + BIT3;
            PLLInfo.NS = (UCHAR)NSCount;
            PLLInfo.RS = (UCHAR)RSCount - 1;
          }
        }
      }
    }
  }
  return PLLInfo;
}
PLL_Info ClockToPLLF4002A(ULONG Clock) {
  ULONG MSCount, NSCount, RSCount, FCKVCO, FCKOUT;
  ULONG dwDiff = Clock * 5 / 1000;
  PLL_Info PLLInfo = {0, 0, 0};
  UCHAR bFound = 0;
  for (MSCount = 1; MSCount <= 7; MSCount++) {
    for (NSCount = 1; NSCount <= 255; NSCount++) {
      FCKVCO = PLLReferenceClock * NSCount / MSCount;
      if ((MaxFCKVCO4002A >= FCKVCO) && (FCKVCO >= MinFCKVCO4002A) &&
          (bFound == 0)) {
        for (RSCount = 0; RSCount <= 7; RSCount++) {
          FCKOUT = FCKVCO >> RSCount;
          if ((Difference(FCKOUT, Clock) <= dwDiff) && (bFound == 0)) {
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
  PLLInfo.MS <<= 3;
  return PLLInfo;
}
void SetF9003APLLReg(UCHAR DisplayPath, PLL_Info PLLInfo, UCHAR bPLLDiv) {
  UCHAR RetValue;
  if (DisplayPath == DISP1) {
    SetCRReg(0xC1, PLLInfo.MS, BIT4 + BIT3);
    SetCRReg(0xC0, PLLInfo.NS, 0xFF);
    SetCRReg(0xCF, PLLInfo.RS, BIT2 + BIT1 + BIT0);
  } else {
    SetCRReg(0xBF, PLLInfo.MS, BIT4 + BIT3);
    SetCRReg(0xBE, PLLInfo.NS, 0xFF);
    SetCRReg(0xCE, PLLInfo.RS, BIT2 + BIT1 + BIT0);
  }
  RetValue = GetCRReg(0xBB);
  SetCRReg(0xBB, RetValue, 0xFF);
}
void WaitIODelay(UCHAR bWaitCount) {
  UCHAR bData = 0;
  while (bWaitCount) {
    bData = GetCRReg(0x00);
    bWaitCount--;
  }
}
void SetF4002APLLReg(UCHAR DisplayPath, PLL_Info PLLInfo, UCHAR bPLLDiv) {
  if (DisplayPath == DISP1) {
    SetCRReg(0xC1, PLLInfo.MS, BIT5 + BIT4 + BIT3);
    SetCRReg(0xC0, PLLInfo.NS, 0xFF);
    SetCRReg(0xCF, PLLInfo.RS, BIT2 + BIT1 + BIT0);
    if (bPLLDiv == 0x2) {
      SetCRReg(0xBB, BIT0, 0xFC);
    } else {
      SetCRReg(0xBB, 0x0, 0xFC);
    }
  } else {
    SetCRReg(0xBF, PLLInfo.MS, BIT5 + BIT4 + BIT3);
    SetCRReg(0xBE, PLLInfo.NS, 0xFF);
    SetCRReg(0xCE, PLLInfo.RS, BIT2 + BIT1 + BIT0);
    if (bPLLDiv == 0x2) {
      SetCRReg(0xBB, BIT2, 0xF3);
    } else {
      SetCRReg(0xBB, 0x0, 0xF3);
    }
  }
  WaitIODelay(10);
}
void SetPolarity(UCHAR DevicePort, UCHAR Value) {
  Value ^= BIT2 + BIT1;
  switch (DevicePort) {
  case CRT_PORT:
    OutPort(MISC_WRITE, ((Value << 5) & 0xC0) | (InPort(MISC_READ) & 0x3F));
    break;
  case DVP1:
  case DVP12:
    SetSRReg(0x20, Value >> 1, BIT1 + BIT0);
    break;
  case DVP2:
    SetSRReg(0x20, Value << 2, BIT4 + BIT3);
    break;
  }
}
void SetFIFO(UCHAR DisplayPath) {
  if (DisplayPath == DISP1) {
    SetCRReg(0xA7, 0x5F, 0xFF);
    SetCRReg(0xA6, 0x3F, 0xFF);
  } else if (DisplayPath == DISP2) {
    SetCRReg(0x35, 0x3F, 0xFF);
    SetCRReg(0x34, 0x3F, 0xFF);
  }
}
void SetPitch(UCHAR DisplayPath, USHORT Value) {
  Value += 7;
  Value >>= 3;
  if (DisplayPath == DISP1) {
    WriteRegToHW(Pitch1, Value);
  } else {
    WriteRegToHW(Pitch2, Value);
  }
  return;
}
USHORT GetPitch(UCHAR DisplayPath) {
  USHORT wPitch;
  if (DisplayPath == DISP1) {
    wPitch = ReadRegFromHW(Pitch1);
  } else {
    wPitch = ReadRegFromHW(Pitch2);
  }
  wPitch <<= 3;
  return wPitch;
}
USHORT GetVDisplayEnd(UCHAR DisplayPath) {
  USHORT wDisplayEnd = 0x0;
  if (DisplayPath == DISP1) {
    wDisplayEnd = ReadRegFromHW(VDispEnd1);
  } else {
    wDisplayEnd = ReadRegFromHW(VDispEnd2);
  }
  wDisplayEnd += 1;
  return wDisplayEnd;
}
void SetColorDepth(UCHAR DisplayPath, UCHAR Value) {
  UCHAR bSetBit = 0x0;
  switch (Value) {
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
  if (DisplayPath == DISP1) {
    SetCRReg(0xA3, bSetBit, 0x0F);
  } else {
    if (Value == 8)
      return;
    SetCRReg(0x33, bSetBit, 0x0F);
  }
}
void ConfigDigitalPort(UCHAR bDisplayPath) {
  UCHAR bDeviceIndex;
  UCHAR bRegValue;
  bDeviceIndex = Get_DEV_ID(bDisplayPath);
  if (bDisplayPath == DISP1) {
    bRegValue = 0x3;
  } else {
    bRegValue = 0x4;
  }
  if (GetDevicePortConfig(bDeviceIndex)) {
    UCHAR PortID = 0;
    PortID = GetDevicePort(bDeviceIndex);
    switch (PortID) {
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
  } else
    CPRINTK(KERN_INFO "Fail Config Digital Port!!!!!\n");
}
void UnLockTiming(UCHAR DisplayPath) {
  if (DisplayPath == DISP1)
    SetSRReg(0x65, 0, 0xFF);
  else
    SetSRReg(0x68, 0, 0xFF);
}
void LockTiming(UCHAR DisplayPath) {
  if (DisplayPath == DISP1)
    SetSRReg(0x65, 0xFF, 0xFF);
  else
    SetSRReg(0x68, 0xFF, 0xFF);
}
void LoadTiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath,
                USHORT wModeNum) {
  UCHAR bDeviceIndex = Get_DEV_ID(bDisplayPath);
  UnLockTiming(bDisplayPath);
  switch (bDeviceIndex) {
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
void LoadVESATiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath,
                    USHORT wModeNum) {
  UCHAR bR_Rate_value = 0x0;
  MODE_INFO *pModeInfo = NULL;
  RRATE_TABLE *pRRateTable = NULL;
  CPRINTK(KERN_INFO "==Enter LoadVESATiming()==\n");
  bR_Rate_value = Get_RRATE_ID(bDisplayPath);
  if (GetModePointerFromVESATable(wModeNum, bR_Rate_value, &pModeInfo,
                                  &pRRateTable)) {
    SetTimingRegs(bDisplayPath, pModeInfo, pRRateTable);
  } else {
    CPRINTK(KERN_INFO "Mode not found!!\n");
  }
  pCBIOSExtension->wScrTimingWidth = pModeInfo->H_Size;
  pCBIOSExtension->wScrTimingHeight = pModeInfo->V_Size;
}
CI_STATUS GetModePointerFromHDMITable(USHORT ModeNum, UCHAR RRIndex,
                                      MODE_INFO **ppModeInfo,
                                      RRATE_TABLE **ppRRateTable) {
  RRATE_TABLE *pRRateTable_temp = NULL;
  MODE_INFO *pModeInfo_temp = NULL;
  CPRINTK(KERN_INFO "Get ModePointer From HDMI Table\n");
  if (!Get_MODE_INFO_From_HDMI_Table(ModeNum, &pModeInfo_temp)) {
    CPRINTK(KERN_INFO "Fail Get ModePointer From HDMI Table\n");
    return ci_false;
  } else {
    pRRateTable_temp = pModeInfo_temp->pRRTable;
    do {
      if (pRRateTable_temp->RRate_ID == RRIndex) {
        (*ppRRateTable) = pRRateTable_temp;
        (*ppModeInfo) = pModeInfo_temp;
        return ci_true;
      } else {
        pRRateTable_temp++;
      }
    } while (pRRateTable_temp != NULL);
  }
  CPRINTK(KERN_INFO "Fail Get ModePointer From HDMI Table\n");
  return ci_false;
}
CI_STATUS bHDMIUnscan(UCHAR ucHDMIType) {
  USHORT wHSize, wVSize;
  switch (ucHDMIType) {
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
  if (wHSize > HDMITable[ucHDMIType].H_Size ||
      wVSize > HDMITable[ucHDMIType].V_Size)
    return ci_true;
  else
    return ci_false;
}
void SetDisplay1UpScalingFactor(MODE_INFO *pModeInfo, MODE_INFO *pPanelInfo) {
  USHORT wScalingVector = 0;
  UCHAR ucScalingCTLReg = (GetSRReg(0x58) & 0xF8);
  if ((pModeInfo->H_Size < pPanelInfo->H_Size) ||
      (pModeInfo->V_Size < pPanelInfo->V_Size)) {
    SetSRReg(0x4B, (UCHAR)(pModeInfo->H_Size - 1), 0xFF);
    SetSRReg(0x4C, (UCHAR)(pModeInfo->H_Size >> 8), 0x0F);
    if ((pModeInfo->H_Size < pPanelInfo->H_Size)) {
      wScalingVector =
          (USHORT)(((u32)(pModeInfo->H_Size << 12)) / pPanelInfo->H_Size);
      SetSRReg(0x59, (UCHAR)wScalingVector, 0xFF);
      SetSRReg(0x5B, (UCHAR)(wScalingVector >> 8), 0x0F);
      ucScalingCTLReg |= BIT2;
    }
    if ((pModeInfo->V_Size < pPanelInfo->V_Size)) {
      wScalingVector =
          (USHORT)(((u32)(pModeInfo->V_Size << 11)) / pPanelInfo->V_Size);
      SetSRReg(0x5A, (UCHAR)wScalingVector, 0xFF);
      SetSRReg(0x5B, (UCHAR)(wScalingVector >> 4), 0x70);
      ucScalingCTLReg |= BIT1;
    }
    if (ucScalingCTLReg & 0x6)
      ucScalingCTLReg |= BIT0;
    SetSRReg(0x58, ucScalingCTLReg, 0xFF);
  }
}
void SetDisplay2UpScalingFactor(MODE_INFO *pModeInfo, MODE_INFO *pPanelInfo) {
  USHORT wScalingVector = 0;
  UCHAR ucScalingCTLReg = (GetSRReg(0x50) & 0xF8);
  if ((pModeInfo->H_Size < pPanelInfo->H_Size) ||
      (pModeInfo->V_Size < pPanelInfo->V_Size)) {
    SetSRReg(0x4D, (UCHAR)(pModeInfo->H_Size - 1), 0xFF);
    SetSRReg(0x4E, (UCHAR)(pModeInfo->H_Size >> 8), 0x0F);
    if ((pModeInfo->H_Size < pPanelInfo->H_Size)) {
      wScalingVector =
          (USHORT)(((u32)(pModeInfo->H_Size << 12)) / pPanelInfo->H_Size);
      SetSRReg(0x51, (UCHAR)wScalingVector, 0xFF);
      SetSRReg(0x53, (UCHAR)(wScalingVector >> 8), 0x0F);
      ucScalingCTLReg |= BIT2;
    }
    if ((pModeInfo->V_Size < pPanelInfo->V_Size)) {
      wScalingVector =
          (USHORT)(((u32)(pModeInfo->V_Size << 11)) / pPanelInfo->V_Size);
      SetSRReg(0x52, (UCHAR)wScalingVector, 0xFF);
      SetSRReg(0x53, (UCHAR)(wScalingVector >> 4), 0x70);
      ucScalingCTLReg |= BIT1;
    }
    if (ucScalingCTLReg & 0x6)
      ucScalingCTLReg |= BIT0;
    SetSRReg(0x50, ucScalingCTLReg, 0xFF);
  }
}
void LoadHDMITiming(CBIOS_Extension *pCBIOSExtension, UCHAR DisplayPath,
                    USHORT ModeNum) {
  UCHAR bR_Rate_value = 0x0, bType = 0;
  MODE_INFO *pModeInfo = NULL, *pMode = NULL;
  RRATE_TABLE *pRRateTable = NULL;
  if (DisplayPath == DISP1) {
    bR_Rate_value = Get_RRATE_ID(DISP1);
  } else {
    bR_Rate_value = Get_RRATE_ID(DISP2);
  }
  bType = Get_HDMI_TYPE();
  if (GetModePointerFromHDMITable(HDMITable[bType].Mode_ID_32bpp, bR_Rate_value,
                                  &pModeInfo, &pRRateTable)) {
    if (bHDMIUnscan(bType)) {
      SetTimingCentering(DisplayPath, pModeInfo, pRRateTable);
      CPRINTK(KERN_INFO "HDMI: Runs Unscan mode \n");
    } else
      SetTimingRegs(DisplayPath, pModeInfo, pRRateTable);
    if (Get_MODE_INFO_From_VESA_Table(ModeNum, &pMode)) {
      if (DisplayPath == DISP1)
        SetDisplay1UpScalingFactor(pMode, pModeInfo);
      else
        SetDisplay2UpScalingFactor(pMode, pModeInfo);
    } else
      CPRINTK(KERN_INFO "HDMI: Get VESA mode error \n");
  } else
    CPRINTK(KERN_INFO "HDMI: Get native mode error \n");
  pCBIOSExtension->wScrTimingWidth = pModeInfo->H_Size;
  pCBIOSExtension->wScrTimingHeight = pModeInfo->V_Size;
  return;
}
void LoadLCDTiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath,
                   USHORT wModeNum) {
  MODE_INFO ModeInfo;
  MODE_INFO *pMode = NULL;
  ModeInfo.H_Size = LCDTable[0].H_Size;
  ModeInfo.V_Size = LCDTable[0].V_Size;
  CPRINTK(KERN_INFO "==Entry Load LCD Timing()==\n");
  SetTimingRegs(bDisplayPath, &ModeInfo, &(LCDTable[0].pPanelTable.Timing));
  if ((!Get_MODE_INFO_From_LCD_Table(wModeNum, &pMode)) &&
      Get_MODE_INFO_From_VESA_Table(wModeNum, &pMode)) {
    if (bDisplayPath == DISP1)
      SetDisplay1UpScalingFactor(pMode, &ModeInfo);
    else
      SetDisplay2UpScalingFactor(pMode, &ModeInfo);
  }
  pCBIOSExtension->wScrTimingWidth = ModeInfo.H_Size;
  pCBIOSExtension->wScrTimingHeight = ModeInfo.V_Size;
  CPRINTK(KERN_INFO "==Exit Load LCD Timing()==\n");
}
void SetTimingCentering(UCHAR DisplayPath, MODE_INFO *pModeInfo,
                        RRATE_TABLE *pRRateTable) {
  USHORT wHDMITypeHSize = 1280, wHDMITypeVSize = 720;
  USHORT wHDiff = 0, wVDiff = 0;
  UCHAR ucDeviceID = Get_DEV_ID(DisplayPath);
  UCHAR ucDevPort = GetDevicePort(ucDeviceID);
  CPRINTK(KERN_INFO "==Enter Set Timing Centering()==\n");
  if (ucDeviceID == HDMI_ID) {
    if (Get_HDMI_TYPE() == HDMI1080P) {
      wHDMITypeHSize = 1920;
      wHDMITypeVSize = 1080;
    }
    wHDiff = (wHDMITypeHSize - pModeInfo->H_Size) >> 1;
    wVDiff = (wHDMITypeVSize - pModeInfo->V_Size) >> 1;
    SetHTotal(DisplayPath, pRRateTable->H_Total);
    SetHBlankingEnd(DisplayPath, pRRateTable->H_Total - wHDiff);
    SetHDisplayEnd(DisplayPath, pModeInfo->H_Size);
    SetHBlankingStart(DisplayPath, pModeInfo->H_Size + wHDiff);
    SetHSyncStart(DisplayPath, pRRateTable->H_Sync_Start - wHDiff);
    SetHSyncEnd(DisplayPath, pRRateTable->H_Sync_End - wHDiff);
    SetVTotal(DisplayPath, pRRateTable->V_Total);
    SetVBlankingEnd(DisplayPath, pRRateTable->V_Total - wVDiff);
    SetVDisplayEnd(DisplayPath, pModeInfo->V_Size);
    SetVBlankingStart(DisplayPath, pModeInfo->V_Size + wVDiff);
    SetVSyncStart(DisplayPath, pRRateTable->V_Sync_Start - wVDiff);
    SetVSyncEnd(DisplayPath, pRRateTable->V_Sync_End - wVDiff);
    SetPixelClock(DisplayPath, pRRateTable->Clock);
    if (ucDeviceID == DVI_ID || ucDeviceID == HDMI_ID)
      SetTMDSDPAReg(pRRateTable->Clock, ucDeviceID);
    SetPolarity(ucDevPort, pRRateTable->Attribute);
  }
}
CI_STATUS isLCDFitMode(UCHAR bDeviceIndex, USHORT wModeNum) {
  MODE_INFO *pModeInfo;
  if (Get_MODE_INFO_From_LCD_Table(wModeNum, &pModeInfo)) {
    if ((wModeNum == pModeInfo->Mode_ID_8bpp) ||
        (wModeNum == pModeInfo->Mode_ID_16bpp) ||
        (wModeNum == pModeInfo->Mode_ID_32bpp)) {
      return ci_true;
    } else {
      return ci_false;
    }
  } else {
    return ci_false;
  }
}
CI_STATUS GetModePointerFromVESATable(USHORT wModeNum, UCHAR ucRRIndex,
                                      MODE_INFO **ppModeInfo,
                                      RRATE_TABLE **ppRRateTable) {
  RRATE_TABLE *pRRateTable_temp = NULL;
  MODE_INFO *pModeInfo_temp = NULL;
  CPRINTK(KERN_INFO "==Enter GetModePointerFromCESATable()==\n");
  if (!Get_MODE_INFO_From_VESA_Table(wModeNum, &pModeInfo_temp)) {
    return ci_false;
  } else {
    pRRateTable_temp = pModeInfo_temp->pRRTable;
    do {
      if (pRRateTable_temp->RRate_ID == ucRRIndex) {
        (*ppRRateTable) = pRRateTable_temp;
        (*ppModeInfo) = pModeInfo_temp;
        return ci_true;
      } else {
        pRRateTable_temp++;
      }
    } while (pRRateTable_temp != NULL);
  }
  CPRINTK(KERN_INFO "==Get ModePointer From VESA Table Fail ==\n");
  return ci_false;
}
CI_STATUS Get_MODE_INFO(USHORT wModeNum, MODE_INFO **ppModeInfo) {
  CI_STATUS ret = ci_false;
  if (Get_MODE_INFO_From_VESA_Table(wModeNum, ppModeInfo)) {
    ret = ci_true;
  } else if (isLCDFitMode(LCD_ID, wModeNum)) {
    Get_MODE_INFO_From_LCD_Table(wModeNum, ppModeInfo);
    ret = ci_true;
  } else if (Get_MODE_INFO_From_HDMI_Table(wModeNum, ppModeInfo)) {
    ret = ci_true;
  } else {
    CPRINTK(KERN_INFO "==Get Mode Info Fail ==\n");
    ret = ci_false;
  }
  return ret;
}
CI_STATUS Get_MODE_INFO_From_HDMI_Table(USHORT wModeNum,
                                        MODE_INFO **ppModeInfo) {
  MODE_INFO *pModeTemp = HDMITable;
  CI_STATUS bCheck = ci_false;
  do {
    if (((pModeTemp->Mode_ID_8bpp) == wModeNum) ||
        ((pModeTemp->Mode_ID_16bpp) == wModeNum) ||
        ((pModeTemp->Mode_ID_32bpp) == wModeNum)) {
      bCheck = ci_true;
      (*ppModeInfo) = pModeTemp;
    }
    pModeTemp++;
  } while ((pModeTemp->pRRTable) != NULL);
  return bCheck;
}
CI_STATUS Get_MODE_INFO_From_LCD_Table(USHORT wModeNum,
                                       MODE_INFO **ppModeInfo) {
  *ppModeInfo = (MODE_INFO *)LCDTable;
  if ((((*ppModeInfo)->Mode_ID_8bpp) == wModeNum) ||
      (((*ppModeInfo)->Mode_ID_16bpp) == wModeNum) ||
      (((*ppModeInfo)->Mode_ID_32bpp) == wModeNum))
    return ci_true;
  else
    return ci_false;
}
CI_STATUS Get_MODE_INFO_From_VESA_Table(USHORT wModeNum,
                                        MODE_INFO **ppModeInfo) {
  MODE_INFO *pModeTemp = VESATable;
  CI_STATUS bCheck = ci_false;
  do {
    if (((pModeTemp->Mode_ID_8bpp) == wModeNum) ||
        ((pModeTemp->Mode_ID_16bpp) == wModeNum) ||
        ((pModeTemp->Mode_ID_32bpp) == wModeNum)) {
      bCheck = ci_true;
      (*ppModeInfo) = pModeTemp;
    }
    pModeTemp++;
  } while ((pModeTemp->pRRTable) != NULL);
  return bCheck;
}
CI_STATUS GetModeColorDepth(USHORT wModeNum, MODE_INFO *pModeInfo,
                            UCHAR *pucColorDepth) {
  if (pModeInfo->Mode_ID_8bpp == wModeNum) {
    *pucColorDepth = 8;
    return ci_true;
  } else if (pModeInfo->Mode_ID_16bpp == wModeNum) {
    *pucColorDepth = 16;
    return ci_true;
  } else if (pModeInfo->Mode_ID_32bpp == wModeNum) {
    *pucColorDepth = 32;
    return ci_true;
  } else {
    *pucColorDepth = 0;
    CPRINTK(KERN_INFO "==Exit4 GetModeColorDepth()== *pucColorDepth = %d\n",
            *pucColorDepth);
    return ci_false;
  }
}
CI_STATUS GetModePitch(USHORT ModeNum, USHORT *pPitch) {
  MODE_INFO *pModeInfo = NULL;
  UCHAR ucColorDepth = 0;
  if (!Get_MODE_INFO(ModeNum, &pModeInfo)) {
    return ci_false;
  } else {
    if (!GetModeColorDepth(ModeNum, pModeInfo, &ucColorDepth)) {
      return ci_false;
    } else {
      ucColorDepth = ucColorDepth >> 4;
      *pPitch = ((pModeInfo->H_Size << ucColorDepth) + 0x7) & 0xFFF8;
    }
  }
  return ci_true;
}
USHORT ReadRegFromHW(REG_OP *pRegOp) {
  USHORT wValue = 0x0;
  UCHAR btemp = 0x0, bMasktemp = 0x0;
  while ((pRegOp->RegGroup) != NR) {
    if (pRegOp->RegGroup == CR) {
      OutPort(COLOR_CRTC_INDEX, (pRegOp->RegIndex));
      btemp = (UCHAR)InPort(COLOR_CRTC_DATA);
    } else {
      OutPort(SEQ_INDEX, (pRegOp->RegIndex));
      btemp = (UCHAR)InPort(SEQ_DATA);
    }
    bMasktemp = (pRegOp->RegMask);
    btemp &= bMasktemp;
    while (!(bMasktemp & BIT0)) {
      bMasktemp = bMasktemp >> 1;
      btemp = btemp >> 1;
    }
    wValue |= (((USHORT)btemp) << (pRegOp->RegShiftBit));
    pRegOp++;
  }
  return wValue;
}
void WriteRegToHW(REG_OP *pRegOp, USHORT value) {
  UCHAR btemp, btemp1;
  UCHAR bCount;
  UCHAR bMasktemp;
  while ((pRegOp->RegGroup) != NR) {
    btemp = 0x0;
    btemp1 = 0x0;
    bCount = 0x0;
    bMasktemp = 0x0;
    bMasktemp = (pRegOp->RegMask);
    while (!(bMasktemp & BIT0)) {
      bMasktemp = bMasktemp >> 1;
      bCount++;
    }
    btemp = value >> (pRegOp->RegShiftBit);
    btemp &= (bMasktemp);
    if (!(pRegOp->RegMask & BIT0)) {
      btemp = btemp << bCount;
    }
    if (pRegOp->RegGroup == CR) {
      OutPort(COLOR_CRTC_INDEX, (pRegOp->RegIndex));
      btemp1 = (UCHAR)InPort(COLOR_CRTC_DATA);
      btemp1 &= ~(pRegOp->RegMask);
      btemp1 |= btemp;
      OutPort(COLOR_CRTC_DATA, btemp1);
    } else {
      OutPort(SEQ_INDEX, (pRegOp->RegIndex));
      btemp1 = (UCHAR)InPort(SEQ_DATA);
      btemp1 &= ~(pRegOp->RegMask);
      btemp1 |= btemp;
      OutPort(SEQ_DATA, btemp1);
    }
    pRegOp++;
  }
}
void UnLockCR0ToCR7() { SetCRReg(0x11, 0x00, BIT7); }
void LockCR0ToCR7() { SetCRReg(0x11, 0x80, BIT7); }
CI_STATUS CheckForModeAvailable(USHORT ModeNum) {
  MODE_INFO *pModeInfo = NULL;
  return Get_MODE_INFO_From_VESA_Table(ModeNum, &pModeInfo);
}
CI_STATUS CheckForNewDeviceAvailable(UCHAR bDeviceIndex) {
  CI_STATUS ret = ci_false;
  ret = GetDevicePortConfig(bDeviceIndex);
  return ret;
}
void CBIOSGetDeviceI2CInformation(UCHAR ucDevice, UCHAR *ucI2Cport,
                                  UCHAR *ucI2CAddress) {
  UCHAR i;
  HandleShareConnector(&ucDevice);
  CPRINTK(KERN_INFO "CBios Get Device=0x%x I2C Information\n", ucDevice);
  *ucI2Cport = 0;
  *ucI2CAddress = 0;
  for (i = 0; i < (sizeof(PortConfig) / sizeof(PORT_CONFIG)); i++) {
    if (PortConfig[i].DevID == ucDevice) {
      *ucI2Cport = (UCHAR)(PortConfig[i].TX_I2C_Port);
      *ucI2CAddress = (UCHAR)(PortConfig[i].TX_I2C_Addr >> 8);
      break;
    }
  }
  if (ucDevice == HDMI_ID || ucDevice == DVI_ID) {
    switch (Get_TMDS_TX_ID()) {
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
void ResetLVDSChannelOutPut() { SetSRReg(0x1E, 0, BIT0 + BIT2); }
void DisableLCDDither() { SetSRReg(0x22, 0, BIT0); }
void EnableSWPSByPass() { SetSRReg(0x32, BIT0, BIT0); }
void DisableSWPSByPass() { SetSRReg(0x32, 0, BIT0); }
void GetHDMIVideoCodeID(UCHAR ucHDMIType, UCHAR *ucHDMIVCID) {
  switch (ucHDMIType) {
  case HDMI640:
    *ucHDMIVCID = 1;
    CPRINTK(KERN_INFO "CBIOS : HDMI 480P Type\n");
    break;
  case HDMI720P:
    *ucHDMIVCID = 4;
    CPRINTK(KERN_INFO "CBIOS : HDMI 720P Type\n");
    break;
  case HDMI1080I:
    *ucHDMIVCID = 5;
    break;
  case HDMI480P:
    *ucHDMIVCID = 2;
    break;
  case HDMI1080P:
    *ucHDMIVCID = 16;
    CPRINTK(KERN_INFO "CBIOS : HDMI 1080P Type\n");
    break;
  default:
    *ucHDMIVCID = 16;
    CPRINTK(KERN_INFO
            "VGA HDMI Type Error, Can not find HDMI Video Code ID !!==\n");
    break;
  }
}
void SetEP932MInitReg(UCHAR ucDeviceID) {
  HDMI_I2C_REG *pInitEP932MReg = (HDMI_I2C_REG *)(&EP932M_INIT_Reg);
  UCHAR ucI2CPort, ucAddr;
  CPRINTK(KERN_INFO "== Set EP HDMI Tx series registers ==\n");
  CBIOSGetDeviceI2CInformation(ucDeviceID, &ucI2CPort, &ucAddr);
  if (ucDeviceID == DVI_ID) {
    CBIOSWriteI2C(ucI2CPort, ucAddr, pInitEP932MReg->ucIndex,
                  pInitEP932MReg->ucData);
    pInitEP932MReg =
        (HDMI_I2C_REG *)((int)pInitEP932MReg + sizeof(HDMI_I2C_REG));
    CBIOSWriteI2C(ucI2CPort, ucAddr, pInitEP932MReg->ucIndex,
                  pInitEP932MReg->ucData);
  } else {
    UCHAR RegData = 0;
    UCHAR ucIndex = 0x08;
    do {
      CBIOSWriteI2C(ucI2CPort, ucAddr, pInitEP932MReg->ucIndex,
                    pInitEP932MReg->ucData);
      pInitEP932MReg =
          (HDMI_I2C_REG *)((int)pInitEP932MReg + sizeof(HDMI_I2C_REG));
    } while (pInitEP932MReg->ucIndex != 0xFF);
    CBIOSReadI2C(ucI2CPort, ucAddr, ucIndex, &RegData);
    CPRINTK(KERN_INFO "==Index = 0x%x, Data = 0x%x==\n", ucIndex, RegData);
    if (Get_TMDS_TX_ID() == TMDS_ID_EP952) {
      RegData |= BIT2;
      RegData &= ~(BIT1 | BIT3);
      RegData = CBIOSWriteI2C(ucI2CPort, ucAddr, ucIndex, RegData);
    }
  }
  CPRINTK(KERN_INFO "== Seting EP HDMI Tx Done ==\n");
}
void SetHDMIInfoframe(UCHAR ucHDMIType) {
  UCHAR ucI2CPort, ucAddr, i, ucHDMIVCID;
  UCHAR Temp_Data[15];
  CBIOSGetDeviceI2CInformation(HDMI_ID, &ucI2CPort, &ucAddr);
  GetHDMIVideoCodeID(ucHDMIType, &ucHDMIVCID);
  for (i = 0; i < 15; i++)
    Temp_Data[i] = 0;
  Temp_Data[1] |= 0x00;
  Temp_Data[1] |= 0x10;
  Temp_Data[1] |= 0x00;
  switch (ucHDMIVCID) {
  case 4:
  case 5:
  case 16:
  case 19:
  case 20:
  case 31:
  case 32:
  case 33:
  case 34:
  case 39:
  case 40:
  case 41:
  case 46:
  case 47:
    Temp_Data[2] |= 0x80;
    break;
  default:
    if (ucHDMIVCID < 76)
      Temp_Data[2] |= 0x40;
    else
      Temp_Data[2] |= 0x80;
    break;
  }
  Temp_Data[2] |= 0x08;
  if (ucHDMIVCID < EP932_VDO_Settings_Max)
    Temp_Data[2] |= EP932_VDO_Settings[ucHDMIVCID].AR_PR & 0x30;
  Temp_Data[2] |= 0x0;
  if (ucHDMIVCID < EP932_VDO_Settings_IT_Start)
    Temp_Data[4] |= EP932_VDO_Settings[ucHDMIVCID].VideoCode;
  if (ucHDMIVCID < EP932_VDO_Settings_Max)
    Temp_Data[5] |= (EP932_VDO_Settings[ucHDMIVCID].AR_PR & 0x0C) >> 2;
  Temp_Data[0] = 0x91;
  for (i = 1; i < 6; ++i) {
    Temp_Data[0] += Temp_Data[i];
  }
  Temp_Data[0] = ~(Temp_Data[0] - 1);
  for (i = 0; i < 14; i++)
    CBIOSWriteI2C(ucI2CPort, ucAddr, Addr_EP932M_AVI_Start + i, Temp_Data[i]);
  for (i = 0; i < 15; i++)
    Temp_Data[i] = 0;
  Temp_Data[1] = 0x1;
  Temp_Data[2] = 0xF;
  Temp_Data[4] = 0x0;
  Temp_Data[0] = 0x8F;
  for (i = 1; i < 6; ++i)
    Temp_Data[0] += Temp_Data[i];
  Temp_Data[0] = ~(Temp_Data[0] - 1);
  for (i = 0; i < 6; i++)
    CBIOSWriteI2C(ucI2CPort, ucAddr, Addr_EP932M_ADO_Start + i, Temp_Data[i]);
  CBIOSWriteI2C(ucI2CPort, ucAddr, Addr_EP932M_Fire_All, 0xF8);
}
void DisableTMDSReg() {
  UCHAR ucI2CPort, ucAddr;
  CBIOSGetDeviceI2CInformation(DVI_ID, &ucI2CPort, &ucAddr);
  CPRINTK(KERN_INFO "== Disable TMDS I2CPort=0x%x,I2CAddr=0x%x ==\n", ucI2CPort,
          ucAddr);
  switch (Get_TMDS_TX_ID()) {
  case TMDS_ID_EP932M:
  case TMDS_ID_EP952:
    CPRINTK(KERN_INFO "== EP series HDMI Tx ==\n");
    CBIOSWriteI2C(ucI2CPort, ucAddr, TMDS_Power, 0x34);
    break;
  case NONE:
    CPRINTK(KERN_INFO "== No Set Tx ==\n");
    break;
  default:
    CPRINTK(KERN_INFO "== Unknown Tx Information ==\n");
    break;
  }
}
void EnableTMDSReg(UCHAR ucDeviceID, UCHAR ucHDMIType) {
  UCHAR ucI2CPort, ucAddr;
  CBIOSGetDeviceI2CInformation(ucDeviceID, &ucI2CPort, &ucAddr);
  CPRINTK(KERN_INFO "== Enable TMDS Reg ==\n");
  CPRINTK(KERN_INFO "==DevID=0x%x, I2C Port=0x%x,I2C Addr=0x%x==\n", ucDeviceID,
          ucI2CPort, ucAddr);
  switch (Get_TMDS_TX_ID()) {
  case TMDS_ID_EP932M:
  case TMDS_ID_EP952:
    SetEP932MInitReg(ucDeviceID);
    if (ucDeviceID == HDMI_ID) {
      SetHDMIInfoframe(ucHDMIType);
    }
    break;
  case NONE:
    CPRINTK(KERN_INFO "== No Set Tx ==\n");
    break;
  default:
    CPRINTK(KERN_INFO "== Unknown Tx Information ==\n");
    break;
  }
}
void TurnOffTxEncReg(UCHAR DisplayPath, UCHAR bDigitalDevice) {
  UCHAR ucDeviceID = 0;
  UCHAR bDVP1 = (bDigitalDevice & DVP1);
  ucDeviceID = Get_DEV_ID(DisplayPath);
  switch (ucDeviceID) {
  case LCD_ID:
    if (bDVP1)
      PowerSequenceOff();
    break;
  case HDMI_ID:
  case DVI_ID:
    DisableTMDSReg();
    if (bDVP1)
      DisableSWPSByPass();
    break;
  }
}
void TurnOnTxEncReg(UCHAR DisplayPath, UCHAR bDigitalDevice) {
  UCHAR ucDeviceID = Get_DEV_ID(DisplayPath);
  UCHAR bDVP1 = (bDigitalDevice & DVP1);
  switch (ucDeviceID) {
  case LCD_ID:
    PowerSequenceOn();
    break;
  case HDMI_ID:
  case DVI_ID:
    if (bDVP1) {
      ResetLVDSChannelOutPut();
      DisableLCDDither();
      EnableSWPSByPass();
    }
    EnableTMDSReg(ucDeviceID, Get_HDMI_TYPE());
    break;
  }
}
void TurnOnDigitalPort(UCHAR bDispPath) {
  UCHAR PortID = 0;
  UCHAR DevID = Get_DEV_ID(bDispPath);
  if (DevID) {
    PortID = GetDevicePort(DevID);
    switch (PortID) {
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
void TurnOffDigitalPort(UCHAR bDeviceIndex) {
  UCHAR PortID = 0;
  if (GetDevicePortConfig(bDeviceIndex)) {
    PortID = GetDevicePort(bDeviceIndex);
    switch (PortID) {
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
UCHAR Get_CRT_SYNC() { return ReadScratch(IDX_CRT_PAD_ON); }
void TurnOnCRTMask() { SetSRReg(0x31, BIT4, BIT4); }
void TurnOffCRTMask() { SetSRReg(0x31, 0, BIT4); }
void TurnOnDVP1Mask() { SetSRReg(0x31, 3, 3); }
void TurnOffDVP1Mask() { SetSRReg(0x31, 0, 3); }
void TurnOnDVP2Mask() { SetSRReg(0x31, 0xc, 0xc); }
void TurnOffDVP2Mask() { SetSRReg(0x31, 0, 0xc); }
void TurnOnDVPMask(UCHAR bDigitalDevice) {
  switch (bDigitalDevice) {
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
void TurnOffDVPMask(UCHAR bDigitalDevice) {
  switch (bDigitalDevice) {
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
  if (Get_CRT_SYNC())
    TurnOffCRTMask();
}
UCHAR GetPortConnectPath(UCHAR PortType) {
  UCHAR SR1F, PortMask = 0;
  SR1F = GetSRReg(0x1F);
  SR1F ^= 0x03;
  switch (PortType) {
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
USHORT TransDevIDtoBit(UCHAR DeviceIndex) { return (1 << (DeviceIndex - 1)); }
void TurnOnCRTPad() { SetCRReg(0xA8, 0x00, BIT7); }
void TurnOffCRTPad() { SetCRReg(0xA8, 0x80, BIT7); }
void TurnOnDVP1Pad() { SetCRReg(0xA3, 0x80, BIT7); }
void TurnOffDVP1Pad() { SetCRReg(0xA3, 0x00, BIT7); }
void TurnOnDVP2Pad() { SetCRReg(0xA3, 0x40, BIT6); }
void TurnOffDVP2Pad() { SetCRReg(0xA3, 0x00, BIT6); }
void TurnOnDVP12Pad() {
  TurnOnDVP1Pad();
  TurnOnDVP2Pad();
}
void TurnOffDVP12Pad() {
  TurnOffDVP1Pad();
  TurnOffDVP2Pad();
}
void TurnOffScaler(UCHAR bDisplayPath) {
  if (bDisplayPath == DISP1)
    SetSRReg(0x58, 0, BIT0);
  else
    SetSRReg(0x50, 0, BIT0);
}
void Set12BitDVP() { SetSRReg(0x1E, 0x00, BIT3); }
void Set24BitDVP() { SetSRReg(0x1E, 0x08, BIT3); }
void TurnOnDAC() { SetCRReg(0xDF, 0x00, BIT2); }
void TurnOffDAC() { SetCRReg(0xDF, 0x04, BIT2); }
void SerialLoadTable(REG_PACKAGE *pREG_PACKAGE_Table) {
  REG_PACKAGE *pTemp_Reg = pREG_PACKAGE_Table;
  do {
    switch (pTemp_Reg->RegGroup) {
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
  } while (pTemp_Reg->RegGroup != NR);
}
void LoadDisplay1VESAModeInitRegs() {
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
void VESASetBIOSData(USHORT ModeNum) {}
void DisableDisplayPathAndDevice(UCHAR bDisplayPath) {
  UCHAR bDeviceIndex = Get_DEV_ID(bDisplayPath);
  ControlPwrSeqOff(bDeviceIndex);
  TurnOffDigitalPort(bDeviceIndex);
  SequencerOff(bDisplayPath);
}
void HandleShareConnector(UCHAR *pDeviceIndex) {
  if (*pDeviceIndex == DVI_ID) {
    *pDeviceIndex = HDMI_ID;
  }
}
UCHAR GetDevicePort(UCHAR bDeviceIndex) {
  UCHAR i;
  HandleShareConnector(&bDeviceIndex);
  for (i = 0; i < (sizeof(PortConfig) / sizeof(PORT_CONFIG)); i++) {
    if (PortConfig[i].DevID == bDeviceIndex)
      return PortConfig[i].PortID;
  }
  CPRINTK(KERN_INFO "== Fail Get Devie Port ==\n");
  return 0;
}
CI_STATUS GetSupportDevice(UCHAR bDeviceIndex) {
  UCHAR i = 0;
  CI_STATUS Result = ci_false;
  for (i = 0; i < (sizeof(PortConfig) / sizeof(PORT_CONFIG)); i++) {
    if (PortConfig[i].DevID == bDeviceIndex) {
      if (PortConfig[i].Attribute & Dev_SUPPORT)
        Result = ci_true;
    } else {
      Result = ci_false;
    }
  }
  return Result;
}
CI_STATUS GetDevicePortConfig(UCHAR bDeviceIndex) {
  UCHAR i;
  UCHAR Result = 0;
  CPRINTK(KERN_INFO "==Enter GetDevicePortConfig()==\n");
  HandleShareConnector(&bDeviceIndex);
  for (i = 0; i < (sizeof(PortConfig) / sizeof(PORT_CONFIG)); i++) {
    if (PortConfig[i].DevID == bDeviceIndex) {
      Result = i;
      break;
    } else {
      Result = BIT7;
    }
  }
  if (Result & BIT7) {
    CPRINTK(KERN_INFO "==GetDevicePortConfig() Fail ==\n");
    return ci_false;
  } else {
    return ci_true;
  }
}
void PowerSequenceOn() {
  if (!(GetSRReg(0x11) & BIT0)) {
    SetSRReg(0x32, BIT1, BIT1);
    SetSRReg(0x11, BIT0, BIT0);
    WaitPowerSequenceDone();
  }
}
void PowerSequenceOff() {
  if (GetSRReg(0x11) & BIT0) {
    SetSRReg(0x11, 0, BIT0);
    WaitPowerSequenceDone();
    SetSRReg(0x32, 0, BIT1);
  }
}
void SequencerOn(UCHAR DisplayPath) {
  if (DisplayPath == DISP1)
    SetSRReg(0x01, 0, BIT5);
  else
    SetCRReg(0x33, 0, BIT0);
}
void SequencerOff(UCHAR bDisplayPath) {
  if (bDisplayPath == DISP1) {
    if (!(GetSRReg(0x01) & BIT5)) {
      WaitLong(1);
    }
    SetSRReg(0x01, BIT5, BIT5);
  } else
    SetCRReg(0x33, BIT0, BIT0);
}
void ControlPwrSeqOn(UCHAR bDeviceIndex) {
  if (TransDevIDtoBit(bDeviceIndex) & (B_LCD + B_LCD2)) {
    PowerSequenceOn();
  }
}
void ControlPwrSeqOff(UCHAR bDeviceIndex) {
  UCHAR PortID = 0;
  if (TransDevIDtoBit(bDeviceIndex) & (B_LCD + B_LCD2)) {
    PortID = GetDevicePort(bDeviceIndex);
    if ((PortID == DVP1) || (PortID == DVP12)) {
      PowerSequenceOff();
    }
  }
}
void WaitLong(UCHAR ucWaitVsyncCount) {
  while (ucWaitVsyncCount != 0) {
    while (!(InPort(COLOR_INPUT_STATUS1_READ) & BIT3))
      ;
    while (InPort(COLOR_INPUT_STATUS1_READ) & BIT3)
      ;
    while (!(InPort(COLOR_INPUT_STATUS1_READ) & BIT3))
      ;
    ucWaitVsyncCount--;
  }
}
UCHAR Get_DEV_ID(UCHAR DisplayPath) {
  return ((DisplayPath == DISP1) ? ReadScratch(IDX_IGA1_DEV_ID)
                                 : ReadScratch(IDX_IGA2_DEV_ID));
}
void Set_DEV_ID(UCHAR DeviceID, UCHAR DisplayPath) {
  if (DisplayPath == DISP1)
    WriteScratch(IDX_IGA1_DEV_ID, DeviceID);
  else
    WriteScratch(IDX_IGA2_DEV_ID, DeviceID);
}
UCHAR Get_NEW_DEV_ID(UCHAR DisplayPath) {
  return ((DisplayPath == DISP1) ? ReadScratch(IDX_NEW_IGA1_DEV_ID)
                                 : ReadScratch(IDX_NEW_IGA2_DEV_ID));
}
void Set_NEW_DEV_ID(UCHAR DeviceID, UCHAR DisplayPath) {
  if (DisplayPath == DISP1)
    WriteScratch(IDX_NEW_IGA1_DEV_ID, DeviceID);
  else
    WriteScratch(IDX_NEW_IGA2_DEV_ID, DeviceID);
}
USHORT Get_LCD_H_SIZE() {
  USHORT wValue;
  wValue = (USHORT)ReadScratch(IDX_LCD_H_SIZE_OVERFLOW);
  wValue <<= 8;
  wValue |= (USHORT)ReadScratch(IDX_LCD_H_SIZE);
  return wValue;
}
USHORT Get_LCD_V_SIZE() {
  USHORT wValue;
  wValue = (USHORT)ReadScratch(IDX_LCD_V_SIZE_OVERFLOW);
  wValue <<= 8;
  wValue |= (USHORT)ReadScratch(IDX_LCD_V_SIZE);
  return wValue;
}
ULONG Get_LCD_SIZE() {
  ULONG dwValue;
  dwValue = (ULONG)Get_LCD_V_SIZE();
  dwValue <<= 16;
  dwValue |= (ULONG)Get_LCD_H_SIZE();
  return dwValue;
}
USHORT Get_LCD2_H_SIZE() {
  USHORT wValue;
  wValue = (USHORT)ReadScratch(IDX_LCD2_H_SIZE_OVERFLOW);
  wValue <<= 8;
  wValue |= (USHORT)ReadScratch(IDX_LCD2_H_SIZE);
  return wValue;
}
USHORT Get_LCD2_V_SIZE() {
  USHORT wValue;
  wValue = (USHORT)ReadScratch(IDX_LCD2_V_SIZE_OVERFLOW);
  wValue <<= 8;
  wValue |= (USHORT)ReadScratch(IDX_LCD2_V_SIZE);
  return wValue;
}
ULONG Get_LCD2_SIZE() {
  ULONG dwValue;
  dwValue = (ULONG)Get_LCD2_V_SIZE();
  dwValue <<= 16;
  dwValue |= (ULONG)Get_LCD2_H_SIZE();
  return dwValue;
}
UCHAR Get_RRATE_ID(UCHAR DisplayPath) {
  return ((DisplayPath == DISP1) ? ReadScratch(IDX_IGA1_RRATE_ID)
                                 : ReadScratch(IDX_IGA2_RRATE_ID));
}
void Set_RRATE_ID(UCHAR RRateID, UCHAR DisplayPath) {
  if (DisplayPath == DISP1)
    WriteScratch(IDX_IGA1_RRATE_ID, RRateID);
  else
    WriteScratch(IDX_IGA2_RRATE_ID, RRateID);
}
UCHAR Get_LCD_TABLE_INDEX(void) { return ReadScratch(IDX_LCD1_TABLE_INDEX); }
UCHAR Get_LCD2_TABLE_INDEX(void) { return ReadScratch(IDX_LCD2_TABLE_INDEX); }
void Set_LCD_TABLE_INDEX(UCHAR bLCDIndex) {
  WriteScratch(IDX_LCD1_TABLE_INDEX, bLCDIndex);
}
USHORT Get_VESA_MODE(UCHAR DisplayPath) {
  UCHAR VESAMode, VESAModeOver;
  if (DisplayPath == DISP1) {
    VESAMode = ReadScratch(IDX_IGA1_VESA_MODE);
    VESAModeOver = ReadScratch(IDX_IGA1_VESA_MODE_OVERFLOW);
  } else {
    VESAMode = ReadScratch(IDX_IGA2_VESA_MODE);
    VESAModeOver = ReadScratch(IDX_IGA2_VESA_MODE_OVERFLOW);
  }
  return ((USHORT)VESAModeOver) << 8 | (USHORT)VESAMode;
}
void Set_VESA_MODE(USHORT ModeNum, UCHAR DisplayPath) {
  if (DisplayPath == DISP1) {
    WriteScratch(IDX_IGA1_VESA_MODE, (UCHAR)ModeNum);
    WriteScratch(IDX_IGA1_VESA_MODE_OVERFLOW, (UCHAR)(ModeNum >> 8));
  } else {
    WriteScratch(IDX_IGA2_VESA_MODE, (UCHAR)ModeNum);
    WriteScratch(IDX_IGA2_VESA_MODE_OVERFLOW, (UCHAR)(ModeNum >> 8));
  }
}
UCHAR Get_TMDS_TX_ID() { return ReadScratch(IDX_TMDS1_TX_ID); }
UCHAR Get_HDMI_TYPE() { return ReadScratch(IDX_HDMI1_TYPE); }
void Set_HDMI_TYPE(UCHAR ucHDMIType) {
  WriteScratch(IDX_HDMI1_TYPE, ucHDMIType);
}
UCHAR Get_HDMI_Output_Signal(UCHAR DisplayPath) {
  return ReadScratch(IDX_HDMI1_CONNECTION_TYPE);
}
void Set_HDMI_Output_Signal(UCHAR ucOutputSignal) {
  WriteScratch(IDX_HDMI1_CONNECTION_TYPE, ucOutputSignal);
}
void ResetATTR() {
  InPort(COLOR_INPUT_STATUS1_READ);
  InPort(MONO_INPUT_STATUS1_READ);
}
void EnableATTR() {
  ResetATTR();
  OutPort(ATTR_DATA_WRITE, 0x20);
}
void SetCRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask) {
  UCHAR btemp = 0x0;
  if (bMask != 0xFF) {
    OutPort(COLOR_CRTC_INDEX, bRegIndex);
    btemp = (UCHAR)InPort(COLOR_CRTC_DATA);
    bRegValue &= bMask;
    btemp &= ~(bMask);
    btemp |= bRegValue;
    OutPort(COLOR_CRTC_DATA, btemp);
  } else {
    OutPort(COLOR_CRTC_INDEX, bRegIndex);
    OutPort(COLOR_CRTC_DATA, bRegValue);
  }
  return;
}
UCHAR GetCRReg(UCHAR bRegIndex) {
  UCHAR btemp = 0x0;
  OutPort(COLOR_CRTC_INDEX, bRegIndex);
  btemp = (UCHAR)InPort(COLOR_CRTC_DATA);
  return btemp;
}
void SetSRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask) {
  UCHAR btemp = 0x0;
  if (bMask != 0xFF) {
    OutPort(SEQ_INDEX, bRegIndex);
    btemp = (UCHAR)InPort(SEQ_DATA);
    bRegValue &= bMask;
    btemp &= ~(bMask);
    btemp |= bRegValue;
    OutPort(SEQ_DATA, btemp);
  } else {
    OutPort(SEQ_INDEX, bRegIndex);
    OutPort(SEQ_DATA, bRegValue);
  }
  return;
}
UCHAR GetSRReg(UCHAR bRegIndex) {
  UCHAR btemp = 0x0;
  OutPort(SEQ_INDEX, bRegIndex);
  btemp = (UCHAR)InPort(SEQ_DATA);
  return btemp;
}
void SetARReg(UCHAR index, UCHAR value) {
  OutPort(ATTR_DATA_WRITE, index);
  OutPort(ATTR_DATA_WRITE, value);
}
UCHAR GetARReg(UCHAR index) {
  UCHAR bTmp;
  InPort(COLOR_INPUT_STATUS1_READ);
  OutPort(ATTR_DATA_WRITE, index);
  bTmp = (UCHAR)InPort(ATTR_DATA_READ);
  InPort(COLOR_INPUT_STATUS1_READ);
  OutPort(ATTR_DATA_WRITE, BIT5);
  return bTmp;
}
void SetGRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask) {
  UCHAR btemp = 0x0;
  if (bMask != 0xFF) {
    OutPort(GRAPH_INDEX, bRegIndex);
    btemp = (UCHAR)InPort(GRAPH_DATA);
    bRegValue &= bMask;
    btemp &= ~(bMask);
    btemp |= bRegValue;
    OutPort(GRAPH_DATA, btemp);
  } else {
    OutPort(GRAPH_INDEX, bRegIndex);
    OutPort(GRAPH_DATA, bRegValue);
  }
  return;
}
void SetMSReg(UCHAR bRegValue) { OutPort(MISC_WRITE, bRegValue); }
UCHAR GetIS1Reg() { return InPort(COLOR_INPUT_STATUS1_READ); }
void ClearFrameBuffer(UCHAR DisplayPath, ULONG *pFrameBufferBase,
                      MODE_INFO *pModeInfo, UCHAR ucColorDepth) {
  ULONG dwWidth = (ULONG)pModeInfo->H_Size, dwHeight = (ULONG)pModeInfo->V_Size,
        dwFactor = 0;
  ULONG i = 0;
  CPRINTK(KERN_INFO "==Enter ClearFrameBuffer()==\n");
  switch (ucColorDepth) {
  case 8:
  case 16:
  case 32:
    dwFactor = 32 / ucColorDepth;
    break;
  default:
    return;
  }
  for (i = 0; i < ((dwWidth * dwHeight) / dwFactor); i++) {
    *(pFrameBufferBase + i) = 0x00000000;
  }
}
ULONG Difference(ULONG Value1, ULONG Value2) {
  if (Value1 > Value2)
    return (Value1 - Value2);
  else
    return (Value2 - Value1);
}
UCHAR ReadScratch(USHORT IndexMask) {
  UCHAR Index = (UCHAR)(IndexMask >> 8);
  UCHAR Mask = (UCHAR)IndexMask;
  UCHAR RetValue;
  RetValue = GetCRReg(Index);
  RetValue &= Mask;
  RetValue = AlignDataToLSB(RetValue, Mask);
  return RetValue;
}
void WriteScratch(USHORT IndexMask, UCHAR Data) {
  UCHAR Index = (UCHAR)(IndexMask >> 8);
  UCHAR Mask = (UCHAR)IndexMask;
  Data = AlignDataToMask(Data, Mask);
  Data &= Mask;
  SetCRReg(Index, Data, Mask);
}
UCHAR AlignDataToLSB(UCHAR bData, UCHAR bMask) {
  bData &= bMask;
  while ((bMask & BIT0) == 0) {
    bData >>= 1;
    bMask >>= 1;
  }
  return bData;
}
UCHAR AlignDataToMask(UCHAR bData, UCHAR bMask) {
  while ((bMask & BIT0) == 0) {
    bData <<= 1;
    bMask >>= 1;
  }
  return bData;
}
void SetDPMS(UCHAR DPMSState, UCHAR DisplayPath) {
  UCHAR RegValue = 0;
  if (DPMSState > DPMS__OFF)
    RegValue = 3;
  else if (DPMSState <= DPMS__SUSPEND)
    RegValue = DPMSState;
  if (DisplayPath == DISP1)
    SetCRReg(0xB6, RegValue, BIT1 + BIT0);
  else if (DisplayPath == DISP2)
    SetCRReg(0x3E, RegValue, BIT1 + BIT0);
}
CI_STATUS DetectMonitor() {
  CI_STATUS ConnectStatus;
  SetCRReg(0xA9, 0x80, 0xFF);
  SetCRReg(0xA8, BIT6, BIT6);
  WaitDisplayPeriod();
  ConnectStatus = ((InPort(INPUT_STATUS_0_READ) & BIT4) ? ci_true : ci_false);
  SetCRReg(0xA8, 0x00, BIT6);
  return ConnectStatus;
}
void WaitDisplayPeriod() {
  while ((InPort(COLOR_INPUT_STATUS1_READ) & BIT0) == 1)
    ;
  while ((InPort(COLOR_INPUT_STATUS1_READ) & BIT0) == 0)
    ;
}
void WaitPowerSequenceDone() {
  UCHAR SR32;
  SR32 = GetSRReg(0x32);
  while (SR32 == GetSRReg(0x32))
    ;
}
USHORT GetVESAMEMSize() {
  UCHAR bHWStrapping;
  bHWStrapping = (GetCRReg(0xAA) & (BIT2 + BIT1 + BIT0));
  return (2 << (bHWStrapping + 3));
}
void SetDeviceSupport() {
  if (GetSupportDevice(CRT_ID)) {
    CPRINTK(KERN_INFO "CRT supported\n");
    bCRTSUPPORT = ci_true;
  }
  if (GetSupportDevice(LCD_ID)) {
    CPRINTK(KERN_INFO "LCD supported\n");
    bLCDSUPPORT = ci_true;
  }
  if (GetSupportDevice(DVI_ID)) {
    CPRINTK(KERN_INFO "DVI supported\n");
    bDVISUPPORT = ci_true;
  }
  if (GetSupportDevice(TV_ID)) {
    CPRINTK(KERN_INFO "TV supported\n");
    bTVSUPPORT = ci_true;
  }
  if (GetSupportDevice(HDMI_ID)) {
    CPRINTK(KERN_INFO "HDMI supported\n");
    bHDMISUPPORT = ci_true;
    bDVISUPPORT = ci_true;
  }
}
CI_STATUS VBE_SetMode(CBIOS_Extension *pCBIOSExtension) {
  USHORT wModeNum = pCBIOSExtension->CBiosArguments.reg.x.BX & 0x01FF;
  USHORT wPitch = 0;
  MODE_INFO *pModeInfo = NULL;
  UCHAR bColorDepth = 0;
  UCHAR bTurnOffCRTSync = 1;
  UCHAR ucDevicePort = 0;
  UCHAR bCurDeviceID, bNewDeviceID;
  CPRINTK(KERN_INFO "==Entry VBE_SetMode Mode number 0x%x== \n", wModeNum);
  if (wModeNum < 0x100) {
    SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);
    return ci_true;
  }
  bCurDeviceID = Get_DEV_ID(DISP1);
  bNewDeviceID = Get_NEW_DEV_ID(DISP1);
  if (bNewDeviceID == HDMI_ID)
    Set_HDMI_TYPE(HDMI1080P);
  if (!Get_MODE_INFO(wModeNum, &pModeInfo)) {
    SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);
    CPRINTK(KERN_INFO "==Exit1 VBE_SetMode return 0x%x== \n",
            VBEFunctionCallFail);
    return ci_true;
  }
  Set_VESA_MODE(wModeNum, DISP1);
  SequencerOff(DISP1);
  TurnOffScaler(DISP1);
  if (bCurDeviceID != bNewDeviceID) {
    TurnOffTxEncReg(DISP1, bCurDeviceID);
    TurnOffDigitalPort(bCurDeviceID);
    Set_DEV_ID(bNewDeviceID, DISP1);
  }
  ucDevicePort = GetDevicePort(bCurDeviceID);
  CPRINTK(KERN_INFO "\n", ucDevicePort);
  LoadDisplay1VESAModeInitRegs();
  LoadTiming(pCBIOSExtension, DISP1, wModeNum);
  GetModePitch(wModeNum, &wPitch);
  SetPitch(DISP1, wPitch);
  CPRINTK(KERN_INFO "\n");
  CPRINTK(KERN_INFO "\n");
  Get_MODE_INFO(wModeNum, &pModeInfo);
  GetModeColorDepth(wModeNum, pModeInfo, &bColorDepth);
  SetColorDepth(DISP1, bColorDepth);
  CPRINTK(KERN_INFO " \n");
  if (!(pCBIOSExtension->CBiosArguments.reg.x.BX & BIT15)) {
    ClearFrameBuffer(DISP1, (ULONG *)(pCBIOSExtension->VideoVirtualAddress),
                     pModeInfo, bColorDepth);
  }
  CPRINTK(KERN_INFO " \n");
  SetFIFO(DISP1);
  CPRINTK(KERN_INFO " \n");
  ConfigDigitalPort(DISP1);
  CPRINTK(KERN_INFO " \n");
  SequencerOn(DISP1);
  if ((bCurDeviceID == CRT_ID) && (bTurnOffCRTSync == 1)) {
    WaitLong(1);
    TurnOnDigitalPort(DISP1);
    while (InPort(COLOR_INPUT_STATUS1_READ) & BIT3)
      ;
    TurnOffDVPMask(ucDevicePort);
  } else {
    WaitLong(1);
    TurnOnDigitalPort(DISP1);
    TurnOffDVPMask(ucDevicePort);
  }
  TurnOnTxEncReg(DISP1, ucDevicePort);
  CPRINTK(KERN_INFO " \n");
  SetVBERerurnStatus(VBEFunctionCallSuccessful,
                     &pCBIOSExtension->CBiosArguments);
  CPRINTK(KERN_INFO "==Exit2 VBE_SetMode return 0x%x== \n",
          VBEFunctionCallSuccessful);
  return ci_true;
}
CI_STATUS VBE_SetGetScanLineLength(CBIOS_ARGUMENTS *pCBiosArguments) {
  USHORT wModeNum;
  MODE_INFO *pModeInfo = NULL;
  UCHAR bColorDepth;
  UCHAR bDispalyPath;
  ULONG dwVESAMemSizeInBytes;
  USHORT wMaxPitchInBytes, wCurrentVDispEnd;
  USHORT VBEReturnStatus = VBEFunctionCallFail;
  USHORT wPitchToBeSet = pCBiosArguments->reg.x.CX;
  CPRINTK(KERN_INFO "==Entry VBE_SetGetScanLineLength== \n");
  if (pCBiosArguments->reg.x.AX == 0x4f06) {
    bDispalyPath = DISP1;
  } else if ((pCBiosArguments->reg.x.AX == 0x4f14) &&
             ((pCBiosArguments->reg.lh.BH == 0x87) ||
              (pCBiosArguments->reg.lh.BH == 0x08))) {
    bDispalyPath = DISP2;
  } else {
    SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
    CPRINTK(KERN_INFO "==Exit1 VBE_SetGetScanLineLength return 0x%x== \n",
            VBEFunctionCallFail);
    return ci_true;
  }
  if (pCBiosArguments->reg.lh.BL <= 3) {
    wModeNum = Get_VESA_MODE(bDispalyPath);
    Get_MODE_INFO(wModeNum, &pModeInfo);
    if (GetModeColorDepth(wModeNum, pModeInfo, &bColorDepth)) {
      VBEReturnStatus = VBEFunctionCallNotSupported;
      dwVESAMemSizeInBytes = ((ULONG)GetVESAMEMSize()) << 20;
      wCurrentVDispEnd = GetVDisplayEnd(bDispalyPath);
      if (((ULONG)(dwVESAMemSizeInBytes / (ULONG)wCurrentVDispEnd) &
           0xFFFF0000) == 0) {
        wMaxPitchInBytes =
            (USHORT)(dwVESAMemSizeInBytes / (ULONG)wCurrentVDispEnd) & 0xFFF8;
      } else {
        wMaxPitchInBytes = 0xFFF8;
      }
      CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Color Depth = 0x%x== \n",
              bColorDepth);
      CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Mem Size = 0x%x== \n",
              (u32)dwVESAMemSizeInBytes);
      CPRINTK(KERN_INFO
              "==VBE_SetGetScanLineLength Current Disp End = 0x%x== \n",
              wCurrentVDispEnd);
      CPRINTK(KERN_INFO "==VBE_SetGetScanLineLength Max Pitch = 0x%x== \n",
              wMaxPitchInBytes);
      if ((pCBiosArguments->reg.lh.BL == 0) ||
          (pCBiosArguments->reg.lh.BL == 2)) {
        if (pCBiosArguments->reg.lh.BL == 0) {
          wPitchToBeSet <<= (bColorDepth >> 4);
        }
        if (wPitchToBeSet <= wMaxPitchInBytes) {
          SetPitch(bDispalyPath, wPitchToBeSet);
        } else {
          SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
          return ci_true;
        }
      }
      if (pCBiosArguments->reg.lh.BL == 3) {
        pCBiosArguments->reg.x.BX = wMaxPitchInBytes;
      } else {
        pCBiosArguments->reg.x.BX = GetPitch(bDispalyPath);
      }
      pCBiosArguments->reg.x.CX =
          pCBiosArguments->reg.x.BX >> (bColorDepth >> 4);
      pCBiosArguments->reg.x.DX =
          (dwVESAMemSizeInBytes / (USHORT)pCBiosArguments->reg.x.BX);
    }
  }
  CPRINTK(KERN_INFO "==Exit2 VBE_SetGetScanLineLength return 0x%x== \n",
          VBEReturnStatus);
  SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
  return ci_true;
}
CI_STATUS VBE_SetGetDACPaletteFormat(CBIOS_ARGUMENTS *pCBiosArguments) {
  USHORT usModeNum;
  UCHAR ucColorDepth;
  MODE_INFO *pModeInfo;
  CPRINTK(KERN_INFO " VBE_SetGetDACPaletteFormat() \n");
  if (pCBiosArguments->reg.lh.BL > 1) {
    SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
    return ci_true;
  }
  SetVBERerurnStatus(VBEFunctionCallInvalid, pCBiosArguments);
  usModeNum = Get_VESA_MODE(DISP1);
  Get_MODE_INFO(usModeNum, &pModeInfo);
  GetModeColorDepth(usModeNum, pModeInfo, &ucColorDepth);
  if (pCBiosArguments->reg.lh.BL == 0) {
    if (pCBiosArguments->reg.lh.BL == 6) {
      SetCRReg(0xA8, 0, BIT1);
      CPRINTK(KERN_INFO "SetCRReg(0xA8, 0, BIT1);\n");
    } else {
      SetCRReg(0xA8, 1, BIT1);
      CPRINTK(KERN_INFO "SetCRReg(0xA8, 1, BIT1);\n");
    }
  } else {
    if (GetCRReg(0xA8) & BIT1)
      pCBiosArguments->reg.lh.BH = 8;
    else
      pCBiosArguments->reg.lh.BH = 6;
  }
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  return ci_true;
}
CI_STATUS VBE_LoadUnloadPaletteData(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR ucStartIndex;
  rdcbool bWaitVSync = rdc_false;
  ULONG *pulARGBData;
  short sNumOfData;
  CPRINTK(KERN_INFO " VBE_LoadUnloadPaletteData()\n");
  SetVBERerurnStatus(VBEFunctionCallNotSupported, pCBiosArguments);
  if (pCBiosArguments->reg.lh.BL & ~0x81)
    return ci_true;
  if (pCBiosArguments->reg.x.CX > 256)
    return ci_true;
  ucStartIndex = pCBiosArguments->reg.lh.DL;
  bWaitVSync = (pCBiosArguments->reg.lh.BL & 0x80) ? rdc_true : rdc_false;
  pulARGBData = (ULONG *)pCBiosArguments->reg.ex._EDI;
  sNumOfData = pCBiosArguments->reg.x.CX;
  if (pCBiosArguments->reg.lh.BL & 0x01) {
    OutPort(DAC_INDEX_READ, ucStartIndex);
    for (; sNumOfData > 0; sNumOfData--, pulARGBData++) {
      *pulARGBData = 0;
      *pulARGBData = InPort(DAC_DATA);
      *pulARGBData <<= 8;
      *pulARGBData |= InPort(DAC_DATA);
      *pulARGBData <<= 8;
      *pulARGBData |= InPort(DAC_DATA);
    }
  } else {
    OutPort(DAC_INDEX_WRITE, ucStartIndex);
    CPRINTK(KERN_INFO " OutPort(0x%x, 0x%x);\n", DAC_INDEX_WRITE, ucStartIndex);
    if (bWaitVSync)
      WaitLong(1);
    for (; sNumOfData > 0; sNumOfData--, pulARGBData++) {
      OutPort(DAC_DATA, (UCHAR)(*pulARGBData >> 16));
      CPRINTK(KERN_INFO " OutPort(0x%x, 0x%x);\n", DAC_DATA,
              (UCHAR)(*pulARGBData >> 16));
      OutPort(DAC_DATA, (UCHAR)(*pulARGBData >> 8));
      CPRINTK(KERN_INFO " OutPort(0x%x, 0x%x);\n", DAC_DATA,
              (UCHAR)(*pulARGBData >> 8));
      OutPort(DAC_DATA, (UCHAR)*pulARGBData);
      CPRINTK(KERN_INFO " OutPort(0x%x, 0x%x);\n", DAC_DATA,
              (UCHAR)*pulARGBData);
    }
  }
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  CPRINTK(KERN_INFO " VBE_LoadUnloadPaletteData() return\n");
  return ci_true;
}
CI_STATUS OEM_QueryBiosInfo(CBIOS_ARGUMENTS *pCBiosArguments) {
  USHORT VBEReturnStatus = VBEFunctionCallFail;
  CPRINTK(KERN_INFO "==Entry OEM_QueryBiosInfo()== \n");
  pCBiosArguments->reg.x.SI = 0;
  if (bCRTSUPPORT) {
    pCBiosArguments->reg.x.SI |= B_CRT;
  }
  if (bLCDSUPPORT) {
    pCBiosArguments->reg.x.SI |= B_LCD;
  }
  if (bTVSUPPORT) {
    pCBiosArguments->reg.x.SI |= B_TV;
  }
  if (bDVISUPPORT) {
    pCBiosArguments->reg.x.SI |= B_DVI;
  }
  VBEReturnStatus = VBEFunctionCallSuccessful;
  SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
  CPRINTK(KERN_INFO "==Exit OEM_QueryBiosInfo()== \n");
  return ci_true;
}
CI_STATUS OEM_QueryBiosCaps(CBIOS_ARGUMENTS *pCBiosArguments) {
  CPRINTK(KERN_INFO "==Entry OEM_QueryBiosCaps()== \n");
  CPRINTK(KERN_INFO "==Exit OEM_QueryBiosCaps()== \n");
  return ci_true;
}
CI_STATUS OEM_QueryExternalDeviceInfo(CBIOS_ARGUMENTS *pCBiosArguments) {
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
CI_STATUS OEM_QueryDisplayPathInfo(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR ScratchTempData;
  CPRINTK(KERN_INFO "==Entry OEM_QueryDisplayPathInfo()== \n");
  pCBiosArguments->reg.ex._EBX = 0;
  pCBiosArguments->reg.lh.BL |= Get_NEW_DEV_ID(DISP1);
  pCBiosArguments->reg.ex._EBX <<= 2;
  ScratchTempData = GetSRReg(0x58);
  if (ScratchTempData & BIT0) {
    ScratchTempData &= (BIT2 + BIT1);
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
  ScratchTempData = GetSRReg(0x50);
  if (ScratchTempData & BIT0) {
    ScratchTempData &= (BIT2 + BIT1);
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
CI_STATUS OEM_QueryDeviceConnectStatus(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR *pucPCIDataStruct = (UCHAR *)PCIDataStruct;
  CPRINTK(KERN_INFO "==Entry OEM_QueryDeviceConnectStatus()== \n");
  pCBiosArguments->reg.x.BX = 0;
  if (*(USHORT *)(pucPCIDataStruct + OFF_DID) == 0x2010) {
    if (GetSRReg(0x3c) & BIT0) {
      pCBiosArguments->reg.x.BX |= B_CRT;
    }
  } else {
  }
  if (bLCDSUPPORT) {
    pCBiosArguments->reg.x.BX |= B_LCD;
  }
  if (bDVISUPPORT) {
    if (*(USHORT *)(((UCHAR *)PCIDataStruct) + OFF_DID) == 0x2010) {
      if (GetSRReg(0x3c) & BIT1) {
        pCBiosArguments->reg.x.BX |= B_DVI;
      }
    } else {
    }
  }
  if (bTVSUPPORT) {
  }
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  return ci_true;
}
CI_STATUS OEM_QuerySupportedMode(CBIOS_ARGUMENTS *pCBiosArguments) {
  int VESATableIndex = 0, VESATableSIZE = sizeof(VESATable) / sizeof(MODE_INFO);
  int RRateTableIndex = 0, RRateTableSize;
  int ModeNumIndex;
  USHORT ModeNum, SerialNumber;
  SerialNumber = pCBiosArguments->reg.x.CX;
  for (VESATableIndex = 0; VESATableIndex < VESATableSIZE; VESATableIndex++) {
    RRateTableSize = VESATable[VESATableIndex].RRTableCount;
    for (ModeNumIndex = 0; ModeNumIndex < 3; ModeNumIndex++) {
      switch (ModeNumIndex) {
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
      for (RRateTableIndex = 0; RRateTableIndex < RRateTableSize;
           RRateTableIndex++) {
        if (!(VESATable[VESATableIndex].pRRTable[RRateTableIndex].Attribute &
              DISABLE)) {
          if (SerialNumber == 0) {
            pCBiosArguments->reg.x.BX = ModeNum;
            GetModeColorDepth(ModeNum, &VESATable[VESATableIndex],
                              &pCBiosArguments->reg.lh.CL);
            pCBiosArguments->reg.lh.CH =
                VESATable[VESATableIndex].pRRTable[RRateTableIndex].RRate_ID;
            pCBiosArguments->reg.ex._EDX = VESATable[VESATableIndex].V_Size
                                               << 16 |
                                           VESATable[VESATableIndex].H_Size;
            SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
            return ci_true;
          } else {
            SerialNumber--;
          }
        }
      }
    }
  }
  CPRINTK(KERN_INFO "==Query Support Mode Fail == \n");
  SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
  return ci_true;
}
ULONG Get_LCD_Panel_Size(void) {
  ULONG dwLCDPanelSize = 0;
  UCHAR ucHigh, ucLow;
  ucLow = ReadScratch(IDX_LCD_V_SIZE);
  ucHigh = ReadScratch(IDX_LCD_V_SIZE_OVERFLOW);
  dwLCDPanelSize = ((ucHigh << 8) | ucLow) << 16;
  ucLow = ReadScratch(IDX_LCD_H_SIZE);
  ucHigh = ReadScratch(IDX_LCD_H_SIZE_OVERFLOW);
  dwLCDPanelSize |= ((ucHigh << 8) | ucLow);
  return dwLCDPanelSize;
}
CI_STATUS OEM_QueryLCDPanelSizeMode(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR ucInData = pCBiosArguments->reg.lh.CL;
  CI_STATUS ret = ci_false;
  CPRINTK(KERN_INFO "==Entry OEM_QueryLCDPanelSizeMode == \n");
  if (ucInData < 3) {
    if (ucInData == 2) {
      pCBiosArguments->reg.x.BX = LCDTable[0].Mode_ID_32bpp;
      pCBiosArguments->reg.lh.CL = 32;
    } else if (ucInData == 1) {
      pCBiosArguments->reg.x.BX = LCDTable[0].Mode_ID_16bpp;
      pCBiosArguments->reg.lh.CL = 16;
    } else {
      pCBiosArguments->reg.x.BX = LCDTable[0].Mode_ID_8bpp;
      pCBiosArguments->reg.lh.CL = 8;
    }
    pCBiosArguments->reg.lh.CH = LCDTable[0].pPanelTable.Timing.RRate_ID;
    pCBiosArguments->reg.ex._EDX = Get_LCD_Panel_Size();
    SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
    ret = ci_true;
  } else {
    SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
    ret = ci_false;
    CPRINTK(KERN_INFO "==Fail OEM_QueryLCDPanelSizeMode == \n");
  }
  return ret;
}
CI_STATUS OEM_QueryLCDPWMLevel(CBIOS_ARGUMENTS *pCBiosArguments) {
  CPRINTK(KERN_INFO "==Entry OEM_QueryLCDPWMLevel()== \n");
  SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
  if (!bLCDSUPPORT)
    return ci_true;
  if ((GetSRReg(0x30) & 0x03) == 0x03)
    pCBiosArguments->reg.lh.BL = GetSRReg(0x30);
  else
    pCBiosArguments->reg.lh.BL = 0;
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  return ci_true;
}
CI_STATUS OEM_SetActive_DisplayDevice(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR bDeviceIndex1 = Get_DEV_ID(DISP1);
  UCHAR bDeviceIndex2 = Get_DEV_ID(DISP2);
  UCHAR bNewDeviceIndex1 = pCBiosArguments->reg.lh.CL & 0x0F;
  UCHAR bNewDeviceIndex2 = (pCBiosArguments->reg.lh.CL >> 4) & 0x0F;
  CPRINTK(KERN_INFO "==Entry OEM_SetActive_DisplayDevice()== \n");
  if ((!CheckForNewDeviceAvailable(bNewDeviceIndex1) &&
       (bNewDeviceIndex1 != 0)) ||
      (!CheckForNewDeviceAvailable(bNewDeviceIndex2) &&
       (bNewDeviceIndex2 != 0))) {
    SetVBERerurnStatus(VBEFunctionCallFail, pCBiosArguments);
    CPRINTK(KERN_INFO "==Exit1 OEM_SetActive_DisplayDevice() return 0x%x== \n",
            VBEFunctionCallFail);
    return ci_true;
  }
  if (bDeviceIndex1 != bNewDeviceIndex1) {
    if (bNewDeviceIndex1 == 0) {
      DisableDisplayPathAndDevice(DISP1);
      Set_DEV_ID(bNewDeviceIndex1, DISP1);
    }
    Set_NEW_DEV_ID(bNewDeviceIndex1, DISP1);
  }
  if (bDeviceIndex2 != bNewDeviceIndex2) {
    if (bNewDeviceIndex2 == 0) {
      DisableDisplayPathAndDevice(DISP2);
      Set_DEV_ID(bNewDeviceIndex2, DISP2);
    }
    Set_NEW_DEV_ID(bNewDeviceIndex2, DISP2);
  }
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  CPRINTK(KERN_INFO "==Exit2 OEM_SetActive_DisplayDevice() return 0x%x== \n",
          VBEFunctionCallSuccessful);
  return ci_true;
}
CI_STATUS OEM_SetVESAModeForDisplay2(CBIOS_Extension *pCBIOSExtension) {
  USHORT wModeNum = pCBIOSExtension->CBiosArguments.reg.x.CX & 0x01FF;
  USHORT wPitch = 0;
  MODE_INFO *pModeInfo = NULL;
  UCHAR bColorDepth = 0;
  UCHAR bCurDeviceID, bNewDeviceID;
  CPRINTK(KERN_INFO "==Entry OEM_SetVESAModeForDisplay2()== \n");
  if (wModeNum < 0x100) {
    SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);
    CPRINTK(KERN_INFO "==Exit1 OEM_SetVESAModeForDisplay2() return 0x%x== \n",
            VBEFunctionCallFail);
    return ci_true;
  }
  bCurDeviceID = Get_DEV_ID(DISP2);
  bNewDeviceID = Get_NEW_DEV_ID(DISP2);
  if (!Get_MODE_INFO(wModeNum, &pModeInfo)) {
    SetVBERerurnStatus(VBEFunctionCallFail, &pCBIOSExtension->CBiosArguments);
    CPRINTK(KERN_INFO "==Exit2 OEM_SetVESAModeForDisplay2() return 0x%x== \n",
            VBEFunctionCallFail);
    return ci_true;
  }
  Set_VESA_MODE(wModeNum, DISP2);
  SequencerOff(DISP2);
  TurnOffScaler(DISP2);
  if (bCurDeviceID != bNewDeviceID) {
    ControlPwrSeqOff(bCurDeviceID);
    TurnOffDigitalPort(bCurDeviceID);
    Set_DEV_ID(bNewDeviceID, DISP2);
  }
  LoadTiming(pCBIOSExtension, DISP2, wModeNum);
  GetModePitch(wModeNum, &wPitch);
  SetPitch(DISP2, wPitch);
  Get_MODE_INFO(wModeNum, &pModeInfo);
  GetModeColorDepth(wModeNum, pModeInfo, &bColorDepth);
  SetColorDepth(DISP2, bColorDepth);
  if (!(pCBIOSExtension->CBiosArguments.reg.x.CX & BIT15)) {
    ClearFrameBuffer(DISP2, (ULONG *)(pCBIOSExtension->VideoVirtualAddress),
                     pModeInfo, bColorDepth);
  }
  SetFIFO(DISP2);
  ConfigDigitalPort(DISP2);
  TurnOnDigitalPort(bNewDeviceID);
  ControlPwrSeqOn(bNewDeviceID);
  SequencerOn(DISP2);
  SetVBERerurnStatus(VBEFunctionCallSuccessful,
                     &pCBIOSExtension->CBiosArguments);
  CPRINTK(KERN_INFO "==Exit3 OEM_SetVESAModeForDisplay2() return 0x%x== \n",
          VBEFunctionCallSuccessful);
  return ci_true;
}
CI_STATUS OEM_SetDevicePowerState(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR display1DeviceID, display2DeviceID, TargetDevice, DMPSState;
  USHORT VBEReturnStatus = VBEFunctionCallFail;
  CPRINTK(KERN_INFO "==Entry OEM_SetDevicePowerState()== \n");
  TargetDevice = pCBiosArguments->reg.lh.CL & 0x0F;
  DMPSState = pCBiosArguments->reg.lh.DL & (BIT1 + BIT0);
  display1DeviceID = Get_DEV_ID(DISP1);
  display2DeviceID = Get_DEV_ID(DISP2);
  if (display1DeviceID == TargetDevice) {
    SetDPMS(DMPSState, DISP1);
    switch (display1DeviceID) {
    case LCD_ID:
      if (DMPSState)
        PowerSequenceOff();
      else
        PowerSequenceOn();
      break;
    case TV_ID:
      break;
    case DVI_ID:
    case HDMI_ID:
      if (DMPSState)
        TurnOffDigitalPort(DISP1);
      else
        TurnOnDigitalPort(DISP1);
      break;
    default:
      break;
    }
    VBEReturnStatus = VBEFunctionCallSuccessful;
  } else if (display2DeviceID == TargetDevice) {
    SetDPMS(DMPSState, DISP2);
    switch (display1DeviceID) {
    case LCD_ID:
      if (DMPSState)
        PowerSequenceOff();
      else
        PowerSequenceOn();
      break;
    case TV_ID:
      break;
    case DVI_ID:
    case HDMI_ID:
      if (DMPSState)
        TurnOffDigitalPort(DISP2);
      else
        TurnOnDigitalPort(DISP2);
      break;
    default:
      break;
    }
    VBEReturnStatus = VBEFunctionCallSuccessful;
  }
  SetVBERerurnStatus(VBEReturnStatus, pCBiosArguments);
  CPRINTK(KERN_INFO "==Exit OEM_SetDevicePowerState() return 0x%x== \n",
          VBEFunctionCallSuccessful);
  return ci_true;
}
CI_STATUS OEM_SetRefreshRate(CBIOS_ARGUMENTS *pCBiosArguments) {
  UCHAR bRRateID, bDisplayPath;
  bRRateID = pCBiosArguments->reg.lh.CL & 0x7F;
  CPRINTK(KERN_INFO "==Entry OEM_SetRefreshRate()== \n");
  if (pCBiosArguments->reg.x.BX == SetDisplay1RefreshRate)
    bDisplayPath = DISP1;
  else
    bDisplayPath = DISP2;
  Set_RRATE_ID(bRRateID, bDisplayPath);
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  CPRINTK(KERN_INFO "==Exit OEM_SetRefreshRate() return 0x%x== \n",
          VBEFunctionCallSuccessful);
  return ci_true;
}
CI_STATUS OEM_SetLCDPWMLevel(CBIOS_ARGUMENTS *pCBiosArguments) {
  SetSRReg(0x2F, 7, 0xFF);
  SetSRReg(0x30, pCBiosArguments->reg.lh.CL, 0xFF);
  return ci_true;
}
CI_STATUS OEM_SetHDMIType(CBIOS_ARGUMENTS *pCBiosArguments) { return ci_true; }
CI_STATUS OEM_SetHDMIOutputSignal(CBIOS_ARGUMENTS *pCBiosArguments) {
  return ci_true;
}
void *SearchString(char *pcKeyWord, UCHAR *from) {
  int i, lenKeyWord;
  lenKeyWord = strlen(pcKeyWord);
  for (i = 0; i < BIOS_ROM_SIZE; i++) {
    if ((*pcKeyWord == *(from + i)) &&
        !memcmp(pcKeyWord, from + i, lenKeyWord)) {
      return from + i;
    }
  }
  return NULL;
}
void ParseTable(char *pcKeyWord, UCHAR *from, UCHAR **pointer) {
  *pointer = (UCHAR *)SearchString(pcKeyWord, from);
  *pointer += strlen(pcKeyWord);
}
void CBIOSInitLCDTable(UCHAR *pjROMLinearAddr) {
  USHORT wVGAROMSIZE = 0, wDevAddress = 0;
  UCHAR *ucTmpData = (UCHAR *)(LCDTable);
  for (wVGAROMSIZE = 0; wVGAROMSIZE < 0x8000; wVGAROMSIZE++) {
    if (*(pjROMLinearAddr + wVGAROMSIZE) == 'L' &&
        *(pjROMLinearAddr + wVGAROMSIZE + 1) == 'C' &&
        *(pjROMLinearAddr + wVGAROMSIZE + 2) == 'D' &&
        *(pjROMLinearAddr + wVGAROMSIZE + 3) == 'T' &&
        *(pjROMLinearAddr + wVGAROMSIZE + 4) == 'B' &&
        *(pjROMLinearAddr + wVGAROMSIZE + 5) == 'L') {
      break;
    }
  }
  if (wVGAROMSIZE != 0x8000) {
    wDevAddress = ReadScratch(IDX_LCD1_TABLE_INDEX);
    if (!wDevAddress) {
      wDevAddress =
          *(pjROMLinearAddr + wVGAROMSIZE + 6 + 5 * sizeof(PANEL_INFO) + 2 + 5);
    }
    pjROMLinearAddr = (UCHAR *)((unsigned int)(pjROMLinearAddr) + wVGAROMSIZE +
                                6 + (wDevAddress - 1) * sizeof(PANEL_INFO));
    memcpy(ucTmpData, pjROMLinearAddr, sizeof(PANEL_INFO));
    LCDTable[0].pPanelTable.Timing.H_Total += LCDTable[0].H_Size;
    LCDTable[0].pPanelTable.Timing.H_Sync_End +=
        LCDTable[0].pPanelTable.Timing.H_Sync_Start;
    LCDTable[0].pPanelTable.Timing.V_Total += LCDTable[0].V_Size;
    LCDTable[0].pPanelTable.Timing.V_Sync_End +=
        LCDTable[0].pPanelTable.Timing.V_Sync_Start;
  }
}
void CBIOSInitPortConfig(UCHAR *pjROMLinearAddr) {
  UCHAR i;
  UCHAR *ucTmpData = (UCHAR *)(PortConfig);
  USHORT wVGAROMSIZE = 0;
  if (pjROMLinearAddr != NULL) {
    for (wVGAROMSIZE = 0; wVGAROMSIZE < 0x8000; wVGAROMSIZE++) {
      if (*(pjROMLinearAddr + wVGAROMSIZE) == 'P' &&
          *(pjROMLinearAddr + wVGAROMSIZE + 1) == 'C' &&
          *(pjROMLinearAddr + wVGAROMSIZE + 2) == 'F' &&
          *(pjROMLinearAddr + wVGAROMSIZE + 3) == 'G')
        break;
    }
    if (wVGAROMSIZE == 0x8000)
      wVGAROMSIZE &= 0;
  }
  if (wVGAROMSIZE) {
    pjROMLinearAddr = (UCHAR *)((int)(pjROMLinearAddr) + wVGAROMSIZE + 4);
    for (i = 0; i < (sizeof(PortConfig) / sizeof(PORT_CONFIG)); i++) {
      if (*(pjROMLinearAddr + i * sizeof(PORT_CONFIG)) == 0xFF)
        break;
    }
    memcpy(ucTmpData, pjROMLinearAddr, i * sizeof(PORT_CONFIG));
  }
}
CI_STATUS OEM_CINT10DataInit(CBIOS_ARGUMENTS *pCBiosArguments) {
  CPRINTK(KERN_INFO "BIOS virtual = 0x%x\n", (u32)pCBiosArguments->reg.ex._ECX);
  CBIOSInitPortConfig((UCHAR *)pCBiosArguments->reg.ex._ECX);
  CPRINTK(KERN_INFO "Port Config = 0x%x\n", PortConfig[0].DevID);
  CPRINTK(KERN_INFO "Port Config = 0x%x\n", PortConfig[0].Attribute);
  CBIOSInitLCDTable((UCHAR *)pCBiosArguments->reg.ex._ECX);
  CPRINTK(KERN_INFO "LCD H size = %u\n", LCDTable[0].H_Size);
  CPRINTK(KERN_INFO "LCD V size = %u\n", LCDTable[0].V_Size);
  ParseTable("PCIR", (UCHAR *)pCBiosArguments->reg.ex._ECX,
             (UCHAR **)(&PCIDataStruct));
  CPRINTK(KERN_INFO "PCI Data Struct = 0x%x\n", (u32)PCIDataStruct);
  ParseTable("D1INIT", (UCHAR *)pCBiosArguments->reg.ex._ECX,
             (UCHAR **)(&Display1VESAModeInitRegs));
  CPRINTK(KERN_INFO "Display1 VESA Mode Init Regs = 0x%x\n",
          (u32)Display1VESAModeInitRegs);
  SetDeviceSupport();
  SetVBERerurnStatus(VBEFunctionCallSuccessful, pCBiosArguments);
  return ci_true;
}
CI_STATUS CInt10(CBIOS_Extension *pCBIOSExtension) {
  CI_STATUS CInt10_Status = ci_false;
  Relocate_IOAddress = pCBIOSExtension->IOAddress;
  switch (pCBIOSExtension->CBiosArguments.reg.x.AX) {
  case VBESetMode:
    CInt10_Status = VBE_SetMode(pCBIOSExtension);
    break;
  case VBESetGetScanLineLength:
    CInt10_Status = VBE_SetGetScanLineLength(&pCBIOSExtension->CBiosArguments);
    break;
  case VBESetGetDACPaletteFormat:
    CInt10_Status =
        VBE_SetGetDACPaletteFormat(&pCBIOSExtension->CBiosArguments);
    break;
  case VBELoadUnloadPaletteData:
    CInt10_Status = VBE_LoadUnloadPaletteData(&pCBIOSExtension->CBiosArguments);
    break;
  case OEMFunction:
    switch (pCBIOSExtension->CBiosArguments.reg.x.BX) {
    case QueryBiosInfo:
      CInt10_Status = OEM_QueryBiosInfo(&pCBIOSExtension->CBiosArguments);
      break;
    case QueryBiosCaps:
      CInt10_Status = OEM_QueryBiosCaps(&pCBIOSExtension->CBiosArguments);
      break;
    case QueryExternalDeviceInfo:
      CInt10_Status =
          OEM_QueryExternalDeviceInfo(&pCBIOSExtension->CBiosArguments);
      break;
    case QueryDisplayPathInfo:
      CInt10_Status =
          OEM_QueryDisplayPathInfo(&pCBIOSExtension->CBiosArguments);
      break;
    case QueryDeviceConnectStatus:
      CInt10_Status =
          OEM_QueryDeviceConnectStatus(&pCBIOSExtension->CBiosArguments);
      break;
    case QuerySupportedMode:
      CInt10_Status = OEM_QuerySupportedMode(&pCBIOSExtension->CBiosArguments);
      break;
    case QueryLCDPanelSizeMode:
      CInt10_Status =
          OEM_QueryLCDPanelSizeMode(&pCBIOSExtension->CBiosArguments);
      break;
    case QueryLCDPWMLevel:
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
      CInt10_Status =
          VBE_SetGetScanLineLength(&pCBIOSExtension->CBiosArguments);
      break;
    case SetActiveDisplayDevice:
      CInt10_Status =
          OEM_SetActive_DisplayDevice(&pCBIOSExtension->CBiosArguments);
      break;
    case SetVESAModeForDisplay2:
      CInt10_Status = OEM_SetVESAModeForDisplay2(pCBIOSExtension);
      break;
    case SetDevicePowerState:
      CInt10_Status = OEM_SetDevicePowerState(&pCBIOSExtension->CBiosArguments);
      break;
    case SetDisplay1RefreshRate:
    case SetDisplay2RefreshRate:
      CInt10_Status = OEM_SetRefreshRate(&pCBIOSExtension->CBiosArguments);
      break;
    case SetLCDPWMLevel:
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
      CInt10_Status =
          VBE_SetGetScanLineLength(&pCBIOSExtension->CBiosArguments);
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
  return CInt10_Status;
}
