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
 * $Name______:BswPfAdp_DemAdapt$
 * $Variant___:13.09.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Dem.h"

/*
 ***************************************************************************************************
 * Globals
 ***************************************************************************************************
 */
uint8 DemOpCycleSet = FALSE;

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
void BswPfAdp_DemAdapter_Proc_10ms(void);

/**
 ***************************************************************************************************
 * BswPfAdp_DemAdapter_Proc_10ms - This will call Dem_SetOperationCycle only once
 *
 * \param           void
 *
 * \retval          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

 //void BswPfAdp_DemAdapter_Proc_10ms(void) hac2kor: code changes done as it is not required
// {
//    if(!DemOpCycleSet)
//  {
//        Dem_SetOperationCycleState(DemConf_DemOperationCycle_DemOperationCycle_0, DEM_CYCLE_STATE_START); //DemOperationCycle_0 is set which is required by dcm_test case(set_fault)
//        DemOpCycleSet = TRUE;
//    }
// }
