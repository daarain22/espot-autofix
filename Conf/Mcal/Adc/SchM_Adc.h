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
 * $Namespace_:\Comp\Adc$
 * $Class_____:H$
 * $Name______:SchM_Adc$
 * $Variant___:AR40.1.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef SCHM_ADC_H
#define SCHM_ADC_H

#include "rba_BswSrv.h"


// Enable/disable lock for Adc driver.
// Note on exclusive area "Driver":
// These exclusive areas must be secured via a CommonLock (Spinlock + Interrupt Lock)
// as the rba_Msc interface functions will be called by ASW and BSW from different cores.
#define SchM_Enter_Adc_Driver()                 rba_BswSrv_GetLockCommon()
#define SchM_Exit_Adc_Driver()                  rba_BswSrv_ReleaseLockCommon()

// Note on exclusive area "CoreLocalInt":
// Must be expanded to a core local interrupt lock for hardware timing purposes.
#define SchM_Enter_Adc_CoreLocalInt()           rba_BswSrv_SuspendCoreLocalInt()
#define SchM_Exit_Adc_CoreLocalInt()            rba_BswSrv_ResumeCoreLocalInt()


#endif // SCHM_ADC_H

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
</BASDKey>*/
