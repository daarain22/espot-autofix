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


/*
 **********************************************************************************************************************
 *! \rba_comp rba_IoSigDio
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigDio_Prv.h"

#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
rba_IoSigDio_ConfigType rba_IoSigDio_Prv_idxPbConfig_u8;

#define  RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
void rba_IoSigDio_Init(const rba_IoSigDio_ConfigType *PbConfig_pcst)
{
    if (NULL_PTR == PbConfig_pcst)
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoSigDio implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_INIT,
                               RBA_IOSIGDIO_E_PARAM_CONFIG);
#endif
    }
    else if (*PbConfig_pcst >= RBA_IOSIGDIO_NUM_CONFIGSETS)
    {
#if( RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON )
        // Id of post-build config set is out of the number of existing post-build config data sets
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_INIT,
                               RBA_IOSIGDIO_E_PARAM_OUT_OF_RANGE);
#endif
    }
    else if (rba_IoSigDio_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_INIT,
                               RBA_IOSIGDIO_E_SEQ_REINIT);
#endif
    }
    else
    {
        // Initialise pointer to post-build configuration data set
        rba_IoSigDio_Prv_PbConfig_pcst = &rba_IoSigDio_PbConfigTable_ast[*PbConfig_pcst];
        // Initialise index of the selected post-build configuration data set
        rba_IoSigDio_Prv_idxPbConfig_u8 = *PbConfig_pcst;
    }
}

/*!
 * \brief Checks the post-build variant of this module.
 *
 * This function checks, if the post-build config set identified by the input pointer parameter is the active one.
 *
 * \param [in] PbConfig_pcst Pointer referring to a post-build config set.
 *
 * \retval E_OK      Post-build config set identified by the input pointer is identical to the active config set.
 * \retval E_NOT_OK  Post-build config set identified by the input pointer is not identical to the active config set
 *                   or is a NULL_PTR.
 *
 */
Std_ReturnType rba_IoSigDio_MoInitCheck(const rba_IoSigDio_ConfigType *PbConfig_pcst)
{
    Std_ReturnType retVal = E_NOT_OK;

    if (NULL_PTR == PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is a NULL pointer
    }
    else if (*PbConfig_pcst >= RBA_IOSIGDIO_NUM_CONFIGSETS)
    {
        retVal = E_NOT_OK; // index is higher than number of configured config sets
    }
    else if (&rba_IoSigDio_PbConfigTable_ast[*PbConfig_pcst] != rba_IoSigDio_Prv_PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is different to active post-build pointer
    }
    else
    {
        retVal = E_OK;     // input pointer is identical to active post-build pointer
    }

    return retVal;
}

#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#endif //(RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

//! @}
