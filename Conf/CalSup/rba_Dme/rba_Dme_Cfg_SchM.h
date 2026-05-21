/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_DME_CFG_SCHM_H
#define RBA_DME_CFG_SCHM_H

#include "rba_BswSrv.h"


/* Note on exclusive area "SetCalPage":
 * If at least one rba_Dme interface function is called from other cores than the rba_Dme processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 * Lock is only used on one {}-level, so optimized and pair enforcing lock macros are allowed
 */
#define SchM_Enter_rba_Dme_SetCalPage()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_Dme_SetCalPage()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Note on exclusive area "SetRequest":
 * If at least one rba_Dme interface function is called from other cores than the rba_Dme processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 * Lock is only used on one {}-level, so optimized and pair enforcing lock macros are allowed
 */
#define SchM_Enter_rba_Dme_SetRequest()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_Dme_SetRequest()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Note on exclusive area "LocalInt":
 * must be expanded to a core local interrupt lock for hardware timing purposes
 * Lock is only used on one {}-level, so optimized and pair enforcing lock macros are allowed
 */
#define SchM_Enter_rba_Dme_CoreLocalInt()   RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT()
#define SchM_Exit_rba_Dme_CoreLocalInt()    RBA_BSWSRV_RESUME_CORE_LOCAL_INT()



/* endif RBA_DME_CFG_SCHM_H */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
