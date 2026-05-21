/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

#ifndef RBA_ADCIFX_H
#define RBA_ADCIFX_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_AdcIfx_Types.h"
#include "rba_MemLay.h"
#include "rba_Reg.h"
#include RBA_REG_VADC_H

//- Macros --------------------------------------------------------------------

//! \brief Vendor ID
#define RBA_ADCIFX_VENDOR_ID                        6

//! \brief Module ID
#define RBA_ADCIFX_MODULE_ID                        255

//! \name AUTOSAR version 4.02
//! The version of this non-AUTOSAR component is equivalent to AUTOSAR 4.02.
//! @{
#define RBA_ADCIFX_AR_RELEASE_MAJOR_VERSION         4 //!< Major version
#define RBA_ADCIFX_AR_RELEASE_MINOR_VERSION         0 //!< Minor version
#define RBA_ADCIFX_AR_RELEASE_REVISION_VERSION      2 //!< Revision version
//! @}

//! \name Software version
//! Version of the vendor specific implementation of the module.
//! @{
#define RBA_ADCIFX_SW_MAJOR_VERSION                 4  //!< Software major version
#define RBA_ADCIFX_SW_MINOR_VERSION                 22 //!< Software minor version
#define RBA_ADCIFX_SW_PATCH_VERSION                 0  //!< Software patch version
//! @}


// Use human readable names instead of abbreviations from register definition.
#define RBA_ADCIFX_NUM_CHANNELS                     RBA_REG_VADC_NUM_CHL
#define RBA_ADCIFX_NUM_RESULT_REGS                  RBA_REG_VADC_NUM_RSLT
#define RBA_ADCIFX_NUM_UNITS                        RBA_REG_VADC_NUM_UNIT

// GMT trigger constants for hardware trigger.
///////////////////////////////////////////////
// Applicable to registers GxQCTRL0 (for normal group) or BRSCTRL (for background group).
// The gate line selection:
#define RBA_ADCIFX_GATE_LINE0               ((1uL << RBA_REG_VADC_GxQCTRL0_GTWC_POS) | (0uL << RBA_REG_VADC_GxQCTRL0_GTSEL_POS))
#define RBA_ADCIFX_GATE_LINE1               ((1uL << RBA_REG_VADC_GxQCTRL0_GTWC_POS) | (1uL << RBA_REG_VADC_GxQCTRL0_GTSEL_POS))
// The edge selection, use gate line as trigger line:
#define RBA_ADCIFX_TRIGGER_WRITE            ((1uL << RBA_REG_VADC_GxQCTRL0_XTWC_POS) | (0x0FuL << RBA_REG_VADC_GxQCTRL0_XTSEL_POS))
#define RBA_ADCIFX_TRIGGER_FALLING_EDGE     (RBA_ADCIFX_TRIGGER_WRITE | (0x01uL << RBA_REG_VADC_GxQCTRL0_XTMODE_POS))
#define RBA_ADCIFX_TRIGGER_RISING_EDGE      (RBA_ADCIFX_TRIGGER_WRITE | (0x02uL << RBA_REG_VADC_GxQCTRL0_XTMODE_POS))
#define RBA_ADCIFX_TRIGGER_BOTH_EDGES       (RBA_ADCIFX_TRIGGER_WRITE | (0x03uL << RBA_REG_VADC_GxQCTRL0_XTMODE_POS))
// The mask for external trigger detection.
#define RBA_ADCIFX_TRIGGER_MASK             (0x03uL << RBA_REG_VADC_GxQCTRL0_XTMODE_POS)

// Applicable to registers GxQMR0
#define RBA_ADCIFX_GxQMR0_ENGT               0x00000005uL // Mode is: conversion reguests are issued.
#define RBA_ADCIFX_GxQMR0_ENTR               0x00000005uL // Mode is: trigger enabled.
#define RBA_ADCIFX_GxQMR0_CEV                0x00000800uL // Clear event flag.
#define RBA_ADCIFX_GxQMR0_FLUSH              0x00000400uL // Mode is: flush queue.
#define RBA_ADCIFX_GxQMR0_CLRV               0x00000100uL // Clear valid bit.

// Applicable to registers GxQSR0
#define RBA_ADCIFX_GxQSR0_EV                 0x00000100uL // Event flag.

