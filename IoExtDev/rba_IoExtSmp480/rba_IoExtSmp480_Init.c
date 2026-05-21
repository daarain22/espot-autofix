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
//! \rba_comp rba_IoExtSmp480
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480_Prv.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Initializes this module.
//
//! This function initializes all global data owned by this module. In particular, it stores the provided pointer
//! to the selected configuration data set for later reference by other module functions.
//
//! \ingroup grp_Proc_Init
//
 //! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_INIT
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in] PbConfig_pcst Pointer to the selected configuration data set
//---------------------------------------------------------------------------------------------------------------------
void rba_IoExtSmp480_Init(const rba_IoExtSmp480_ConfigType *PbConfig_pcst)
{
    if (NULL_PTR == PbConfig_pcst)
    {
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoExtSmp480 implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_INIT,
                               RBA_IOEXTSMP480_E_PARAM_CONFIG);
#endif
        // Initialise pointer to post-build configuration data with NULL.
        // The interface functions will then reject all requests.
        rba_IoExtSmp480_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (NULL_PTR != rba_IoExtSmp480_Prv_PbConfig_pcst)
    {
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_INIT,
                               RBA_IOEXTSMP480_E_SEQ_REINIT);
#endif
        // Don't modify pointer to post-build configuration data
    }
    else if (*PbConfig_pcst >= RBA_IOEXTSMP480_NUM_CONFIGSETS)
    {
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        // Id of post-build config set is outside of the number of existing post-build config data sets
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_INIT,
                               RBA_IOEXTSMP480_E_PARAM_RANGE);
#endif
    }
    else
    {
        // Initialise pointer to post-build configuration data
        rba_IoExtSmp480_Prv_PbConfig_pcst = &rba_IoExtSmp480_PbConfigTable_ast[*PbConfig_pcst];
    }
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Check if given pointer is currently active post build set
//
//
//! \rba_reentrant
//! \rba_sync
//
//! \param [in] idxPB_cpcu8 Pointer to the selected configuration data set

//! \return  E_OK        Post-build config set identified by the input pointer is identical to the active config set.
//!          E_NOT_OK    Post-build config set identified by the input pointer is not identical to the active config set
//!                      or is a NULL_PTR.
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoExtSmp480_MoInitCheck( const rba_IoExtSmp480_ConfigType *PbConfig_pcst )
{
    Std_ReturnType retVal = E_NOT_OK;

    if (NULL_PTR != PbConfig_pcst)
    {
        if ( rba_IoExtSmp480_Prv_PbConfig_pcst == &rba_IoExtSmp480_PbConfigTable_ast[*PbConfig_pcst] )
        {
            // Post-build config set identified by the input pointer is identical to the active config set
            retVal = E_OK;
        }
        else
        {
            // Else path to avoid Misra warning
        }
    }
    else
    {
        // Else path to avoid Misra warning
    }
    return retVal;
}
#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

//! @}

