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

/* internal functions prototype */
void SetVBERerurnStatus(USHORT VBEReturnStatus, CBIOS_ARGUMENTS *pCBiosArguments);

void SetTimingRegs(UCHAR ucDisplayPath, MODE_INFO *pModeInfo, RRATE_TABLE *pRRateTable);
void SetHTotal(UCHAR DisplayPath, USHORT Value);
void SetHDisplayEnd(UCHAR DisplayPath, USHORT Value);
void SetHBlankingStart(UCHAR DisplayPath, USHORT Value);
void SetHBlankingEnd(UCHAR DisplayPath, USHORT Value);
void SetHSyncStart(UCHAR DisplayPath, USHORT Value);
void SetHSyncEnd(UCHAR DisplayPath, USHORT Value);
void SetVTotal(UCHAR DisplayPath, USHORT Value);
void SetVDisplayEnd(UCHAR DisplayPath, USHORT Value);
void SetVBlankingStart(UCHAR DisplayPath, USHORT Value);
void SetVBlankingEnd(UCHAR DisplayPath, USHORT Value);
void SetVSyncStart(UCHAR DisplayPath, USHORT Value);
void SetVSyncEnd(UCHAR DisplayPath, USHORT Value);
void SetPixelClock(UCHAR DisplayPath, ULONG Clock);
PLL_Info ClockToPLLF4002A(ULONG Clock);
PLL_Info ClockToPLLF9003A(ULONG Clock);
void SetF4002APLLReg(UCHAR DisplayPath, PLL_Info PLLInfo, UCHAR bPLLDiv);
void SetF9003APLLReg(UCHAR DisplayPath, PLL_Info PLLInfo, UCHAR bPLLDiv);
void SetPolarity(UCHAR DevicePort, UCHAR Value);
void SetFIFO(UCHAR DisplayPath);
void SetPitch(UCHAR DisplayPath, USHORT Value);
USHORT GetPitch(UCHAR DisplayPath);
USHORT GetVDisplayEnd(UCHAR DisplayPath);
void SetColorDepth(UCHAR DisplayPath, UCHAR Value);
void ConfigDigitalPort(UCHAR bDisplayPath);
void LoadTiming(CBIOS_Extension *pCBIOSExtension, UCHAR DisplayPath, USHORT ModeNum);
void LoadVESATiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath, USHORT wModeNum);
void LoadLCDTiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath, USHORT wModeNum);
void LoadHDMITiming(CBIOS_Extension *pCBIOSExtension, UCHAR bDisplayPath, USHORT wModeNum);
void UnLockTiming(UCHAR DisplayPath);
void LockTiming(UCHAR DisplayPath);
void SetDisplay1UpScalingFactor(MODE_INFO *pModeInfo, MODE_INFO *pPanelInfo);
void SetDisplay2UpScalingFactor(MODE_INFO *pModeInfo, MODE_INFO *pPanelInfo);
void SetTimingCentering(UCHAR DisplayPath, MODE_INFO *pModeInfo, RRATE_TABLE *pRRateTable);

CI_STATUS isLCDFitMode(UCHAR bDeviceIndex, USHORT wModeNum);
CI_STATUS GetModePointerFromVESATable(USHORT wModeNum, UCHAR bRRIndex, MODE_INFO **ppModeInfo, RRATE_TABLE **ppRRateTable);
CI_STATUS Get_MODE_INFO(USHORT wModeNum, MODE_INFO **ppModeInfo);
CI_STATUS Get_MODE_INFO_From_LCD_Table(USHORT bDewModeNum, MODE_INFO **ppModeInfo);
CI_STATUS Get_MODE_INFO_From_HDMI_Table(USHORT wModeNum, MODE_INFO **ppModeInfo);
CI_STATUS Get_MODE_INFO_From_VESA_Table(USHORT wModeNum, MODE_INFO **ppModeInfo);
CI_STATUS GetModeColorDepth(USHORT wModeNum, MODE_INFO *pModeInfo, UCHAR *pbColorDepth);
ULONG Get_LCD_Panel_Size(void);
CI_STATUS GetModePitch(USHORT ModeNum, USHORT *pPitch);
USHORT ReadRegFromHW(REG_OP *pRegOp);
void WriteRegToHW(REG_OP *pRegOp, USHORT value);
void UnLockCR0ToCR7(void);
void LockCR0ToCR7(void);
CI_STATUS CheckForModeAvailable(USHORT ModeNum);
CI_STATUS CheckForNewDeviceAvailable(UCHAR bDeviceIndex);
void Display1TurnOnTX(void);
void Display1TurnOffTX(void);
void Display2TurnOnTX(void);
void Display2TurnOffTX(void);
void TurnOnDigitalPort(UCHAR DisplayPath);
void TurnOffDigitalPort(UCHAR bDeviceIndex);
void TurnOffTxEncReg(UCHAR DisplayPath, UCHAR bDigitalDevice);
void DisableTMDSReg(void);
void DisableSWPSByPass(void);
void ResetLVDSChannelOutPut(void);
void DisableLCDDither(void);
void EnableSWPSByPass(void);

void HandleShareConnector(UCHAR *pDeviceIndex);

UCHAR GetPortConnectPath(UCHAR PortType);
USHORT TransDevIDtoBit(UCHAR DeviceIndex);
void TurnOnCRTPad(void);
void TurnOffCRTPad(void);
void TurnOnDVP1Pad(void);
void TurnOffDVP1Pad(void);
void TurnOnDVP2Pad(void);
void TurnOffDVP2Pad(void);
void TurnOnDVP12Pad(void);
void TurnOffDVP12Pad(void);
void TurnOffScaler(UCHAR bDisplayPath);

void Set12BitDVP(void);
void Set24BitDVP(void);
void TurnOnDAC(void);
void TurnOffDAC(void);

void SerialLoadTable(REG_PACKAGE *pREG_PACKAGE_Table);

void LoadDisplay1VESAModeInitRegs(void);
void VESASetBIOSData(USHORT ModeNum);
void DisableDisplayPathAndDevice(UCHAR DisplayPath);
CI_STATUS GetDevicePortConfig(UCHAR bDeviceIndex);
CI_STATUS GetSupportDevice(UCHAR bDeviceIndex);
UCHAR  GetDevicePort(UCHAR DeviceIndex);
UCHAR Get_CRT_SYNC(void);
void TurnOffDVPMask(UCHAR ucDevPort);
void TurnOnDVPMask(UCHAR ucDevPort);
void TurnOffCRTMask(void);
void TurnOffDVP1Mask(void);
void TurnOffDVP2Mask(void);
void TurnOnCRTMask(void);
void TurnOnDVP1Mask(void);
void TurnOnDVP2Mask(void);
void PowerSequenceOn(void);
void PowerSequenceOff(void);
void SequencerOn(UCHAR DisplayPath);
void SequencerOff(UCHAR bDisplayPath);
void ControlPwrSeqOn(UCHAR bDeviceIndex);
void ControlPwrSeqOff(UCHAR bDeviceIndex);

void WaitLong(UCHAR ucWaitVsyncCount);
UCHAR Get_DEV_ID(UCHAR DisplayPath);
void Set_DEV_ID(UCHAR DeviceID, UCHAR DisplayPath);
UCHAR Get_NEW_DEV_ID(UCHAR DisplayPath);
void Set_NEW_DEV_ID(UCHAR DeviceID, UCHAR DisplayPath);
USHORT Get_LCD_H_SIZE(void);
USHORT Get_LCD_V_SIZE(void);
ULONG Get_LCD_SIZE(void);
USHORT Get_LCD2_H_SIZE(void);
USHORT Get_LCD2_V_SIZE(void);
ULONG Get_LCD2_SIZE(void);
UCHAR Get_RRATE_ID(UCHAR DisplayPath);
void Set_RRATE_ID(UCHAR RRateID, UCHAR DisplayPath);
UCHAR Get_LCD_TABLE_INDEX(void);
UCHAR Get_LCD2_TABLE_INDEX(void);
void Set_LCD_TABLE_INDEX(UCHAR bLCDIndex);
USHORT Get_VESA_MODE(UCHAR DisplayPath);
void Set_VESA_MODE(USHORT ModeNum, UCHAR DisplayPath);
UCHAR Get_TMDS_TX_ID(void);
UCHAR Get_HDMI_TYPE(void);
void Set_HDMI_TYPE(UCHAR ucHDMIType);
UCHAR Get_HDMI_Output_Signal(UCHAR DisplayPath);
void Set_HDMI_Output_Signal(UCHAR ucOutputSignal);
void GetHDMIVideoCodeID(UCHAR ucHDMIType, UCHAR* ucHDMIVCID);
void SetEP932MInitReg(UCHAR ucDeviceID);
void SetHDMIInfoframe(UCHAR ucHDMIType);

void ResetATTR(void);
void EnableATTR(void);
void SetCRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask);
UCHAR GetCRReg(UCHAR bRegIndex);
void SetSRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask);
UCHAR GetSRReg(UCHAR bRegIndex);
void SetARReg(UCHAR index,UCHAR value);
UCHAR GetARReg(UCHAR index);
void SetGRReg(UCHAR bRegIndex, UCHAR bRegValue, UCHAR bMask);
void SetMSReg(UCHAR bRegValue);
UCHAR GetIS1Reg(void);
void ClearFrameBuffer(UCHAR DisplayPath,ULONG *pFrameBufferBase,MODE_INFO *pModeInfo, UCHAR bColorDepth);
ULONG Difference(ULONG Value1, ULONG Value2);
UCHAR ReadScratch(USHORT IndexMask);
void WriteScratch(USHORT IndexMask, UCHAR Data);
UCHAR AlignDataToLSB(UCHAR bData, UCHAR bMask);
UCHAR AlignDataToMask(UCHAR bData, UCHAR bMask);
void SetDPMS(UCHAR DPMSState, UCHAR DisplayPath);
CI_STATUS DetectMonitor(void);
void WaitDisplayPeriod(void);
void WaitPowerSequenceDone(void);
USHORT GetVESAMEMSize(void);
void SetDeviceSupport(void);

/* I2C function */
void CBIOSI2CWriteClock(UCHAR I2CPort, UCHAR data);
void CBIOSI2CDelay(UCHAR I2CPort);
void CBIOSI2CWriteData(UCHAR I2CPort, UCHAR data);
void CBIOSI2CStart(UCHAR I2CPort);
void CBIOSSendI2CDataByte(UCHAR I2CPort, UCHAR Data);
UCHAR CBIOSCheckACK(UCHAR I2CPort);
UCHAR CBIOSReceiveI2CDataByte(UCHAR I2CPort, UCHAR I2CSlave);
void CBIOSSendNACK(UCHAR I2CPort);
void CBIOSI2CStop(UCHAR I2CPort);
UCHAR CBIOSReadI2C(UCHAR I2CPort, UCHAR I2CSlave, UCHAR RegIdx, UCHAR* RegData);
UCHAR CBIOSWriteI2C(UCHAR I2CPort, UCHAR I2CSlave, UCHAR RegIdx, UCHAR RegData);
void CBIOSGetDeviceI2CInformation(UCHAR ucDevice, UCHAR* ucI2Cport, UCHAR* ucI2CAddress);


