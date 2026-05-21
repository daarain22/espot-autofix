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
#include "rba_Gtm_Cfg_Prv.h"

/**
 ***************************************************************************************************
 * \brief Interface to CMU clock enable / disable settings.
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
 *     if ( rba_Gtm_ChkCmuClkEn()) != E_OK )
 *     {
 *         // error case, do something
 *     }
 *     else
 *     {
 *         // fine, nothing to do
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_ChkCmuClkEn (void)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check CLK0..7 and FXCLK status
    // take care: the enable mask is 0x2 but reading of enabled lines will return 0x3!
    if ((GTM.CMU.CLK_EN & 0x00C0FFFFu) == (rba_Gtm_Cmu_cst.regClkEn_u32 | (rba_Gtm_Cmu_cst.regClkEn_u32 >> 1u)))
    {
        xRet = E_OK;
    }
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
