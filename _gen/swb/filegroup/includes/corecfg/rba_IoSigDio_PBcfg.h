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

#ifndef RBA_IOSIGDIO_PBCFG_H
#define RBA_IOSIGDIO_PBCFG_H

/*
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
*/

// Number of different post-build data sets
#define RBA_IOSIGDIO_NUM_CONFIGSETS                             1

// Additional post-build data set initialization structures
#define rba_IoSigDio_Config                                     rba_IoSigDio_ConfigSet_4Cyl

/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/

// Extern declarations of post-build data sets
#define RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H
extern const rba_IoSigDio_ConfigType rba_IoSigDio_ConfigSet_4Cyl;
#define RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Extern declaration of array with all configured post build data sets
#define  RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H
extern const rba_IoSigDio_PbConfig_tst rba_IoSigDio_PbConfigTable_ast[RBA_IOSIGDIO_NUM_CONFIGSETS];
#define  RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#endif
