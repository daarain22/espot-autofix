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
* $Name______:DcmAppl_DcmGetROEDidInfo$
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
 * DcmAppl_DcmGetROEDidInfo :-\n
 * This function is invoked by Dcm during INIT, in this call the DID info is passed to the application, if the application wants to activate the monitoring
 *  for a DID without onChangeOfDidIdenditifier call from the tester, the application can update the Roestate to be DCM_ROE_ACTIVE
 *  which is as good as simulating an activate event, if not they can leave it as it is.
 *
 * @param[in]     Did : DID to be monitored by ROE
 * @param[in]	  RoeeventID : RoeEventID configured for the DID.
 * @param[out]    Dcm_RoeStateType : Application to update the state of the ROE whether ACTIVE/UNACTIVE
 * @param[out]    RoeRxPduId : NRC to be set by the application
 * @retval        void
  *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmGetROEDidInfo( uint16 Did, uint8 RoeeventID,Dcm_RoeStateType* Roestate, PduIdType* RoeRxPduId)
{
    (void)(Did);
    (void)(RoeeventID);
    (void)(Roestate);
    (void)(RoeRxPduId);
	/*TESTCODE-START
	DcmTest_DcmAppl_DcmGetROEDidInfo( Did,RoeeventID,Roestate,RoeRxPduId);
	TESTCODE-END*/
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif
