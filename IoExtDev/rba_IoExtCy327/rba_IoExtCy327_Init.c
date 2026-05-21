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

//--------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//--------------------------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------------------
// Includes
//--------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"

//--------------------------------------------------------------------------------------------------------------------
// Variables
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoExtCy327_PbConfig_tst *rba_IoExtCy327_Prv_PbConfig_pcst;

#define  RBA_IOEXTCY327_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

//--------------------------------------------------------------------------------------------------------------------
// Code
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
void rba_IoExtCy327_Init(const rba_IoExtCy327_ConfigType* idxPb_cpcst)
{

    if (rba_IoExtCy327_Prv_PbConfig_pcst != NULL_PTR)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID, RBA_IOEXTCY327_INSTANCE_ID, RBA_IOEXTCY327_SERVICE_ID_INIT,
                                                                                         RBA_IOEXTCY327_E_SEQ_REINIT);
#endif

    }
    else if (idxPb_cpcst == NULL_PTR)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        // This rba_IoExtCy327 implementation only supports post-build configuration
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID, RBA_IOEXTCY327_INSTANCE_ID, RBA_IOEXTCY327_SERVICE_ID_INIT,
                                                                                        RBA_IOEXTCY327_E_PARAM_NULL);
#endif
        rba_IoExtCy327_Prv_PbConfig_pcst = NULL_PTR;

    }
    else if(*idxPb_cpcst >= RBA_IOEXTCY327_CFG_NUM_CONFIGSETS )
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        // If the number of ConfigSets are more than the configured
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID, RBA_IOEXTCY327_INSTANCE_ID, RBA_IOEXTCY327_SERVICE_ID_INIT,
                                                                                       RBA_IOEXTCY327_E_PARAM_CONFIG);
#endif
        rba_IoExtCy327_Prv_PbConfig_pcst = NULL_PTR;
    }
    else
    {
        rba_IoExtCy327_Prv_PbConfig_pcst = rba_IoExtCy327_PbConfigTable_apst[*idxPb_cpcst];

    }


}

/*
 ****************************************************************************************************************
 * \rba_IoExtCy327_MoInitCheck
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
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_MoInitCheck(const rba_IoExtCy327_ConfigType *PbConfig_pcst)
{
    Std_ReturnType retVal = E_NOT_OK;

    if (NULL_PTR == PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is a NULL pointer
    }
    else if (*PbConfig_pcst >= RBA_IOEXTCY327_CFG_NUM_CONFIGSETS)
    {
        retVal = E_NOT_OK; // index is higher than number of configured config sets
    }
    else if (rba_IoExtCy327_PbConfigTable_apst[*PbConfig_pcst] != rba_IoExtCy327_Prv_PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is different to active post-build pointer
    }
    else
    {
        retVal = E_OK;     // input pointer is identical to active post-build pointer
    }

    return retVal;
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/

//! @}

