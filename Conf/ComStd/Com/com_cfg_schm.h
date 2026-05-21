/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Com$
 * $Class_____:H_TPL$
 * $Name______:Com_Cfg_SchM$
 * $Variant___:AR40.16.0.3$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef _COM_SCHM_H
#define _COM_SCHM_H

#include "SchM.h"
/*This header file should be included if locks from "rba_srv" module needs to be invoked */
#include "rba_BswSrv.h"


/* If the RTE code generation is Involved please include the below file */
#include "SchM_Com.h"

#define SchM_Enter_Com_TxIpduProtArea(FUNCTIONNAME) SchM_Enter_Com_TxIpduProtArea_##FUNCTIONNAME()
#define SchM_Exit_Com_TxIpduProtArea(FUNCTIONNAME) SchM_Exit_Com_TxIpduProtArea_##FUNCTIONNAME()

#define SchM_Enter_Com_RxSigBuff(FUNCTIONNAME) SchM_Enter_Com_RxSigBuff_##FUNCTIONNAME()
#define SchM_Exit_Com_RxSigBuff(FUNCTIONNAME) SchM_Exit_Com_RxSigBuff_##FUNCTIONNAME()

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_INVALIDATESIGNAL(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_INVALIDATESIGNAL(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_MAINFUNCTIONROUTESIGNALS(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_MAINFUNCTIONROUTESIGNALS(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_MAINFUNCTIONTX(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_MAINFUNCTIONTX(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDDYNSIGNAL(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDDYNSIGNAL(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDIPDU(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDIPDU(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDSIGNAL(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDSIGNAL(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDSIGNALGRP(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDSIGNALGRP(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_TRIGGERTRANS(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_TRIGGERTRANS(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SIGTXCHANGEMODE(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SIGTXCHANGEMODE(void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_TXCONFIRMATION(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_TXCONFIRMATION(void);


LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxPduBuffer(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxPduBuffer(void);

#ifdef COM_TX_SIGNALGROUP
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxGrpSigBuffer(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxGrpSigBuffer(void);
#endif /* #ifdef COM_TX_SIGNALGROUP */

#ifdef COM_TXDOUBLEBUFFER
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxPduDoubleBuffer(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxPduDoubleBuffer(void);
#endif
#ifdef COM_RX_SIGNALGROUP
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxGrpSigSecBuff (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxGrpSigSecBuff (void);
#endif /* #ifdef COM_RX_SIGNALGROUP */

#ifdef COM_RX_SIGNALGROUP
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxGrpSigBuff(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxGrpSigBuff (void);
#endif /* #ifdef COM_RX_SIGNALGROUP */

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigBuff_MAINFUNCTIONRX (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigBuff_MAINFUNCTIONRX (void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigBuff_RECEIVESIGNAL (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigBuff_RECEIVESIGNAL  (void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigBuff_RXINDICATION (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigBuff_RXINDICATION (void);

#ifdef COM_RX_DYNAMIC_SIGNAL_SUPPORT
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigDynBuff (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigDynBuff (void);
#endif /* #ifdef COM_RX_DYNAMIC_SIGNAL_SUPPORT */

#ifdef COM_RxSigUpdateTimeout
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigToTicks (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigToTicks (void);
#endif /* #ifdef COM_RxSigUpdateTimeout */

#ifdef COM_RxSigGrpUpdateTimeout
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigGrpToTicks(void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigGrpToTicks(void);
#endif /*#ifdef COM_RxSigGrpUpdateTimeout*/

#ifdef COM_SIGNALGATEWAY
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigGwQueueProtArea (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigGwQueueProtArea (void);

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigGwMcLockProtArea (void);
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigGwMcLockProtArea (void);

#endif /* #ifdef COM_SIGNALGATEWAY */
/* NOTE to Integrator : These below Exclusive areas can be defined depending on the project scenario,
 */

/* NOTE on Exclusive area SchM_Enter_Com_TxDoubleBufferNoNest:
 * If the project uses double buffer and alive counters(counters are updated in call-out functions
 * which is called in Com_SendIpdu()), then due to trigger transmit interrupt it is possible that
 * frame with same counter is transmitted twice.
 * To avoid this behaviour enable this exclusive area
 * IMP : If exclusive area SchM_Enter_Com_TxDoubleBufferNoNest is active, please ensure that exclusive area
 * SchM_Enter_Com_TxDoubleBufferRepErrNoNest is inactive.
 */
#ifdef COM_TXDOUBLEBUFFER
/* NOTE on exclusive area SchM_Enter_Com_TxPduDoubleBufferNoNest:
 * If double buffer is used and the mentioned behavior in the NOTE section of SchM_Enter_Com_TxDoubleBuffer is not
 * required, then please disable exclusive area SchM_Enter_Com_TxDoubleBuffer & enable SchM_Enter_Com_TxPduBufferNoNest
  * Write Operation:
 * 1) Com_MainfunctionTx
 * 2) Com_SendSignal
 * 3) Com_TriggerIpduSend
 * 4) Com_SendSignalGroup
 * Read Operation :
 * 1) Com_TriggerTransmit
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxPduDoubleBuffer(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxPduDoubleBuffer(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #ifdef COM_TXDOUBLEBUFFER */

/* NOTE on Exclusive area INVALIDATESIGNAL:
Resource:
Tx Ipdu buffer: The signal value is being updated in the Tx Ipdu buffer
Scenario:
The below are the possibilites of shared resource access(Inconsistent Tx Ipdu data)
If any other signal of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_SendDynSignal
 *   a. If a dynamic signal update is called for a signal from the same Ipdu
 * 2) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger- Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the stack
 * 3) Com_SendSignal
 *   a. If a signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignalGroup
 *   a. If a signal group update is called for a signal group from the same Ipdu
 * Read Operation :
 * 1) Com_TriggerTransmit
 *   a.The data of the Ipdu could be read here
 */

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_INVALIDATESIGNAL (void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_INVALIDATESIGNAL (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}

/* NOTE on Exclusive area MAINFUNCTIONROUTESIGNALS:
Resource:
Tx Ipdu buffer: The Data from Tx shadow buffer is getting copied to the Tx Ipdu buffer
Scenario:
The below are the possibilites of shared resource access(Inconsistent Tx Ipdu data)
If any other signal of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_SendDynSignal
 *   a. If a dynamic signal update is called for a signal from the same Ipdu
 * 2) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 3) Com_SendSignal
 *   a. If a signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignalGroup
 *   a. If a signal group update is called for a signal group from the same Ipdu
 * Read Operation :
 * 1) Com_TriggerTransmit
 *   a.The data of the Ipdu could be read here
 * 2) Com_SigTxChangeMode
 *   a.The data of the Individual groups signals is fetched to evaluate TMS
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_MAINFUNCTIONROUTESIGNALS(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_MAINFUNCTIONROUTESIGNALS(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area MAINFUNCTIONTX:
Resource:
Tx Ipdu based flags and timers: Tx Ipdu based flags and timers: The set of Tx Timers and Tx flags are updated
Scenario:
The below are the possibilites of shared resource access
 * Write Operation:
 * 1) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 2) Com_SigTxChangeMode
 *   a. a set of tx timers and Tx Flags are updated
 * 3) Com_TxConfirmation
 *   a. a set of tx timers and Tx Flags are updated
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_MAINFUNCTIONTX(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_MAINFUNCTIONTX(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area SENDDYNSIGNAL:
Resource:
Tx Ipdu buffer: The Data is updated into the Tx Ipdu buffer for a Dynamic signal
Scenario:
The below are the possibilites of shared resource access(Inconsistent Tx Ipdu data)
If any other signal/Signal group of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_InvalidateSignal
 *   a. If a signal update is called for a signal from the same Ipdu with invalid value
 * 2) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 3) Com_SendSignal
 *   a. If a signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignalGroup
 *   a. If a signal group update is called for a signal group from the same Ipdu
 * 5)Com_MainfunctionRouteSignals:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu
 * Read Operation :
 * 1) Com_TriggerTransmit
 *   a.The data of the Ipdu could be read here
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDDYNSIGNAL(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDDYNSIGNAL(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area SENDIPDU:
Resource:
Tx Ipdu buffer: a. The Data is updated into the Tx Ipdu buffer via Ipdu callout
Tx Ipdu buffer: b. Data is read by the other ComStack modules.
Scenario:
The below are the possibilites of shared resource access(Inconsistent Tx Ipdu data)
If any other signal/Signal group of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_InvalidateSignal
 *   a. If a signal update is called for a signal from the same Ipdu with invalid value
 * 2) Com_SendSignal
 *   a. If a signal update is called for a signal from the same Ipdu
 * 3) Com_SendDynSignal
 *   a. If a dynamic signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignalGroup
 *   a. If a signal group update is called for a signal group from the same Ipdu
 * 5)Com_MainfunctionRouteSignals:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu
 * Read Operation :
 * 6) Com_TriggerTransmit
 *   a.The data of the Ipdu could be read here
 * 7) Com_SigTxChangeMode
 *   a. The data of signal group buffers is read here
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDIPDU_DATA(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDIPDU_DATA(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area SENDIPDU_TXFLAGS:
Resource:
Tx Ipdu based flags and timers: The set of Tx Timers and Tx flags are updated
Scenario:
The below are the possibilites of shared resource access
 * Write Operation:
 * 1) Com_MainfunctionTx
 *   a. The Tx Ipdu data and Tx Flags are updated
 * 2) Com_SigTxChangeMode
 *   a. a set of tx timers and Tx Flags are updated when called from Com_SendSignal/Com_SendSignalGroup
 * 3) Com_TxConfirmation
 *   a. a set of tx timers and Tx Flags are updated
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDIPDU_TXFLAGS(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDIPDU_TXFLAGS(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area SENDSIGNAL:
Resource:
Tx Ipdu buffer: The Data is updated into the Tx Ipdu buffer for a signal
Scenario:
The below are the possibilites of shared resource access(Inconsistent Tx Ipdu data)
If any other signal/Signal group of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_InvalidateSignal
 *   a. If a signal update is called for a signal from the same Ipdu with invalid value
 * 2) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 3) Com_SendDynSignal
 *   a. If a dynamic signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignalGroup
 *   a. If a signal group update is called for a signal group from the same Ipdu
 * 5)Com_MainfunctionRouteSignals:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu
 * Read Operation :
 * 1) Com_TriggerTransmit
 *   a.The data of the Ipdu could be read here
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDSIGNAL(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDSIGNAL(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area SENDSIGNALGRP:
Resource:
Tx Ipdu buffer: The Data is updated into the Tx Ipdu buffer for a signal group from a shadow buffer
Scenario:
The below are the possibilites of shared resource access (Inconsistent Tx Ipdu data)
If any other signal/Signal group of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_InvalidateSignal
 *   a. If a signal update is called for a signal from the same Ipdu with invalid value
 * 2) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 3) Com_SendDynSignal
 *   a. If a dynamic signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignal
 *   a. If a signal update is called for a signal  from the same Ipdu
 * 5)Com_MainfunctionRouteSignals:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu
 * Read Operation :
 * 1) Com_TriggerTransmit
 *   a.The data of the Ipdu could be read here
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SENDSIGNALGRP(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SENDSIGNALGRP(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area TRIGGERTRANSMIT:
Resource:
Tx Ipdu buffer: The Data is being read from the Tx Ipdu buffer
Scenario:
The below are the possibilites of shared resource access (Inconsistent read of Tx Ipdu data)
If any other signal/Signal group of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1) Com_InvalidateSignal
 *   a. If a signal update is called for a signal from the same Ipdu with invalid value
 * 2) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 3) Com_SendDynSignal
 *   a. If a dynamic signal update is called for a signal from the same Ipdu
 * 4) Com_SendSignal
 *   a. If a signal update is called for a signal  from the same Ipdu
 * 5)Com_MainfunctionRouteSignals:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu
 * 6) Com_SendSignalGroup
 *   a. If a signal group data update is called for a signal group  from the same Ipdu
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_TRIGGERTRANSMIT(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_TRIGGERTRANSMIT(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area SIGTXCHANGEMODE:
Resource:
Tx Ipdu based flags and timers: The set of Tx Timers and Tx flags are updated + Read operation of Tx group signal shadow buffers
Scenario:
The below are the possibilites of shared resource access(Inconsistent read of Tx Ipdu data)
If any other signal of a this particular Ipdu is being updated by any of the below API's
 * Write Operation:
 * 1)Com_MainfunctionRouteSignals:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu, this could result in inconsistent read here
 * 2)Com_SendSignalGroup:
 *   a. If a signal group data update is triggered for a signal group from the same Ipdu
 * 3) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 4) Com_MainfunctionTx
 *   a. a set of tx timers and Tx Flags are updated
 * 5) Com_TxConfirmation
 *   a. a set of tx timers and Tx Flags are updated
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_SIGTXCHANGEMODE(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_SIGTXCHANGEMODE(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area TXCONFIRMATION:
Resource:
Tx Ipdu based flags and timers: The set of Tx Timers and Tx flags are updated
Scenario:
The below are the possibilites of shared resource access
 * Write Operation:
 * 1) Com_SendIPdu
 *   a. If the transmission is initiated for the Ipdu from Com_MainfunctionTx/Event trigger then Callout can update Tx Ipdu
 *   b. The Tx Ipdu data can be updated by other modules along the communication stack
 * 2) Com_SigTxChangeMode
 *   a. a set of tx timers and Tx Flags are updated when called from Com_SendSignal/Com_SendSignalGroup
 * 3) Com_MainfunctionTx
 *   a. a set of tx timers and Tx Flags are updated
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxIpduProtArea_TXCONFIRMATION(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxIpduProtArea_TXCONFIRMATION(void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}

#ifdef COM_TX_SIGNALGROUP
/* NOTE on Exclusive area of GRPSIGNALBUFFER: Can be generated
 * The Group signal shadow buffer is read/written as below
 * Write Operation:
 * 1) Com_InvalidateShadowSignal
 * 2) Com_UpdateShadowSignal
 * Read Operation :
 * 1) Com_SendSignalGroup
 * 2) Com_IPduGroupControl to change the state of a Ipdu group to Started.
 */

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_TxGrpSigBuffer(void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_TxGrpSigBuffer(void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #ifdef COM_TX_SIGNALGROUP */

/* NOTE on Exclusive area of RXIPDUBUFFER:
 * The Rx Ipdu buffer is written in Com_RxIndication
 * The same data buffer is Read Com_MainFunctionRx for deferred processing

 * If there is a possibility that the above API can interrupt each other for Rx IPdu buffer access,
 * then this exclusive area needs to be enabled in Com_Cfg_SchM.h file.
 */

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxPduBuffer(void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxPduBuffer(void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}




#ifdef COM_RxSigUpdateTimeout
/* NOTE on Exclusive area of SigUpdatebitTimer: Can be generated
 * The Group signal shadow buffer is read/written as below
 * Write Operation:
 * 1) Com_ReceptionDMControl
 * 2) Com_MainFunctionRx
 * 3) Com_RxIndication
 * Read Operation :
 * 1) Com_ReceptionDMControl
 * 2) Com_MainFunctionRx
 * 3) Com_RxIndication
 * */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigToTicks (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigToTicks (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #ifdef COM_RxSigUpdateTimeout */

#ifdef COM_RxSigGrpUpdateTimeout
/* NOTE on Exclusive area of SigUpdatebitTimer: Can be generated
 * The Group signal shadow buffer is read/written as below
 * Write Operation:
 * 1) Com_ReceptionDMControl
 * 2) Com_MainFunctionRx
 * 3) Com_RxIndication
 * Read Operation :
 * 1) Com_ReceptionDMControl
 * 2) Com_MainFunctionRx
 * 3) Com_RxIndication
 * */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigGrpToTicks (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigGrpToTicks (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /*#ifdef COM_RxSigGrpUpdateTimeout */

/* NOTE on Exclusive area MAINFUNCTIONRX:
Resource:
Rx Signal buffer: 	  1. The Rx signal buffer is updated here in case of timeout
Rx Timeout operation: 2. Rx Timeout operation consistency is to be ensured using this lock
Scenario:
The below are the possibilites of shared resource access
 * Write Operation:
 * 1) Com_RxIndication
 *   a. Signal data is updated per signal into the signal buffers
 *   b. Signal data is updated for float signals
 *	Read Operation:
 * 2) Com_ReceiveSignal
 *   a. Signal data is read from the signal buffers.
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigBuff_MAINFUNCTIONRX (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigBuff_MAINFUNCTIONRX (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area RXINDICATION:
Resource:
Rx Signal buffer: 	1. The Rx signal buffer is updated here in case of Ipdu reception
Scenario:
The below are the possibilites of shared resource access
 * Write Operation:
 * 1) Com_MainfunctionRx
 *   a. Signal data is updated per signal after timeout
 *	Read Operation:
 * 2) Com_ReceiveSignal
 *   a. Signal data is read from the signal buffers.
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigBuff_RXINDICATION (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigBuff_RXINDICATION (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
/* NOTE on Exclusive area RECEIVESIGNAL :
Resource:
1. The Rx signal buffer is read here after Ipdu reception
Scenario:
The below are the possibilites of shared resource access
 * Write Operation:
 * 1) Com_MainfunctionRx
 *   a. Signal data is updated per signal after timeout
 * 2) Com_RxIndication
 *   a. Signal data is updated per signal into the signal buffers
 *   b. Signal data is updated for float signals
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigBuff_RECEIVESIGNAL (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigBuff_RECEIVESIGNAL  (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#ifdef COM_RX_DYNAMIC_SIGNAL_SUPPORT
/* NOTE on Exclusive area of Rx Signal buffer: Can be generated
 * The application buffer is updated here, and the protection is intended for Rx dynamic signal buffer
 * Write Operation:
 * 1) Com_RxIndication
 * Read Operation :
 * 1) Com_ReceiveSignal
 */
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigDynBuff (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigDynBuff (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #ifdef COM_RX_DYNAMIC_SIGNAL_SUPPORT */

#ifdef COM_RX_SIGNALGROUP
/* NOTE on Exclusive area of RXGRPSIGNALSECONDBUFFER: Can be generated
 * The Group signal shadow buffer is read/written as below
 * Write Operation:
 * 1) Com_RxIndication
 * 2) Com_MainfunctionRx
 * Read Operation :
 * 1) Com_ReceiveSignalGroup
 */
/* As the lock is around the loop for all the group signals the Interrupt locking time can vary*/
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxGrpSigSecBuff (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxGrpSigSecBuff(void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #ifdef COM_RX_SIGNALGROUP */

#ifdef COM_RX_SIGNALGROUP
/* NOTE on Exclusive area of Rx group Signal buffer: Can be generated
 * The application buffer is updated here, and the protection is intended for Rx group signal buffer
 * Write Operation:
 * 1) Com_ReceiveSignalGroup
 * Read Operation :
 * 1) Com_ReceiveShadowSignal
 */
/* As the lock is around the loop for all the group signals the Interrupt locking time can vary*/
LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxGrpSigBuff (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxGrpSigBuff (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #ifdef COM_RX_SIGNALGROUP */

#if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY)
/* NOTE on Exclusive area updating the queue:
 * If there is a possibility that this below APIs can interrupt Com_mainfucntionTx
 * The TXTIMEOUT timer is read/written as below
 * Write Operation:
 * 1) Com_MainfunctionRx
 * 2) Com_RxIndication (Multiple Calls of Com_RxIndication)
 * Read Operation :
 * 1) Com_MainfunctionRouteSignals
 */

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigGwQueueProtArea (void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigGwQueueProtArea (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}

/* NOTE on Exclusive area when accessing the Gw buffers of signals -- This is a multicore lock:
 * If there is a possibility that in an explicit multi-core scenario
 * Write Operation:
 * 1) Com_RxIndication (Multiple Calls of Com_RxIndication) in one core
 * Read Operation :
 * 1) Com_MainfunctionRouteSignals in other core
 * There can be inconsitencies in the data access, hence this area is enabled
 */

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Enter_Com_RxSigGwMcLockProtArea (void)
{
	/*The integrator shall place his code here which would disable/lock the interrupt*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, COM_CODE) SchM_Exit_Com_RxSigGwMcLockProtArea (void)
{
	/*The integrator shall place his code here which would enable/unlock the interrupt*/
    rba_BswSrv_ReleaseLockCommon();
}
#endif /* #if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY)*/

#endif /* _SCHM_COM_H */
/*<BASDKey>
*********************************************************************************************************
* $History___:
*
* AR40.16.0.3; 0     27.04.2015 BSH4KOR
*   CSCRM00856872;CSCRM00850445;CSCRM00812627;CSCRM00856806
*
* AR40.16.0.2; 0     20.03.2015 KHS4KOR
*   CSCRM00799424	Com4.0: Fix the defect CSCRM00797304
*
* AR40.16.0.1; 0     19.02.2015 KHS4KOR
*   CSCRM00763837	[ComStd][ComVeh][Com]Applizierbarkeit der Senderate der
*   CAN-Frames
*   CSCRM00771635	[Com AR40]Grouping of Interrupt Lock shall be configurable by
*   Project
*   CSCRM00775599	[ComStd]BSW03/15 COM Buffer im Inca Sichtbar machen
*   CSCRM00706772	[ComStd]ComSrv: Provide delievery note in ARML format as
*   described in CDG documentation process
*   CSCRM00780972	[AEEE-Pro] : *Cfg_BSWMD.arxml not getting registered to
*   MetaDataFramework in AEEE-Pro
*   CSCRM00761166	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00774144	[ComStd]Integration activities for AR40.16.0.1
*   CSCRM00782161	[ComStd]Correct CLF of ComStd package to allow variant control
*    via project
*   CSCRM00788005	[ComStd][rba_Nds][rba_ComScl] Integrate rba_Nds and rba_ComScl
*    into BASD (PAC:ComStd AR40.16.0.1)
*   CSCRM00715362	[CUBAS_ComSrv] MSR Docu format (*_fs.xml) --> AUTOSAR Docu
*   format (*_BswDoc.arxml)
*
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00759293	[CUBAS_Com]All comstack components have to create the
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00765398	[ComStd][ComSrv] Update doors specifications for Aspice
*   compliant - Part1
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
*
* AR40.15.2.0; 0     08.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
*
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding
*   PostBuildSelectable support, only AR4.0
*
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00621295	[Com Ar40]Optimize OAW Scripts to accelerate generation of
*   C-Code
*   CSCRM00675923	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00672785	[Com-AR40] Com_Constraints.ext: ComSignals - Validation Error
*   CSCRM00683412	[Com40]BSWDM shall contain the configured value fo the main
*   cycle.
*   CSCRM00678330	[COM Ar40]BSW03/14 ComStack BMW Anpassung fuer _PduControl
*   _PduCtrl_C - Platform
*   CSCRM00683522	[ComStd]BSW03/14 ComStack BMW Anpassung fuer
*   Com_TriggerTransmit - Platform
*   CSCRM00682381	[ComStd]BSW03/14 ComStack BMW Anpassung fuer kein Warning bei
*   konfiguierter aber nicht vorhandener PDU Gruppe - Platform
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
*
* AR40.11.0.0; 0     28.03.2014 BSH4KOR
*   CSCRM00649767	Com: Fix Defect in Com : CSCRM00649776
*   CSCRM00636453	Com4.0: Fix MemMap issue
*   CSCRM00648647	[Com]Release Activities for March Baseline
*   CSCRM00646062	[ComStd]Correct the wrong forwarding value to
*   demRbEventChangedOutsideOfRunningOS per Dem paramdef
*   CSCRM00648467	[ComStd 4.0] Prepare Integration stand for March baseline.
*   CSCRM00648369	[ComStd] Fix the problem in oaw forwarding script when Dem
*   module paramdef is not present.
*
* AR40.10.0.0; 1     01.01.2014 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594522	[ComStd]Update and extend content of _fs.XML documentation of
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest
*   understanding
*   CSCRM00587994	[Com4.0] Multi-Core Support
*   CSCRM00612067	[Com 4.0] Fix Errata 3815
*   CSCRM00587988	[COM40]Optimize of Com_Cfg_SchM.h_tpl
*
* AR40.10.0.0; 0     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594522	[ComStd]Update and extend content of _fs.XML documentation of
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest
*   understanding
*   CSCRM00587994	[Com4.0] Multi-Core Support
*   CSCRM00612067	[Com 4.0] Fix Errata 3815
*   CSCRM00587988	[COM40]Optimize of Com_Cfg_SchM.h_tpl
*
* $
*********************************************************************************************************
</BASDKey>*/
