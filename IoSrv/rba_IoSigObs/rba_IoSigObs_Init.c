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
//! \rba_comp rba_IoSigObs
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigObs.h"

#if (RBA_IOSIGOBS_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGOBS_START_SEC_CODE
#include RBA_IOSIGOBS_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Initializes this module.
//
//! This function initializes all global data owned by this module. In particular, it stores the provided pointer
//! to the selected configuration data set for later reference by other module functions.
//
//! \rba_service_id RBA_IOSIGOBS_SERVICE_ID_INIT
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in] PbConfig_pcst Pointer to the selected configuration data set
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigObs_Init(const rba_IoSigObs_ConfigType *PbConfig_pcst)
{
    if (PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoSigObs implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_INIT,
                               RBA_IOSIGOBS_E_PARAM_CONFIG);
#endif
        // Initialise pointer to post-build configuration data with NULL.
        // The interface functions will then reject all requests.
        rba_IoSigObs_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (rba_IoSigObs_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_INIT,
                               RBA_IOSIGOBS_E_SEQ_REINIT);
#endif
        // Don't modify pointer to post-build configuration data
    }
    else
    {
        // Initialise pointer to post-build configuration data
        rba_IoSigObs_Prv_PbConfig_pcst = PbConfig_pcst;
    }
}

#define  RBA_IOSIGOBS_STOP_SEC_CODE
#include RBA_IOSIGOBS_CFG_MEMMAP_H

#endif

//! @}
