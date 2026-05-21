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
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:SchM_Port$
* $Variant___:14.03.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef SCHM_PORT_H
#define SCHM_PORT_H

#include "rba_BswSrv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

    /* Note on exclusive area "SetIocr":
     * These exclusive areas must be secured via a CommonLock (Spinlock + Interrupt Lock)
     * as the Port interface functions will be called by ASW and BSW from different cores.
     */
    #define SchM_Enter_Port_SetIocr()       RBA_BSWSRV_GET_LOCK_COMMON()
    #define SchM_Exit_Port_SetIocr()        RBA_BSWSRV_RELEASE_LOCK_COMMON()

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    /* Note on exclusive area "SetMscr":
     * These exclusive areas must be secured via a CommonLock (Spinlock + Interrupt Lock)
     * as the Port interface functions will be called by ASW and BSW from different cores.
     */
    #define SchM_Enter_Port_SetMscr()       RBA_BSWSRV_GET_LOCK_COMMON()
    #define SchM_Exit_Port_SetMscr()        RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif

/* Note on exclusive area "CoreLocalInt":
 * Must be expanded to a core local interrupt lock for hardware timing purposes.
 */
#define SchM_Enter_Port_CoreLocalInt()  RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT()
#define SchM_Exit_Port_CoreLocalInt()   RBA_BSWSRV_RESUME_CORE_LOCAL_INT()

/* endif SCHM_PORT_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
