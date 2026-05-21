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
* $Domain____:BASD$Namespace_:
* $Class_____:H_TPL$Name______:
* $Variant___:AR40.10.0.0$Revision__:
**********************************************************************************************************************
</BASDKey>*/


#ifndef CANIF_CFG_SCHM_H
#define CANIF_CFG_SCHM_H

#include "SchM.h"

/* If the RTE code generation is Involved please include the below files */
#include "SchM_CanIf.h"
#include "SchM_Can.h"

#include "rba_BswSrv.h"

extern rba_BswSrv_Lock_to CanIf_Lock_st;

/* The integrator shall implement the particular services SchM_Enter and SchM_Exit */

/* Since there is currently only one resource used, there is no need to consider the resource name */

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_TxBufAccessNoNest(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_TxBufAccessNoNest(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_RxBufAccessNoNest(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_RxBufAccessNoNest(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_ControllerState(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_ControllerState(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_TxRxNotifNoNest(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_TxRxNotifNoNest(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_DynIdNoNest(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_DynIdNoNest(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_PNPduStatusNoNest(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_PNPduStatusNoNest(void);

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_TxMuxing(void);
LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_TxMuxing(void);



LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_TxBufAccessNoNest(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanIf_Lock_st);
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_TxBufAccessNoNest(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanIf_Lock_st);
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_RxBufAccessNoNest(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanIf_Lock_st);
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_RxBufAccessNoNest(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanIf_Lock_st);
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_ControllerState(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_ControllerState(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockCommon();
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanIf_Lock_st);
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanIf_Lock_st);
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_TxRxNotifNoNest(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanIf_Lock_st);
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_TxRxNotifNoNest(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanIf_Lock_st);
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_DynIdNoNest(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanIf_Lock_st);
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_DynIdNoNest(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanIf_Lock_st);
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_PNPduStatusNoNest(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanIf_Lock_st);
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_PNPduStatusNoNest(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanIf_Lock_st);
}


LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Enter_CanIf_TxMuxing(void)
{
    /* The integrator shall place here the code which would lock the interrupts */
    /*NOTE: This lock shall ensure to disable TX-request and TX-confirmation interrupts since this is used in
     * CanIf_Transmit() and CanIf_TxConfirmation(); else it would affect the TX-multiplexing behaviour.*/
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, CANIF_CODE) SchM_Exit_CanIf_TxMuxing(void)
{
    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockCommon();
}

#endif /* _CANIF_CFG_SCHM_H */


/*<BASDKey>
*********************************************************************************************************
* $History___:
*
* AR40.10.0.0; 0     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00611680	[CanIf][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00601711	[CanIf] Multi-Core Support
*   CSCRM00588419	[CanIf4.0] Defect correction [Can] pending Rx indication will
*   be processed by next Can Rx interrupt
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest
*   understanding
*   CSCRM00610596	[CanIf AR40]Add J1939Tp in the IF case of
*   CanIf_CfgC_TxPduCfg.xpt
*   CSCRM00599582	[CanIf]Update and extend content of _fs.XML documentation of
*   ComStd components
*   CSCRM00605299	[CanIf AR40]To fix code generation issues in CanIf
*   CSCRM00608086	[ComStd]CanIf: Service for CanIfTxPduTargetPduId ->
*   CanIfTxPduId conversion - Improvement
*
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00515861	[CanIf4.0]Support of OFFLINE_ACTIVE modes
*   CSCRM00540043	[ComStd_CanIf] move function switch from function declaration
*   into function definition
*   CSCRM00570851	[CanIf4.0] remove compiler warnings in CanIf COMP
*
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in
*   AR40.7.0.0 package.
*
* AR40.7.0.0; 0     22.03.2013 MOR5COB
*
*
* $
*********************************************************************************************************
</BASDKey>*/
