/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_T15$
 * $Class_____:C$
 * $Name______:rba_T15_Signal_Cfg$
 * $Variant___:AR40.6.0.0_PRE$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/*
 ***********************************************************************************************************************
 * INTEGRATION HINTS:
 * ------------------
 * The content of this file is divided into two different sections:
 * 1. Section "PREFERRED": Settings in this section are typically used by the most projects.
 * 2. Section "PROJECT"  : Settings in this section are can only be set by projects.
 *
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


// Check version
#include "rba_T15.h"
#if ( (!defined(RBA_T15_SW_MAJOR_VERSION)) || (!defined(RBA_T15_SW_MINOR_VERSION)) || (!defined(RBA_T15_SW_PATCH_VERSION)) )
    #error "rba_T15 version information missing or incomplete"
#else
    #if ( (RBA_T15_SW_MAJOR_VERSION != 7) || (RBA_T15_SW_MINOR_VERSION != 0) || (RBA_T15_SW_PATCH_VERSION < 0) )
        #error "rba_T15 version mismatch between component and configuration"
    #endif
#endif

#include "rba_T15_Prv.h"
#include "rba_T15_Environment_Cfg.h"


/**
 * @rba_comp rba_T15_Signal_Cfg
 * @ingroup rba_T15
 * @{
 */




/*
 ***********************************************************************************************************************
 * Begin section: PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * Callouts
 ***********************************************************************************************************************
 */

#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/**
 * @brief   Terminal 15 substitution during initialization
 * @param   rba_T15_Signal_Pair_tst     *pair_pst   - Pointer to a pair of signal and validity
 *
 * This callout provides the possibility to substitute the "original" logical terminal 15 signal
 * which is calculated in rba_T15_Singal.\n
 * The substitution value is <b>pair_pst->signal</b>.\n
 * If the substitution shall be active is determinde with <b>pair_pst->valid</b>.\n
 * If substitution is active (pair_pst->valid=rba_T15_SignalValid_e) the pair_pst->singal will be taken as new signal.\n
 * If substitution is inactive (pair_pst->valid=rba_T15_SignalInValid_e) the "original" signal in rba_T15_Signal is taken as new signal.
 * Or in other words, this callout has no influence to the calculation of the logical terminal 15 signal.\n
 * @verbatim
 *       pair_pst->valid ------
 *                        |
 *                        |
 *                    ________
 *                    |       |
 *  original signal --|--o\   |
 *                    |    \o----- new signal
 *  pair_pst->signal--|--o    |
 *                    |_______|
 * @endverbatim
 *
 * @rba_example
 * First example: Disable replacement statically.
 * @code
 * void rba_T15_Signal_Callout_GetSubIni(rba_T15_Signal_Pair_tst* pair_pst)
 * {
 *     pair_pst->valid = rba_T15_Signal_InValid_e;
 * }
 * @endcode
 *
 * Second example: Replace logical terminal 15 signal statically with off.
 * @code
 * void rba_T15_Signal_Callout_GetSubIni(rba_T15_Signal_Pair_tst* pair_pst)
 * {
 *
 *     pair_pst->valid = rba_T15_Signal_Valid_e;
 *     pair_pst->signal = rba_T15_Signal_Off_e;
 * }
 * @endcode
 */
FUNC(void, AUTOMATIC) rba_T15_Signal_Callout_GetSubIni(rba_T15_Signal_Pair_tst* pair_pst)
{
    pair_pst->valid = rba_T15_Signal_InValid_e;
	pair_pst->signal = rba_T15_Signal_Off_e;
}

#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/*
 ***********************************************************************************************************************
 * End section: PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED
 ***********************************************************************************************************************
 */




/*
 ***********************************************************************************************************************
 * Begin section: PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
 */
/*
 ***********************************************************************************************************************
 * Callouts
 ***********************************************************************************************************************
 */

