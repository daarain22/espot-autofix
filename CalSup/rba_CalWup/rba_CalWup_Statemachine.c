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

#include "rba_IoSigPwr.h"
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) || \
	(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Reset.h"
#if (!defined(RBA_RESET_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_RESET_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_RESET_AR_RELEASE_MINOR_VERSION) || \
	(RBA_RESET_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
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
uint32 rba_CalWup_stTimeoutDel_u32;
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
  * \brief rba_CalWup_PowerSupplyShutOff() rba_CalWup Power Supply Shut-off functionality
  *
  * Function shuts off the power supply by controlling the power supply module
  *
  * \param   no parameters used (void)
  * \return  no return values (void)
  *
  * \rba_example
  * \code
  *      rba_CalWup_PowerSupplyShutOff();
  * \endcode
  ***************************************************************************************************
  */
void rba_CalWup_PowerSupplyShutOff(void)
{
    /* power supply module supports steering MR and PWR_SPLY */
    (void) rba_IoSigPwr_SetReg_Fin_Wak (TRUE);
    (void) rba_IoSigPwr_SetReg_Fin_Wak_E (TRUE);
    (void) rba_IoSigPwr_SetReg_Nl (TRUE);    /* switching off main relay and power supply is not really */
    (void) rba_IoSigPwr_SetReg_PsOff (TRUE); /* necessary, only to be more robust                       */
}
/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Statemachine() rba_CalWup Statemachine
 * Functions checks states to leave Calibration Wakeup. These are could be T15 on event or timeout is
 * running out.
 * In case the timeout is running out, the power stage will shut off, in case of leave Calibration
 * Wakeup a reset is released.
 * Function shall be called in CalWup 10ms Task
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Statemachine();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Statemachine (void)
{
    uint32 stFinishRequested_u32;

    /* Get finish requests */
    stFinishRequested_u32 = rba_CalWup_Finish();

    if(stFinishRequested_u32 != 0uL)
    {
        /* Finish Calibration Wakeup requested */
        rba_CalWup_stWakeUp_u8 |= RBA_CALWUP_STATE_FINISHREQ;
        /* for debugging disable reset, because T15 is always on during debugging */
        /* value of rba_CalWup_DisableResetDebug_u16 is set to 0 in rba_CalWup_Init() */

	 /*For leaving the CalWup with a Reset on */
	 /*detection of T15 , Callback function or Calibration label*/
#if (RBA_CALWUP_USERSHUTDOWN_ENABLE == STD_ON)
	  	StopScheduleTable(OS_CalWup_Timetable);
        ActivateTask(OS_CalWup_Exit_Task);
#else
#if (RBA_CALWUP_DEBUGENABLE == STD_ON)
        if (rba_CalWup_DisableResetDebug_u16 != 0x1975uL)
        {
            rba_Reset_Request(RBA_RESET_RBA_CALWUP_E, RBA_RESET_RBA_CALWUPFINISH_E, (uint32)stFinishRequested_u32);
        }
#else
        rba_Reset_Request(RBA_RESET_RBA_CALWUP_E, RBA_RESET_RBA_CALWUPFINISH_E, (uint32)stFinishRequested_u32);
#endif
#endif
    }
    else
    {
        /* clear Finish Calibration Wakeup request*/
        rba_CalWup_stWakeUp_u8 &= (uint8)~(RBA_CALWUP_STATE_FINISHREQ);
    }
    /* wait until no more CalWakeup delay requests are active */
    if (rba_CalWup_stTimeoutDel_u32 != 0uL)
    {
        /* write to global state variable */
        rba_CalWup_stWakeUp_u8 |= RBA_CALWUP_STATE_COMACTIVE;

        /* Set state, clear timeout active flag */
        rba_CalWup_stWakeUp_u8 &= (uint8)~(RBA_CALWUP_STATE_TIMEOUT);

        /* reset CalWakeup delay request */
        rba_CalWup_stTimeoutDel_u32 = 0uL;

        /* restart CalWup delay timer */
        rba_CalWup_WaitTimeout();
    }
    else /* there are no more CalWakeup delay requests... */
    {
        /* write to global state variable */
        /* Set state to timeout is running */
        rba_CalWup_stWakeUp_u8 |= RBA_CALWUP_STATE_TIMEOUT;

        /* ... for more than CalWup delay time */
        if (rba_CalWup_GetTimer() == 0uL)
        {
            /* Set state to timeout is running */
            rba_CalWup_stWakeUp_u8 |= RBA_CALWUP_STATE_SHUTDOWN;
		/*Shut downs the ECU and the calibrations are saved in EDRAM */
#if (RBA_CALWUP_USERSHUTDOWN_ENABLE == STD_ON)
        	StopScheduleTable(OS_CalWup_Timetable);
            ActivateTask(OS_CalWup_Shutdown_Task);
#else
            /* Shut off power supply */
            rba_CalWup_PowerSupplyShutOff();
#endif
        }
    }
}

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Statemachine_Init() Init function of rba_CalWup statemachine
 * Function reset timeout for rba_CalWup statemachine
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Statemachine_Init();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Statemachine_Init (void)
{
    /* set timeout delay to 0 */
    rba_CalWup_stTimeoutDel_u32 = 0uL;
    /* set timer value of timeout to start value */
    rba_CalWup_WaitTimeout();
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
