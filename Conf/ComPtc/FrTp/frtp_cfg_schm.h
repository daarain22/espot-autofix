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
* $Namespace_:\Comp\FrTp$
* $Class_____:H_TPL$
* $Name______:FrTp_Cfg_SchM$
* $Variant___:AR40.7.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#ifndef __FRTP_CFG_SCHM_H__
#define __FRTP_CFG_SCHM_H__

#include "ComStack_Types.h"
#include "rba_BswSrv.h"
/* SchM_Enter_FrTp_ProtArea and SchM_Exit_FrTp_ProtArea is used for interrupt locking/unlocking by the FrTp module using the COMMON lock (for multi-core implementation)*/
/* SchM_Enter_FrTp_ProtAreaNoNest and SchM_Exit_FrTp_ProtAreaNoNest is used for interrupt locking/unlocking by the FrTp module using the NONEST lock (for multi-core implementation)*/
/* The integrator shall use the above nomenclature if implementing the application that triggers FrTp is in single core or multi core but the functions SchM_Enter_FrTp_ProtArea_MC & SchM_Exit_FrTp_ProtArea_MC should be used only in a multi core implementation
   moreover, these functions should be mapped to COMMON lock in a multi-core architecture,whereas in a single core architecture these functions shall be left blank*/


LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForSingleCoreNoNest (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForSingleCoreNoNest (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForSingleCore (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForSingleCore (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForMultiCoreNoNest_MC (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForMultiCoreNoNest_MC (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForMultiCore_MC (void);
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForMultiCore_MC (void);



/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForSingleCoreNoNest (void)
{
    /* this lock is used for single core environment only, user can place locking procedures here.  For Multi core environment keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to call*/
#else
    rba_BswSrv_PrvGetLockCommon();
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForSingleCoreNoNest (void)
{
    /* this lock is used for single core environment only, user can place locking procedures here.  For Multi core environment keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to call*/
#else
    rba_BswSrv_PrvReleaseLockCommon();
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForSingleCore (void)
{
    /* this lock is used for single core environment only, user can place locking procedures here.  For Multi core environment keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to call*/
#else
    rba_BswSrv_PrvGetLockCommon();
#endif
}

/* Single Core Lock. To be left blank in multi core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForSingleCore (void)
{
    /* this lock is used for single core environment only, user can place locking procedures here.  For Multi core environment keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    /* No Function to call*/
#else
    rba_BswSrv_PrvReleaseLockCommon();
#endif
}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForMultiCoreNoNest_MC (void)
{
    /* this lock is used only for multi core environment, user can place locking procedures for Multi core here. For Single core keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvGetLockCommon();
#else
    /*no function call*/
#endif
}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForMultiCoreNoNest_MC (void)
{
    /* this lock is used only for multi core environment, user can place locking procedures for Multi core here. For Single core keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvReleaseLockCommon();
#else
    /*no function call*/
#endif
}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Enter_FrTp_LockForMultiCore_MC (void)
{
    /* this lock is used only for multi core environment, user can place locking procedures for Multi core here. For Single core keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvGetLockCommon();
#else
    /*no function call*/
#endif
}

/* Multi Core Lock. To be left blank in Single core environment */
LOCAL_INLINE FUNC(void, FRTP_CODE) SchM_Exit_FrTp_LockForMultiCore_MC (void)
{
    /* this lock is used only for multi core environment, user can place locking procedures for Multi core here. For Single core keep it blank */
#if (MCU_RB_NR_OF_AVL_CORES > 1)
    rba_BswSrv_PrvReleaseLockCommon();
#else
    /*no function call*/
#endif
}

#endif /* __FRTP_CFG_SCHM_H__ */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
*
* AR40.7.0.0; 4     23.12.2013 PMJ3KOR
*   CSCRM00606394
*
* AR40.7.0.0; 3     22.11.2013 PMJ3KOR
*   CSCRM00593179
*
* AR40.7.0.0; 2     20.11.2013 PMJ3KOR
*   CSCRM00593179
*
* AR40.7.0.0; 1     22.10.2013 PMJ3KOR
*   CSCRM00561062 CSCRM00582652 : Multicore Support and bugfix errata 3697
*
* AR40.7.0.0; 0     31.07.2013 PMJ3KOR
*   CSCRM00545010 : Commasso integration
*
* AR40.6.0.0; 4     20.06.2013 VEU2COB
*   CSCRM00537354 removal of misra warnings
*   - Review Points Implementation
*
* AR40.6.0.0; 3     17.04.2013 PMJ3KOR
*   Review Points Implementation
*
* AR40.6.0.0; 2     16.04.2013 PMJ3KOR
*   AprilTasksReviewPoint ImplFinal
*
* AR40.6.0.0; 1     15.04.2013 PMJ3KOR
*   After Review April Baseline task
*
* AR40.6.0.0; 0     04.04.2013 PMJ3KOR
*
*
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
