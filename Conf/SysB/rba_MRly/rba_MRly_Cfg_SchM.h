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
 * $Name______:rba_MRly_Cfg_SchM$
 * $Variant___:13.05.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef RBA_MRLY_CFG_SCHM_H
#define RBA_MRLY_CFG_SCHM_H

#include "rba_BswSrv.h"

/* Exclusive area SchM_Enter_rba_MRly_Ctrl SchM_Exit_rba_MRly_Ctrl:
 * If at least one rba_MRly interface function is called from other cores than the rba_MRly processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
#define SchM_Enter_rba_MRly_Ctrl()          RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_MRly_Ctrl()           RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Exclusive area SchM_Enter_rba_MRly_Sens SchM_Exit_rba_MRly_Sens:
 * If at least one rba_MRly interface function is called from other cores than the rba_MRly processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
#define SchM_Enter_rba_MRly_Sens()          RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_MRly_Sens()           RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Exclusive area SchM_Enter_rba_MRly_Sens_Simd SchM_Exit_rba_MRly_Sens_Simd:
 * If at least one rba_MRly interface function is called from other cores than the rba_MRly processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
#define SchM_Enter_rba_MRly_Sens_Simd()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_MRly_Sens_Simd()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Exclusive area SchM_Enter_rba_MRly_Sens_Measd SchM_Exit_rba_MRly_Sens_Measd:
 * If at least one rba_MRly interface function is called from other cores than the rba_MRly processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
#define SchM_Enter_rba_MRly_Sens_Measd()    RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_MRly_Sens_Measd()     RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Exclusive area SchM_Enter_rba_MRly_Diag_Stk SchM_Exit_rba_MRly_Diag_Stk:
 * If at least one rba_MRly interface function is called from other cores than the rba_MRly processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
#define SchM_Enter_rba_MRly_Diag_Stk()          RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_MRly_Diag_Stk()           RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* endif RBA_MRLY_CFG_SCHM_H */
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
