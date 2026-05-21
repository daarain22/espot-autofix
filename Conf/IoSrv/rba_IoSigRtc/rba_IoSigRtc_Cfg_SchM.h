/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef SCHM_RBA_IOSIGRTC_H
#define SCHM_RBA_IOSIGRTC_H

#include "rba_BswSrv.h"
/* no version supervision because of missing defines inside the rba_BswSrv.h */

/* Note on exclusive area "GlobalVariables":
 * This pair of locking functions is used within rba_IoSigRtc's API functions. Therefore no assumptions regarding origin
 * of function calls shall be made. Always aim for the highest level of protection: CommonLock (Spinlock + Interrupt Lock).
 * The only exception are single core systems where an Interrupt Lock is sufficient.
 */
#define SchM_Enter_rba_IoSigRtc_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoSigRtc_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* endif SCHM_RBA_IOSIGRTC_H */
#endif

