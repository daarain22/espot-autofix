/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_CalWup.h"
#if (!defined(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_CALWUP_AR_RELEASE_MINOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	(STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
	(STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_CALWUP_ENABLE == STD_ON)

#include "WdgIf.h"
#if (!defined(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (WDGIF_TYPES_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "rba_T15.h"

#include "rba_CalWup_Prv.h"
#include "SchM_rba_CalWup.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H
uint32 (*rba_CalWup_FinishFunc_pf)(void);
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H
uint8 rba_CalWup_Finish_u8;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H
/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
# define  RBA_CALWUP_START_SEC_CODE
# include RBA_CALWUP_MEMMAP_H
/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Finish() Function
 * This process is called in 10ms Calwup Task.
 * This process enables finish of Calibration Wakeup without T15 on.
 * Two sources to request finish Calibration Wakeup are possible, label Calwup_Finish_C and
 * callback function Calwup_FinishFunc_pf.
 * Differencies between CalWup_Finish_u8 and Calwup_Finish_C trigger switch. CalWup_Finish_u8 is
 * initializied in CalWup_Finish_Proc_Ini with current value of Calwup_Finish_C.
 * Returnvalue of Calwup_FinishFunc_pf has to different to 0x0ul and constant until reset.
 * Before switch to normal Op Mode the counter of Monitor modul in Cy320 has to be less than 5.
 * The switch to normal OP Mode is done by SyC_CalWakeupFinish.
 * \return      uint32
 *
 * \rba_example
 * \code
 *
 * \endcode
 ***************************************************************************************************
 */

uint32 rba_CalWup_Finish (void)
{
    uint32           stFinishRequested_u32;

    stFinishRequested_u32 = 0uL;
#if (RBA_CALWUP_USERCALLBACK_ENABLE == STD_ON)
    rba_CalWup_FinishFunc_pf = RBA_CALWUP_USERCALLBACK_FUNC;
#endif
     /* check if there is a user function to call */
    if (rba_CalWup_FinishFunc_pf != NULL_PTR)
    {   /* check if there was a new finish event */
        if ((*rba_CalWup_FinishFunc_pf)() != 0x0uL)
        {
            /* Finish Calwup requested */
            stFinishRequested_u32 = 1uL;
        }
    }

    if (SchM_CData_rba_CalWup_rba_CalWup_Finish_C() != 0)
    {
        /* Finish Calwup requested */
        stFinishRequested_u32 = 1uL;
    }

    /* Check state of T15 */
    if (rba_T15_Signal_Get() == rba_T15_Signal_On_e)
    {
        /* Finish Calwup requested */
        stFinishRequested_u32 = 1uL;
    }

    return stFinishRequested_u32;
}

#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/* (RBA_CALWUP_ENABLE == STD_ON) */
#endif
/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
