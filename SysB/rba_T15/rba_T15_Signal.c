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

#include "Efx.h"
#include "rba_IoSigPwr.h"
#include "SchM_rba_T15.h"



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

/* Undebounced T15 signal from rba_IoSigPwr_GetReg_St */
static VAR(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_Undebounced_en;

/* Validity of undebounced T15 signal rba_IoSigPwr_GetReg_St */
static VAR(rba_T15_Signal_StatusValid_ten, AUTOMATIC) rba_T15_Signal_UndebouncedValid_en;

/* Debounced T15 signal*/
static VAR(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_Debounced_en;

/* Logical T15 signal */
static VAR(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_Logical_en;


/* Local Variables accessed by Ini and Proc */
/* Structure for Efx_Debounce State */
static VAR(Efx_DebounceState_Type, AUTOMATIC) rba_T15_Signal_DebounceState_st;

/* Structure for Efx_Debounce Param */
/*MISRA RULE 8.8 VIOLATION: Variable is used for debugging (read only), therefore not static declaration */
VAR(Efx_DebounceParam_Type, AUTOMATIC) rba_T15_Signal_DebounceParam_st;

#define RBA_T15_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_T15_Cfg_MemMap.h"



#define RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_T15_Cfg_MemMap.h"
/* Return Value of T15 Debug in ShutDown (located in special RAM area) */
static VAR(rba_T15_Signal_Pair_tst, AUTOMATIC) rba_T15_ShDwnDbgPair;

#define RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_T15_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_T15_START_SEC_MEASUREMENT_8
#include "rba_T15_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_T15_Signal_Logical_MP;
VAR(uint8, AUTOMATIC) rba_T15_Signal_Debounced_MP;
VAR(uint8, AUTOMATIC) rba_T15_Signal_Undebounced_MP;
VAR(uint8, AUTOMATIC) rba_T15_Signal_UndebouncedValid_MP;
#define RBA_T15_STOP_SEC_MEASUREMENT_8
#include "rba_T15_Cfg_MemMap.h"



#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/*
 ***************************************************************************************************
 * Local function prototypes
 ***************************************************************************************************
 */


static rba_T15_Signal_Status_ten rba_T15_Mux(rba_T15_Signal_Status_ten sig1, rba_T15_Signal_Status_ten sig2, rba_T15_Signal_StatusValid_ten valid);
static void rba_T15_Signal_Prv_GetOnPin(rba_T15_Signal_Pair_tst *pair);
/*
 ***************************************************************************************************
 * Processes
 ***************************************************************************************************
 */



/**
 * @brief Initialization Process for terminal 15 signal
 *
 * Initialization process has to be scheduled before public get-functions are called.
 * Must be scheduled after CY32X Ini process
 */
FUNC(void, AUTOMATIC) rba_T15_Signal_Init(void)
{
    /* Return value from Hw*/
    rba_T15_Signal_Pair_tst hwSignalPair;
    /* Sub Ini stage */
    rba_T15_Signal_Pair_tst subIniPair;

    /* Initialization of Debounce*/
    boolean DebounceIn;

    /* Undebounced T15 signal  */
    rba_T15_Signal_Status_ten undebouncedSignal;
    /* Validity of undebounced T15 signal */
    rba_T15_Signal_StatusValid_ten undebouncedSignalValid;
    /* Debounced T15 signal*/
    rba_T15_Signal_Status_ten debouncedSignal;
    /* Logical T15 signal */
    rba_T15_Signal_Status_ten logicalSignal;

    /*
     ***********************************************************************************************
     * Callout section
     ***********************************************************************************************
     */


    rba_T15_Signal_Prv_GetOnPin(&hwSignalPair);
    rba_T15_Signal_Callout_GetSubIni(&subIniPair);


    /*
     ***********************************************************************************************
     * Hardware Signal (undebounced)
     ***********************************************************************************************
     */


    undebouncedSignal = hwSignalPair.signal;
    undebouncedSignalValid = hwSignalPair.valid;


    /* Last driver communication not successfull */
    if(undebouncedSignalValid == rba_T15_Signal_InValid_e)
    {
        /* Replace value for T15 with true to avoid short switch off of T15.
        * If communication is disturbed for longer time SEO and Error Counter will take care*/
        undebouncedSignal = rba_T15_Signal_On_e;
    }


    /*
     ***********************************************************************************************
     * Initialize Debounce
     ***********************************************************************************************
     */


    DebounceIn = (boolean) (undebouncedSignal == rba_T15_Signal_On_e) ? (TRUE) : (FALSE);

    /* Initialization of debounce state*/
    Efx_DebounceInit(&rba_T15_Signal_DebounceState_st, DebounceIn);

    /* Initialization of debounce parameter */
    Efx_DebounceSetParam(&rba_T15_Signal_DebounceParam_st, (sint32)SchM_CData_rba_T15_rba_T15_Signal_tiDebHiLo_C(), (sint32)SchM_CData_rba_T15_rba_T15_Signal_tiDebLoHi_C());


    /*
     ***********************************************************************************************
     * Hardware Signal (debounced)
     ***********************************************************************************************
     */


    debouncedSignal = rba_T15_Mux(undebouncedSignal, subIniPair.signal, subIniPair.valid);


    /*
     ***********************************************************************************************
     * Logical value
     ***********************************************************************************************
     */


    logicalSignal = debouncedSignal;

    /* Copy internal signals to static variables. */
    rba_T15_Signal_Undebounced_en = undebouncedSignal;
    rba_T15_Signal_UndebouncedValid_en = undebouncedSignalValid;
    rba_T15_Signal_Debounced_en = debouncedSignal;
    rba_T15_Signal_Logical_en = logicalSignal;

    /* update measurement points */
    rba_T15_Signal_Logical_MP           = (uint8)rba_T15_Signal_Logical_en;
    rba_T15_Signal_Debounced_MP         = (uint8)rba_T15_Signal_Debounced_en;
    rba_T15_Signal_Undebounced_MP       = (uint8)rba_T15_Signal_Undebounced_en;
    rba_T15_Signal_UndebouncedValid_MP  = (uint8)rba_T15_Signal_UndebouncedValid_en;
}


/**
 * @brief Cyclic Process for terminal 15 signal
 *
 * Scheduling every 10ms
 */
FUNC (void, AUTOMATIC) rba_T15_Signal_MainFunction(void)
{

    /* Return value from Hw*/
    rba_T15_Signal_Pair_tst hwSignalPair;
    /* Sub1 stage */
    rba_T15_Signal_Pair_tst sub1Pair;
    /* Sub2 stage */
    rba_T15_Signal_Pair_tst sub2Pair;
    /* Dbg stage */
    rba_T15_Signal_Pair_tst dbgPair;

    /* Debounce in*/
    boolean DebounceIn;
    /* Debounce out*/
    boolean DebounceOut;

    /* Undebounced T15 signal  */
    rba_T15_Signal_Status_ten undebouncedSignal;
    /* Validity of undebounced T15 signal */
    rba_T15_Signal_StatusValid_ten undebouncedSignalValid;
    /* Debounced T15 signal*/
    rba_T15_Signal_Status_ten debouncedSignal;
    /* Signal after first substitution stage */
    rba_T15_Signal_Status_ten sub1Signal;
    /* Signal after second substitution stage */
    rba_T15_Signal_Status_ten sub2Signal;
    /* Logical T15 signal */
    rba_T15_Signal_Status_ten logicalSignal;

    /*
     ***********************************************************************************************
     * Callout section
     ***********************************************************************************************
     */


    rba_T15_Signal_Prv_GetOnPin(&hwSignalPair);
    rba_T15_Signal_Callout_GetSub1(&sub1Pair);
    rba_T15_Signal_Callout_GetSub2(&sub2Pair);
    rba_T15_Signal_GetDbg(&dbgPair);


    /*
     ***********************************************************************************************
     * Hardware Signal (undebounced)
     ***********************************************************************************************
     */


    undebouncedSignal = hwSignalPair.signal;
    undebouncedSignalValid = hwSignalPair.valid;

    /* Last driver communication not successfull */
    if(undebouncedSignalValid == rba_T15_Signal_InValid_e)
    {
        /* Replace value for T15 with true to avoid short switch off of T15.
        * If communication is disturbed for longer time SEO and Error Counter will take care*/
        undebouncedSignal = rba_T15_Signal_On_e;
    }


    /*
     ***********************************************************************************************
     * Hardware Signal (debounced)
     ***********************************************************************************************
     */


    /* Cast to bolean as input for debounce */
    DebounceIn = (boolean) (undebouncedSignal == rba_T15_Signal_On_e) ? (TRUE) : (FALSE);
    /* Debounce of hardware signal */
    DebounceOut = (boolean)Efx_Debounce_u8_u8(DebounceIn, &rba_T15_Signal_DebounceState_st, &rba_T15_Signal_DebounceParam_st, (sint32)RBA_T15_CFG_DT);
    /* Set debounced signal */
    debouncedSignal = (DebounceOut == TRUE) ? (rba_T15_Signal_On_e) : (rba_T15_Signal_Off_e);


    /*
     ***********************************************************************************************
     * Sub 1 stage
     ***********************************************************************************************
     */


    sub1Signal = rba_T15_Mux(debouncedSignal, sub1Pair.signal, sub1Pair.valid);


    /*
     ***********************************************************************************************
     * Sub 2 stage
     ***********************************************************************************************
     */


    sub2Signal = rba_T15_Mux(sub1Signal, sub2Pair.signal, sub2Pair.valid);


    /*
     ***********************************************************************************************
     * Logical value
     ***********************************************************************************************
     */


    logicalSignal = rba_T15_Mux(sub2Signal,  dbgPair.signal , dbgPair.valid);


    /* Copy internal signals to static variables */

    SchM_Enter_rba_T15_Signal();

    rba_T15_Signal_Undebounced_en = undebouncedSignal;
    rba_T15_Signal_UndebouncedValid_en = undebouncedSignalValid;
    rba_T15_Signal_Debounced_en = debouncedSignal;
    rba_T15_Signal_Logical_en = logicalSignal;

    SchM_Exit_rba_T15_Signal();

    /* update measurement points */
    rba_T15_Signal_Logical_MP           = (uint8)rba_T15_Signal_Logical_en;
    rba_T15_Signal_Debounced_MP         = (uint8)rba_T15_Signal_Debounced_en;
    rba_T15_Signal_Undebounced_MP       = (uint8)rba_T15_Signal_Undebounced_en;
    rba_T15_Signal_UndebouncedValid_MP  = (uint8)rba_T15_Signal_UndebouncedValid_en;
}


/*
 * @brief Selection between two signals
 * @param sig1      First signal
 * @param sig2      Second signal
 * @param valid     Validity of second signal
 * @return If second signal is valid (valid == rba_T15_Signal_Valid_e) the second signal will be taken, otherwise the first one
 *
 * valid  ------
 *              |
 *              |
 *         ________
 *         |       |
 * sig1   -|--o\   |
 *         |    \----- retval
 * sig2   -|--o    |
 *         |_______|
 *
 */
static rba_T15_Signal_Status_ten rba_T15_Mux(rba_T15_Signal_Status_ten sig1, rba_T15_Signal_Status_ten sig2, rba_T15_Signal_StatusValid_ten valid)
{
    /* Locate to register to avoid RAM usage in ShutDown */
    register rba_T15_Signal_Status_ten retval;

    /* If validity signal has status valid return sig2 else sig1 */
    retval = (valid == rba_T15_Signal_Valid_e) ? (sig2) : (sig1);

    return retval;
}



/**
 * @brief   Terminal 15 hardware abstraction
 * @param   *pair Pointer of type rba_T15_Signal_Pair_tst (pair of signal + validity)
 *
 * This callout returns the terminal 15 signal from the hardware and the validity of
 * this information.\n
 * The terminal 15 signal from hardware is <b>pair->signal</b>\n
 * The validity of this signal is <b>pair->valid</b>\n
 * Based on this information rba_T15_Signal calculates the derived terminal 15 signals (raw, debounced, logical...)
 *
* @verbatim
 *  ________________________                        ______________
 *  |                       |     /---pair->signal->|
 *  |   T15 Hardware        |-----                  | rba_T15_Signal
 *  |_______________________|     \---pair->valid-->|____________
 *
 * @endverbatim
 *
 * @warning Ensure consistency of pair->signal and pair->validity in multi core systems.
 *
  * @rba_example
 * @code
 * #include "rba_IoSigPwr.h"
 *
 * void rba_T15_Signal_Callout_GetHw(rba_T15_Signal_Pair_tst *pair)
 * {
 *     Std_ReturnType pwrValid;
 *     boolena pwrSignal;
 *
 *     pwrValid = rba_IoSigPwr_GetReg_St(&pwrSignal);
 *
 *     pair->signal = = (pwrSignal == TRUE) ? rba_T15_Signal_On_e : rba_T15_Signal_Off_e;
 *     pair->valid = (pwrValid  == E_OK) ? rba_T15_Signal_Valid_e : rba_T15_Signal_InValid_e;
 * }
 *
 * @endcode
 */
static FUNC(void, AUTOMATIC) rba_T15_Signal_Prv_GetOnPin(rba_T15_Signal_Pair_tst *pair)
{

    boolean pwrSignal = FALSE;
    Std_ReturnType pwrValid;
    pwrValid = rba_IoSigPwr_GetReg_St(&pwrSignal);

    SchM_Enter_rba_T15_Signal();
    pair->signal = (pwrSignal == TRUE) ? (rba_T15_Signal_On_e) : (rba_T15_Signal_Off_e);
    pair->valid = (pwrValid  == E_OK) ? (rba_T15_Signal_Valid_e) : (rba_T15_Signal_InValid_e);
    SchM_Exit_rba_T15_Signal();

}



/*
 ***************************************************************************************************
 * APIs
 ***************************************************************************************************
 */


/**
 * @brief Logical terminal 15 signal
 * @return Logical terminal 15 signal
 * The logical terminal 15 signal represents the whish of the driver that the ECU shall be in a (ready to) run state
 * The logical terminal 15 signal can be calculated out of different input signals (priorized).
 * An update of the return value is triggered if rba_T15_Signal_Init is calculated or
 * if rba_T15_Signal_MainFunction is calculated. This interface must not be used in ShutDown.
 */
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_Get(void)
{
    rba_T15_Signal_Status_ten logicalSignal;

    SchM_Enter_rba_T15_Signal();
    logicalSignal = rba_T15_Signal_Logical_en;
    SchM_Exit_rba_T15_Signal();

    return logicalSignal;
}

/**
 * @brief Debounced terminal 15 hardware signal
 * @return Terminal 15 hardware signal (debounced)
 * The debounced terminal 15 signal is the hardware signal which is connected to terminal 15 hardware pin.\n
 * Debounce parameters are: rba_T15_Signal_tiDebHiLo_C and rba_T15_Signal_tiDebLoHi_C
 * An update of the return value is triggered if rba_T15_Signal_Init is calculated or
 * if rba_T15_Signal_MainFunction is calculated. This interface must not be used in ShutDown.
 */
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_GetHwDeb(void)
{
    rba_T15_Signal_Status_ten debouncedSignal;

    SchM_Enter_rba_T15_Signal();
    debouncedSignal = rba_T15_Signal_Debounced_en;
    SchM_Exit_rba_T15_Signal();

    return debouncedSignal;
}

/**
 * @brief Undebounced terminal 15 hardware signal
 * @return Terminal 15 hardware signal (undebounced)
 * The undebounced terminal 15 signal is the hardware signal which is connected to terminal 15 pin.\n
 * An update of the return value is triggered if rba_T15_Signal_Init is calculated or
 * if rba_T15_Signal_MainFunction is calculated. This interface must not be used in ShutDown.\n
 * In case of communication errors (SPI or MSC) the hardware value is invalid. Validity status
 * can be read with rba_T15_Signal_GetHwRawVld().
 * If Undebounced terminal 15 hardware signal is invalid the undebounced terminal 15 hardware signal will be reported as On.
 * This avoids short switching of other components. In case of longer lasting communiction errors secure engine off path and external watchdog will disable functionality.
 */
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_GetHwRaw(void)
{
    rba_T15_Signal_Status_ten undebouncedSignal;

    SchM_Enter_rba_T15_Signal();
    undebouncedSignal = rba_T15_Signal_Undebounced_en;
    SchM_Exit_rba_T15_Signal();

    return undebouncedSignal;
}

/**
 * @brief Validity of undebounced terminal 15 hardware signal
 * @return Validity of terminal 15 hardware signal (undebounced)
 * An update of the return value is triggered if rba_T15_Signal_Init is calculated or
 * if rba_T15_Signal_MainFunction is calculated. This interface must not be used in ShutDown.
 */
FUNC(rba_T15_Signal_StatusValid_ten, AUTOMATIC) rba_T15_Signal_GetHwRawVld(void)
{
    rba_T15_Signal_StatusValid_ten undebouncedSignalValid;

    SchM_Enter_rba_T15_Signal();
    undebouncedSignalValid = rba_T15_Signal_UndebouncedValid_en;
    SchM_Exit_rba_T15_Signal();

    return undebouncedSignalValid;
}

/**
 * @brief Signal and validity of undebounced terminal 15 hardware signal
 * @return rba_T15_Signal_Pair_tst *pair_pst
 * An update of the return value is triggered if rba_T15_Signal_Init is calculated or
 * if rba_T15_Signal_MainFunction is calculated. This interface must not be used in ShutDown.
 */
FUNC(void, RBA_T15_CODE) rba_T15_Signal_GetHwRawPair(rba_T15_Signal_Pair_tst *pair_pst)
{

    SchM_Enter_rba_T15_Signal();
    pair_pst->signal = rba_T15_Signal_Undebounced_en;
    pair_pst->valid = rba_T15_Signal_UndebouncedValid_en;
    SchM_Exit_rba_T15_Signal();

}


/**
 * @brief Undebounced terminal 15 hardware signal in ShutDown
 * @return Terminal 15 hardware signal in ShutDown (undebounced)
 * The undebounced terminal 15 signal is the hardware signal which is connected to terminal 15.
 * @warning This interface must only be called in ShutDown. A SPI/MSC communication is started every time.
 * If Undebounced terminal 15 hardware signal is invalid the undebounced terminal 15 hardware signal will be reported as Off.
 * This avoids resets in shutdown.
 */
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_GetShDwn(void)
{
    /* Returnvalue */
    rba_T15_Signal_Status_ten retval;
    /* Return Value of T15 Hw in ShutDown (located in special RAM area) */
    rba_T15_Signal_Pair_tst rba_T15_ShDwnHwPair;
    /* Get Hw value */
    rba_T15_Signal_Prv_GetOnPin(&rba_T15_ShDwnHwPair);

    SchM_Enter_rba_T15_Signal();
    /* If communication error in Shutdown overwrite signal with off to avoid reset loop */
    if (rba_T15_ShDwnHwPair.valid == rba_T15_Signal_InValid_e)
    {
        rba_T15_ShDwnHwPair.signal = rba_T15_Signal_Off_e;

    }
    SchM_Exit_rba_T15_Signal();

    /* Get debug value */
    rba_T15_Signal_GetDbg(&rba_T15_ShDwnDbgPair);

    /* Check if debug or Hw value shall be used */
    retval = rba_T15_Mux(rba_T15_ShDwnHwPair.signal, rba_T15_ShDwnDbgPair.signal, rba_T15_ShDwnDbgPair.valid);

    return retval;
}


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