#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/**
 * @brief   Terminal 15 substitution during cyclical execution (stage 1)
 * @param   rba_T15_Signal_Pair_tst     *pair_pst   Pointer to a pair of signal and validity
 *
 * This callout provides the possibility to substitute the "original" logical terminal 15 signal
 * which is calculated in rba_T15_Singal.\n
 * The substitution value is <b>pair_pst->signal</b>.\n
 * If the substitution shall be active is determinde with <b>pair_pst->valid</b>.\n
 * If substitution is active (pair_pst->valid=rba_T15_SignalValid_e) the pair_pst->singal will be taken as new signal.\n
 * If substitution is inactive (pair_pst->valid=rba_T15_SignalInValid_e) the "original" signal in rba_T15_Signal is taken as new signal.
 * Or in other words, this callout has no influence to the calculation of the logical terminal 15 signal.\n
 * @verbatim
 *       pair_pst->valid ------
 *                        |
 *                        |
 *                    ________
 *                    |       |
 *  original signal --|--o\   |
 *                    |    \o----- new signal
 *  pair_pst->signal--|--o    |
 *                    |_______|
 * @endverbatim
 *
 * @warning Ensure consistency of pair_pst->signal and pair_pst->validity in multi core systems.
 *
 * @rba_example
 * First example: Disable replacement statically.
 * @code
 * void rba_T15_Signal_Callout_GetSub1(rba_T15_Signal_Pair_tst* pair_pst)
 * {
 *     pair_pst->valid = rba_T15_Signal_InValid_e;
 * }
 * @endcode
 *
 * Second example: Replace logical terminal 15 signal with CAN signal if CAN signal is valid
 * @code
 * #include "can.h"
 * void rba_T15_Signal_Callout_GetSub1(rba_T15_Signal_Pair_tst* pair_pst)
 * {
 *
 *     pair_pst->valid = ((Can_GetT15Valid() == TRUE) ? (rba_T15_Signal_Valid_e) : (rba_T15_Signal_InValid_e));
 *     pair_pst->signal = ((Can_GetT15() == TRUE) ? (rba_T15_Signal_On_e) : (rba_T15_Signal_Off_e));
 * }
 * @endcode
 */
FUNC(void, AUTOMATIC) rba_T15_Signal_Callout_GetSub1(rba_T15_Signal_Pair_tst* pair_pst)
{
    pair_pst->valid = rba_T15_Signal_InValid_e;
	pair_pst->signal = rba_T15_Signal_Off_e;
}


/**
 * @brief   Terminal 15 substitution during cyclical execution (stage 2)
 * @param   rba_T15_Signal_Pair_tst     *pair_pst   Pointer to a pair of signal and validity
 *
 * This callout provides the possibility to substitute the "original" logical terminal 15 signal
 * which is calculated in rba_T15_Singal.\n
 * The substitution value is <b>pair_pst->signal</b>.\n
 * If the substitution shall be active is determinde with <b>pair_pst->valid</b>.\n
 * If substitution is active (pair_pst->valid=rba_T15_SignalValid_e) the configured value in pair_pst->singal will be taken as new signal.\n
 * If substitution is inactive (pair_pst->valid=rba_T15_SignalInValid_e) the "original" signal in rba_T15_Signal is taken as new signal.
 * Or in other words, this callout has no influence to the calculation of the logical terminal 15 signal.\n
 * @verbatim
 *      pair_pst->valid ------
 *                        |
 *                        |
 *                    ________
 *                    |       |
 *  original signal --|--o\   |
 *                    |    \o----- new signal
 *  pair_pst->signal--|--o    |
 *                    |_______|
 * @endverbatim
 *
 * @warning Ensure consistency of pair_pst->signal and pair_pst->validity in multi core systems.
 *
 * @rba_example
 * First example: Disable replacement statically.
 * @code
 * void rba_T15_Signal_Callout_GetSub2(rba_T15_Signal_Pair_tst* pair_pst)
 * {
 *     pair_pst->valid = rba_T15_Signal_InValid_e;
 * }
 * @endcode
 *
 * Second example: Replace logical terminal 15 with ATS. The logical terminal 15 signal
 * will be replaced if the ATS_GetStatus function returns that substituation is active.
 * @code
 * #include "ats.h"
 * void rba_T15_Signal_Callout_GetSub2(rba_T15_Signal_Pair_tst *pair_pst)
 * {
 *     pair_pst->valid = (ATS_GetStatus(T15_I_D_ATS) == ATS_ST_ACT) ? rba_T15_Signal_Valid_e : rba_T15_Signal_InValid_e);
 *     pair_pst->signal = ((ATS_GetActrVal8(T15_I_D_ATS) == FALSE) ? rba_T15_Signal_Off_e : rba_T15_Signal_On_e);
 * }
 * @endcode
 */
FUNC(void, AUTOMATIC) rba_T15_Signal_Callout_GetSub2(rba_T15_Signal_Pair_tst *pair_pst)
{
    pair_pst->valid = rba_T15_Signal_InValid_e;
	pair_pst->signal = rba_T15_Signal_Off_e;
}


#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/*
 ***********************************************************************************************************************
 * End section: PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT
 ***********************************************************************************************************************
 */



/*! @} */

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

