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

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "rba_IoExtL9959.h"

#include "Spi.h"
#if (!defined(SPI_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SPI_AR_RELEASE_MINOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuDio.h"
#if (!defined(RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtL9959_Prv.h"
/*
**********************************************************************************************************************
* Constants
**********************************************************************************************************************
*/
#define  RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H
// Transformation of precompile to post build idx
static const uint8 rba_IoExtL9959_ConfigSet_4Cyl_PbIdxTable_acu8[2] =
{
    // L9959_1_1
    rba_IoExtL9959_1_1_4Cyl,
    // L9959_2_1
    rba_IoExtL9959_2_1_4Cyl
};

// Transformation of Hbr signals to devices. This is possible because the L9959 has got a
// 1:1 relation between signal and device.
static const uint8 rba_IoExtL9959_ConfigSet_4Cyl_SignalTable_acu8[2] =
{
    // ThrVlv_O_T_B1
    rba_IoExtL9959_1_1_4Cyl,
    // TrbCh_O_T_B1
    rba_IoExtL9959_2_1_4Cyl
};

// Transformation of Pvmt signals to devices.
static const uint8 rba_IoExtL9959_ConfigSet_4Cyl_PvmtSignalTable_acu8[1] =
{
    // rba_IoSigPwr_SignalPvmtMain
    rba_IoExtL9959_1_1_4Cyl
};

// Device array of all signals used in data set "rba_IoExtL9959_ConfigSet_4Cyl"
static const rba_IoExtL9959_DeviceConfig_tst rba_IoExtL9959_ConfigSet_4Cyl_Devices_acst[2] =
{
    {
        // L9959_1_1 => Signal "ThrVlv_O_T_B1"

        500,                                                                                         // Initial period
        0,                                                                                       // Initial duty cycle
        50,                                                                      // Settling time e.g throttle closing
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIR_ThrVlv_O_T_B1,                                       // DIR Signal
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIS_ThrVlv_O_T_B1,                                       // DIS Signal
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_ThrVlv_O_T_B1,                                           // PWM Signal
        rba_IoExtLib_Sig_L9959__ThrVlv_O_T_B1,                       // rba_IoExtLib-Signal-ID new TestedFlags-Concept
        rba_IoSigDio_stActive_e,                                                            //DIS line state after ini
        rba_IoExtLib_L9959__DEV_01,                                                                    //Device Number
        0xFE,                                                                         // Device config data REG_CONFIG
        rba_IoExtL9959_1_1,                                                                    // Precompile device ID
        0x59                                                                                              // Slew rate
    },
    {
        // L9959_2_1 => Signal "TrbCh_O_T_B1"

        500,                                                                                         // Initial period
        0,                                                                                       // Initial duty cycle
        50,                                                                      // Settling time e.g throttle closing
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIR_TrbCh_O_T_B1,                                        // DIR Signal
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIS_TrbCh_O_T_B1,                                        // DIS Signal
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_TrbCh_O_T_B1,                                            // PWM Signal
        rba_IoExtLib_Sig_L9959__TrbCh_O_T_B1,                        // rba_IoExtLib-Signal-ID new TestedFlags-Concept
        rba_IoSigDio_stActive_e,                                                            //DIS line state after ini
        rba_IoExtLib_L9959__DEV_02,                                                                    //Device Number
        0xFE,                                                                         // Device config data REG_CONFIG
        rba_IoExtL9959_2_1,                                                                    // Precompile device ID
        0x59                                                                                              // Slew rate
    }
};

const rba_IoExtL9959_PbConfig_tst rba_IoExtL9959_ConfigSets_acst[RBA_IOEXTL9959_NUM_DATASETS] = 
{
    {
        &rba_IoExtL9959_ConfigSet_4Cyl_Devices_acst[0],                                      // Pointer to device array
        &rba_IoExtL9959_ConfigSet_4Cyl_PbIdxTable_acu8[0],                                      // Post build idx table
        &rba_IoExtL9959_ConfigSet_4Cyl_SignalTable_acu8[0],                                             // Signal table
        &rba_IoExtL9959_ConfigSet_4Cyl_PvmtSignalTable_acu8[0],                                    // Pvmt signal table
        &rba_IoExtL9959_Spi_pcst,                                                                      // SPI structure
         2                                                                                         // Number of devices
    }
};
#define  RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H

#define  RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_32BIT
#include RBA_IOEXTL9959_MEMMAP_H
// Post-build data set index
const uint32 rba_IoExtL9959_ConfigSet_4Cyl = 0;

#define  RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_32BIT
#include RBA_IOEXTL9959_MEMMAP_H



