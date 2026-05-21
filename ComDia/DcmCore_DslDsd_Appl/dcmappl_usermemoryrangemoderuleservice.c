/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_UserMemoryRangeModeRuleService$
* $Variant___:AR40.8.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Uds_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

#if (((DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)))

 /**
 * @ingroup DCM_TPL
 * DcmAppl_UserMemoryRangeModeRuleService :-\n
 * Function to do specific checks on the DID read/write/control operation before processing the service.The ErrorCode parameter(Nrc_u8) needs to be updated by the application in case of failed checks.
 *
 * @param[in]     adrMemoryAddress_u32 : Address location from which data should be read/written
 * @param[in]     dataDataLength_u32 :length of the data to be read/written
 * @param[in]     dataDirection_en: Indicates whether the memory location is being read/written (DCM_SUPPORT_READ/DCM_SUPPORT_WRITE)
 * @param[out]    Nrc_u8 : NRC to be set by the application
 * @retval        Std_ReturnType
 *                E_OK   : Memory location specific checks passed successfully \n
 *	              E_NOT_OK  : Memory location specific checks failed\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_CODE) DcmAppl_UserMemoryRangeModeRuleService(P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8,VAR(uint32,AUTOMATIC) adrMemoryAddress_u32,VAR(uint32,AUTOMATIC) dataDataLength_u32,VAR(Dcm_Direction_t,AUTOMATIC) dataDirection_en)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal_u8;
    PARAM_UNUSED(adrMemoryAddress_u32);
    PARAM_UNUSED(dataDataLength_u32);
    PARAM_UNUSED(dataDirection_en);
	retVal_u8 = E_OK;
	*Nrc_u8= 0x00;
	/*TESTCODE-START
	retVal_u8=DcmTest_DcmAppl_UserMemoryRangeModeRuleService(Nrc_u8,adrMemoryAddress_u32,dataDataLength_u32,dataDirection_en);
	TESTCODE-END*/
	return (retVal_u8);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

