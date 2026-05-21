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

#ifndef RBA_IOSIGADC_PBCFG_H
#define RBA_IOSIGADC_PBCFG_H

/*
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
*/

// Number of different post-build data sets
#define RBA_IOSIGADC_NUM_CONFIGSETS                             1

// Additional post-build data set initialization structures
#define rba_IoSigAdc_Config                                     rba_IoSigAdc_ConfigSet_4Cyl

/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/

// Extern declarations of post-build data sets
#define  RBA_IOSIGADC_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGADC_CFG_MEMMAP_H

extern const rba_IoSigAdc_ConfigType rba_IoSigAdc_ConfigSet_4Cyl;

#define  RBA_IOSIGADC_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGADC_CFG_MEMMAP_H


// Extern declaration of array with all configured post build data sets
#define  RBA_IOSIGADC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

extern const rba_IoSigAdc_PbConfig_tst rba_IoSigAdc_PbConfigTable_ast[RBA_IOSIGADC_NUM_CONFIGSETS];

#define  RBA_IOSIGADC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

// Extern declaration of Callback notifications
#define  RBA_IOSIGADC_START_SEC_CALLOUT_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

// There are no Callback function or R-Port assigned for a Signal
#define  RBA_IOSIGADC_STOP_SEC_CALLOUT_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

#endif
