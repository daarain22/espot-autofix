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

#include "rba_CalWup_Prv.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H
/* Variable is used for timeout */
uint32 rba_CalWup_Timer10ms_u32;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Timer10ms() Softwaretimer
 *
 * This function rba_CalWup_Timer decrement a software timer. Has to be called in 10ms Task
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Timer10ms();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Timer10ms(void)
{
    if(rba_CalWup_Timer10ms_u32 > 0uL)
    {
        rba_CalWup_Timer10ms_u32--;
    }
}

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_WaitTimeout() Retrigger timeout
 *
 * This function rba_CalWup_WaitTimeout set timeout to start value RBA_CALWUP_TIMER_START
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_WaitTimeout();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_WaitTimeout(void)
{
    rba_CalWup_Timer10ms_u32 = RBA_CALWUP_TIMER_START;
}

 /*!
 ***************************************************************************************************
 * \brief rba_CalWup_GetTimer() Get current value of timer
 *
 * This function rba_CalWup_GetTimer returns current value of timer rba_CalWup_Timer10ms_u32
 *
 * \return      uint32
 * \retval      current value of timer rba_CalWup_Timer10ms_u32
 * \rba_example
 * \code
 *      curtimer_u32 = rba_CalWup_GetTimer();
 * \endcode
 ***************************************************************************************************
 */

uint32 rba_CalWup_GetTimer(void)
{
    return (rba_CalWup_Timer10ms_u32);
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
