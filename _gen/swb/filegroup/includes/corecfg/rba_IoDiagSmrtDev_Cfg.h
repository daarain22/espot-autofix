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

#ifndef RBA_IODIAGSMRTDEV_CFG_H
#define RBA_IODIAGSMRTDEV_CFG_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagSmrtDev_Types.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
#define RBA_IODIAGSMRTDEV_MEMMAP_H "rba_IoDiagSmrtDev_Cfg_MemMap.h"

/* Enables the component */
#define RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE                     STD_ON

/* Enables/disables the version info API */
#define RBA_IODIAGSMRTDEV_VERSION_INFO_API                      STD_ON

/* Enables/disables the development error detection functionality */
#define RBA_IODIAGSMRTDEV_DEV_ERROR_DETECT                      STD_ON


#endif /* RBA_IODIAGSMRTDEV_CFG_H */
