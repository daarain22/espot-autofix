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
 * $Name______:rba_IoExtSmp480_Cfg_SchM$
 * $Variant___:13.05.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_IOEXTSMP480_CFG_SCHM_H
#define RBA_IOEXTSMP480_CFG_SCHM_H

#include "rba_BswSrv.h"
/* no version supervision because of missing defines inside the rba_BswSrv.h */

/* Note on exclusive area "GlobalVariables":
 * This pair of locking functions is used within the SMP480's API functions. Therefore no assumptions regarding origin
 * of function calls shall be made. Always aim for the highest level of protection: CommonLock (Spinlock + Interrupt Lock).
 * The only exception are single core systems where an Interrupt Lock is sufficient.
 */
#define SchM_Enter_rba_IoExtSmp480_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtSmp480_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * 13.05.00_COMMON; 0     30.05.2013 PBR4KOR
 *   Git Synchronization of the May 2013 delivery
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoExtSmp480_Cfg_SchM$
 **********************************************************************************************************************
</BASDKey>*/

