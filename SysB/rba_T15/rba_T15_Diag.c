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
 * \rba_comp rba_T15_Signal
 * \ingroup rba_T15
 * \brief Terminal 15 signal creation
 *  @{
 */


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "rba_T15.h"
#include "rba_T15_Prv.h"
#include "rba_T15_Cfg.h"
#include "rba_T15_Cfg_SchM.h"
#include "Dem.h"
#include "Mcu.h"
#include "SchM_rba_T15.h"
#ifdef RBA_T15_CFG_DEV_ERROR_DETECT
#include "Det.h"
#endif




/*
***************************************************************************************************
* Defines
***************************************************************************************************
*/


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define RBA_T15_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_T15_Cfg_MemMap.h"


#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
static VAR(rba_T15_Diag_Struct_tst, RBA_T15_VAR_CLEARED_UNSPECIFIED) rba_T15_Diag_Struct_ComInVld_st;
#endif


#if  (defined(RBA_T15_CFG_DIAG_COMOFF_HWON))
static VAR(rba_T15_Diag_Struct_tst, RBA_T15_VAR_CLEARED_UNSPECIFIED) rba_T15_Diag_Struct_ComOff_HwOn_st;
#endif


#if  (defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
static VAR(rba_T15_Diag_Struct_tst, RBA_T15_VAR_CLEARED_UNSPECIFIED) rba_T15_Diag_Struct_ComOn_HwOff_st;
#endif

#define RBA_T15_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_T15_Cfg_MemMap.h"

/*
 ***************************************************************************************************
 * Local function prototypes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Processes
 ***************************************************************************************************
 */


#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/* Only required if at least on diagnosis is active */
#if (defined(RBA_T15_CFG_DIAG))
/* Initialization of structur */
static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DiagState_Init(rba_T15_Diag_Struct_tst *diagStruct_pst, uint32 preOk_u32, uint32 preFault_u32, Dem_EventIdType demEventName);
/* State machine calculation */
static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DiagState_Calculate(rba_T15_Diag_Struct_tst *diagStruct_pst);

/* Diagnosis abstractions */
static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_SigInVldDiag(rba_T15_Diag_Struct_tst *diagStruct_pst, boolean extEnableCondition_b, rba_T15_Signal_Pair_tst signal_st);
#if  ( (defined(RBA_T15_CFG_DIAG_COMON_HWOFF)) || (defined(RBA_T15_CFG_DIAG_COMOFF_HWON)))
static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_SigCompareDiag(rba_T15_Diag_Struct_tst *diagStruct_pst, boolean extEnableCondition_b, rba_T15_Signal_Pair_tst signalA_st, rba_T15_Signal_Pair_tst signalB_st);
#endif

/* Internal debounce functions */
static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DebSetTimes(rba_T15_Deb_tst *deb_pst, uint32 preFault_u32, uint32 preOk_u32);
static FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Prv_DebElapsed(const rba_T15_Deb_tst  *const deb_cpcst);
static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DebStart(rba_T15_Deb_tst *deb_pst, rba_T15_Deb_Direction_ten direction_e);
#endif



/**
 * @brief Initialization Process for terminal 15 diagnosis
 *
 * This process is empty if no diagnosis is configured
 *
 */
FUNC(void, RBA_T15_CODE) rba_T15_Diag_Init(void)
{

#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
    /* Initialize ComInVld diagnosis */
    rba_T15_Diag_Prv_DiagState_Init(&rba_T15_Diag_Struct_ComInVld_st, SchM_CData_rba_T15_rba_T15_Diag_ComInVld_tiDebPreOk_C(), SchM_CData_rba_T15_rba_T15_Diag_ComInVld_tiDebPreFault_C(), DemConf_DemEventParameter_rba_T15_Diag_ComInVld_Event);
#endif


#if  (defined(RBA_T15_CFG_DIAG_COMOFF_HWON))
    /* Initialize ComOff_HwOn */
    rba_T15_Diag_Prv_DiagState_Init(&rba_T15_Diag_Struct_ComOff_HwOn_st, SchM_CData_rba_T15_rba_T15_Diag_ComOff_HwOn_tiDebPreOk_C(), SchM_CData_rba_T15_rba_T15_Diag_ComOff_HwOn_tiDebPreFault_C(), DemConf_DemEventParameter_rba_T15_Diag_ComOff_HwOn_Event);
#endif


#if  (defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
    rba_T15_Diag_Prv_DiagState_Init(&rba_T15_Diag_Struct_ComOn_HwOff_st, SchM_CData_rba_T15_rba_T15_Diag_ComOn_HwOff_tiDebPreOk_C(), SchM_CData_rba_T15_rba_T15_Diag_ComOn_HwOff_tiDebPreFault_C(), DemConf_DemEventParameter_rba_T15_Diag_ComOn_HwOff_Event);
#endif


}


/**
 * @brief Cyclic Process for terminal 15 diagnosis
 *
 * Scheduling every 10ms
 *
 * This process is empty if no diagnosis is configured
 *
 */
FUNC (void, RBA_T15_CODE) rba_T15_Diag_MainFunction(void)
{
/* If at least one diagnosis is enabled*/
#if  (defined(RBA_T15_CFG_DIAG))
    boolean _enableCond_b;
    rba_T15_Signal_Pair_tst _signalPairCom_st;
#endif

/* If one diagnosis is enabled which uses Hw-Signal */
#if (defined(RBA_T15_CFG_DIAG_COMOFF_HWON) || defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
    rba_T15_Signal_Pair_tst _signalPairHw_st;
#endif

/* If at least one diagnosis is enabled*/
#if  (defined(RBA_T15_CFG_DIAG))
    /* Get T15 com signal and validity */
    rba_T15_Diag_Callout_GetSigs(&_signalPairCom_st);
#endif

/* If one diagnosis is enabled which uses Hw-Signal */
#if (defined(RBA_T15_CFG_DIAG_COMOFF_HWON) || defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
    rba_T15_Signal_GetHwRawPair(&_signalPairHw_st);
#endif

/* ComInVld Diagnosis*/
#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
    /* Get enable condition of ComInVld */
    _enableCond_b = rba_T15_Diag_Callout_GetEnable_ComInVld();
    /* Calculate diagnosis */
    rba_T15_Diag_Prv_SigInVldDiag(&rba_T15_Diag_Struct_ComInVld_st, _enableCond_b, _signalPairCom_st);
#endif

#if  (defined(RBA_T15_CFG_DIAG_COMOFF_HWON))
    /* Get enable condition of ComOn_HwOff */
    _enableCond_b = rba_T15_Diag_Callout_GetEnable_ComOff_HwOn();
    /* Calculate diagnosis */
    rba_T15_Diag_Prv_SigCompareDiag(&rba_T15_Diag_Struct_ComOff_HwOn_st, _enableCond_b, _signalPairHw_st, _signalPairCom_st );
#endif

#if  (defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
    /* Get enable condition of ComOn_HwOff */
    _enableCond_b = rba_T15_Diag_Callout_GetEnable_ComOn_HwOff();
    /* Calculate diagnosis */
    rba_T15_Diag_Prv_SigCompareDiag(&rba_T15_Diag_Struct_ComOn_HwOff_st, _enableCond_b, _signalPairCom_st,  _signalPairHw_st );
#endif


}

/**
 * Diagnosis if a signal gets valid
 * This function detects a fault if signal_st.valid is invalid.
 * This function detects ok/healing if signal_st.valid is valid.
 * Diagnosis is enabled if extEnableCondition_b is TRUE
 *
 * Fault reaction: faultCondition_b will be set in diagStruct_pst which is evaluated in "rba_T15_Diag_Prv_DiagState_Calculate"
 *
 * Inputs: extEnableCondition_b => External enable condition is written directly to diagStruc_pst
 * Inputs: signal_st.valid      => Validitiy of evaluated signal
 *
 * Calculated conditions of diagStruct_pst:
 * - enableCondition_b
 * - faultCondition_b
 * - okCondition_b
 *
 */
#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
    static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_SigInVldDiag(rba_T15_Diag_Struct_tst *diagStruct_pst, boolean extEnableCondition_b, rba_T15_Signal_Pair_tst signal_st)
    {
        boolean _faultCondition_b;
        boolean _okCondtion_b;

        /* Calculate fault and ok condition */
        if (signal_st.valid == rba_T15_Signal_Valid_e)
        {
            _faultCondition_b = FALSE,
            _okCondtion_b = TRUE;
        }
        else
        {
            _faultCondition_b = TRUE,
            _okCondtion_b = FALSE;
        }

        /* Write input values for state machine of diagnosis to structure */
        SchM_Enter_rba_T15_Diag();
        diagStruct_pst->enableCondition_b = extEnableCondition_b;
        diagStruct_pst->faultCondition_b = _faultCondition_b;
        diagStruct_pst->okCondition_b = _okCondtion_b;
        SchM_Exit_rba_T15_Diag();

        /* Calculate diagnosis */
        rba_T15_Diag_Prv_DiagState_Calculate(diagStruct_pst);
    }
#endif

/**
 * Diagnosis compares two signals
 * This function detects a fault if signalA_st.signal is On and signalB_st.signal Off.
 * This function detects ok/healing if signalA_st.signal is equal to signalB_st.signal
 * Diagnosis is enabled if extEnableCondition_b is TRUE AND if signalB_st.singal is valid AND if signalA_st.signal is valid
 *
 * Fault reaction: faultCondition_b will be set in diagStruct_pst which is evaluated in "rba_T15_Diag_Prv_DiagState_Calculate"
 * Ok reaction: okCondition_b will be set in diagStruct_pst
 *
 * Inputs: extEnableCondition_b => External enable condition
 * Inputs: signal_stA.valid     => Validitiy of signalA
 * Inputs: signal_stB.valid     => Validitiy of signalB
 * Inputs: signal_stA.signal    => Value of signalA
 * Inputs: signal_stA.signal    => Value of signalB
 *
 * Calculated conditions of diagStruct_pst:
 * - enableCondition_b
 * - faultCondition_b
 * - okCondition_b
 */
#if  ( (defined(RBA_T15_CFG_DIAG_COMON_HWOFF)) || (defined(RBA_T15_CFG_DIAG_COMOFF_HWON)))
    static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_SigCompareDiag(rba_T15_Diag_Struct_tst *diagStruct_pst, boolean extEnableCondition_b, rba_T15_Signal_Pair_tst signalA_st, rba_T15_Signal_Pair_tst signalB_st)
        {
            boolean _faultCondition_b;
            boolean _okCondtion_b;
            boolean _enableCondition_b;

            /* Diagnosis is enabled if external enable condition is set and both signals are valid */
            if ((extEnableCondition_b == ENABLED ) && (signalA_st.valid == rba_T15_Signal_Valid_e) && (signalB_st.valid == rba_T15_Signal_Valid_e) )
            {
                _enableCondition_b = ENABLED;
            }
            else
            {
                _enableCondition_b = DISABLED;
            }

            /* Fault is detected if signalA_st is On and signal_B_st is Off */
            if ((signalA_st.signal == rba_T15_Signal_On_e) && (signalB_st.signal == rba_T15_Signal_Off_e))
            {
                _faultCondition_b = TRUE;
            }
            else
            {
                _faultCondition_b = FALSE;
            }

            /* Ok is detected if both signals are equal */
            if (signalA_st.signal == signalB_st.signal )
            {
                _okCondtion_b = TRUE;
            }
            else
            {
                _okCondtion_b = FALSE;
            }

           /* Write input values for state machine of diagnosis to structure */
           SchM_Enter_rba_T15_Diag();
           diagStruct_pst->enableCondition_b = _enableCondition_b;
           diagStruct_pst->faultCondition_b = _faultCondition_b;
           diagStruct_pst->okCondition_b = _okCondtion_b;
           SchM_Exit_rba_T15_Diag();

           /* Calculate diagnosis */
           rba_T15_Diag_Prv_DiagState_Calculate(diagStruct_pst);

        }

#endif


/*Priv functions are only available if at least on diagnosis is active */
#if (defined(RBA_T15_CFG_DIAG))

    /* Initialize structure with Parameters*/
    static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DiagState_Init(rba_T15_Diag_Struct_tst *diagStruct_pst, uint32 preOk_u32, uint32 preFault_u32, Dem_EventIdType demEventName)
    {
        rba_T15_Diag_Struct_tst diagStructCopy;

        SchM_Enter_rba_T15_Diag();
        diagStructCopy = (*diagStruct_pst);
        SchM_Exit_rba_T15_Diag();


        rba_T15_Diag_Prv_DebSetTimes(&(diagStructCopy.deb_st), preFault_u32, preOk_u32);
        /* Set name of DemEvent */
        diagStructCopy.demEventName = demEventName;

        /* Diagnosis is in State Off after initialization */
        diagStructCopy.sM_en = rba_T15_Diag_Off_e;
        diagStructCopy.enableCondition_b = DISABLED;
        diagStructCopy.faultCondition_b = FALSE;
        diagStructCopy.okCondition_b = FALSE;

        SchM_Enter_rba_T15_Diag();
        (*diagStruct_pst) = diagStructCopy;
        SchM_Exit_rba_T15_Diag();
    }

    /* Main function for calculating next diagnosis state*/
    static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DiagState_Calculate(rba_T15_Diag_Struct_tst *diagStruct_pst)
    {
        #ifdef RBA_T15_CFG_DEV_ERROR_DETECT
        /* service ids (for this static function) */
        /* MISRA RULE 19.5 VIOLATION: The Det error ids belong to a function and shall be close to Det-Call to keep overview. */
        #define RBA_T15_DIAG_PRV_DIAGSTATE_CALCULATE_SERVICE_ID                    (10)
        // error ids
        /* MISRA RULE 19.5 VIOLATION: The Det error ids belong to a function and shall be close to Det-Call to keep overview. */
        #define RBA_T15_DIAG_PRV_DIAGSTATE_CALCULATE_STATE_INVALID                 (0)           /// Calculated Diag state for rba_T15 is Invalid
        #endif

        rba_T15_Diag_Struct_tst diagStructCopy;
        rba_T15_Diag_State_ten nextState_st;

        /* Ensure consistency of "input" signals */
        SchM_Enter_rba_T15_Diag();
        diagStructCopy = (*diagStruct_pst);
        SchM_Exit_rba_T15_Diag();

        nextState_st = diagStructCopy.sM_en;

        /* State control flow:
         * 1.) Execute actions of current state
         * 1.) Calculate next state
         * 2.) Execute Transtion actions
         */

        /* Evaluate current state and calculate next state */
        switch (diagStructCopy.sM_en)
        {
            case rba_T15_Diag_Ok_e:
            {
                /* Calculate action of current state */
                Dem_ReportErrorStatus(diagStructCopy.demEventName, DEM_EVENT_STATUS_PASSED);

                /* Check if diagnosis is disabled => Go to "Off"*/
                if (diagStructCopy.enableCondition_b == DISABLED)
                {
                    nextState_st = rba_T15_Diag_Off_e;
                }
                /* Check ok condtion => stay in "Ok" (this avoids toggling if fault and ok condition are active) */
                else if (diagStructCopy.okCondition_b == TRUE)
                {
                    nextState_st = rba_T15_Diag_Ok_e;
                }
                /* Check fault condition => go to "PreFault" */
                else if (diagStructCopy.faultCondition_b == TRUE)
                {
                    nextState_st = rba_T15_Diag_PreFault_e;
                    /* Transition condition => Start Timer to delay  Ok => Fault transition */
                    rba_T15_Diag_Prv_DebStart(&(diagStructCopy.deb_st), rba_T15_Deb_PreFault_e);
                }
                /* No condition active => stay */
                else
                {
                    nextState_st = rba_T15_Diag_Ok_e;
                }

            } break; /* End case rba_T15_Diag_Ok_e */

            case rba_T15_Diag_PreFault_e:
            {
                /* Check if diagnosis is disabled */
                if (diagStructCopy.enableCondition_b == DISABLED)
                {
                    nextState_st = rba_T15_Diag_Off_e;
                }
                /* Check ok condtion => Go to in "Ok" */
                else if (diagStructCopy.okCondition_b == TRUE)
                {
                    nextState_st = rba_T15_Diag_Ok_e;
                }
                /* Check if timer has elapsed => Go to "Fault" */
                else if (rba_T15_Diag_Prv_DebElapsed(&(diagStructCopy.deb_st)) == TRUE)
                {
                    nextState_st = rba_T15_Diag_Fault_e;
                }
                /* Timer not elapsed, stay in current state */
                else
                {
                    nextState_st = rba_T15_Diag_PreFault_e;
                }

            } break; /* End case rba_T15_Diag_PreFault_e */

            case rba_T15_Diag_Fault_e:
            {
                /* Calculate action of current state */
                Dem_ReportErrorStatus(diagStructCopy.demEventName, DEM_EVENT_STATUS_FAILED);

                /* Check if diagnosis is disabled */
                if (diagStructCopy.enableCondition_b == DISABLED)
                {
                    nextState_st = rba_T15_Diag_Off_e;
                }
                /* Check fault condtion => stay in "Fault" (this avoids toogling if both conditions are true) */
                else if (diagStructCopy.faultCondition_b == TRUE)
                {
                    nextState_st = rba_T15_Diag_Fault_e;

                }
                /* Check ok condition => Go to "PreOk"*/
                else if (diagStructCopy.okCondition_b == TRUE)
                {
                    nextState_st = rba_T15_Diag_PreOk_e;
                    /* Transition condition => Start Timer to delay  Fault to Ok transition */
                    rba_T15_Diag_Prv_DebStart(&(diagStructCopy.deb_st), rba_T15_Deb_PreOk_e);
                }
                /* No condition fullfiled, stay in current state */
                else
                {
                    /* Stay in current state */
                    nextState_st = rba_T15_Diag_Fault_e;
                }
            } break; /* End case rba_T15_Diag_Fault_e */

            case rba_T15_Diag_PreOk_e:
            {
                /* Check if diagnosis is disabled */
                if (diagStructCopy.enableCondition_b == DISABLED)
                {
                    nextState_st = rba_T15_Diag_Off_e;
                }
                /* Check fault condtion => Go to "fault" */
                else if (diagStructCopy.faultCondition_b == TRUE)
                {
                    nextState_st = rba_T15_Diag_Fault_e;
                }
                /* Check if timer has elapsed => Go to "Fault" */
                else if (rba_T15_Diag_Prv_DebElapsed(&(diagStructCopy.deb_st)) == TRUE)
                {
                    nextState_st = rba_T15_Diag_Ok_e;
                }
                /* Timer not elapsed, stay in current state */
                else
                {
                    nextState_st = rba_T15_Diag_PreOk_e;
                }
            } break; /* End case rba_T15_Diag_PreOk_e */

            case rba_T15_Diag_Off_e:
            {
                /* Check if diagnosis is enabled and ok condtiond */
                if ( (diagStructCopy.enableCondition_b == ENABLED) && (diagStructCopy.okCondition_b == TRUE) )
                {
                    nextState_st = rba_T15_Diag_PreOk_e;
                    /* Transition condition => Start Timer to delay  Ok to Fault transition */
                    rba_T15_Diag_Prv_DebStart(&(diagStructCopy.deb_st), rba_T15_Deb_PreOk_e);
                }
                /* Check if diagnosis is enabled and fault condtiond */
                else if ( (diagStructCopy.enableCondition_b == ENABLED) && (diagStructCopy.faultCondition_b == TRUE) )
                {
                    nextState_st = rba_T15_Diag_PreFault_e;
                    /* Transition condition => Start Timer to delay  Fault to Ok transition */
                    rba_T15_Diag_Prv_DebStart(&(diagStructCopy.deb_st), rba_T15_Deb_PreFault_e);
                }
                /* Stay in current state */
                else
                {
                    nextState_st = rba_T15_Diag_Off_e;
                }

            } break; /* End case rba_T15_Diag_Off_e */

            default:
            {
                #ifdef RBA_T15_CFG_DEV_ERROR_DETECT
                /* Error: state is not defined*/
                Det_ReportError((VAR(uint16,AUTOMATIC))RBA_T15_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_T15_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_T15_DIAG_PRV_DIAGSTATE_CALCULATE_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_T15_DIAG_PRV_DIAGSTATE_CALCULATE_STATE_INVALID);
                #endif

                nextState_st = rba_T15_Diag_Off_e;

            } break; /* End of default */
        } /* End of evaluation of current state  */

        /* Update next state */
        diagStructCopy.sM_en = nextState_st;

        /* Ensure consistency of "output" signals */
        SchM_Enter_rba_T15_Diag();
        (*diagStruct_pst) = diagStructCopy;
        SchM_Exit_rba_T15_Diag();

    } /* End of static actions  */


    /*
     * @brief Start debounce
     *
     * @param deb_pst       Pointer to debounce structure
     * @param direction_e   Active direction (rba_T15_Deb_PreFault_e or rba_T15_Deb_PreOk_e
     *
     * Function stores current CPU TIM3 time and choose debounce direction.\n
     * If rba_T15_Deb_PreFault_e was choosen the debounce time deb_pst->debPreFault_u32 is active\n
     * If rba_T15_Deb_PreOk_e was choosen the debounce time deb_pst->debPreOk_u32 is active\n
     */
    static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DebStart(rba_T15_Deb_tst *deb_pst, rba_T15_Deb_Direction_ten direction_e)
    {
        /* Store current deb_pst value */
        deb_pst->val_u32 = Mcu_Rb_GetTIM3;
        /* Set direction */
        deb_pst->debDirection_e = direction_e;
    }

    /*
     * @brief Check if debounce time has elapsed
     *
     * @param Pointer to debounce structure
     * @return TRUE if debounce time has elapsed
     *
     * Function checks if selected debounce time has elapsed
     */
    static FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Prv_DebElapsed(const rba_T15_Deb_tst  *const deb_cpcst)
    {
       uint32  diff_u32;
       uint32  debounceTime_u32;
       boolean retVal_b;

        /* New time - old time, one overflow is possible because of usage of uint */
       diff_u32 = Mcu_Rb_GetTIM3 - deb_cpcst->val_u32;
        /* Select debounce time */
       debounceTime_u32 = (deb_cpcst->debDirection_e == rba_T15_Deb_PreFault_e) ? deb_cpcst->debPreFault_u32 : deb_cpcst->debPreOk_u32;
        /* Timer elapsed? */
        retVal_b = (boolean)(diff_u32 > debounceTime_u32) ? TRUE : FALSE;
        return retVal_b;
    }

    /*
     * @brief Set debounce times
     *
     * @param Pointer to debounce structure
     * @param preFault_u32 => Debounce in [ms]
     * @param preOk_u32 => Debounce in [ms]
     *
     * Function stores debounce time in structure
     */
    static FUNC(void, RBA_T15_CODE) rba_T15_Diag_Prv_DebSetTimes(rba_T15_Deb_tst *deb_pst, uint32 preFault_u32, uint32 preOk_u32)
    {
        deb_pst->debPreOk_u32 = MCU_RB_MS_TO_TIM3TICKS(preOk_u32);
        deb_pst->debPreFault_u32 = MCU_RB_MS_TO_TIM3TICKS(preFault_u32);
        return;
    }

#endif

/**
 * @brief State of ComInVld Diagnosis
 * @return rba_T15_Diag_State_ten *DiagRes_pen state of Diagnosis
 * @return Std_ReturnType
 *
 * The diagnosis ComInVld checks if external ComSignal is valid or not. The interfaces rba_T15_Diag_Get_ComInVld returns the current diagnosis state.
 * Fault condition: Terminal 15 Com signal is invalid.
 * Ok condition: Terminal 15 Com signal is valid.
 * Enable condition: Callout for external enable condition rba_T15_Diag_Callout_GetEnable_ComInVld() returns TRUE.
 *
 * If Fault is detected the Dem Event DemConf_DemEventParameter_rba_T15_Diag_ComInVld_Event will be reported as DEM_EVENT_STATUS_FAILED.
 * If Ok is detected the Dem Event DemConf_DemEventParameter_rba_T15_Diag_ComInVld_Event will be reported as DEM_EVENT_STATUS_PASSED.
 * Transition between Ok and Fault is delayed with rba_T15_Diag_ComInVld_tiDebPreFault_C.
 * Transition between Fault and Ok is delayed with rba_T15_Diag_ComInVld_tiDebPreOk_C.
 *
 * If Std_ReturnType is E_NOT_OK than DiagRes_pen is not valid.
 *
 * This interface is availabe if diagnosis is enabled by configuration: "Diagnosis terminal 15 invalid (Com = INVALID) = Diagnosis is enabled ".
 */
#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
Std_ReturnType rba_T15_Diag_Get_ComInVld(rba_T15_Diag_State_ten *DiagRes_pen)
{
    SchM_Enter_rba_T15_Diag();
    *DiagRes_pen = rba_T15_Diag_Struct_ComInVld_st.sM_en;
    SchM_Exit_rba_T15_Diag();

    return E_OK;
}
#endif

/**
 * @brief State of ComOff_HwOn Diagnosis
 * @return rba_T15_Diag_State_ten *DiagRes_pen state of Diagnosis
 * @return Std_ReturnType
 *
 * The diagnosis ComOff_HwOn checks if the external ComSignal is equal to the terminal 15 hardware singal. The interfaces rba_T15_Diag_Get_ComOff_HwOn returns the current diagnosis state.
 * Fault condition: Terminal 15 Com signal is Off and terminal 15 hardware signal is On.
 * Ok condition: Terminal 15 Com signal and terminal 15 hardwares signal are equal.
 * Enable condition: Callout for external enable condition rba_T15_Diag_Callout_GetEnable_ComInVld() returns TRUE and terminal 15 Com signal is valid and terminal 15 hardware singal is valid.
 *
 * If Fault is detected the Dem Event DemConf_DemEventParameter_rba_T15_Diag_ComOff_HwOn_Event will be reported as DEM_EVENT_STATUS_FAILED.
 * If Ok is detected the Dem Event DemConf_DemEventParameter_rba_T15_Diag_ComOff_HwOn_Event will be reported as DEM_EVENT_STATUS_PASSED.
 * Transition between Ok and Fault is delayed with rba_T15_Diag_ComOff_HwOn_tiDebPreFault_C.
 * Transition between Fault and Ok is delayed with rba_T15_Diag_ComOff_HwOn_tiDebPreOk_C.
 *
 * If Std_ReturnType is E_NOT_OK than DiagRes_pen is not valid.
 *
 * This interface is availabe if diagnosis is enabled by configuration: "Diagnosis terminal 15 not plausible (Com = OFF, Hw = ON) = Diagnosis is enabled ".
 */
#if  (defined(RBA_T15_CFG_DIAG_COMOFF_HWON))
Std_ReturnType rba_T15_Diag_Get_ComOff_HwOn(rba_T15_Diag_State_ten *DiagRes_pen)
{
    SchM_Enter_rba_T15_Diag();
    *DiagRes_pen = rba_T15_Diag_Struct_ComOff_HwOn_st.sM_en;
    SchM_Exit_rba_T15_Diag();

    return E_OK;
}
#endif

/**
 * @brief State of ComOn_HwOff Diagnosis
 * @return rba_T15_Diag_State_ten *DiagRes_pen state of Diagnosis
 * @return Std_ReturnType
 *
 * The diagnosis ComOn_HwOff checks if the external ComSignal is equal to the terminal 15 hardware singal. The interfaces rba_T15_Diag_Get_ComOn_HwOff returns the current diagnosis state.
 * Fault condition: Terminal 15 Com signal is On and terminal 15 hardware signal is Off.
 * Ok condition: Terminal 15 Com signal and terminal 15 hardwares signal are equal.
 * Enable condition: Callout for external enable condition rba_T15_Diag_Callout_GetEnable_ComOn_HwOff() returns TRUE and terminal 15 Com signal is valid and terminal 15 hardware singal is valid.
 *
 * If Fault is detected the Dem Event DemConf_DemEventParameter_rba_T15_Diag_ComOn_HwOff_Event will be reported as DEM_EVENT_STATUS_FAILED.
 * If Ok is detected the Dem Event DemConf_DemEventParameter_rba_T15_Diag_ComOn_HwOff_Event will be reported as DEM_EVENT_STATUS_PASSED.
 * Transition between Ok and Fault is delayed with rba_T15_Diag_ComOn_HwOff_tiDebPreFault_C.
 * Transition between Fault and Ok is delayed with rba_T15_Diag_ComOn_HwOff_tiDebPreOk_C.

 *
 * If Std_ReturnType is E_NOT_OK than DiagRes_pen is not valid.
 *
 * This interface is availabe if diagnosis is enabled by configuration: "Diagnosis terminal 15 not plausible (Com = OFF, Hw = ON) = Diagnosis is enabled ".
 */
#if  (defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
Std_ReturnType rba_T15_Diag_Get_ComOn_HwOff(rba_T15_Diag_State_ten *DiagRes_pen)
{
    SchM_Enter_rba_T15_Diag();
    *DiagRes_pen = rba_T15_Diag_Struct_ComOn_HwOff_st.sM_en;
    SchM_Exit_rba_T15_Diag();

    return E_OK;
}
#endif

#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"



//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
