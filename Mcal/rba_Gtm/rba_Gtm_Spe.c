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
 * \brief Resolves SPE channel ID to SPE module number
 *
 * Resolves SPE channel ID to SPE module number.
 *
 * \param[in]       idChan_cen   SPE channel ID
 *
 * \param[out]      ptrUnitVal_cpu8   pointer to storage location of TIM module number
 *
 * \return Std_ReturnType  E_OK if resolving was successful
 *                         E_NOT_OK if channel ID is not configured in currently selected post build variant
 *
 * Long function description can be added here. So the parameter description above will stay close
 * to the function header
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void any_function(void)
 * {
 *     Std_ReturnType xRet = E_NOT_OK;
 *     uint8          numSpeMod_u8;
 *     xRet |= rba_Gtm_GetSpeIdx(<Channel_ID>, &numSpeMod_u8);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetSpeMod (rba_Gtm_SpeId_ten const idChan_cen,
                                  uint8*            const ptrModule_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
#if (RBA_GTM_NUM_SPEIDS > 0)
    uint8_least    idxModule_qu8;
    // check parameter idChan_cen
    if ( idChan_cen < RBA_GTM_NUM_SPEIDS_E )
    {
        // read module number from SPE resolver
        idxModule_qu8 = rba_Gtm_SpeRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxSpeMod_u8;
        // check for valid module index
        if ( idxModule_qu8 < RBA_GTM_NUM_SPE_MODULES )
        {
            // now return module index and error status
            *ptrModule_cpu8 = (uint8)idxModule_qu8;
            xRet            = E_OK;
        }
    }
#else
    (void)idChan_cen;
    (void)ptrModule_cpu8;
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
