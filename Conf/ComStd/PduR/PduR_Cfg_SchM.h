//<BASDKey>
//-----------------------------------------------------------------------------
// COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of its contents to
// others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
// Administrative Information (automatically filled in)
// $Domain____:BASD$
// $Namespace_:\Comp\PduR$
// $Class_____:H_TPL$
// $Name______:PduR_Cfg_SchM$
// $Variant___:AR40.10.0.0$
// $Revision__:0$
//-----------------------------------------------------------------------------
//</BASDKey>

#ifndef PDUR_CFG_SCHM_H
#define PDUR_CFG_SCHM_H

#include "SchM.h"
#include "rba_BswSrv.h"

extern rba_BswSrv_Lock_to PduR_Lock_st;

/* If the RTE code generation is Involved please include the below file */
//#include "SchM_PduR.h"

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockTpGatewayBuffer(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockTpGatewayBuffer(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockDisableRoutingNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockDisableRoutingNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockEnableRoutingNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockEnableRoutingNoNest(void);


LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTx(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTx(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTxConf(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTxConf(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockTpGatewayCopyRxData(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockTpGatewayCopyRxData(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockTpGatewayCopyTxDataNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockTpGatewayCopyTxDataNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTriggerTxNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTriggerTxNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTriggerTxConf(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTriggerTxConf(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockMcTpTxCopyTxData(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockMcTpTxCopyTxData(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockMcTpTxConf(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockMcTpTxConf(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockMCTxConfNoNest(void);
LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockMCTxConfNoNest(void);
// The integrator shall implement the particular services SchM_Enter and SchM_Exit.

// Since there is currently only one resource used (PDUR_RESOURCE), there is no need to consider the resource name

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTx(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTx(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTxConf(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTxConf(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTriggerTxConf(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTriggerTxConf(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockEnableRoutingNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockIFGatewayTriggerTxNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockDisableRoutingNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockDisableRoutingNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockMCTxConfNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockMCTxConfNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockIFGatewayTriggerTxNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockEnableRoutingNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockTpGatewayBuffer(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockTpGatewayBuffer(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockTpGatewayCopyRxData(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockTpGatewayCopyRxData(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockMcTpTxCopyTxData(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockMcTpTxCopyTxData(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockMcTpTxConf(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockMcTpTxConf(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
	    rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Enter_PduR_LockTpGatewayCopyTxDataNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockNonest(&PduR_Lock_st);
}

LOCAL_INLINE FUNC(void, PDUR_CODE) SchM_Exit_PduR_LockTpGatewayCopyTxDataNoNest(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockNonest(&PduR_Lock_st);
}

#endif /* _PDUR_CFG_SCHM_H */

// -------- END OF FILE -------------------------------------------------------
