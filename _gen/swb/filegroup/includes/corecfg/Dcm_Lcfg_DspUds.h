/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef DCM_LCFG_DSPUDS_H
#define DCM_LCFG_DSPUDS_H
/*
 ***************************************************************************************************
 *    DCM Appl API Prototyes generated from configuration
 ***************************************************************************************************
*/
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(Std_ReturnType,DCM_APPL_CODE) Dcm_DidServices_F186_ReadData(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) adrData_pu8);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/***Extern declarations to obtain NRC value from the application in case of E_NOT_OK return from ReadData API ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE)  DcmAppl_DcmReadDataNRC(VAR(uint16,AUTOMATIC)Did,VAR(uint32,AUTOMATIC)DidSignalPosn,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);


 /***Extern declarations for XXX_ReadData of type USE_DATA_SYNCH_FNC ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf202_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf202_1_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf202_2_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf202_3_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf202_4_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf201_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0xf200_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1000_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_MIL_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1002_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1002_1_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1002_2_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1002_3_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1003_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_Cntr20msTask_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1005_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1006_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1006_1_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1007_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1008_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1008_1_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1008_2_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1009_0_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1009_1_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1009_2_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUDS_RDBI_ID_0x1009_3_ReadData (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C100h_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C101h_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C102h_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C103h_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_CALID_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_ADSDID_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_VIN_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EROTAN_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_RSCOTSN_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_PD_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSCBIdentification_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSBootCtrlIdentification_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSInfoBlockTTNumbers_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSInfoBlockTestResults_Read (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);

/***Extern declarations for XXX_ReadDataLength functions.***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSCBIdentification_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) DidLength);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSBootCtrlIdentification_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) DidLength);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSInfoBlockTTNumbers_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) DidLength);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_SSInfoBlockTestResults_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) DidLength);





/***Extern declarations for XXX_WriteData of type USE_DATA_SYNCH_FNC  and of fixed length ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C100h_Write (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C101h_Write (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C102h_Write (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_C103h_Write (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_VIN_Write (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);




/***Extern declarations for XXX_FreezeCurrentStateFnc of type USE_DATA_SYNCH_FNC ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_FCSF (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);


/***Extern declarations for XXX_ResetToDefaultFnc of type USE_DATA_SYNCH_FNC ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_RTDF (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);


/***Extern declarations for ReturnControlToEcuFnc of type USE_DATA_SYNCH_FNC ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_MIL_RCTECU (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_RCTECU (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);


/***Extern declarations for ShortTermAdjustmentFnc of type USE_DATA_SYNCH_FNC ***/
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_MIL_STA (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_STA (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);

/***Routine control Appl functions***/







/*** Extern declaration for DcmDspUds_Rid_0305_Result ***/
extern FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_Rid_0305_Result(
                         VAR(uint32, AUTOMATIC) dataIn1,

                         VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut1,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut2,
                         P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) dataOut3,
                          P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) CurrentDataLength,
                          CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode);


/*** Extern declaration for DcmDspUds_Rid_0305_Stop ***/
extern FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_Rid_0305_Stop(
                         VAR(uint32, AUTOMATIC) dataIn1,
                         VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut1,
                          CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode);


/*** Extern declaration for DcmDspUds_Rid_0305_Start ***/
extern FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_Rid_0305_Start(
                         VAR(uint32, AUTOMATIC) dataIn1,
                         VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut1,
                          CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode);







/***Seca dcmDspSecurityGetSeedFnc functions with Useport  USE_SYNCH_FNC ***/
extern FUNC(Std_ReturnType, DCM_APPL_CODE) DcmAppl_DcmGetSeed(VAR(Dcm_SecLevelType,AUTOMATIC) SecLevel_u8,VAR(uint8,AUTOMATIC) Seedlen_u8,VAR(uint8,AUTOMATIC) AccDataRecsize_u8,P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) SecurityAccessDataRecord,P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Seed,P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
/***Seca dcmDspSecurityCompareKeyFnc functions with Useport  USE_SYNCH_FNC ***/
extern FUNC(Std_ReturnType, DCM_APPL_CODE) DcmAppl_DcmCompareKey(VAR(uint8,AUTOMATIC) KeyLen,P2VAR(uint8,AUTOMATIC,DCM_INTERN_CONST) Key);

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* DCM_LCFG_DSPUDS_H */

