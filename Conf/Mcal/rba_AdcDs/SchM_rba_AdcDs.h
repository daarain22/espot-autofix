/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:SchM_rba_AdcDs$
 * $Variant___:13.11.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef SCHM_RBA_ADCDS_H
#define SCHM_RBA_ADCDS_H

#include "rba_BswSrv.h"


// Enable/disable lock for rba_AdcDs driver.
// Note on exclusive area "Driver":
// These exclusive areas must be secured via a CommonLock (Spinlock + Interrupt Lock)
// as the rba_Msc interface functions will be called by ASW and BSW from different cores.
#define SchM_Enter_rba_AdcDs_Driver()           rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_AdcDs_Driver()            rba_BswSrv_ReleaseLockCommon()

// Note on exclusive area "CoreLocalInt":
// Must be expanded to a core local interrupt lock for hardware timing purposes.
#define SchM_Enter_rba_AdcDs_CoreLocalInt()     RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT()
#define SchM_Exit_rba_AdcDs_CoreLocalInt()      RBA_BSWSRV_RESUME_CORE_LOCAL_INT()


#endif // SCHM_RBA_ADCDS_H

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
</BASDKey>*/
