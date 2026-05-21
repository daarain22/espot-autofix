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
* $Class_____:C_TPL$
* $Name______:DcmAppl_DcmGetP2Timings$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmGetP2Timings : This API is used to get the values of P2ServerMax and P2StarServer Max\n
 * when the vendor specific DiagnosticSessionControl service is configured.\n
 *
 * @param[in]  dataSessionId_u8    active session level
 * @param[out] adrP2Timing_pu32   Pointer to P2ServerMax value
 * @param[out] adrP2StarTiming_pu32 Pointer to P2StarServerMax value
 *
 * @retval     void
 *
 */
#if((DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)||(DCM_CFG_RESTORING_ENABLED != DCM_CFG_OFF))
#if(DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED == DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void, DCM_APPL_CODE) DcmAppl_DcmGetP2Timings(
                                        P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) adrP2Timing_pu32,
                                        P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) adrP2StarTiming_pu32,
                                        VAR(Dcm_SesCtrlType, AUTOMATIC) dataSessionId_u8
                                     )
{
	/*TESTCODE-START
		if(dataSessionId_u8 == 0x01)
	{
		*adrP2Timing_pu32 = 50000;
		*adrP2StarTiming_pu32= 5000000;
	}
	else
	{
		*adrP2Timing_pu32= 40000;
		*adrP2StarTiming_pu32= 4000000;
	}

	TESTCODE-END*/
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
