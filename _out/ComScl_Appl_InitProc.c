
/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */
/*<VersionHead>
 * This File is generated using BCT Tool (automatically filled in) as listed below.
 *
 * $Generator__: rba_ComScl / AR40.16.0.0 	Module Package Version
 * $Editor_____: Editor version can not be generated! 		Tool Version
 * $Model______: 1.0.0.0 					ECU Parameter Definition Version
 *
 </VersionHead>*/
/* MANDATORY_INTERFACES:      */
#include "rba_Nds_CommonSettings.h"
#include "rba_ComScl_InitProc.h"

/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */
/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */
void rba_ComScl_Scl_SigApplPort_Init(void);
void rba_ComScl_Scl_SigGrpApplPort_Init(void);

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */
/******************************************************************************/
/* rba_ComScl_Scl_ApplicationPort_Init */
/* Function Calls ApplicationPort Init Functions */
/* Arguments : NONE */
/* Returns   : NONE */
/******************************************************************************/
void rba_ComScl_Scl_Init(void) {
	rba_ComScl_Scl_SigApplPort_Init();
	rba_ComScl_Scl_SigGrpApplPort_Init();
}

/******************************************************************************/
/* rba_ComScl_Scl_SigApplPort_Init */
/* Function declares Signal ApplicationPort(s) with InitValue */
/* Arguments : NONE */
/* Returns   : NONE */
/******************************************************************************/
void rba_ComScl_Scl_SigApplPort_Init(void) {
	/* Initialize Signal ApplicationPort Variables */

	Com_aACCDes = 0;

	Com_aACCPtdDvtNgv = 0;

	Com_aACCPtdDvtPsv = 0;

	Com_ACC01Chksum = 0;

	Com_aGbxMax = 0;

	Com_AIRBG01Chksum = 0;

	Com_aLng = 0;

	Com_aPhiSlp = 0;

	Com_aTrnvrs = 0;

	Com_BEM01Chksum = 0;

	Com_CHRSM01Chksum = 0;

	Com_ctACC01MsgCnt = 0;

	Com_ctAIRBG01MsgCnt = 0;

	Com_ctBEM01MsgCnt = 0;

	Com_ctCHRSM01MsgCnt = 0;

	Com_ctEPB01MsgCnt = 0;

	Com_ctESP01MsgCnt = 0;

	Com_ctESP02MsgCnt = 0;

	Com_ctESP03MsgCnt = 0;

	Com_ctESP05MsgCnt = 0;

	Com_ctGBX01MsgCnt = 0;

	Com_ctGBX02MsgCnt = 0;

	Com_ctGBX03MsgCnt = 0;

	Com_ctLH01MsgCnt = 0;

	Com_ctLS01MsgCnt = 0;

	Com_ctLWI01MsgCnt = 0;

	Com_ctSCU01MsgCnt = 0;

	Com_ctSTIGN01MsgCnt = 0;

	Com_ctTRLR01MsgCnt = 0;

	Com_daACCNgvDes = 0;

	Com_daACCPsvDes = 0;

	Com_dphiWhlSpd = 0;

	Com_dtrqTSCLim = 0;

	Com_EPB01Chksum = 0;

	Com_ESP01Chksum = 0;

	Com_ESP02Chksum = 0;

	Com_ESP03Chksum = 0;

	Com_ESP05Chksum = 0;

	Com_GBX01Chksum = 0;

	Com_GBX02Chksum = 0;

	Com_GBX03Chksum = 0;

	Com_lMlgDIA = 0;

	Com_LS01Chksum = 0;

	Com_LWI01Chksum = 0;

	Com_nASTDes = 0;

	Com_nIdlDes = 0;

	Com_nTrbn = 0;

	Com_numDrvPrgSwt = 0;

	Com_pBrkBstLP = 0;

	Com_pBrkWiSign = 0;

	Com_phiWhlAg = 0;

	Com_phiWhlAgADS = 0;

	Com_pwrAltDes = 0;

	Com_rClgFan = 0;

	Com_rClthPos = 0;

	Com_rDrvRstn = 0;

	Com_resFlSysRaw1 = 0;

	Com_resFlSysRaw2 = 0;

	Com_resFlSysRaw3 = 0;

	Com_resFlSysRaw4 = 0;

	Com_rTra = 0;

	Com_SCU01Chksum = 0;

	Com_stACC = 0;

	Com_stACCDyn = 0;

	Com_stACStrtStop = 0;

	Com_stADS = 0;

	Com_stBrkBstLP = 0;

	Com_stBrkStrtStop = 0;

	Com_stCoDrvPrg = 0;

	Com_stConvClth = 0;

	Com_stCrCtlPanCod = 0;

	Com_stCrshIntsty = 0;

	Com_stEEMStrtStop = 0;

	Com_stEnvTErr = 0;

	Com_stEPB = 0;

	Com_stEPBErr = 0;

	Com_stFAStrtStop = 0;

	Com_stFlSysErr1 = 0;

	Com_stFlSysErr2 = 0;

	Com_stFlSysErr3 = 0;

	Com_stFlSysErr4 = 0;

	Com_stGbxHtgReq = 0;

	Com_stGbxIntv = 0;

	Com_stGbxOBDCutOffVlv = 0;

	Com_stGbxStrtStop = 0;

	Com_stGear = 0;

	Com_stGearLvr = 0;

	Com_STIGN01Chksum = 0;

	Com_stKessyStrtStop = 0;

	Com_stNIdlIncr = 0;

	Com_stParkAsstStrtStop = 0;

	Com_stQSPStrtStop = 0;

	Com_stSeatBeltLckDrv = 0;

	Com_stShOffVlvDiag = 0;

	Com_stSlipStrtSpdIntv = 0;

	Com_stThmMng = 0;

	Com_stWtHtrStp = 0;

	Com_tEnvT = 0;

	Com_tEnvTUnFlt = 0;

	Com_tGbx = 0;

	Com_tiASTDes = 0;

	Com_tiDay = 0;

	Com_tiHour = 0;

	Com_tiMinute = 0;

	Com_tiMonth = 0;

	Com_tiScnd = 0;

	Com_tiT15Off = 0;

	Com_tiYear = 0;

	Com_trqACCmpr = 0;

	Com_trqConvLos = 0;

	Com_trqGbxAdv = 0;

	Com_trqGbxIntv = 0;

	Com_trqInrTCSDCSDes = 0;

	Com_trqInrTCSLead = 0;

	Com_trqPreCtl = 0;

	Com_trqPrt = 0;

	Com_volFlTnkQnt = 0;

	Com_vVeh = 0;

	Com_vVehDspl = 0;

	Com_vWhlFrtL = 0;

	Com_vWhlFrtR = 0;

	Com_vWhlRrL = 0;

	Com_vWhlRrR = 0;

}
/******************************************************************************/
/* rba_ComScl_Scl_SigGrpApplPort_Init */
/* Function declares SignalGroup ApplicationPort(s) with InitValue */
/* Arguments : NONE */
/* Returns   : NONE */
/******************************************************************************/
void rba_ComScl_Scl_SigGrpApplPort_Init(void) {
	/* Initialize SignalGroup ApplicationPort Variables */

}

