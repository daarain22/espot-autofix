/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\CanTp$
 * $Class_____:H_TPL$
 * $Name______:CanTp_Cfg_SchM$
 * $Variant___:AR40.7.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef __CANTP_CFG_SCHM_H__
#define __CANTP_CFG_SCHM_H__

#include "ComStack_Types.h"
#include "rba_BswSrv.h"
/* SchM_Enter_CanTp_ProtArea and SchM_Exit_CanTp_ProtArea is used for interrupt locking/unlocking by the CanTp module using the COMMON lock (for multi-core implementation)*/
/* SchM_Enter_CanTp_ProtAreaNoNest and SchM_Exit_CanTp_ProtAreaNoNest is used for interrupt locking/unlocking by the CanTp module using the NONEST lock (for multi-core implementation)*/
/* The integrator shall use the above nomenclature if implementing the application that triggers CanTp is in single core or multi core but the functions SchM_Enter_CanTp_ProtArea_MC & SchM_Exit_CanTp_ProtArea_MC should be used only in a multi core implementation
 moreover, these functions should be mapped to COMMON lock in a multi-core architecture,whereas in a single core architecture these functions shall be left blank*/

LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_TmrLockforMultiCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_TmrLockforMultiCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_TmrLockforSingleCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_TmrLockforSingleCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_LockforMultiCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_LockforMultiCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_LockforSingleCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_LockforSingleCore(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_LockforSingleCore_NoNest(void);
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_LockforSingleCore_NoNest(void);

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_TmrLockforMultiCore(void)
{
    /*The integrator shall place his code here which would disable/lock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvGetLockCommon();
#else
    /* No Function to call*/
#endif

}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_TmrLockforMultiCore(void)
{
    /*The integrator shall place his code here which would enable/unlock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvReleaseLockCommon();
#else
    /* No Function to call*/
#endif

}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_TmrLockforSingleCore(void)
{
    /*The integrator shall place his code here which would disable/lock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to be called here */
#else
    rba_BswSrv_PrvGetLockCommon();
#endif

}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_TmrLockforSingleCore(void)
{
    /*The integrator shall place his code here which would enable/unlock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to be called here */
#else
    /* No Function to be called here */
    rba_BswSrv_PrvReleaseLockCommon();
#endif

}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_LockforMultiCore(void)
{
    /*The integrator shall place his code here which would disable/lock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvGetLockCommon();
#else
    /* No Function to call*/
#endif
}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_LockforMultiCore(void)
{
    /*The integrator shall place his code here which would enable/unlock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvReleaseLockCommon();
#else
    /* No Function to call*/
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_LockforSingleCore(void)
{
    /*The integrator shall place his code here which would disable/lock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to be called here */
#else
    rba_BswSrv_PrvGetLockCommon();
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_LockforSingleCore(void)
{
    /*The integrator shall place his code here which would enable/unlock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to be called here */
#else
    /* No Function to be called here */
    rba_BswSrv_PrvReleaseLockCommon();
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Enter_CanTp_LockforSingleCore_NoNest(void)
{
    /*The integrator shall place his code here which would disable/lock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to be called here */
#else
    rba_BswSrv_PrvGetLockCommon();
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, CANTP_CODE) SchM_Exit_CanTp_LockforSingleCore_NoNest(void)
{
    /*The integrator shall place his code here which would enable/unlock the interrupt*/
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to be called here */
#else
    /* No Function to be called here */
    rba_BswSrv_PrvReleaseLockCommon();
#endif
}

#endif /* __CANTP_CFG_SCHM_H__ */

