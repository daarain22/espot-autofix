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
#include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

// Initialize the configuration pointer with NULL before it gets initialized
const rba_IoExtCj950_PbConfig_tst *rba_IoExtCj950_Prv_PbConfig_pcst ;

#define  RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/*
 ***************************************************************************************************
 * \rba_IoExtCJ950_Init
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] idxPbConfig_cpu32 Pointer to the selected configuration data set
 ***************************************************************************************************
 */
void rba_IoExtCj950_Init(const rba_IoExtCj950_ConfigType* idxPbConfig_cpu32)
{
    /* check post-build configuration data with NULL */
    if(idxPbConfig_cpu32 == NULL_PTR)
    {
# if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_INIT,
                            RBA_IOEXTCJ950_E_PARAM_CONFIG);
# endif
    }
    else if(*idxPbConfig_cpu32 >= RBA_IOEXTCJ950_NUM_DATASETS)
    {
# if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_INIT,
                            RBA_IOEXTCJ950_E_INVALID_DATASET);
# endif
    }
    else if(rba_IoExtCj950_Prv_PbConfig_pcst != NULL_PTR)
    {
        // Pointer to selected post-build configuration data set already initialized -> illegal re-init
# if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_INIT,
                            RBA_IOEXTCJ950_E_SEQ_REINIT);
# endif
    }
    else
    {
        /*stores the provided pointer to the selected configuration data set for later
        reference by other module functions*/
        rba_IoExtCj950_Prv_PbConfig_pcst =  &rba_IoExtCj950_ConfigSets_acst[*idxPbConfig_cpu32];
    }
}
/*
 ***************************************************************************************************
 * \rba_IoExtCj950_MoInitCheck
 * \brief Checks whether the currenlty active post-build configure set is same as what was
 * initialized. This is required by Ecum for monitoring the state of Post build pointer if it has
 * been corrupted. *
 *
 * \param      idxPbConfig_cpu32 Pointer to the currently active configuration data set
 * \return     E_OK     - Post build pointer is pointing to currently active configuration set
 *             E_NOT_OK - Post build pointer is pointing to changed or corrupted data in memory.
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_MoInitCheck(const rba_IoExtCj950_ConfigType* idxPbConfig_cpu32)
{
    /*Initializing return Value*/
    Std_ReturnType retValue_uo = E_NOT_OK;

    /*Check if the currently active post-build pointer is same as initialized or has been corrupted*/
    if((NULL_PTR == idxPbConfig_cpu32)
    || (*idxPbConfig_cpu32 >= RBA_IOEXTCJ950_NUM_DATASETS)
    || (&(rba_IoExtCj950_ConfigSets_acst[*idxPbConfig_cpu32]) != rba_IoExtCj950_Prv_PbConfig_pcst))
    {
        retValue_uo = E_NOT_OK;
    }
    else
    {
        retValue_uo = E_OK;
    }

    return retValue_uo;
}
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

