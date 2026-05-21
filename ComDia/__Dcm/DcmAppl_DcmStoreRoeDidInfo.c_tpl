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
* $Name______:DcmAppl_DcmStoreRoeDidInfo$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Roe_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)

#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)


 /**
 * @ingroup DCM_TPL
 * DcmAppl_DcmStoreRoeDidInfo :-\n
 * Function to do specific checks on the subfunction parameter before processing the service.The ErrorCode parameter(Nrc_u8) needs to be updated by the application in case of failed checks.
 *
 * @param[in]       DID : DID to be monitored by ROE
 * @param[in]	    Subfunc_u8 : Subfunction of the service under process
 * @param[in]       Subfunc_u8 : Subfunction of the service under process
 * @param[in]       Subfunc_u8 : Subfunction of the service under process
 * @param[in]       Subfunc_u8 : Subfunction of the service under process
 * @param[inout]    None
 * @param[out]      None
 * @retval          Std_ReturnType
 *                  E_OK   :    storing event successful.
 *	                E_NOT_OK  : Storing event not ok, NRC 0x10 will be triggered by DCM service
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmStoreRoeDidInfo( uint16 Did, uint8 RoeeventID, Dcm_RoeStateType Roestate, PduIdType RoeRxPduId,boolean dspRoeStorageState_b)
{
	VAR(Std_ReturnType,AUTOMATIC) retVal_u8 = E_OK;
    (void)(Did);
    (void)(RoeeventID);
    (void)(Roestate);
    (void)(RoeRxPduId);
    (void)(dspRoeStorageState_b);
	/*TESTCODE-START
	retVal_u8=DcmTest_DcmAppl_DcmStoreRoeDidInfo( Did, RoeeventID, Roestate, RoeRxPduId,dspRoeStorageState_b);
	TESTCODE-END*/
	return (retVal_u8);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif
