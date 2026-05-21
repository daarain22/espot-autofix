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
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigHbr.h"

#if (RBA_IOSIGHBR_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHBR_START_SEC_PBS_CLEARED_UNSPECIFIED
# include RBA_IOSIGHBR_MEMMAP_H

const rba_IoSigHbr_ConfigType *rba_IoSigHbr_Prv_PbConfig_pcst;

# define  RBA_IOSIGHBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
# include RBA_IOSIGHBR_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHBR_START_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H

/***********************************************************************************************
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module.
 * In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 ***********************************************************************************************/
void rba_IoSigHbr_Init(const rba_IoSigHbr_ConfigType *PbConfig_pcst)
{
    if (PbConfig_pcst == NULL_PTR)
    {
        // This IoSigHbr implementation only supports post-build configuration
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_INIT,
                                      RBA_IOSIGHBR_E_PARAM_CONFIG)
        rba_IoSigHbr_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (rba_IoSigHbr_Prv_PbConfig_pcst != NULL_PTR)
    {
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        RBA_IOSIGHBR_DET_REPORTERROR( RBA_IOSIGHBR_SERVICE_ID_INIT,
                                      RBA_IOSIGHBR_E_SEQ_REINIT)
    }
    else
    {
        rba_IoSigHbr_Prv_PbConfig_pcst = PbConfig_pcst;
    }
}
# define  RBA_IOSIGHBR_STOP_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H

#endif

