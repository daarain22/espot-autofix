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
//! \rba_comp rba_IoSigRtc
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigRtc.h"
#include "rba_IoSigRtc_Prv.h"

#if (RBA_IOSIGRTC_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Initializes this module.
//
//! This function initializes all global data owned by this module.
//! In particular, it stores a pointer to the selected configuration data set for later reference by other module
//! functions, dependant on the given post-build configset ID.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_INIT
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in] idPbConfig_pcu16 Pointer to ID of the selected post-build configuration data set
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigRtc_Init(const rba_IoSigRtc_ConfigType *idPbConfig_pcu16)
{
    if (idPbConfig_pcu16 == NULL_PTR)
    {
        // This IoSigRtc implementation only supports post-build configuration
        RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INIT, RBA_IOSIGRTC_E_PARAM_CONFIG )

        // Initialise pointer to post-build configuration data with NULL.
        // The interface functions will then reject all requests.
        rba_IoSigRtc_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (*idPbConfig_pcu16 >= RBA_IOSIGRTC_NUM_DATASETS)
    {
        // Id of post build array bigger than the number of existing post build data sets -> illegal call
        RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INIT, RBA_IOSIGRTC_E_PARAM_RANGE )

        // Initialise pointer to post-build configuration data with NULL.
        // The interface functions will then reject all requests.
        rba_IoSigRtc_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (rba_IoSigRtc_Prv_PbConfig_pcst != NULL_PTR)
    {
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INIT, RBA_IOSIGRTC_E_SEQ_REINIT )
        // Don't modify pointer to post-build configuration data
    }
    else
    {
        // Initialise pointer to post-build configuration data
        rba_IoSigRtc_Prv_PbConfig_pcst = &rba_IoSigRtc_Prv_ConfigSets_acst[*idPbConfig_pcu16];
    }
}

#define  RBA_IOSIGRTC_STOP_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#endif

//! @}

