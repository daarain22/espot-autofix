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
* $Namespace_:\Comp\rba_Svbb$
* $Class_____:H$
* $Name______:rba_Svbb_Cfg_SchM$
* $Variant___:AR40.2.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_SVBB_CFG_SCHM_H
#define RBA_SVBB_CFG_SCHM_H

#include "rba_BswSrv.h"

/* Note on exclusive area "SetState":
 * If at least one SP is called from other cores than rba_Svbb_Monitor_Proc
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 * Lock is only used on one {}-level, so optimized and pair enforcing lock macros are allowed
 */
#define SchM_Enter_rba_SvbbEtk_SetState()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_SvbbEtk_SetState()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Note on exclusive area "RevDistab":
 * If there are several cores
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Lock is only used on one {}-level, so optimized and pair enforcing lock macros are allowed
 */
#define SchM_Enter_rba_SvbbEtk_RevDistab()    RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_SvbbEtk_RevDistab()     RBA_BSWSRV_RELEASE_LOCK_COMMON()


/* endif RBA_SVBB_CFG_SCHM_H */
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
