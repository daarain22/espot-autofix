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
#include "rba_IoSigHlfBr.h"
#include "rba_IoSigHlfBr_Prv.h"

#if (RBA_IOSIGHLFBR_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHLFBR_START_SEC_PBS_CLEARED_UNSPECIFIED
# include RBA_IOSIGHLFBR_MEMMAP_H

const rba_IoSigHlfBr_PbConfig_tst *rba_IoSigHlfBr_Prv_PbConfig_pcst;

# define  RBA_IOSIGHLFBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
# include RBA_IOSIGHLFBR_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHLFBR_START_SEC_CODE
# include RBA_IOSIGHLFBR_MEMMAP_H

/***********************************************************************************************
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module.
 * In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 ***********************************************************************************************/
void rba_IoSigHlfBr_Init(const rba_IoSigHlfBr_ConfigType *idxPbConfig_pcst)
{
    if (    (idxPbConfig_pcst == NULL_PTR)
         || (*idxPbConfig_pcst >= RBA_IOSIGHLFBR_NUM_DATASETS))
    {
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_INIT, RBA_IOSIGHLFBR_E_PARAM_CONFIG)
        // Ini index out of range
        // The interface functions will then reject all requests.
        rba_IoSigHlfBr_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (rba_IoSigHlfBr_Prv_PbConfig_pcst != NULL_PTR)
    {
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        RBA_IOSIGHLFBR_DET_REPORTERROR(RBA_IOSIGHLFBR_SERVICE_ID_INIT, RBA_IOSIGHLFBR_E_SEQ_REINIT)
    }
    else
    {
        rba_IoSigHlfBr_Prv_PbConfig_pcst = &rba_IoSigHlfBr_ConfigSets_cast[*idxPbConfig_pcst];
    }
}
# define  RBA_IOSIGHLFBR_STOP_SEC_CODE
# include RBA_IOSIGHLFBR_MEMMAP_H

#endif

