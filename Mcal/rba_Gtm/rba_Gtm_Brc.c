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
 * \brief Interface to resolve a BRC output ID to its ARU address
 *
 * This function resolves a configured BRC output channel ID to its ARU address. This address
 * will be used to configure any GTM unit which consumes the provided data. If a channel is
 * not configured in the currently active Pb variant noting is done and the function will
 * return E_NOT_OK.
 *
 * \param[in]    rba_Gtm_BrcOutId_ten xBrcOutId_en: BRC output ID
 * \param[in]    uint16*              adrDest_pu16: pointer to return location
 *
 * \return       Std_ReturnType  returns E_OK or E_NOT_OK as described
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void MyFunction(void)
 * {
 *     Std_ReturnType stRet = E_OK;
 *     uint16         adrBrcOut_u16;
 *     // get BRC output ID to initialise ARU source address in MCS RAM
 *     stRet = rba_Gtm_GetBrcOutDestAdr(rba_Gtm_BrcOut_myBrcOut, &adrBrcOut_u16);
 *     // check if resolving was successful
 *     if (stRet == E_OK)
 *     {
 *         // write MCS channel read address
 *         ...
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetBrcOutDestAdr (rba_Gtm_BrcOutId_ten xBrcOutId_en, uint16* adrDest_pu16)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint16 adrDest_u16;
    // check parameter xBrcOutId_en
    if (xBrcOutId_en < RBA_GTM_NUM_BRCOUTIDS_E)
    {
        adrDest_u16 = rba_Gtm_BrcOutRslvr_acu8[xBrcOutId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (adrDest_u16 < 255)
        {
            xRet = E_OK;
            *adrDest_pu16 = adrDest_u16;
        }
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
