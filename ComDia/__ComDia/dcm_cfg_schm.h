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
* $Class_____:H_TPL$
* $Name______:Dcm_Cfg_SchM$
* $Variant___:AR40.7.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/



#ifndef _DCM_CFG_SCHM_H
#define _DCM_CFG_SCHM_H


#include "rba_BswSrv.h"
#include "SchM.h"

/* SchM_Enter_Dcm_ExclusiveArea_0 and SchM_Exit_Dcm_ExclusiveArea_0 interrupt lock/unlock API has been used in the following cases  */
/* 1. This APIs are used while handling the statemachines of DSL.  																	*/
/*		1.1	It is used while updating the State variable of DSL ("stDslState_e")														*/
/*      1.2 It is used while updating the DSL state to start a new protocol during preemption ("stDslPreemptionState_e")				*/
/* 2.  This APIs are used while receiving a request and transmitting a response.													*/
/*		2.1 It is used while updating the copy of old active Tx PDU in DCM("dataOldtxPduId_u8")											*/
/*		2.2 It is used while updating the Tx/Rx PDUID on which the request was received("dataOldtxPduId_u8")							*/
/*		2.3 It is used while updating the active Roe's Rx PDU ID																	*/
/* 		2.4 It is used while updating the length of the request("request")															*/
/* 		2.5 It is used while updating the current active protocol and active service table("datActiveSrvtable_u8")					*/
/* 		2.6 It is used While updating the protocol,ConnectionID, TPSduLEngth elements of "Dcm_DsldGlobal_st" variable.				*/
/* 3. While updating the global timeout values p2, p2*, p3 of "Dcm_DsldTimer_st" variable. 											*/
/* 4. While locking out the session and security of the ECU (using "Dcm_DsldGlobal_st"),while resetting to default session from a
	  non-default session. 																											*/
/* 5. While updation of ROE state machine variable "Dcm_DsldRoeScheduler_st" and to enable the schedule and queue variables for ROE.							*/
/* 6. While over writing the "Dcm_RoeTransmitQueue_au8" buffer.																			*/
/* 7. While updating the DSD state machine variable "Dcm_DsldGlobal_st" for paged buffer handling.								   */
/* 8. While updating the DSL state machine variable "Dcm_DsldGlobal_st" for paged buffer handling.								   */

#define SchM_Enter_Dcm_DsldTimer_NoNest() RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_Dcm_DsldTimer_NoNest()  RBA_BSWSRV_RELEASE_LOCK_COMMON()

LOCAL_INLINE void SchM_Enter_Dcm_Global_NoNest(void);
LOCAL_INLINE void SchM_Exit_Dcm_Global_NoNest(void);


LOCAL_INLINE void SchM_Enter_Dcm_Global_NoNest(void)
{
    /*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();

}

LOCAL_INLINE void SchM_Exit_Dcm_Global_NoNest(void)
{
    /*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}


#endif /* _DCM_SCHM_H */
