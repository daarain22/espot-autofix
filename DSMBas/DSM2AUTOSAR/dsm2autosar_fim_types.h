/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef _DSM2AUTOSAR_FIM_TYPES_H
#define _DSM2AUTOSAR_FIM_TYPES_H

/**
 ***************************************************************************************************
 * \moduledescription
 *             FiM - standard data types (This file corresponds to the Autosar header FiM_Types.h)
 *
 * \scope      API
 ***************************************************************************************************
 */

#include "Std_Types.h"
#include "Rte_FiM_Type.h"           /* RTE data types */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* As per Autosar, a unique version identifier per FC is necessary. But we can not use the FC version
 * from SDOM directly here since AUTOSAR expects it to be representable as uint8  */
#define FIM_SW_MAJOR_VERSION            (4u)
#define FIM_SW_MINOR_VERSION            (1u)
#define FIM_SW_PATCH_VERSION            (0u)

/* Major/Minor/Revision Release Version number of AUTOSAR specification which the FiM implementation
 * is based on */
#define FIM_AR_RELEASE_MAJOR_VERSION    (4u)
#define FIM_AR_RELEASE_MINOR_VERSION    (0u)
#define FIM_AR_RELEASE_REVISION_VERSION (2u)

/* Module and vendor IDs (representable as uint16) */
/* BOSCH vendor id from HIS */
#define FIM_VENDOR_ID                   (6u)
/* The module id for FiM as defined by AUTOSAR */
#define FIM_MODULE_ID                   (11u)

/*
 ***************************************************************************************************
 * Datatypes
 ***************************************************************************************************
 */
/* Type of the post build configuration structure for FiM - if postbuild configuration via
 * FiM_ConfigType is really supported, this datatype will be a complex structure depending
 * on project configuration */
typedef uint8 FiM_ConfigType;

#endif /* _DSM2AUTOSAR_FIM_TYPES_H */
