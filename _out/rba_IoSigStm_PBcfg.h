/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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

#ifndef RBA_IOSIGSTM_PBCFG_H
#define RBA_IOSIGSTM_PBCFG_H

/*
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
*/

// Number of different post-build data sets
#define RBA_IOSIGSTM_NUM_CONFIGSETS                             1

// Additional post-build data set initialization structures
#define rba_IoSigStm_Config                                     rba_IoSigStm_ConfigSet_4Cyl

/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/

// Extern declarations of post-build data sets
#define RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGSTM_CFG_MEMMAP_H

extern const rba_IoSigStm_ConfigType rba_IoSigStm_ConfigSet_4Cyl;

#define RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGSTM_CFG_MEMMAP_H

// Extern declaration of array with all configured post build data sets
#define  RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H
extern const rba_IoSigStm_PbConfig_tst rba_IoSigStm_PbConfigTable_st;
#define  RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif
