/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:C$
 * $Name______:BswPfAdp_MemAdapt$
 * $Variant___:13.09.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*
 * Workaround to ensure NvM data is available before depending Bsw Initializations and Asw Initialization is processed.
 * This function shall be entered before the first Asw Initialization task is executed, e.g. at the end of the OS_BswIniStart_Task.
 */
#include "MemIf.h"
#include "NvM.h"
#include "rba_SyC.h"

void ProcessBswInit(void);

void ProcessBswInit(void)
{
    do
    {
        MemIf_Rb_MainFunction();// process Fee/Fls and Ea/Eep main functions
        NvM_MainFunction();     // process NvM_ReadAll
        rba_SyC_MainFunction(); // process Initialization state machine: STARTUP1, STARTUP2 and STARTUP3
                                // hint: STARTUP1 waits for NvM_ReadAll to be finished
    }
    while(rba_SyC_States_Init_GetState() != RBA_SYC_STATES_INIT_STARTUP3);
}
