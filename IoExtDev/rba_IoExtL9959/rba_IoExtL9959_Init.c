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

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_PBcfg.h"

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
const rba_IoExtL9959_PbConfig_tst *rba_IoExtL9959_Prv_PbConfig_pcst;
# define  RBA_IOEXTL9959_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
/*
 *******************************************************************************************************************
 * \rba_IoExtL9959_Init
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 *******************************************************************************************************************
 */
void rba_IoExtL9959_Init(const rba_IoExtL9959_ConfigType* idPbConfig_pcst)
{
    uint8_least cntrSig_qu8;                // Signal loop counter
    uint8_least idxDevice_qu8;              // index extracted out of post build structure to hit the correct device

    if (idPbConfig_pcst == NULL_PTR)
    {
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_INIT,
                               RBA_IOEXTL9959_E_PARAM_CONFIG);
# endif
        // Initialise pointer to post-build configuration data with NULL.
        // The interface functions will then reject all requests.
        rba_IoExtL9959_Prv_PbConfig_pcst = NULL_PTR;
    }
    else if (*idPbConfig_pcst >= (rba_IoExtL9959_ConfigType)RBA_IOEXTL9959_NUM_DATASETS)
    {
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_INIT,
                               RBA_IOEXTL9959_E_PARAM_CONFIG);
# endif
        // Ini index out of range
        // The interface functions will then reject all requests.
        rba_IoExtL9959_Prv_PbConfig_pcst = NULL_PTR;
    }

    else if (rba_IoExtL9959_Prv_PbConfig_pcst != NULL_PTR)
    {
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_INIT,
                               RBA_IOEXTL9959_E_SEQ_REINIT);
        // Don't modify pointer to post-build configuration data
# endif
    }
    else
    {
        // Initialise pointer to post-build configuration data
        rba_IoExtL9959_Prv_PbConfig_pcst = &rba_IoExtL9959_ConfigSets_acst[*idPbConfig_pcst];
        // Loop over all signals
       for (cntrSig_qu8 = 0; cntrSig_qu8 < (uint8_least)RBA_IOEXTL9959_MAXNUM_HBRSIGS; cntrSig_qu8++)
       {
           idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[cntrSig_qu8];
           if(rba_IoExtL9959_DummyDevice != idxDevice_qu8)
           {
               rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en = rba_IoExtL9959_Ini_Start_e;
           }
        }
    }
}
/*
 *******************************************************************************************************************
 * \rba_IoExtL9959_MoInitCheck
 * \brief Check the post-build variant.
 *
 * This function checks, if the post-build config set provided by the input pointer parameter is the active one.
 *
 * \param [in] PbConfig_pcst Pointer referring to a post-build config set.
 *
 * \retval E_OK      Post-build config set identified by the input pointer is identical to the active config set.
 * \retval E_NOT_OK  Post-build config set identified by the input pointer is not identical to the active config set
 *                   or is a NULL_PTR.
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_MoInitCheck(const rba_IoExtL9959_ConfigType *idPbConfig_pcst)
{
    Std_ReturnType retVal = E_NOT_OK;

    if (NULL_PTR == idPbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is a NULL pointer
    }
    else if (*idPbConfig_pcst >= (rba_IoExtL9959_ConfigType)RBA_IOEXTL9959_NUM_DATASETS)
    {
        retVal = E_NOT_OK; // index is higher than number of configured config sets
    }
    else if (&rba_IoExtL9959_ConfigSets_acst[*idPbConfig_pcst] != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        retVal = E_NOT_OK; // input pointer is different to active post-build pointer
    }
    else
    {
        retVal = E_OK;     // input pointer is identical to active post-build pointer
    }

    return retVal;
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif


