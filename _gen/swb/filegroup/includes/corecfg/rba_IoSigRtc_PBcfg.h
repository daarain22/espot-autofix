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

#ifndef RBA_IOSIGRTC_PBCFG_H
#define RBA_IOSIGRTC_PBCFG_H

//---------------------------------------------------------------------------------------------------------------------
// Defines
//---------------------------------------------------------------------------------------------------------------------

// Number of different post-build data sets
#define RBA_IOSIGRTC_NUM_DATASETS                1
#define RBA_IOSIGRTC_NVM_BLOCKLENGTH             1

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Extern declarations of post-build configuration set ID's
extern const rba_IoSigRtc_ConfigType rba_IoSigRtc_ConfigSet_4Cyl;

#define  RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Redefinitions of post-build set identifiers to fulfill AUTOSAR 4.2.1 naming pattern for init structures
#define rba_IoSigRtc_Config rba_IoSigRtc_ConfigSet_4Cyl

// Extern declarations of variables necessary for usage of NvRAM
#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_32
#include RBA_IOSIGRTC_MEMMAP_H

extern rba_IoSigRtc_StcProtRamStartValues_tu32 rba_IoSigRtc_StopCounter_ProtRam_Blk_u32;

#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_32
#include RBA_IOSIGRTC_MEMMAP_H

#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_8
#include RBA_IOSIGRTC_MEMMAP_H

extern rba_IoSigRtc_StcNvRamStartValues_tu8 rba_IoSigRtc_StopCounter_NvM_RAM_Blk_u8;

#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_8
#include RBA_IOSIGRTC_MEMMAP_H

#define  RBA_IOSIGRTC_START_SEC_CONST_8
#include RBA_IOSIGRTC_MEMMAP_H

// Declaration of ROM block for usage of NvM FirstInit-feature
extern const rba_IoSigRtc_StcNvMFirstInitValue_tu8 rba_IoSigRtc_NvM_ROM_Blk_cu8;

#define  RBA_IOSIGRTC_STOP_SEC_CONST_8
#include RBA_IOSIGRTC_MEMMAP_H


#endif

