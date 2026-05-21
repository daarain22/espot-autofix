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

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Gtm.h"

/**
 ***************************************************************************************************
 * \brief Interface to read ARU round trip time measurement results
 *
 * This function is used to check if the current settings (enable/disable) of all CMU clocks
 * and FXCLK still match the configuration settings. The return value
 * is E_OK in case all settings match the configured ones, else E_NOT_OK.
 *
 * \param[in]       -
 *
 * \return       Std_ReturnType  returns E_OK or E_NOT_OK as described
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void MyFunction(void)
 * {
 *     if ( rba_Gtm_GetAruRoundTripTime()) != E_OK )
 *     {
 *         // error case, do something
 *     }
 *     else
 *     {
 *         // fine, evaluate results
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetAruRoundTripTime (rba_Gtm_Artt_tst* dataReturn_pst)
{
    Std_ReturnType xRet = E_NOT_OK;
#ifdef RBA_GTM_MCS_CHAN_ARUROUNDTRIPTIME_CONF
    rba_Gtm_AruRoundTripTime_Func_tst* dataChan_pst;
    // initialise pointer to channel data
    /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
    if (E_OK == rba_Gtm_GetPtrToMcsVars(rba_Gtm_Mcs_AruRoundTripTime, (void*)&dataChan_pst))
    {
        // convert MCS channel results to ns and put them into the return structure
        dataReturn_pst->tiArttTicks_u32   = dataChan_pst->tiArttTicks;
        dataReturn_pst->tiArttNs_u32      = rba_Gtm_TbuTS0Ticks2Ns(dataChan_pst->tiArttTicks);
        dataReturn_pst->cntrLimitVltn_u32 = dataChan_pst->cntrLimitVltn;
        xRet = E_OK;
    }
#else
    (void)dataReturn_pst;
#endif
    return xRet;
}
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"


/** @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
