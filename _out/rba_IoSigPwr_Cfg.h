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

#ifndef RBA_IOSIGPWR_CFG_H
#define RBA_IOSIGPWR_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGPWR_CFG_MEMMAP_H "rba_IoSigPwr_MemMap.h"

// Enables/disables the component.
#define RBA_IOSIGPWR_CFG_MODULE_ACTIVE                                         STD_ON
// Enables/disables the development error detection functionality.
#define RBA_IOSIGPWR_CFG_DEV_ERROR_DETECT                                      STD_ON
// Enables/disables the diagnosis for main relay and sensor supply.
#define RBA_IOSIGPWR_CFG_DIAG_API                                              STD_ON
// Enables/disables the PVMT interface.
#define RBA_IOSIGPWR_CFG_PVMT_API                                              STD_ON
// Enables/disables the version info API.
#define RBA_IOSIGPWR_CFG_VERSION_INFO_API                                      STD_ON
// Defines for non configurable API's.
#define RBA_IOSIGPWR_CFG_SENS_SPLY_API                                         STD_ON
#define RBA_IOSIGPWR_CFG_WAKEUP_API                                            STD_OFF

// PVMT device types
#define RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPE_CJ950                                0
#define RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPE_L9959                                1
// Sensor supply device types
#define RBA_IOSIGPWR_CFG_SENSSPLY_DEVICE_CY327                                 0
// Maximum number of sensor supply capable devices configured
#define RBA_IOSIGPWR_CFG_MAX_SENSSPLY_DEVICES                                  1

// Sensor supply define list.
#define rba_IoSigPwrConf_rba_IoSigPwr_Signal_rba_IoExtCy327_SignalVltSply_GS1  0
#define rba_IoSigPwrConf_rba_IoSigPwr_Signal_rba_IoExtCy327_SignalVltSply_GS2  1
#define rba_IoSigPwrConf_rba_IoSigPwr_Signal_rba_IoExtCy327_SignalVltSply_GS3  2
#define RBA_IOSIGPWR_MAX_NUM_VLTSPLY                                           3
// Number of sensor supplies for each configset.
#define RBA_IOSIGPWR_NUM_VLTSPLY_4CYL                                          3

// Main relay define list.
#define rba_IoSigPwrConf_rba_IoSigPwr_Signal_rba_IoSigPwr_SignalMrly           0
#define RBA_IOSIGPWR_MAX_NUM_MRLY                                              1

#endif
