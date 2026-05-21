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
* $Name______:DcmAppl_UserRIDModeRuleService$
* $Variant___:AR40.8.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rc_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

#if((DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF))

 /**
 * @ingroup DCM_TPL
 * DcmAppl_UserRIDModeRuleService :-\n
 * Function to do specific checks on the RID in  the routine control requests before processing the service.The ErrorCode parameter(Nrc_u8) needs to be updated by the application in case of failed checks.
 *
 * @param[in]     rid_u16 : RID under processing
 * @param[out]    Nrc_u8 : NRC to be set by the application
 * @retval        Std_ReturnType
 *                E_OK   : RID specific checks passed successfully \n
 *	              E_NOT_OK  : RID specific checks failed\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_UserRIDModeRuleService(P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8, VAR(uint16,AUTOMATIC) rid_u16, VAR(uint8,AUTOMATIC) subfunction_u8)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal_u8 = E_OK;
    PARAM_UNUSED(rid_u16);
    PARAM_UNUSED(subfunction_u8);

	*Nrc_u8= 0x00;
	/*TESTCODE-START
	retVal_u8=DcmTest_DcmAppl_UserRIDModeRuleService(Nrc_u8,rid_u16,subfunction_u8);
	TESTCODE-END*/
	return (retVal_u8);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