// Applicable to registers GxASMR (for normal group) and BRSMR (for background group).
#define RBA_ADCIFX_SMR_CLRPND                0x00000100uL // Mode is: stop, clear pending.
#define RBA_ADCIFX_SMR_TRIGGER               0x00000004uL // Mode is: enable ext. trigger.
#define RBA_ADCIFX_SMR_ENSI                  0x00000008uL // Mode is: enable source interrupt (after last pending conversion is finished).
#define RBA_ADCIFX_SMR_AUTOSCAN              0x00000010uL // Mode is: autoscan enabled.
#define RBA_ADCIFX_SMR_LOAD_EVENT            0x00000209uL // Mode is: load event generated, enable interrupt, conversion request if pending bit(s) set.
#define RBA_ADCIFX_SMR_RPTDIS                0x00010000uL // Mode is: cancelled conversion is discarded.
#define RBA_ADCIFX_SMR_ENABLE_HW_TRIGGER     0x0000010DuL // Mode is: clear pending, enable trigger + interrupt, conversion request if pending bit(s) set.

// Applicable to registers GxQBUR0_QINR0. Note that GxQBUR0 identic with GxQINR0.
#define RBA_ADCIFX_GxQINR0_EXTR              0x00000080uL // Mode is: external trigger.
#define RBA_ADCIFX_GxQINR0_RF                0x00000020uL // Mode is: refill after conversion.
#define RBA_ADCIFX_GxQINR0_ENSI              (1uL << RBA_REG_VADC_GxQBUR0_ENSI_POS)  // Mode is: enable source interrupt.
#define RBA_ADCIFX_GxQINR0_CH_MASK           0x0000001FuL // Channel mask for writing channel to queue.

// Arbiter constants
// Note: The arbiter runs on request only. Permanent running may lead to problems with synchronous
//       conversion. The reason seems to be the common reference which is not stable enough to convert
//       2 neighboured channels simultanously. The setting minimizes the problem.
#define RBA_ADCIFX_GxARBCFG                 (  (0x03uL << RBA_REG_VADC_GxARBCFG_ANONC_POS)   /* Normal operation for all working converters. */ \
                                             | (0uL << RBA_REG_VADC_GxARBCFG_ARBRND_POS)     /* 4 arbitration slots per round. */ \
                                             | (0x01uL << RBA_REG_VADC_GxARBCFG_ARBM_POS))   /* Arbiter runs on request only. */
// Workaround for ADC-Spike-Bug
// Set the arbiter to 16 slots (tARB = 640ns @ tSlot = 40ns).
#define RBA_ADCIFX_GxARBCFG_SPIKE_WA_25MHZ  (  (0x03uL << RBA_REG_VADC_GxARBCFG_ANONC_POS)   /* Normal operation for all working converters. */ \
                                             | (2uL << RBA_REG_VADC_GxARBCFG_ARBRND_POS)     /* 16 arbitration slots per round. */ \
                                             | (0x01uL << RBA_REG_VADC_GxARBCFG_ARBM_POS))   /* Arbiter runs on request only. */

#define RBA_ADCIFX_GxARBPR                   0x0700001AuL // Slot 0 (queued source, HW triggered): priority 2, cancel-inject-repeat mode
                                                          // Slot 1 (group scan source, SW triggered): priority 1, wait-for-start mode
                                                          // Slot 2 (background): priority 0, wait-for-start mode

#define RBA_ADCIFX_SEFCLR                    0x00000003uL // Clear all service requests.

// The number of IFX VADC units with calibration capability.
#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
#define RBA_ADCIFX_CALIBRATED_UNITS                 11u
#elif (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL)
#define RBA_ADCIFX_CALIBRATED_UNITS                 8u
#elif (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
#define RBA_ADCIFX_CALIBRATED_UNITS                 4u
#else
#error "RBA_ADCIFX_CALIBRATED_UNITS not defined for selected machine type."
#endif

