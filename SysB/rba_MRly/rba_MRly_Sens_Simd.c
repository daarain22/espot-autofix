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
 * \rba_comp rba_MRly_Sens_Simd
 * \ingroup rba_MRly
 * \brief Actual main relay state (simulated)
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
    #define RBA_MRLY_DET_ERROR_STATE_INVALID           (0)    //!< state not defined

#endif


/*
***************************************************************************************************
* Variables
***************************************************************************************************
*/


#define RBA_MRLY_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

/* Instance of state machine for simulated state machine */
static VAR(rba_MRly_Sens_States_ten, AUTOMATIC) rba_MRly_Sens_Simd_State_en;
/* Debounce instance for transtion between simulated main relay states */
static VAR(rba_MRly_Deb_tst, AUTOMATIC) rba_MRly_Sens_Simd_Deb_st;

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
FUNC(void, AUTOMATIC) rba_MRly_Sens_Simd_Ini(void)
{
    /* Next simulated main relay state */
    rba_MRly_Sens_States_ten nextState = rba_MRly_Sens_IsOpen_e;

    /* Copy debounce values to internal structure */
    rba_MRly_DebSetTimes(&rba_MRly_Sens_Simd_Deb_st, SchM_CData_rba_MRly_rba_MRly_Sens_Simd_tiHiLo_C(), SchM_CData_rba_MRly_rba_MRly_Sens_Simd_tiLoHi_C());

    switch (rba_MRly_Ctrl_Get())
    {
        /* Check main relay target state  */
        case rba_MRly_Ctrl_Close_e:
            nextState = rba_MRly_Sens_IsClosing_e;
            /* Start debouncing of simulated signal */
            rba_MRly_DebStart(&rba_MRly_Sens_Simd_Deb_st, rba_MRly_Deb_DirectionLoHi_e);
        break;

        case rba_MRly_Ctrl_Open_e:
            nextState = rba_MRly_Sens_IsOpen_e;
        break;
        default:
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_SENS_SIMD_INI_SERVICE_ID,
                                RBA_MRLY_DET_ERROR_STATE_INVALID);
            #endif
        }break;

    }

    rba_MRly_Sens_Simd_State_en = nextState;

}

/* Cyclical runnable for simulated main relay state */
FUNC(void, AUTOMATIC) rba_MRly_Sens_Simd_Proc_10ms(void)
{

    /* Simulated main relay state (copie of rba_MRly_Sens_Simd_State_en) */
    rba_MRly_Sens_States_ten nextState;
    rba_MRly_Sens_States_ten currentState;

    boolean openingCondition;
    boolean closingCondition;

    rba_MRly_Ctrl_States_ten targetState;

    /* Get internal data */
    SchM_Enter_rba_MRly_Sens_Simd();
    currentState = rba_MRly_Sens_Simd_State_en;
    nextState = rba_MRly_Sens_Simd_State_en;
    SchM_Exit_rba_MRly_Sens_Simd();

    /* Get main relay target state */
    targetState = rba_MRly_Ctrl_Get();

    /* Calculate closing / opening condition */
    openingCondition = (boolean) (targetState == rba_MRly_Ctrl_Open_e) ? (TRUE) : (FALSE);
    closingCondition = !openingCondition;

    switch (currentState)
    {
        /* Main relay is in state Open */
        case rba_MRly_Sens_IsOpen_e:
            /* Transition condition to IsClosing fullfiled */
            if (closingCondition == TRUE)
            {
                rba_MRly_DebStart(&rba_MRly_Sens_Simd_Deb_st, rba_MRly_Deb_DirectionLoHi_e);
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
            else if (rba_MRly_DebElapsed(&rba_MRly_Sens_Simd_Deb_st) == TRUE)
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
                rba_MRly_DebStart(&rba_MRly_Sens_Simd_Deb_st, rba_MRly_Deb_DirectionHiLo_e);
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
            else if (rba_MRly_DebElapsed(&rba_MRly_Sens_Simd_Deb_st) == TRUE)
            {
                nextState = rba_MRly_Sens_IsOpen_e;
            }
            else
            {
                /* stay in current state */
                nextState = currentState;
            }
        break;
        default:
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_SENS_SIMD_PROC_SERVICE_ID,
                                RBA_MRLY_DET_ERROR_STATE_INVALID);
            #endif

            rba_MRly_DebStart(&rba_MRly_Sens_Simd_Deb_st, rba_MRly_Deb_DirectionHiLo_e);
            nextState = rba_MRly_Sens_IsOpening_e;


        }
        break;
    }

    SchM_Enter_rba_MRly_Sens_Simd();
    rba_MRly_Sens_Simd_State_en = nextState;
    SchM_Exit_rba_MRly_Sens_Simd();

}


/**
 * @brief Simulated actual main relay state
 * @return Simulated actual main relay state
 *
 * Returns the simulated state of the main relay. After the command is given to
 * close the main relay a debounce time is started. If this time has elapsed the
 * simulated main relay state is reported as closed. The same happens if the command
 * is given to open the main relay.
 *
 * \rba_example
 * \code
 * #include "rba_MRly.h"

 *
 * void main(void)
 * {
 *      switch (rba_MRly_Sens_Simd_Get())
 *      {
 *          case rba_MRly_Sens_IsOpen_e:
 *          // Simulated state of main relay is open
 *          break;
 *
 *          case rba_MRly_Sens_IsClosed_e:
 *          // Simulated state of main relay is closed
 *          break;
 *
 *          case rba_MRly_Sens_IsClosing_e:
 *          case rba_MRly_Sens_IsOpening_e:
 *          // Simulated state of main relay undefined (transition phase)
 *          break;
 *      }
 * }
 * \endcode
 *
 */
FUNC(rba_MRly_Sens_States_ten, AUTOMATIC) rba_MRly_Sens_Simd_Get(void)
{
    rba_MRly_Sens_States_ten currentState;

    SchM_Enter_rba_MRly_Sens_Simd();
    currentState = rba_MRly_Sens_Simd_State_en;
    SchM_Exit_rba_MRly_Sens_Simd();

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

