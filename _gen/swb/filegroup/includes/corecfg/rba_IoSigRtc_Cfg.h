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

#ifndef RBA_IOSIGRTC_CFG_H
#define RBA_IOSIGRTC_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGRTC_MEMMAP_H "rba_IoSigRtc_MemMap.h"

#define RBA_IOSIGRTC_CFG_MODULE_ACTIVE           STD_ON
#define RBA_IOSIGRTC_CFG_DEV_ERROR_DETECT        STD_ON
#define RBA_IOSIGRTC_CFG_VERSION_INFO_API        STD_ON

// Signal IDs
#define rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter                0x00

#define RBA_IOSIGRTC_NUM_SIGNALS                 1
#define RBA_IOSIGRTC_NUM_SIGNALS_DIAG            1
#define RBA_IOSIGRTC_NUM_DEVICES                 2

// Device types
#define RBA_IOSIGRTC_CFG_DEVICE_TYPE_CY327       0
#define RBA_IOSIGRTC_CFG_DEVICE_TYPE_NULL        1

#endif

