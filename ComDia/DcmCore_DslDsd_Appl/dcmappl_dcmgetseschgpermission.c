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
* $Name______:DcmAppl_DcmGetSesChgPermission$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Dsc_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && ( DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF ) )


/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmGetSesChgPermission :\n
 *  Request to application, to check if the conditions allow to start requested session control.
 *  The application needs to provide this function as a callback function.
 *  DCM provides only an example of this function.
 *
 *
 * @param[in]           SesCtrlTypeActive   Active session control type value
 * @param[in]           SesCtrlTypeNew      Requested session control type value
 * @param[out]          ErrorCode
 * @retval          Permission of application.\n
 *                  E_OK: 						session can be started\n
 *                  DCM_E_SESSION_NOT_ALLOWED: 	session is not allowed to start\n
 *                  DCM_E_PENDING: 				Some more time required to change the requested session\n
 *
 * NOTE: DCM_E_FORCE_RCRRP should not be used as a return from this API\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmGetSesChgPermission(
										VAR(Dcm_SesCtrlType,AUTOMATIC) SesCtrlTypeActive,
										VAR(Dcm_SesCtrlType,AUTOMATIC) SesCtrlTypeNew,
										P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
										)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    PARAM_UNUSED(SesCtrlTypeActive);
    PARAM_UNUSED(SesCtrlTypeNew);
	*ErrorCode = 0x00;

	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_DcmGetSesChgPermission(SesCtrlTypeActive,SesCtrlTypeNew,ErrorCode);
	TESTCODE-END*/

    return (retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /*( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && ( DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF ) )*/


