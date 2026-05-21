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

#ifndef RBA_IOEXTCY327_CFG_SCHM_H
#define RBA_IOEXTCY327_CFG_SCHM_H

#include "rba_BswSrv.h"


/* Global variables exclusive area */
#define SchM_Enter_rba_IoExtCy327_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtCy327_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

#ifndef RBA_BSWSRV_PARAM_UNUSED
#define RBA_IOEXTCY327_PARAM_UNUSED(param)          (void)(param)
#else
#define RBA_IOEXTCY327_PARAM_UNUSED                 RBA_BSWSRV_PARAM_UNUSED
#endif

/* RBA_IOEXTCY327_CFG_SCHM_H */
#endif



