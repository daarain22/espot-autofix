//<BASDKey>
//-----------------------------------------------------------------------------
// COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of its contents to
// others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
// Administrative Information (automatically filled in)
// $Domain____:BASD$
// $Namespace_:\Comp\Nm$
// $Class_____:H_TPL$
// $Name______:Nm_Cfg_SchM$
// $Variant___:AR40.8.0.0$
// $Revision__:0$
//-----------------------------------------------------------------------------
//</BASDKey>


#ifndef NM_CFG_SCHM_H
#define NM_CFG_SCHM_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      BSW Scheduler header file defining Nm Exclusive areas
 *
 * \scope               This is included only by Nm module
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "SchM.h"
/*This header file should be included if locks from "rba_srv" module needs to be invoked */
#include "rba_BswSrv.h"

extern rba_BswSrv_Lock_to Nm_Lock_st;

/* If the RTE code generation is Involved please include the below file */
//#include "SchM_Nm.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE FUNC(void, NM_CODE) SchM_Enter_Nm_CallbacksNoNest(void);
LOCAL_INLINE FUNC(void, NM_CODE) SchM_Exit_Nm_CallbacksNoNest(void);

LOCAL_INLINE FUNC(void, NM_CODE) SchM_Enter_Nm_MainFunctionNoNest(void);
LOCAL_INLINE FUNC(void, NM_CODE) SchM_Exit_Nm_MainFunctionNoNest(void);

/* NOTE on Exclusive area SchM_Enter_Nm_CallbacksNoNest:
 *
 * macros to suspend and resume interrupts for Exclusive area
 *
 * */

LOCAL_INLINE FUNC(void, NM_CODE)  SchM_Enter_Nm_CallbacksNoNest(void)
		{
			/*The integrator should place the code here which Disables/Locks the interrupt*/
            rba_BswSrv_GetLockNonest(&Nm_Lock_st);
		}

LOCAL_INLINE FUNC(void, NM_CODE) SchM_Exit_Nm_CallbacksNoNest(void)
		{
			/*The integrator should place the code here which Enables/Unlocks the interrupt*/
            rba_BswSrv_ReleaseLockNonest(&Nm_Lock_st);
		}

/* NOTE on Exclusive area SchM_Enter_Nm_MainFunctionNoNest:
 *
 * macros to suspend and resume interrupts for Exclusive area
 *
 * */

LOCAL_INLINE FUNC(void, NM_CODE) SchM_Enter_Nm_MainFunctionNoNest(void)
		{
			/*The integrator should place the code here which Disables/Locks the interrupt*/
            rba_BswSrv_GetLockNonest(&Nm_Lock_st);
		}

LOCAL_INLINE FUNC(void, NM_CODE) SchM_Exit_Nm_MainFunctionNoNest(void)
		{
			/*The integrator should place the code here which Enables/Unlocks the interrupt*/
            rba_BswSrv_ReleaseLockNonest(&Nm_Lock_st);
		}

#endif /* _NM_CFG_SCHM_H */
