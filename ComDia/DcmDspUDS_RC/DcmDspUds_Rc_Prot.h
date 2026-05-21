/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:H$
* $Name______:DcmDspUds_Rc_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RC_PROT_H
#define _DCMDSPUDS_RC_PROT_H

#if (DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)

#define 	DCM_RC_STARTROUTINE 		1u
#define 	DCM_RC_STOPROUTINE			2u
#define 	DCM_RC_REQUESTRESULTS		3u

#define 	DCM_RC_INVLDSIGINDEX		0u

typedef struct
{
	uint16 posnStart_u16;
	uint16 dataLength_u16;
	uint16 idxSignal_u16;
	DcmDspEndiannessType dataendianness_en;
	DcmDspDataType dataType_en;
} Dcm_DspRoutineSignalInfo_tst;

typedef struct
{
	uint32  dataSecBitMask_u32;
    uint32  dataSessBitMask_u32;
    P2FUNC(Std_ReturnType,TYPEDEF,adrUserRidModeRule_pfct) (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA),VAR(uint16,AUTOMATIC),VAR(uint8,AUTOMATIC));
#if(DCM_CFG_DSP_MODERULEFORROUTINES !=DCM_CFG_OFF )
    P2FUNC(boolean,TYPEDEF,adrModeRule_pfct) (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA));
#endif
	CONSTP2CONST(Dcm_DspRoutineSignalInfo_tst, TYPEDEF, DCM_INTERN_CONST) adrStartInSignalRef_cpcst;
	CONSTP2CONST(Dcm_DspRoutineSignalInfo_tst, TYPEDEF, DCM_INTERN_CONST) adrStopInSignalRef_cpcst;
	CONSTP2CONST(Dcm_DspRoutineSignalInfo_tst, TYPEDEF, DCM_INTERN_CONST) adrReqRslInSignalRef_cpcst;
	CONSTP2CONST(Dcm_DspRoutineSignalInfo_tst, TYPEDEF, DCM_INTERN_CONST) adrStartOutSignalRef_cpcst;
	CONSTP2CONST(Dcm_DspRoutineSignalInfo_tst, TYPEDEF, DCM_INTERN_CONST) adrStopOutSignalRef_cpcst;
	CONSTP2CONST(Dcm_DspRoutineSignalInfo_tst, TYPEDEF, DCM_INTERN_CONST) adrReqRsltOutSignalRef_cpcst;
	uint16   	dataCtrlOptRecSizeStart_u16;
	uint16   	dataCtrlOptRecSizeStop_u16;
	uint16   	dataCtrlOptRecSizeReqRslt_u16;
	uint16   	dataStsOptRecSizeStart_u16;
	uint16   	dataStsOptRecSizeStop_u16;
	uint16   	dataStsOptRecSizeReqRslt_u16;
	uint16  	dataMinCtrlOptRecSizeStart_u16;
	uint16   	dataMinCtrlOptRecSizeStop_u16;
	uint16   	dataMinCtrlOptRecSizeReqRslt_u16;
	uint16  	dataMinStsOptRecSizeStart_u16;
	uint16  	dataMinStsOptRecSizeStop_u16;
	uint16  	dataMinStsOptRecSizeReqRslt_u16;
	uint8		nrStartInSignals_u8;
	uint8		nrStopInSignals_u8;
	uint8		nrReqRslInSignals_u8;
	uint8		nrStartOutSignals_u8;
	uint8		nrStopOutSignals_u8;
	uint8		nrReqRsltOutSignals_u8;
} Dcm_DspRoutineInfoType_tst;

/*Enum to store the status of the routine*/
typedef enum {
	DCM_ROUTINE_IDLE, /*Routine is not started*/
	DCM_ROUTINE_STOP,    /*Routine is  started and stopped */
	DCM_ROUTINE_STARTED, /*Routine is  started*/
	DCM_ROUTINE_STOP_PENDING /*Routine stop call returns pending*/
}Dcm_DspRoutineStatusType_ten;

