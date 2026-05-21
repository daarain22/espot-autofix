/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwm_Prv.h"

#if (RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
rba_IoSigPwm_ConfigType rba_IoSigPwm_Prv_idxPbConfig_u8;

#define  RBA_IOSIGPWM_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H

/*
 **********************************************************************************************************************
 *Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGPWM_START_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H

/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */

void rba_IoSigPwm_Init(const rba_IoSigPwm_ConfigType *PbConfig_pcst)
{
    if (NULL_PTR == PbConfig_pcst )
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoSigPwm implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_INIT,
                                                RBA_IOSIGPWM_E_PARAM_CONFIG);
#endif
     }
    else if (*PbConfig_pcst >= RBA_IOSIGPWM_NUM_CONFIGSETS)
    {
#if( RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON )
        // Id of post-build config set is out of the number of existing post-build config data sets
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID,RBA_IOSIGPWM_INSTANCE_ID,
                                               RBA_IOSIGPWM_SERVICE_ID_INIT,
                                               RBA_IOSIGPWM_E_PARAM_OUT_OF_RANGE);
#endif
     }
    else if (rba_IoSigPwm_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_INIT,
                                                RBA_IOSIGPWM_E_SEQ_REINIT);
#endif
        // Don't modify pointer to post-build configuration data set
    }
    else
    {
        // Initialise pointer to post-build configuration data set
        rba_IoSigPwm_Prv_PbConfig_pcst = &rba_IoSigPwm_PbConfigTable_ast[*PbConfig_pcst];
        // Initialise index of the selected post-build configuration data set
        rba_IoSigPwm_Prv_idxPbConfig_u8 = *PbConfig_pcst;
    }
}

#define  RBA_IOSIGPWM_STOP_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#endif

