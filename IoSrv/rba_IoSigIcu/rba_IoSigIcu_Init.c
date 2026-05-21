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

#include "rba_IoSigIcu_Prv.h"

#if (RBA_IOSIGICU_CFG_MODULE_ACTIVE == STD_ON)

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOSIGICU_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGICU_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
rba_IoSigIcu_ConfigType rba_IoSigIcu_Prv_idxPbConfig_u8;

#define  RBA_IOSIGICU_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGICU_CFG_MEMMAP_H


//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */

void rba_IoSigIcu_Init(const rba_IoSigIcu_ConfigType *PbConfig_pcst)
{
    if (NULL_PTR == PbConfig_pcst)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoSigIcu implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_INIT,
                                                RBA_IOSIGICU_E_PARAM_CONFIG);
#endif
    }
    else if (*PbConfig_pcst >= RBA_IOSIGICU_NUM_CONFIGSETS)
    {
#if( RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON )
        // Id of post-build config set is out of the number of existing post-build config data sets
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_INIT,
                                                RBA_IOSIGICU_E_PARAM_OUT_OF_RANGE);
#endif
     }
    else if (rba_IoSigIcu_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_INIT,
                                                RBA_IOSIGICU_E_SEQ_REINIT);
#endif
    }
    else
    {
        // Initialise pointer to post-build configuration data set
        rba_IoSigIcu_Prv_PbConfig_pcst = &rba_IoSigIcu_PbConfigTable_ast[*PbConfig_pcst];
        // Initialise index of the selected post-build configuration data set
        rba_IoSigIcu_Prv_idxPbConfig_u8 = *PbConfig_pcst;
    }
}

/*!
 * \brief Checks the Initialisation Status of this module.
 *
 * This function compares the postbuild pointer which has been set during init with the input pointer
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 *
 * \retval Std_ReturnType  E_OK     - If input pointer is identical to configured postbuild pointer
 *                         E_NOT_OK - In case the pointers are different and the input pointer is NULL
 */
Std_ReturnType rba_IoSigIcu_MoInitCheck(const rba_IoSigIcu_ConfigType *PbConfig_pcst)
{
    Std_ReturnType stRetVal = E_NOT_OK;

    if (NULL_PTR == PbConfig_pcst)
    {
        stRetVal = E_NOT_OK; // input pointer is a NULL pointer
    }
    else if (*PbConfig_pcst >= RBA_IOSIGICU_NUM_CONFIGSETS)
    {
        stRetVal = E_NOT_OK; /* index is higher than number of configured
                                configuration sets */
    }
    else if (&rba_IoSigIcu_PbConfigTable_ast[*PbConfig_pcst]
                                             != rba_IoSigIcu_Prv_PbConfig_pcst)
    {
        stRetVal = E_NOT_OK; /* input pointer is different to
                                active post-build pointer */
    }
    else
    {
        stRetVal = E_OK;     /* input pointer is identical to active
                                post-build pointer */
    }
    return stRetVal;
}

#define  RBA_IOSIGICU_STOP_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

#endif


