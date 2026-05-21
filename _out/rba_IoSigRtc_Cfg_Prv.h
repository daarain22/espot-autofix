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

#ifndef RBA_IOSIGRTC_CFG_PRV_H
#define RBA_IOSIGRTC_CFG_PRV_H

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Array of device configurations
extern const rba_IoSigRtc_DeviceConfig_tst rba_IoSigRtc_DeviceConfig_acst [RBA_IOSIGRTC_NUM_DEVICES];

#define  RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

#define RBA_IOSIGRTC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Declaration of array with all post-build configuration sets
extern const rba_IoSigRtc_PBConfig_tst rba_IoSigRtc_Prv_ConfigSets_acst [RBA_IOSIGRTC_NUM_DATASETS];

#define RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

#define  RBA_IOSIGRTC_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Declaration of array for counter diagnosis variables
extern rba_IoSigRtc_CounterDiag_tst rba_IoSigRtc_CounterDiag_ast [RBA_IOSIGRTC_NUM_SIGNALS];
// Declaration of array to store startvalue of stopcounter
extern rba_IoSigRtc_StcStartValues_tst rba_IoSigRtc_StcStartValues_ast [RBA_IOSIGRTC_NUM_SIGNALS];

#define  RBA_IOSIGRTC_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

#endif

