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

#ifndef RBA_IOSIGOBS_PBCFG_H
#define RBA_IOSIGOBS_PBCFG_H

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

// index mapping for duplicate config-sets
// --> no duplicate config-sets

// postbuild selection index according to AUTOSAR V 4.2.1
#define rba_IoSigObs_Config                 rba_IoSigObs_ConfigSet_4Cyl


#define  RBA_IOSIGOBS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGOBS_CFG_MEMMAP_H

// Extern declarations of post-build data sets
extern const rba_IoSigObs_ConfigType rba_IoSigObs_ConfigSet_4Cyl;

#define  RBA_IOSIGOBS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGOBS_CFG_MEMMAP_H

#endif
