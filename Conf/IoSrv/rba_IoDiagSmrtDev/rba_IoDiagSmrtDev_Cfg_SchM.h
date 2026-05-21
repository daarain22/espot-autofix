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

#ifndef SCHM_RBA_IODIAGSMRTDEV_H
#define SCHM_RBA_IODIAGSMRTDEV_H

#include "rba_BswSrv.h"

/* Global variables exclusive area
 * Due to access of signal specific global variables
 * => protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                   RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoDiagSmrtDev_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoDiagSmrtDev_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()


#endif