// The buffer alignment for external multiplexers.
// The sizes must be large enough to hold the complete buffer area. The size
// is enlarged to the minimum number of 2**n DMA channels.
//////////////////////////////////////////////////////////////////////////////
#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
#if (ADC_CFG_EMUX0_DMA_CHANNELS == 8)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX0     RBA_MEMLAY_USE_RAM0_A256
#elif (ADC_CFG_EMUX0_DMA_CHANNELS == 4)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX0     RBA_MEMLAY_USE_RAM0_A128
#elif (ADC_CFG_EMUX0_DMA_CHANNELS == 2)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX0     RBA_MEMLAY_USE_RAM0_A64
#elif (ADC_CFG_EMUX0_DMA_CHANNELS == 1)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX0     RBA_MEMLAY_USE_RAM0_A32
#else
#error "ADC_CFG_EMUX0_DMA_CHANNELS must be 1, 2, 4 or 8."
#endif
#endif

#if (ADC_CFG_EMUX1_CONTROL == STD_ON)
#if (ADC_CFG_EMUX1_DMA_CHANNELS == 8)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX1     RBA_MEMLAY_USE_RAM0_A256
#elif (ADC_CFG_EMUX1_DMA_CHANNELS == 4)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX1     RBA_MEMLAY_USE_RAM0_A128
#elif (ADC_CFG_EMUX1_DMA_CHANNELS == 2)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX1     RBA_MEMLAY_USE_RAM0_A64
#elif (ADC_CFG_EMUX1_DMA_CHANNELS == 1)
#define RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX1     RBA_MEMLAY_USE_RAM0_A32
#else
#error "ADC_CFG_EMUX1_DMA_CHANNELS must be 1, 2, 4 or 8."
#endif
#endif

//- Typedefs ------------------------------------------------------------------

//- Variables -----------------------------------------------------------------

// The DMA buffers for external multiplexers.
// Use multiple of 32Bytes. See buffer alignment above.
////////////////////////////////////////////////////////
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
extern RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX0(uint32, rba_AdcIfx_resBufExtMux0_au32[ADC_CFG_EMUX0_DMA_CHANNELS][ADC_CFG_EMUX0_EXT_CHANNELS]);
#endif
#if (ADC_CFG_EMUX1_CONTROL == STD_ON)
extern RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX1(uint32, rba_AdcIfx_resBufExtMux1_au32[ADC_CFG_EMUX1_DMA_CHANNELS][ADC_CFG_EMUX1_EXT_CHANNELS]);
#endif
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }

#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
//! \brief The one and only Background group.
//! (Inplementation is done in rba_AdcIfx.c, but do not declare in Adc.h)
extern const Adc_Cfg_GroupConfigType* rba_AdcIfx_bkgGroupConfig_pcst;
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"

///////////////////////////////////////////////////////////////////////////////
// Helper structures.
///////////////////////////////////////////////////////////////////////////////

#define RBA_ADCDS_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
//! \brief The current converted group and (maybe) a suspended group is filled in here.
//! (Inplementation is done in Adc.c, but do not declare in Adc.h)
extern Adc_Prv_ConversionInfoType Adc_Prv_conversionInfo_st[];
#define RBA_ADCDS_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

extern void             rba_AdcIfx_Init(const Adc_ConfigType* actualConfig_pcst);
extern void             rba_AdcIfx_DeInit(void);
extern void             rba_AdcIfx_StartGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern void             rba_AdcIfx_StopGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Std_ReturnType   rba_AdcIfx_ReadGroup(Adc_ValueGroupType* resultBuffer_puo, const Adc_Cfg_GroupConfigType* groupConfig_pcst, Adc_ValueGroupType* dataBuffer_puo);
extern void             rba_AdcIfx_EnableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern void             rba_AdcIfx_DisableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst);

#if (ADC_CFG_ENABLE_MEDC17_LEGACY == STD_ON)
// Special functions for legacy adapters.
extern Std_ReturnType   rba_AdcIfx_StartForceLow(Adc_Cfg_SignalNumber_ten signalNumber_en);
extern void             rba_AdcIfx_StopForceLow(void);
#endif

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
// Special functions for safety features.
extern Std_ReturnType   rba_AdcIfx_GetSafetyCheckResult(void);
#endif

// Helper functions for conversion start.
extern void rba_AdcIfx_Prv_StartBackgroundConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern void rba_AdcIfx_Prv_StartConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst);

// Special functions for complex drivers.
extern Std_ReturnType   rba_AdcIfx_SetChannelConversion(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8);
extern Std_ReturnType   rba_AdcIfx_SetupDmaChannel(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8);

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#endif // RBA_ADCIFX_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
