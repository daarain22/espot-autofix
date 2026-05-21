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

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigAdc.h"

#if (RBA_IOSIGADC_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigAdc_Prv.h"

//-------------------------------------------------------------------------------------------------------------------
// Variables
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGADC_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
rba_IoSigAdc_ConfigType rba_IoSigAdc_Prv_idxPbConfig_u8;

#define  RBA_IOSIGADC_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGADC_CFG_MEMMAP_H

//-------------------------------------------------------------------------------------------------------------------
// Code
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */

void rba_IoSigAdc_Init(const rba_IoSigAdc_ConfigType *PbConfig_pcst)
{
    if (NULL_PTR == PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoSigAdc implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_INIT,
                RBA_IOSIGADC_E_PARAM_CONFIG);
#endif
    }
    else if (*PbConfig_pcst >= RBA_IOSIGADC_NUM_CONFIGSETS)
    {
#if( RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON )
        // Postbuild configset is out of the number of existing postbuild config datasets -> illegal postbuild dataset
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_INIT,
                RBA_IOSIGADC_E_PARAM_OUT_OF_RANGE);
#endif
    }
    else if (rba_IoSigAdc_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_INIT,
                RBA_IOSIGADC_E_SEQ_REINIT);
#endif
    }
    else
    {
        // Initialise pointer to post-build configuration data
        rba_IoSigAdc_Prv_PbConfig_pcst = &rba_IoSigAdc_PbConfigTable_ast[*PbConfig_pcst];

        // Initialise index of the selected post-build configuration data set
        rba_IoSigAdc_Prv_idxPbConfig_u8 = *PbConfig_pcst;
    }
}

/*!
 * \brief Checks the post-build variant of this module.
 *
 * This function checks, if the post-build config set identified by the input pointer parameter is the active one.
 *
 * \param [in] PbConfig_pcst Pointer referring to a post-build config set.
 *
 * \retval Std_ReturnType  E_OK      Post-build config set identified by the input pointer is identical to the
 *                                   active config set.
 *                         E_NOT_OK  Post-build config set identified by the input pointer is not identical to the
 *                                   active config set or is a NULL_PTR.
 *
 */
Std_ReturnType rba_IoSigAdc_MoInitCheck(const rba_IoSigAdc_ConfigType *PbConfig_pcst)
{
    Std_ReturnType retVal = E_NOT_OK;

    if (NULL_PTR == PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is a NULL pointer
    }
    else if (*PbConfig_pcst >= RBA_IOSIGADC_NUM_CONFIGSETS)
    {
        retVal = E_NOT_OK; // index is higher than number of configured configs sets
    }
    else if (&rba_IoSigAdc_PbConfigTable_ast[*PbConfig_pcst] != rba_IoSigAdc_Prv_PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is different to active post-build pointer
    }
    else
    {
        retVal = E_OK;     // input pointer is identical to active post-build pointer
    }

    return retVal;
}

#define  RBA_IOSIGADC_STOP_SEC_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

#endif
