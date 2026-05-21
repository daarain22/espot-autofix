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
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCJ950_CFG_SCHM_H
#define RBA_IOEXTCJ950_CFG_SCHM_H

#include "rba_BswSrv.h"
/* Global variables exclusive area */
#define SchM_Enter_rba_IoExtCj950_GlobalVariables() RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtCj950_GlobalVariables()  RBA_BSWSRV_RELEASE_LOCK_COMMON()

/*If interrupts and tasks on current core must not interrupt the following code*/
#define SchM_Enter_rba_IoExtCj950_CoreLocalInt()    RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT()
#define SchM_Exit_rba_IoExtCj950_CoreLocalInt()     RBA_BSWSRV_RESUME_CORE_LOCAL_INT()

#define SchM_Enter_rba_IoExtCj950_1516()            RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtCj950_1516()             RBA_BSWSRV_RELEASE_LOCK_COMMON()


#endif

