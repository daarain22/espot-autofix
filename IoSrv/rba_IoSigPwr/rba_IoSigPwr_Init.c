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
 *************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoSigPwr
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Initializes this module.
//
//! This function initializes all global data owned by this module. In particular, it stores the provided pointer
//! to the selected configuration data set for later reference by other module functions.
//
//! \rba_service_id RBA_IOSIGPWR_SERVICE_ID_INIT
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in] PbConfig_pcst Pointer to the selected configuration data set
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigPwr_Init(const rba_IoSigPwr_ConfigType *PbConfig_pcst)
{
    if (PbConfig_pcst == NULL_PTR)
    {
        // This IoSigPwr implementation only supports post-build configuration
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_INIT, RBA_IOSIGPWR_E_PARAM_CONFIG )

        // Initialise pointer to post-build configuration data with NULL.
        // The interface functions will then reject all requests.
        rba_IoSigPwr_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (rba_IoSigPwr_Prv_PbConfig_pcst != NULL_PTR)
    {
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        RBA_IOSIGPWR_DET_REPORTERROR( RBA_IOSIGPWR_SERVICE_ID_INIT, RBA_IOSIGPWR_E_SEQ_REINIT )

        // Don't modify pointer to post-build configuration data
    }
    else
    {
        // Initialise pointer to post-build configuration data
        rba_IoSigPwr_Prv_PbConfig_pcst = PbConfig_pcst;
    }
}

#define  RBA_IOSIGPWR_STOP_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#endif

//! @}
