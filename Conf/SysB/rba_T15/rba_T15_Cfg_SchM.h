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
* $Name______:rba_T15_Cfg_SchM$
* $Variant___:13.05.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_T15_CFG_SCHM_H
#define RBA_T15_CFG_SCHM_H

#include "rba_BswSrv.h"


/* Exclusive area SchM_Enter_rba_T15_Signal and SchM_Exit_rba_T15_Signal:
 * If at least one rba_T15 Signal interface function is called from other cores than the rba_T15 processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock.
 */
#define SchM_Enter_rba_T15_Signal()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_T15_Signal()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Exclusive area SchM_Enter_rba_T15_Diag and SchM_Exit_rba_T15_Diag:
 * If at least one rba_T15 Signal interface function is called from other cores than the rba_T15 processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock.
 */
#define SchM_Enter_rba_T15_Diag()       RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_T15_Diag()        RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* endif RBA_T15_CFG_SCHM_H */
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
