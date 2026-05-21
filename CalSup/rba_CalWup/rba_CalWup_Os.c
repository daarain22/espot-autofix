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

/* common declarations */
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

#include "Os.h" /* specified in SWS. required for StartOS */
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || \
	(OS_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
	#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || \
	(OS_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
	#error "AUTOSAR minor version undefined or mismatched"
#endif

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

#define RBA_CALWUP_OS_RELOAD_VAL_R20MS_CTR    2   /* quantisation is 10ms */
#define RBA_CALWUP_OS_RELOAD_VAL_R50MS_CTR    5   /* quantisation is 10ms */
#define RBA_CALWUP_OS_RELOAD_VAL_R100MS_CTR   10  /* quantisation is 10ms */
#define RBA_CALWUP_OS_RELOAD_VAL_R200MS_CTR   20  /* quantisation is 10ms */
#define RBA_CALWUP_OS_RELOAD_VAL_R1000MS_CTR  100 /* quantisation is 10ms */


/*---------------------------------------------------------------------
 * Variables
 *---------------------------------------------------------------------
 */

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H
static sint8 rba_CalWup_cntActvTask_20ms_s8;
static sint8 rba_CalWup_cntActvTask_100ms_s8;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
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
 * \brief rba_CalWup_Last_Proc_Ini() Last process of CalWup ini task
 * Function init rba_CalWup_cntActvTask_20ms_s8 and rba_CalWup_cntActvTask_100ms_s8
 * and activates OS_CalWup_Ini_End task
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Last_Proc_Ini();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Last_Proc_Ini(void)
{
    rba_CalWup_cntActvTask_20ms_s8 = 1;
    rba_CalWup_cntActvTask_100ms_s8  = (((6*10) + (1*50)) - (50/2))/10;       /* =8 */

    /* activate initialization processes which require interrupts                                 */

    (void)ActivateTask(OS_CalWup_IniEnd_Task);
}

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Last_Proc_IniEnd() Last process of CalWup ini task
 * Function activates OS_CalWup_100ms_Task, OS_CalWup_20ms_Task, OS_CalWup_Bg_Task and starts
 * Os Timetable for CalWup Op mode
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Last_Proc_IniEnd();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Last_Proc_IniEnd(void)
{
	(void)ActivateTask(OS_CalWup_100ms_Task);
    (void)Schedule (); /* needed for activating cooperative tasks                                       */
    (void)ActivateTask(OS_CalWup_20ms_Task);
    (void)Schedule (); /* needed for activating cooperative tasks                                       */
    /* activate ERCOSEK time table with an delay of 50us                                          */
    (void)StartScheduleTableRel (OS_CalWup_Timetable, (TickType)(50000uL / OSTICKDURATION_SystemTimer));
}

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Last10msTask_Proc() Last Process of Os CalWup 10ms Task
 * Function activates OS_CalWup_100ms_Task, OS_CalWup_20ms_Task
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Statemachine_Init();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Last10msTask_Proc(void)
{
    rba_CalWup_cntActvTask_100ms_s8--;
    if(rba_CalWup_cntActvTask_100ms_s8 <= 0)
    {
        rba_CalWup_cntActvTask_100ms_s8 = RBA_CALWUP_OS_RELOAD_VAL_R100MS_CTR;

        (void) ActivateTask(OS_CalWup_100ms_Task);
    }
    rba_CalWup_cntActvTask_20ms_s8--;
    if(rba_CalWup_cntActvTask_20ms_s8 <= 0)
    {
        rba_CalWup_cntActvTask_20ms_s8 = RBA_CALWUP_OS_RELOAD_VAL_R20MS_CTR;

        (void) ActivateTask(OS_CalWup_20ms_Task);
    }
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
