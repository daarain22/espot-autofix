/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\NvM$
 * $Class_____:C$
 * $Name______:NvM_GetDataIndex$
 * $Variant___:AR40.6.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "NvM.h"

#include "Rte_NvM.h"

#if (NVM_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"    // TRACE[NVM556] NvM module shall include Det.h
// TRACE[NVM089] Check version compatibility of included header files
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != NVM_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != NVM_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

#include "NvM_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/* MR12 RULE 8.3 VIOLATION: The parameter identifiers in Rte's generated declaration of this depend on Rte vendor */
Std_ReturnType NvM_GetDataIndex(NvM_BlockIdType BlockId, uint8 *DataIndexPtr)
{
    // TRACE[NVM449] Service for getting the currently set DataIndex of a dataset NVRAM block
    Std_ReturnType stReturn_u8 = E_NOT_OK;

    if (NvM_Prv_Main_st.isInitialized_rAM_b != TRUE)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM602] Report the DET error NVM_E_NOT_INITIALIZED when the NVM is not yet initialized
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_GET_DATA_INDEX, NVM_E_NOT_INITIALIZED);
#endif
    }

    // Check provided parameters
    else if ((BlockId < NVM_PRV_FIRST_USED_BLOCK) || (BlockId >= NVM_PRV_NR_BLOCKS))
    {
        // TRACE[NVM311] Also allow applications to send requests for block ID 1
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM604] Report the DET error NVM_E_PARAM_BLOCK_ID when the passed BlockID is out of range
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_GET_DATA_INDEX, NVM_E_PARAM_BLOCK_ID);
#endif
    }

    else if(DataIndexPtr == NULL_PTR)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM605] Report the DET error NVM_E_PARAM_DATA when a NULL pointer is passed via the parameter DataIndexPtr
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_GET_DATA_INDEX, NVM_E_PARAM_DATA);
#endif
    }

    else
    {
        // Parameters are valid
        if (NvM_Prv_BlockDescriptors_acst[BlockId].BlockManagementType_en == NVM_BLOCK_DATASET)
        {
            // TRACE[NVM021] Get the current data index of the selected block if its management type is NVM_BLOCK_DATASET
            // No SchM lock can and should be done here to allow calling this function from NvM callbacks without deadlocks
            *DataIndexPtr = NvM_Prv_idxDataSet_rAMwA_au8[BlockId];
        }
        else
        {
            // TRACE[NVM265] For blocks with other management types, set the index pointed to by DataIndexPtr to zero
            *DataIndexPtr = 0;
#if (NVM_DEV_ERROR_DETECT == STD_ON)
            // TRACE[NVM603] Report the DET error NVM_E_PARAM_BLOCK_TYPE when the request is not possible in conjunction with the configured block management type
            // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
            (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_GET_DATA_INDEX, NVM_E_PARAM_BLOCK_TYPE);
#endif
        }

        stReturn_u8 = E_OK;
    }

    // Return whether this operation was successful
    return stReturn_u8;
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
