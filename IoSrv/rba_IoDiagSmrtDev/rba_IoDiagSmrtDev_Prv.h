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

#ifndef RBA_IODIAGSMRTDEV_PRV_H
#define RBA_IODIAGSMRTDEV_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagSmrtDev.h"

#if( RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagSmrtDev_Det.h"

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
#define  RBA_IODIAGSMRTDEV_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGSMRTDEV_MEMMAP_H
/* Pointer to the selected post-build configuration data set */
extern P2CONST(rba_IoDiagSmrtDev_xPbConfig_tst, AUTOMATIC, RBA_IODIAGSMRTDEV_APPL_CONST) \
    rba_IoDiagSmrtDev_Prv_PbConfig_pcst;
#define  RBA_IODIAGSMRTDEV_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGSMRTDEV_MEMMAP_H


#endif /* RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE */

#endif /* RBA_IODIAGSMRTDEV_PRV_H */
