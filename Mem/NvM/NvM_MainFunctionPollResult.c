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
 * $Name______:NvM_MainFunctionPollResult$
 * $Variant___:AR40.5.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "NvM.h"

#include "Rte_NvM.h"

#include "NvM_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

void NvM_Prv_MainFunctionPollResult(void)
{
    // Get the result of the job identified by idActiveJob_rMwM_en

    // Input main state variables:
    // - idActiveBlock_rAMwM_u16
    // Output main state variables:
    // - stActiveJobResult_rMwM_en
    // - Activity_rAMwM_en

    // TRACE[NVM346] Check the status of the currently active MemIf job
    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MemIf_GetJobResult(NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].idxDevice_u8);
    if (NvM_Prv_Main_st.stActiveJobResult_rMwM_en != MEMIF_JOB_PENDING)
    {
        // MemIf job has ended -> switch to result evaluation
        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_RESULT_EVAL;
    }
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

    /*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
