/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigStm_Prv.h"

#if (RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGSTM_START_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H


/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
// ARREF: IoSigStm_RBA_662
void rba_IoSigStm_Init(const rba_IoSigStm_ConfigType *PbConfig_pcst)
{
    // ARREF: IoSigStm_RBA_704
    if (NULL_PTR == PbConfig_pcst)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        // This IoSigStm implementation only supports post-build configuration
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_INIT,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
    }
    else if (*PbConfig_pcst >= RBA_IOSIGSTM_NUM_CONFIGSETS)
    {
#if( RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON )
        // Id of post-build config set is out of the number of existing post-build config data sets
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_INIT,
                               RBA_IOSIGSTM_E_PARAM_OUT_OF_RANGE);
#endif
    }
    // ARREF: IoSigStm_RBA_2877
    else if (rba_IoSigStm_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_INIT,
                               RBA_IOSIGSTM_E_SEQ_REINIT);
#endif
        // Don't modify pointer to post-build configuration data
    }
    else
    {
        // ARREF: IoSigStm_RBA_703
        // Initialise pointer to post-build configuration data
        rba_IoSigStm_Prv_PbConfig_pcst = &rba_IoSigStm_PbConfigTable_st;
    }
}

#define  RBA_IOSIGSTM_STOP_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
