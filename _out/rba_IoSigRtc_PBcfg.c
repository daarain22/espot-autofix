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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigRtc.h"
#include "rba_IoSigRtc_Prv.h"

#include "rba_IoExtCy327.h"
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtNull_Rtc.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_32
#include RBA_IOSIGRTC_MEMMAP_H

rba_IoSigRtc_StcProtRamStartValues_tu32 rba_IoSigRtc_StopCounter_ProtRam_Blk_u32;

#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_32
#include RBA_IOSIGRTC_MEMMAP_H

#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_8
#include RBA_IOSIGRTC_MEMMAP_H

rba_IoSigRtc_StcNvRamStartValues_tu8 rba_IoSigRtc_StopCounter_NvM_RAM_Blk_u8;

#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_8
#include RBA_IOSIGRTC_MEMMAP_H

#define  RBA_IOSIGRTC_START_SEC_CONST_8
#include RBA_IOSIGRTC_MEMMAP_H

// Definition of ROM block for usage of NvM FirstInit-feature
const rba_IoSigRtc_StcNvMFirstInitValue_tu8 rba_IoSigRtc_NvM_ROM_Blk_cu8 = 0xFF;

#define  RBA_IOSIGRTC_STOP_SEC_CONST_8
#include RBA_IOSIGRTC_MEMMAP_H


#define  RBA_IOSIGRTC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Array of descriptors for all signals used in data set "rba_IoSigRtc_ConfigSet_4Cyl"
static const rba_IoSigRtc_SignalConfig_tst rba_IoSigRtc_ConfigSet_4Cyl_SignalDescs_acst[RBA_IOSIGRTC_NUM_SIGNALS] =
{
    {
        // Signal StopCounter
        1000u,
        8640000u,
        0x00800000u,
        MCU_RB_MS_TO_TIM3TICKS(50),
        DemConf_DemEventParameter_rba_IoSigRtc_StopCounter,
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalRtc_StopCounter,
        1,
        RBA_IOSIGRTC_CFG_DEVICE_TYPE_CY327,
        TRUE,
        0
    }
};

// Array of descriptors for NvRam data in data set "rba_IoSigRtc_ConfigSet_4Cyl"
static const rba_IoSigRtc_SignalNvRamData_tst rba_IoSigRtc_SignalNvRamData_4Cyl_acst[1] =
{
    {
         // Signal StopCounter
         &rba_IoSigRtc_StopCounter_ProtRam_Blk_u32,
         &rba_IoSigRtc_StopCounter_NvM_RAM_Blk_u8,
         NvMConf_NvMBlockDescriptor_rba_IoSigRtc_StopCounter_Blk,
    }
};

// Array with all configured post build data sets
const rba_IoSigRtc_PBConfig_tst rba_IoSigRtc_Prv_ConfigSets_acst[RBA_IOSIGRTC_NUM_DATASETS] =
{
    {
        &rba_IoSigRtc_ConfigSet_4Cyl_SignalDescs_acst[0],
        &rba_IoSigRtc_SignalNvRamData_4Cyl_acst[0]
    }
};

// Index of data set "rba_IoSigRtc_ConfigSet_4Cyl"
const rba_IoSigRtc_ConfigType rba_IoSigRtc_ConfigSet_4Cyl         = 0;

#define  RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

