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
 * $Name______:rba_T15_Diag_Cfg$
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
 * @rba_comp rba_T15_Diag_Cfg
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
 * End section: PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED
 ***********************************************************************************************************************
 */




/*
 ***********************************************************************************************************************
 * Begin section: PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************/


/*
 ***********************************************************************************************************************
 * Callouts
 ***********************************************************************************************************************
 */


#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"


/**
 * @brief   Terminal 15 Diagnosis callout to get Com terminal 15 signals
 * @param   rba_T15_Signal_Pair_tst     *pair_pst   Pointer to a pair of signal and validity
 *
 * Terminal 15 diagnosis compares the terminal 15 hardware signal of the voltage regulator with
 * external terminal 15 signals received via Com layer. If terminal 15 diagnosis is activated this
 * callout is needed to get "T15 Com" and "T15 Com Valid" signal.
 *
 * @verbatim
 * Terminal 15 Diagnosis inputs / outputs
 *
 *                           _______________
 * T15 hardware ------------|				|----- Diagnosis ComOff_HwOn
 * T15 Com -----------------|  				|
 * T15 Com Valid -----------|	T15 Diag	|----- Diagnosis ComOn_HwOff
 * Ext. Enable condition ---| 				|
 *							|_______________|----- Diagnosis ComInVld
 *
 * @endverbatim
 *
 * @rba_example
 *
 * Example: Terminal 15 is provided via CAN. This is just an example without real interfaces.
 * @code
 * #include "can.h"
 * void rba_T15_Diag_Callout_GetSigs(rba_T15_Signal_Pair_tst* pair_pst)
 * {
 *
 *     pair_pst->valid = ((Can_GetT15Valid() == TRUE) ? (rba_T15_Signal_Valid_e) : (rba_T15_Signal_InValid_e));
 *     pair_pst->signal = ((Can_GetT15() == TRUE) ? (rba_T15_Signal_On_e) : (rba_T15_Signal_Off_e));
 * }
 * @endcode
 *
 * @warning Ensure consistency of pair_pst->signal and pair_pst->validity in multi core systems.
 *
 */
#if (defined(RBA_T15_CFG_DIAG))
    FUNC(void, AUTOMATIC) rba_T15_Diag_Callout_GetSigs(rba_T15_Signal_Pair_tst *pair_pst)
    {
       pair_pst->valid = ((Can_GetT15Valid() == TRUE) ? (rba_T15_Signal_Valid_e) : (rba_T15_Signal_InValid_e));
       pair_pst->signal = ((Can_GetT15() == TRUE) ? (rba_T15_Signal_On_e) : (rba_T15_Signal_Off_e));
    }
#endif


/**
 * @brief   Terminal 15 Diagnosis callout to switch diagnosis ON/OFF during runtime
 *
 * If this callout returns TRUE, the diagnosis rba_T15_Diag_ComInVld is calculated.
 * If this callout returns FALSE, the diagnosis rba_T15_Diag_ComInVld is in state "Diagnosis Off"
 *
 * This callout is needed, because if Network Management has finished its execution then the terminal 15 Signal via Com will get invalid
 * and the diagnosis terminal 15 Com invalid would report an fault.
 * It has to be ensured that this callout returns FALSE if Network Managment has finished.
 *
 * @rba_example
 *
 * Example: Network management is active during terminal 15 is switched on (Configuration like MEDC17)
 * @code
 * boolean rba_T15_Diag_Callout_GetEnable_ComInVld(void)
 * {
 *     rba_T15_Signal_Status_ten _t15Hw;
 *     boolean _retVal;
 *
 *     _t15Hw = rba_T15_Signal_GetHwRaw();
 *
 *     if (_t15Hw == rba_T15_Signal_On_e)
 *     {
 *         // As long as terminal 15 hardware is on, it's assumed that Network Management is active. Diagnosis can be executed.
 *         _retVal = TRUE;
 *     }
 *     else
 *     {
 *         // Switch of diagnosis.
 *         _retVal = FALSE;
 *     }
 *
 *     return _retVal;
 * }
 *
 * @endcode
 *
 *
 *
 */
#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
    FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Callout_GetEnable_ComInVld(void)
    {
      rba_T15_Signal_Status_ten _t15Hw;
      boolean _retVal;
 
      _t15Hw = rba_T15_Signal_GetHwRaw();
 
      if (_t15Hw == rba_T15_Signal_On_e)
      {
          // As long as terminal 15 hardware is on, it's assumed that Network Management is active. Diagnosis can be executed.
          _retVal = TRUE;
      }
      else
      {
          // Switch of diagnosis.
          _retVal = FALSE;
      }
 
      return _retVal;
    }
#endif


/**
 * @brief   Terminal 15 Diagnosis callout to switch diagnosis ON/OFF during runtime
 * If this callout returns TRUE, the diagnosis rba_T15_Diag_ComOff_HwOn is calculated.
 * If this callout returns FALS, the diagnosis rba_T15_Diag_ComOff_HwOn is in state "Diagnosis Off"
 *
 * This callout is needed, if in case of project specific conditions the diagnosis shall be switched off (like Ubatt or special vehicle states).
 *
 * @rba_example
 *
 * Example: Switch diagnosis off if project specific condition is fullfiled
 * @code
 * boolean rba_T15_Diag_Callout_GetEnable_ComOff_HwOn(void)
 * {
 *     boolean _retVal;
 *
 *     if (Project specific condition)
 *     {
 *         // Diagnosis can be executed.
 *         _retVal = TRUE;
 *     }
 *     else
 *     {
 *         // Switch of diagnosis.
 *         _retVal = FALSE;
 *     }
 *
 *     return _retVal;
 * }
 *
 */
#if  (defined(RBA_T15_CFG_DIAG_COMOFF_HWON))
    FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Callout_GetEnable_ComOff_HwOn(void)
    {
      boolean _retVal;
 
      if (Project specific condition)
      {
          // Diagnosis can be executed.
          _retVal = TRUE;
      }
      else
      {
          // Switch of diagnosis.
          _retVal = FALSE;
      }
 
      return _retVal;
    }
#endif


/**
 * @brief   Terminal 15 Diagnosis callout to switch diagnosis ON/OFF during runtime
 * If this callout returns TRUE, the diagnosis rba_T15_Diag_ComOn_HwOff is calculated.
 * If this callout returns FALS, the diagnosis rba_T15_Diag_ComOn_HwOff is in state "Diagnosis Off"
 *
 * This callout is needed, if in case of project specific conditions the diagnosis shall be switched off (like Ubatt or special vehicle states).
 *
 * @rba_example
 *
 * Example: Switch diagnosis off if project specific condition is fullfiled
 * @code
 * boolean rba_T15_Diag_ComOn_HwOff(void)
 * {
 *     boolean _retVal;
 *
 *     if (Project specific condition)
 *     {
 *         // Diagnosis can be executed.
 *         _retVal = TRUE;
 *     }
 *     else
 *     {
 *         // Switch of diagnosis.
 *         _retVal = FALSE;
 *     }
 *
 *     return _retVal;
 * }
 *
 */
#if  (defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
    FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Callout_GetEnable_ComOn_HwOff(void)
    {
      boolean _retVal;
 
      if (Project specific condition)
      {
          // Diagnosis can be executed.
          _retVal = TRUE;
      }
      else
      {
          // Switch of diagnosis.
          _retVal = FALSE;
      }
 
      return _retVal;
    }
#endif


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

