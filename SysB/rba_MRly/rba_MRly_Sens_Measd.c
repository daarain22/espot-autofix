/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/**
 * \rba_comp rba_MRly_Sens_Measd
 * \ingroup rba_MRly
 * \brief Actual main relay state (measured)
 *  @{
 */


/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/


#include "rba_MRly.h"
#include "rba_MRly_Prv.h"
#include "rba_MRly_Cfg_SchM.h"

#ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
#include "Det.h"

// error ids
    #define RBA_MRLY_DET_ERROR_STATE_INVALID           (0)    /// state not defined
#endif

/*
***************************************************************************************************
* Variables
***************************************************************************************************
*/


#define RBA_MRLY_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

/* Instance of state machine for measured state machine */
static VAR(rba_MRly_Sens_States_ten, AUTOMATIC) rba_MRly_Sens_Measd_State_en;
/* Debounce instance for transtion between measured main relay states */
static VAR(rba_MRly_Deb_tst, AUTOMATIC) rba_MRly_Sens_Measd_Deb_st;

#define RBA_MRLY_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


/*
***************************************************************************************************
* Functions
***************************************************************************************************
*/


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/* Initialization function for simulated main relay state */
FUNC(void, AUTOMATIC) rba_MRly_Sens_Measd_Ini(void)
{
    /* Next measured main relay state */
    rba_MRly_Sens_States_ten nextState;

    /* Copy debounce values to internal structure */
    rba_MRly_DebSetTimes(&rba_MRly_Sens_Measd_Deb_st, SchM_CData_rba_MRly_rba_MRly_Sens_Measd_tiHiLo_C(), SchM_CData_rba_MRly_rba_MRly_Sens_Measd_tiLoHi_C());

    nextState = rba_MRly_Sens_IsOpen_e;

    rba_MRly_Sens_Measd_State_en = nextState;
}

/* Cyclical runnable for simulated main relay state */
FUNC(void, AUTOMATIC) rba_MRly_Sens_Measd_Proc_10ms(void)
{

    /* Simulated main relay state (copie of rba_MRly_Sens_Measd_State_en) */
    rba_MRly_Sens_States_ten nextState;
    rba_MRly_Sens_States_ten currentState;

    boolean openingCondition;
    boolean closingCondition;

    uint32 mesuredVoltage;

    /* Get internal data */
    SchM_Enter_rba_MRly_Sens_Measd();
    currentState = rba_MRly_Sens_Measd_State_en;
    nextState = rba_MRly_Sens_Measd_State_en;
    SchM_Exit_rba_MRly_Sens_Measd();

    /* Get measured voltage after main relay  */
    mesuredVoltage = rba_MRly_Sens_Measd_GetBatteryVoltage();

    /* Calculate closing / opening condition */
    if (mesuredVoltage  < SchM_CData_rba_MRly_rba_MRly_Sens_Measd_uBattClosedThr_C())
    {
        openingCondition = TRUE;
        closingCondition = FALSE;
    }
    else
    {
        openingCondition = FALSE;
        closingCondition = TRUE;
    }



    switch (currentState)
    {
        /* Main relay is in state Open */
        case rba_MRly_Sens_IsOpen_e:
            /* Transition condition to IsClosing fullfiled */
            if (closingCondition == TRUE)
            {
                rba_MRly_DebStart(&rba_MRly_Sens_Measd_Deb_st, rba_MRly_Deb_DirectionLoHi_e);
                nextState = rba_MRly_Sens_IsClosing_e;
            }
        break;

        /* Main relay is in state IsClosing*/
        case rba_MRly_Sens_IsClosing_e:
            /* Transition back to state Open */
            if (openingCondition == TRUE)
            {
                nextState = rba_MRly_Sens_IsOpen_e;
            }
            /* Transition to state Closed if deb_pst has elapsed */
            else if (rba_MRly_DebElapsed(&rba_MRly_Sens_Measd_Deb_st) == TRUE)
            {
                nextState = rba_MRly_Sens_IsClosed_e;

            }
            else
            {
                /* stay in current state */
                nextState = currentState;
            }
        break;

        /* Main relay is in state Open */
        case rba_MRly_Sens_IsClosed_e:
            /* Transition condition to state IsOpening */
            if (openingCondition == TRUE)
            {
                rba_MRly_DebStart(&rba_MRly_Sens_Measd_Deb_st, rba_MRly_Deb_DirectionHiLo_e);
                nextState = rba_MRly_Sens_IsOpening_e;
            }
        break;

        case rba_MRly_Sens_IsOpening_e:
            /* Transition back to state Closed*/
            if(closingCondition == TRUE)
            {
                nextState = rba_MRly_Sens_IsClosed_e;
            }
            /* Transition to state Open */
            else if (rba_MRly_DebElapsed(&rba_MRly_Sens_Measd_Deb_st) == TRUE)
            {
                nextState = rba_MRly_Sens_IsOpen_e;
            }
            else
            {
                nextState = currentState;
            }
        break;

        default:
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_SENS_MEASD_PROC_SERVICE_ID,
                                RBA_MRLY_DET_ERROR_STATE_INVALID);
            #endif

            if (mesuredVoltage  < SchM_CData_rba_MRly_rba_MRly_Sens_Measd_uBattClosedThr_C())
            {
                nextState = rba_MRly_Sens_IsOpen_e;
            }
            else
            {
                nextState = rba_MRly_Sens_IsClosed_e;
            }
        }
        break;
    }

    SchM_Enter_rba_MRly_Sens_Measd();
    rba_MRly_Sens_Measd_State_en = nextState;
    SchM_Exit_rba_MRly_Sens_Measd();

}


/**
 * @brief Measured actual main relay state
 * @return Measured actual main relay state
 *
 * Returns the measured actual state of the main relay. The battery voltage after the main relay is evaluated. If a
 * threshold is overriden for a calibratable time the main relay will be reported as closed.
 *
 * \rba_example
 * \code
 * #include "rba_MRly.h"

 *
 * void main(void)
 * {
 *      switch (rba_MRly_Sens_Measd_Get())
 *      {
 *          case rba_MRly_Sens_IsOpen_e:
 *          // Measured state of main relay is open
 *          break;
 *
 *          case rba_MRly_Sens_IsClosed_e:
 *          // Simulated state of main relay is closed
 *          break;
 *
 *          case rba_MRly_Sens_IsClosing_e:
 *          case rba_MRly_Sens_IsOpening_e:
 *          // Measured state of main relay undefined (transition phase)
 *          break;
 *      }
 * }
 * \endcode
 *
 */
FUNC(rba_MRly_Sens_States_ten, AUTOMATIC) rba_MRly_Sens_Measd_Get(void)
{
    rba_MRly_Sens_States_ten currentState;

    SchM_Enter_rba_MRly_Sens_Measd();
    currentState = rba_MRly_Sens_Measd_State_en;
    SchM_Exit_rba_MRly_Sens_Measd();

    return currentState;

}

//! @}

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

