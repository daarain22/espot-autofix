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

#ifndef RBA_IOSIGHBR_PBCFG_H
#define RBA_IOSIGHBR_PBCFG_H

// Device types
#define RBA_IOSIGHBR_CFG_DEVICE_TYPE_L9959 0 // Device driver name: rba_IoExtL9959
#define RBA_IOSIGHBR_CFG_DEVICE_TYPE_NULL 1 // Device driver name: rba_IoExtNull


//---------------------------------------------------------------------------------------------------------------------
// Externals
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOSIGHBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGHBR_MEMMAP_H

// Declaration of pointer to post-build data sets
extern const rba_IoSigHbr_ConfigType rba_IoSigHbr_ConfigSet_4Cyl;

#define rba_IoSigHbr_Config rba_IoSigHbr_ConfigSet_4Cyl


#define  RBA_IOSIGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGHBR_MEMMAP_H

#endif

