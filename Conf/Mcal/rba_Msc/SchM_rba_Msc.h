/*<BASDKey>
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_Msc$
 * $Class_____:H$
 * $Name______:SchM_rba_Msc$
 * $Variant___:AR40.1.2.0_COMMON$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/

#ifndef SCHM_RBA_MSC_H
#define SCHM_RBA_MSC_H


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "rba_BswSrv.h"


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// Note on exclusive area "Driver":
// These exclusive areas must be secured via a common lock (spin lock + interrupt lock)
// as the rba_Msc interface functions will be called by ASW and BSW from different cores.
#define SchM_Enter_rba_Msc_Driver()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_Msc_Driver()      rba_BswSrv_ReleaseLockCommon()


#endif

/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:
 * 
 * AR40.1.2.0_COMMON; 0     23.10.2013 HGJ2FE
 *   Add BASD footer for header files, remove unused macros, improve comments 
 *   and unify layout
 * 
 * AR40.0.2.0; 1     28.06.2012 HGJ2FE
 *   Update to Git version BASD_TRANSFER_2012_06
 * 
 * AR40.0.2.0; 0     21.03.2012 MMO1SI
 *   BASD_TRANSFER_2012_03
 * 
 * $
 ***********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name______:SchM_rba_Msc$
 ***********************************************************************************************************************
</BASDKey>*/