#if(DCM_CFG_DSP_NUMISRIDAVAIL > 0)
typedef P2FUNC(Std_ReturnType,TYPEDEF,IsRIDAvailFnc_pf) (VAR(uint16,AUTOMATIC) RID_u16);
#endif
typedef struct
{
    uint16    	dataRId_u16;
	boolean   	dataFixedLen_b;
	boolean   	UsePort;
#if(DCM_CFG_DSP_NUMISRIDAVAIL>0)
	uint16      idxRIDSupportedFnc_u16;
#endif
	CONSTP2CONST(Dcm_DspRoutineInfoType_tst, TYPEDEF, DCM_INTERN_CONST) adrRoutineInfoRef_cpcst;
	P2FUNC( Std_ReturnType, TYPEDEF, adrCallRoutine_pfct) ( VAR(uint8, AUTOMATIC) ) ;
	boolean     flgStartRoutine_b;
	boolean     flgStopRoutine_b;
	boolean     flgStopRoutineOnSessionChange_b;
	boolean     flgReqSequenceErrorSupported_b;
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)

	uint8 		dataConfigMask_u8;
#endif
	boolean		dataReqRslt_b;
} Dcm_DspRoutineType_tst;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DspRoutineStatusType_ten, DCM_VAR) Dcm_RoutineStatus_aen[DCM_CFG_RC_NUMRIDS];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if(DCM_CFG_DSP_NUMISRIDAVAIL>0)
extern CONST (IsRIDAvailFnc_pf,DCM_CONST) Dcm_RIDIsAvail[DCM_CFG_DSP_NUMISRIDAVAIL];
#endif
extern CONST(Dcm_DspRoutineType_tst, DCM_CONST) Dcm_DspRoutine_cast[DCM_CFG_RC_NUMRIDS];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_NegativeResponseCodeType,DCM_VAR) 						Dcm_RCNegResCode_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint16,DCM_VAR) 											Dcm_RCCurrDataLength_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_OpStatusType,DCM_VAR)									Dcm_RCOpStatus_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern P2VAR(uint8,DCM_VAR,DCM_INTERN_DATA) 							Dcm_RCInPtr_pu8;
extern P2VAR(uint8,DCM_VAR,DCM_INTERN_DATA) 							Dcm_RCOutPtr_pu8;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(uint32,DCM_CODE) Dcm_RCGetSigVal_u32 ( VAR(DcmDspDataType,AUTOMATIC) dataSigType_en, VAR(uint16,AUTOMATIC) idxSignalIndex_u16);
extern FUNC(void,DCM_CODE) Dcm_RCSetSigVal ( VAR(DcmDspDataType,AUTOMATIC) dataSigType_en, VAR(uint16,AUTOMATIC) idxSignalIndex_u16, VAR(uint32,AUTOMATIC) dataSigVal_u32);
extern FUNC(void,DCM_CODE) Dcm_RoutineSetSesCtrlType (VAR(Dcm_SesCtrlType, AUTOMATIC) dataSesCtrlType_u8);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* DCM_CFG_DSP_ROUTINECONTROL_ENABLED */
#endif /* _DCMDSPUDS_RC_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.9.0.0; 0     30.12.2014 GET1COB
*   CSCRM00724044
* 
* AR40.8.0.0; 6     12.08.2014 PJR4KOR
*   CSCRM00706773
* 
* AR40.8.0.0; 5     17.07.2014 PJR4KOR
*   CSCRM00675277
* 
* AR40.8.0.0; 4     19.05.2014 GET1COB
*   CSCRM00653655
* 
* AR40.8.0.0; 3     17.05.2014 CRA4KOR
*   CSCRM00653003
* 
* AR40.8.0.0; 2     08.04.2014 GET1COB
*   CSCRM00620659
* 
* AR40.8.0.0; 1     13.03.2014 GET1COB
*   CSCRM00633091
* 
* AR40.8.0.0; 0     16.01.2014 GET1COB
*   CSCRM00587603
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
