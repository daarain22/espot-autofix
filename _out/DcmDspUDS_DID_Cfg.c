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

#include "DcmDspUDS_DID_cfg.h"

/***********************************************/
/* Dummyfunctions if no ATS /AVS is configured */
/***********************************************/

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_MIL_STA( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) ControlOptionRecord , P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_MIL_RCTECU( P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_MIL_Read( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) Data)
{
	return (E_NOT_OK);
}

void DcmDspUds_DID_ATS_ResetAll(void) {

}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_EGR_STA( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) ControlOptionRecord , P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_EGR_RCTECU( P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);

}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_EGR_Read( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) Data)
{

	return (E_NOT_OK);

}

FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_FCSF (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{

	return (E_NOT_OK);

}

FUNC(Std_ReturnType,DCM_APPL_CODE) DcmDspUds_DID_EGR_RTDF (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);

}
/***************************************************************************************************
 *  Read function for AVS configuration with short name: Testx
 *
 *  and
 *
 *  Write function for AVS configuration with short name: Testx
 *
 ***************************************************************************************************/

FUNC(Std_ReturnType, DCM_CODE) DcmDspUds_DID_C100h_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_C100h_Write( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) Data , P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_CODE) DcmDspUds_DID_C101h_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_C101h_Write( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) Data , P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_CODE) DcmDspUds_DID_C102h_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_C102h_Write( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) Data , P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_CODE) DcmDspUds_DID_C103h_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
	return (E_NOT_OK);
}

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_DID_C103h_Write( P2VAR(uint8, DCM_VAR, DCM_INTERN_DATA) Data , P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_INTERN_DATA) ErrorCode)
{
	return (E_NOT_OK);
}

