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

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "Std_Types.h"
#include "rba_AdcDs.h"
#include "rba_AdcDsJdp.h"
#include "rba_AdcDs_Cfg.h"
#include "rba_BswSrv.h"
#include "rba_Reg.h"
#include RBA_REG_SIUL2_H
#include RBA_REG_MC_CGM_H
#include RBA_REG_INTC_H
#include "rba_MemLay.h"

#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
// This include is needed for using GetCoreID()
#   include "Os.h"
#endif

//- Macros --------------------------------------------------------------------

#define RBA_ADCDSJDP_RESET_KEY              0x00005AF0u
#define RBA_ADCDSJDP_MCR_SINGLE_ENDED       (1uL << RBA_REG_SDADC_MCR_MODE_POS)
#define RBA_ADCDSJDP_MCR_MODULATOR_ON       (1uL << RBA_REG_SDADC_MCR_EN_POS)

#define RBA_ADCDSJDP_OSR_TAB_LENGTH         22uL

#define RBA_ADCDSJDP_DMA_TCD_SSIZE16        (0x01u << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)
#define RBA_ADCDSJDP_DMA_TCD_SSIZE32        (0x02u << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)

// Forgotten definition in register header: wrap around mode.
#define RBA_ADCDSJDP_RBA_REG_SDADC_MCR_WRMODE_POS       RBA_REG_SDADC_UL(3)

// Some register content from GTMs TIM register
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBU_TS0          0uL
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBU_TS1          1uL
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBU_TS2          2uL
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_CNTS             3uL

#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TPWM             0uL      // PWM Measurement Mode (TPWM)
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TPIM             1uL      // Pulse Integration Mode (TPIM)
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TIEM             2uL      // Input Event Mode (TIEM)
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TIPM             3uL      // Input Prescaler Mode (TIPM)
#define RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBCM             4uL      // Bit Compression Mode (TBCM)

// CGM Register content for clock multiplexer.
#define RBA_ADCDSJDP_CGM_CLOCK_OSCILLATOR               0uL       // 16MHz int. RC osc.
#define RBA_ADCDSJDP_CGM_CLOCK_CRYSTAL                  1uL       // 20MHz external crystal osc.
#define RBA_ADCDSJDP_CGM_CLOCK_PLL0PHI                  2uL       // PLL0 PHI (value see RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ)

// Values of modulator frequency from data sheet.
#define RBA_ADCDSJDP_FRQ_MOD_MIN                        14uL      // Minimum of modulator frequency (MHz).
#define RBA_ADCDSJDP_FRQ_MOD_MAX                        16uL      // Maximum of modulator frequency (MHz).
#define RBA_ADCDSJDP_FRQ_OSCILLATOR                     16uL      // The frequency of the internal oscillator (MHz).
#define RBA_ADCDSJDP_FRQ_CRYSTAL                        20uL      // The frequency of the quartz (MHz).

// Calculate modulator clock divider for compare.
// If the divider has a remainder the value is ok, otherwise subtract 1. This is required because
// the resultant sigma delta ADC clock will have a period (DIV + 1) times of auxiliary clock.
#define RBA_ADCDSJDP_CALC_DIVIDER(frqIn, frqMod)        (((frqIn) / (frqMod)) - ((((frqIn) % (frqMod)) != 0uL) ? 0uL : 1uL))

// Applicable to SIUL2 MSCR registers: Analog Pad Control, put on for analog inputs.
#define RBA_ADCDSJDP_PRV_MSCR_APC                       (1u << RBA_REG_SIUL2_MSCRx_APC_POS)

// Definitions for calibration process
///////////////////////////////////////

// The range 62259 is the 95% value of 65536 which is the maximum available range from -32768...+32767.
#define RBA_ADCDSJDP_RANGE                              62259uL

// Define the number of samples which are used for average value calculation.
#define RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES        16uL
// The overall size of the calibration buffer.
#define RBA_ADCDSJDP_PRV_CALIBBUFFER_SIZE               64      // for modification: modify RBA_ADCDSJDP_PRV_CALIBBUFFER_ADDRESSBITS, too
#define RBA_ADCDSJDP_PRV_CALIBBUFFER_ADDRESSBITS        7uL       // number of toggling Bits for 2 x RBA_ADCDSJDP_PRV_CALIBBUFFER_SIZE (buffer is uint16)
// Throw away these number of measurements before evaluation.
// Note: It takes 23 samples before the offset measurement becomes stable!
#define RBA_ADCDSJDP_PRV_INVALID_MEASUREMENTS           23uL
// The DMA samples and counter value.
// Note: For cut1 and cut2 devices 1 must be added to counter to ensure that the required number becomes equal if odd.
//       The reason is the malfunction of the FIFO which triggers every second conversion only.
#define RBA_ADCDSJDP_PRV_DMA_SAMPLES                    (RBA_ADCDSJDP_PRV_INVALID_MEASUREMENTS + RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES)
#define RBA_ADCDSJDP_PRV_DMA_SAMPLE_COUNTER             (RBA_ADCDSJDP_PRV_DMA_SAMPLES + 1uL)

// The absolute maximum of sample time before timeout error will break calibration part.
// Note: The maximum time is about (RBA_ADCDSJDP_PRV_DMA_SAMPLE_COUNTER * 1/(output_sample_rate)) which is 1280us @31.25kHz.
#define RBA_ADCDSJDP_CALIB_TIMEOUT_TICKS                (MCU_RB_US_TO_TICKS(2000uL))

#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
#   define RBA_ADCDSJDP_INTC_DMA1_IRQ                      53u
#   define RBA_ADCDSJDP_INTC_DMA0_IRQ                      (RBA_ADCDSJDP_INTC_DMA1_IRQ + 64u)
#else
// This is the IRQ offset of the first DMA channel in the interrupt controller.
// The tables match for devices 2, 3 and 4.
#   define RBA_ADCDSJDP_INTC_DMA0_IRQ                      53u
#   define RBA_ADCDSJDP_INTC_DMA1_IRQ                      (RBA_ADCDSJDP_INTC_DMA0_IRQ + 64u)
#endif
// Note that define for RBA_REG_INTC_PSRx_SWTA_POS is wrong at this moment.
#define RBA_ADCDSJDP_INTC_PSRx_SWTA_POS                 8uL       // RBA_REG_INTC_PSRx_SWTA_POS

// The upper and lower bound of the gain factor
#define RBA_ADCDSJDP_GAIN_CALIBRATION_DEVIATION         10uL // in %
#define RBA_ADCDSJDP_GAIN_CALIBRATION_DIVIDER_MIN       (RBA_ADCDS_GAIN_CALIBRATION_DIVIDER - (RBA_ADCDS_GAIN_CALIBRATION_DIVIDER/RBA_ADCDSJDP_GAIN_CALIBRATION_DEVIATION))
#define RBA_ADCDSJDP_GAIN_CALIBRATION_DIVIDER_MAX       (RBA_ADCDS_GAIN_CALIBRATION_DIVIDER + (RBA_ADCDS_GAIN_CALIBRATION_DIVIDER/RBA_ADCDSJDP_GAIN_CALIBRATION_DEVIATION))
#define RBA_ADCDSJDP_IMPROVED_GAINCALIB_DIVIDER_MIN     (RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER - (RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER/RBA_ADCDSJDP_GAIN_CALIBRATION_DEVIATION))
#define RBA_ADCDSJDP_IMPROVED_GAINCALIB_DIVIDER_MAX     (RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER + (RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER/RBA_ADCDSJDP_GAIN_CALIBRATION_DEVIATION))

// The upper and lower bound of the offset is 1% (uncalibrated accuracy is 0.4%)
#define RBA_ADCDSJDP_OFFSET_CALIBRATION_MIN             (0 - (sint32)(RBA_ADCDSJDP_RANGE/100uL))
#define RBA_ADCDSJDP_OFFSET_CALIBRATION_MAX             (0 + (sint32)(RBA_ADCDSJDP_RANGE/100uL))

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

typedef enum
{
    RBA_ADCDSJDP_STEP_IDLE,
    RBA_ADCDSJDP_STEP_GAIN_I,
    RBA_ADCDSJDP_STEP_GAIN_II,
    RBA_ADCDSJDP_STEP_OFFSET
} rba_AdcDsJdp_CalibStep_ten;

//- External variables --------------------------------------------------------

#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

// Pointer to configuration.
const rba_AdcDs_ConfigType* rba_AdcDsJdp_Config_pcst;

// The info table where values should be written to.
// This will be created and it's length must match all available hardware units.
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
rba_AdcDs_InfoEntry_tst rba_AdcDsJdp_infoTable_st[RBA_ADCDSJDP_NUM_UNITS+1];
#else
rba_AdcDs_InfoEntry_tst rba_AdcDsJdp_infoTable_st[RBA_ADCDSJDP_NUM_UNITS];
#endif

#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"


#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
// Table ensures index access to HW units. The reason for this is the fact that
// JDP SDADC units are scattered over internal memory.
const rba_AdcDsJdp_SDADC_Dev2_Unit_tst rba_AdcDsJdp_Units_cst =
{
    {

    // Access must match Adc_Rb_HwUnitType definitions.
    &SDADC_0,
    NULL_PTR,
    NULL_PTR,
    &SDADC_3,

    },
};

#else

// Table ensures index access to HW units. The reason for this is the fact that
// JDP ADC units are scattered over internal memory.
const rba_Reg_SDADC_Unit_tst rba_AdcDsJdp_Units_cst =
{
    {

    &SDADC_0,

    &SDADC_1,
    &SDADC_2,
    &SDADC_3,
    &SDADC_4,
    &SDADC_5,

#if (RBA_REG_SDADC_NUM_UNIT > 6)

    &SDADC_6,
    &SDADC_7,
    &SDADC_8,
    &SDADC_9,

#endif

    },
};

#endif
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"

//- Variables -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
//! \brief The oversampling rates (OSRs) available for JDP.
//! \note: The offset inside this structure is the content for the MCR register field.
static const rba_AdcDs_DecimationRate_tuo rba_AdcDsJdp_OsrTable_auo[RBA_ADCDSJDP_OSR_TAB_LENGTH] =
{
     24,     28,     32,     36,
     40,     44,     48,     56,
     64,     72,     75,     80,
     88,     96,    112,    128,
    144,    160,    176,    192,
    224,    256,
};

//! Group delay for OSRs from upper rba_AdcDsJdp_OsrTable_auo.
//! The values are the number of Tclk clocks (Tclk is fADCD_M / 2). Clock fADCD_M is 16MHz always
//! which is equivalent to 62.5ns period time.
//###################################################################################
// Note: Changes to the content of this table shall increment the value of the macro
// RBA_ADCDS_OSD_CORRECTION_VERSION!
//###################################################################################
//! Note1: Round up to full ns!
//! Note2: There is an additional delay of 0.5 * (sample times + 2.5), therefore (OSR+2,5)*0.5 was added to delay cycles from data sheet.
//! Note3: PBCLK (Dev2: 40MHz, other devices 50MHz) leads to additional delay of 2.5 clocks.
static const uint32 rba_AdcDsJdp_GroupDelayTable_u32[RBA_ADCDSJDP_OSR_TAB_LENGTH] =
{
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
      31156,    // (uint32)((( 235.5 + ( 24 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 24
      36344,    // (uint32)((( 275   + ( 28 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 28
      41531,    // (uint32)((( 314.5 + ( 32 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 32
      46719,    // (uint32)((( 354   + ( 36 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 36
      51906,    // (uint32)((( 393.5 + ( 40 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 40
      57094,    // (uint32)((( 433   + ( 44 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 44
      62281,    // (uint32)((( 472.5 + ( 48 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 48
      72656,    // (uint32)((( 551.5 + ( 56 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 56
      83031,    // (uint32)((( 630.5 + ( 64 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 64
      93406,    // (uint32)((( 709.5 + ( 72 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 72
      98156,    // (uint32)((( 746   + ( 75 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 75
     103781,    // (uint32)((( 788.5 + ( 80 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 80
     114156,    // (uint32)((( 867.5 + ( 88 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 88
     124531,    // (uint32)((( 946.5 + ( 96 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 96
     145281,    // (uint32)(((1104.5 + (112 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 112
     166031,    // (uint32)(((1262.5 + (128 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 128
     186781,    // (uint32)(((1420.5 + (144 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 144
     207531,    // (uint32)(((1578.5 + (160 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 160
     228281,    // (uint32)(((1736.5 + (176 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 176
     249031,    // (uint32)(((1894.5 + (192 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 192
     290531,    // (uint32)(((2210.5 + (224 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 224
     332031,    // (uint32)(((2526.5 + (256 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.04) + 0.5),      // OSR = 256
#else
      31144,    // (uint32)((( 235.5 + ( 24 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 24
      36331,    // (uint32)((( 275   + ( 28 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 28
      41519,    // (uint32)((( 314.5 + ( 32 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 32
      46706,    // (uint32)((( 354   + ( 36 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 36
      51894,    // (uint32)((( 393.5 + ( 40 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 40
      57081,    // (uint32)((( 433   + ( 44 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 44
      62269,    // (uint32)((( 472.5 + ( 48 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 48
      72644,    // (uint32)((( 551.5 + ( 56 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 56
      83019,    // (uint32)((( 630.5 + ( 64 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 64
      93394,    // (uint32)((( 709.5 + ( 72 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 72
      98144,    // (uint32)((( 746   + ( 75 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 75
     103769,    // (uint32)((( 788.5 + ( 80 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 80
     114144,    // (uint32)((( 867.5 + ( 88 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 88
     124519,    // (uint32)((( 946.5 + ( 96 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 96
     145269,    // (uint32)(((1104.5 + (112 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 112
     166019,    // (uint32)(((1262.5 + (128 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 128
     186769,    // (uint32)(((1420.5 + (144 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 144
     207519,    // (uint32)(((1578.5 + (160 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 160
     228269,    // (uint32)(((1736.5 + (176 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 176
     249019,    // (uint32)(((1894.5 + (192 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 192
     290519,    // (uint32)(((2210.5 + (224 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 224
     332019,    // (uint32)(((2526.5 + (256 + 2.5) * 0.5) * 62.5 * 2) + (2.5 / 0.05) + 0.5),      // OSR = 256
#endif
};

#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"

#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
#if (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)
static const uint32 rba_AdcDsJdp_SFR_Value_u32 = (1uL << RBA_REG_SDADC_SFR_DFORF_POS) | (1uL << RBA_REG_SDADC_SFR_DFFF_POS);
static uint32 rba_AdcDsJdp_CDR_Value_u32;
#endif // (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)
#endif // (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
// DMA which is used for current calibration cycle.
static uint8 rba_AdcDsJdp_Prv_dmaUnit_u8;
static uint8 rba_AdcDsJdp_Prv_dmaChannel_u8;
static uint8 rba_AdcDsJdp_Prv_dmaGtmUnit_u8;
static uint8 rba_AdcDsJdp_Prv_dmaGtmChannel_u8;

// Save current register content before calibration is started.
static rba_Reg_DMA_Tcd_Reg_tst rba_AdcDsJdp_Prv_dmaSave_st;
static rba_Reg_DMA_Tcd_Reg_tst rba_AdcDsJdp_Prv_dmaGtmSave_st;
static rba_Reg_SDADC_tst rba_AdcDsJdp_Prv_unitSettings_st;

// Hold cumulated values for multistep evaluation.
static sint32 rba_AdcDsJdp_Prv_sumValues_s32;

#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
static rba_AdcDsJdp_CalibStep_ten rba_AdcDsJdp_CalibStep_en = RBA_ADCDSJDP_STEP_IDLE;
#endif

#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
// Calibration results will be stored here:
RBA_MEMLAY_USE_SYSRAM_A128(static sint16, rba_AdcDsJdp_Prv_calibBuffer_as16[RBA_ADCDSJDP_PRV_CALIBBUFFER_SIZE]);
#endif

//- Declarations --------------------------------------------------------------


//- Local functions ------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

static Std_ReturnType rba_AdcDsJdp_Prv_SetModulatorClockDivider(rba_AdcDs_Divider_tuo clkDivider_uo);
static void rba_AdcDsJdp_Prv_StartNewCycle(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, boolean restartDmaFromTop_b);

#if (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)
static void rba_AdcDsJdp_StartupCalibration(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
#endif

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
static Std_ReturnType rba_AdcDsJdp_PrepareCalibAndStartGainMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsJdp_EvaluateGainPAndStartGainNMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsJdp_EvaluateGainNAndStartOffsetMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsJdp_EvaluateOffsetAndFinalizeMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsJdp_EvaluateCalibrationResults(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static Std_ReturnType rba_AdcDsJdp_Prv_IsMeasurementFinished(void);
static sint32 rba_AdcDsJdp_Prv_GetCalibMeasurementSum(void);
static void rba_AdcDsJdp_StartDMAForCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, uint32 numberOfSamples_u32);
#endif

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
#if (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)
static void rba_AdcDsJdp_Prv_InitializeGatingWorkaround(rba_AdcDs_HwUnitType hwUnit_en, uint8 unitValueDma_u8, uint8 channelValueDma_u8);
#endif
#endif

// For DMA transfers the number of toggling address bits will be limited for safe operation.
// This helper function calculates the changing bits next to following 2**n buffer size.
// @p: bufferLength_u32 - the length of the DMA buffer
// @p: dataWidth_u32 - the transfer data width (8Bit -> 1; 16Bit -> 2; 32Bit -> 4) given by sizeof operator
// @r: the number of toggling address bits
LOCAL_INLINE uint32 rba_AdcDsJdp_Prv_GetNumberOfTogglingDmaAddressBits(const uint32 bufferLength_u32, const uint32 dataWidth_u32)
{
    uint32 tmpBufferLength_u32 = 1;

    // The number of toggling bits to represent one transfer in format of data width.
    uint32 togglingBits_u32 = dataWidth_u32 >> 1uL;

    // Calculates the number of bits which may change. Note that check for overflow is not required,
    // there is not enough RAM available on devices.
    while (bufferLength_u32 > tmpBufferLength_u32)
    {
        togglingBits_u32++;
        tmpBufferLength_u32 <<= 1uL;
    }

    return togglingBits_u32;
}

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
// The converter stops writing conversion results to FIFO as long as the error flags are set.
// So it is required to call this inline function where ever conversion overflow is possible.
LOCAL_INLINE void rba_AdcDsJdp_Prv_FreeBlockedResultWriting(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{

#if (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)

    ///////////////////////////////////////////////////////////////////////////////////////////////
    // Note:
    // If the gating mode is used and the related workaround is in progress the blocking must not be
    // solved here. It is done by workaround-DMA. If the code will be executed anyway there is an
    // additional DMA transfer of the value because the resetting of DFORF leads to new conversion
    // results and therefore to one HW trigger to DMA which cannot be reset.
    ///////////////////////////////////////////////////////////////////////////////////////////////
    if ((unit_pcst->gateLine_en == RBA_ADCDS_GATE_OFF) || (unit_pcst->gateLevel_en == RBA_ADCDS_GATE_LEVEL_OFF))

#endif
    {
        // Get the hardware unit from logical unit.
        rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

        // Clean complete FIFO (dephth 16) by dummy read.
        sint32 count_s32 = 16;
        while (count_s32 > 0)
        {
            SDADC.UNIT[hwUnit_en]->CDRODA0;
            count_s32--;
        }

        // Reset possible errors for writing next conversion results.
        SDADC.UNIT[hwUnit_en]->SFR = (1uL << RBA_REG_SDADC_SFR_DFORF_POS) | (1uL << RBA_REG_SDADC_SFR_DFFF_POS);
    }
}
#endif

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
// The same function as rba_AdcDsJdp_Prv_FreeBlockedResultWriting for use during calibration.
// The code has to be executed without any workaround restrictions.
LOCAL_INLINE void rba_AdcDsJdp_Prv_FreeBlockedResultWritingInCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Clean complete FIFO (dephth 16) by dummy read.
    sint32 count_s32 = 16;
    while (count_s32 > 0)
    {
        SDADC.UNIT[hwUnit_en]->CDRODA0;
        count_s32--;
    }

    // Reset possible errors for writing next conversion results.
    SDADC.UNIT[hwUnit_en]->SFR = (1uL << RBA_REG_SDADC_SFR_DFORF_POS) | (1uL << RBA_REG_SDADC_SFR_DFFF_POS);
}
#endif

//- Functions -----------------------------------------------------------------

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
#if (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)
static void rba_AdcDsJdp_Prv_InitializeGatingWorkaround(rba_AdcDs_HwUnitType hwUnit_en, uint8 unitValueDma_u8, uint8 channelValueDma_u8)
{
    uint8 dmaUnitCDR_u8;
    uint8 dmaChannelCDR_u8;
    uint8 dmaUnitSFR_u8;
    uint8 dmaChannelSFR_u8;
    uint8 dmaUnitValueDma_u8;
    uint8 dmaChannelValueDma_u8;
    static uint32 channelValueDmaMarker_u32[RBA_ADCDS_HW_UNIT_MAX];

    // Every unit must hold own value transferring DMA.
    // Note: The DMA register has a width of 8 bit. Unfortunately the DMA cannot write to 8-bit peripherals
    // without ECC problems. Therefore the 32-bit access is used. The NOP bits of the surrounding registers
    // will be set to 1 to ensure that nothing will be modified there. Write to the uint32 base address
    // of the block (which is SERQ register)
    channelValueDmaMarker_u32[hwUnit_en] =  ((uint32)channelValueDma_u8 << 24uL) | 0x00808080u;

    /* MR12 RULE 10.1, 10.3, 13.5 VIOLATION:
       Variable rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWAx_u8 is casted from enum to uint8 during initialization.
       Therefore it is possible here to use it here as an enum.
       Function free of side effects, returns internal information only, of interest only if pointer to gating DMA is valid. */
    if (    (rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst != NULL_PTR)
         && (rba_Dma_GetIdx(rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWA1_u8, &dmaUnitCDR_u8, &dmaChannelCDR_u8) == E_OK)
         && (rba_Dma_GetIdx(rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWA2_u8, &dmaUnitSFR_u8, &dmaChannelSFR_u8) == E_OK)
         && (rba_Dma_GetIdx(rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWA3_u8, &dmaUnitValueDma_u8, &dmaChannelValueDma_u8) == E_OK)
         && ((dmaUnitCDR_u8 == dmaUnitSFR_u8) && (dmaUnitCDR_u8 == dmaUnitValueDma_u8)))
    {
        // Read from CDR register to dummy value
        // Note: The FIFO must be cleared completely (16x). The reason is that it will be filled
        //       although the gate is inactive. The values will come out immediately after next active gate.
        /////////////////////////////////////////////////////////////////////////////////////////////////////

        // Source address for DMA is the result register, clear offset.
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].SADDR = (uint32)&SDADC.UNIT[hwUnit_en]->CDRODA0;

        // Do not increment source/destination addresses.
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].SOFF = 0;
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].DOFF = 0;

        // Set transfer attributes:
        // - source address 32-bit, fix
        // - destination address 32-bit, fix
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].ATTR = (uint16)(  (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                                                       | (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));

        // Destination is buffer.
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Pointer assignment to a register requires cast. */
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].DADDR = (uint32)&rba_AdcDsJdp_CDR_Value_u32;

        // The minor loop counter holds the number of !!! B Y T E S !!! per DMA request.
        // Note: The FIFO must be cleared completely (16x).
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].NBYTES_MLX = 16uL * sizeof(rba_AdcDsJdp_CDR_Value_u32);

        // enable channel preemption for _WA1 workaround DMA
        eDMA_PTR(dmaUnitCDR_u8)->DCHPRI[dmaChannelCDR_u8] |= (uint8)(1u << RBA_REG_DMA_DCHPRIx_ECP_POS);

        // Link channels
        /////////////////

        // The major loop counter holds the number of DMA requests per trigger.
        // Load the beginning iteration count (BITER) register and the counter register.
        // Enables master for channel-to-channel linking on minor loop complete.
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].BITER_ELINKX =   (uint16)(1uL << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS)
                                                                      | (uint16)((uint16)dmaChannelSFR_u8 << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS)
                                                                      | (uint16)(1uL << RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS);
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].CITER_ELINKX =   (uint16)(1uL << RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_POS)
                                                                      | (uint16)((uint16)dmaChannelSFR_u8 << RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS)
                                                                      | (uint16)(1uL << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS);

        // Major link stuff.
        // NOTE: The minor link is supressed if a major link is coming up. Therefore
        //       both links has to be enabled to ensure complete transmission.
        eDMA_PTR(dmaUnitCDR_u8)->TCD[dmaChannelCDR_u8].CSR = (uint16)((uint16)dmaChannelSFR_u8 << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS)
                                                                    | (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS);

        // Write to SFR register to reset DFORF
        ////////////////////////////////////////

        // Source address for DMA is the result register, clear offset.
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Pointer assignment to a register requires cast. */
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].SADDR = (uint32)&rba_AdcDsJdp_SFR_Value_u32;

        // Do not increment source/destination addresses.
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].SOFF = 0;
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].DOFF = 0;

        // Set transfer attributes:
        // - source address 32-bit, fix
        // - destination address 32-bit, fix
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].ATTR = (uint16)(  (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                                                       | (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));

        // Destination is buffer.
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].DADDR = (uint32)&SDADC.UNIT[hwUnit_en]->SFR;

        // The minor loop counter holds the number of !!! B Y T E S !!! per DMA request.
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].NBYTES_MLX = sizeof(rba_AdcDsJdp_SFR_Value_u32);

        // Link channels
        /////////////////

        // The major loop counter holds the number of DMA requests per trigger.
        // Load the beginning iteration count (BITER) register and the counter register.
        // Enables master for channel-to-channel linking on minor loop complete.
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].BITER_ELINKX =   (uint16)(1uL << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS)
                                                                      | (uint16)((uint16)dmaChannelValueDma_u8 << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS)
                                                                      | (uint16)(1uL << RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS);
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].CITER_ELINKX =   (uint16)(1uL << RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_POS)
                                                                      | (uint16)((uint16)dmaChannelValueDma_u8 << RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS)
                                                                      | (uint16)(1uL << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS);

        // Major link stuff.
        // NOTE: The minor link is supressed if a major link is coming up. Therefore
        //       both links has to be enabled to ensure complete transmission.
        eDMA_PTR(dmaUnitSFR_u8)->TCD[dmaChannelSFR_u8].CSR = (uint16)((uint16)dmaChannelValueDma_u8 << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS)
                                                                    | (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS);

        // Enable transfer DMA
        ///////////////////////

        // Source address for DMA is the result register, clear offset.
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Pointer assignment to a register requires cast. */
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].SADDR = (uint32)&channelValueDmaMarker_u32[hwUnit_en];

        // Do not increment source/destination addresses.
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].SOFF = 0;
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].DOFF = 0;

        // Set transfer attributes:
        // - source address 32-bit, fix
        // - destination address 32-bit, fix
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].ATTR = (uint16)(  (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                                                                 | (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));

        // Destination is the uint32 base address of the block.
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].DADDR = (uint32)&eDMA_PTR(unitValueDma_u8)->SERQ;

        // The minor loop counter holds the number of !!! B Y T E S !!! per DMA request.
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].NBYTES_MLX = sizeof(uint32);

        // The major loop counter holds the number of DMA requests before SW interrupt will appear.
        // Load the beginning iteration count (BITER) register and the counter register.
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].BITER_ELINKX = 1;
        eDMA_PTR(dmaUnitValueDma_u8)->TCD[dmaChannelValueDma_u8].CITER_ELINKX = 1;

        // Enable DMA
        //////////////

        eDMA_PTR(dmaUnitSFR_u8)->SERQ = dmaChannelSFR_u8 & 0x3Fu;
        eDMA_PTR(dmaUnitCDR_u8)->SERQ = dmaChannelCDR_u8 & 0x3Fu;
        eDMA_PTR(dmaUnitValueDma_u8)->SERQ = dmaChannelValueDma_u8 & 0x3Fu;
    }
}
#endif
#endif

///////////////////////////////////////////////////////////////////////////////
//! \brief Initialize processor specific stuff.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param configuration_pcst: Pointer to post-build configuration.
//!
//! \return E_OK if the initialization was successful, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post AdcDsJdp is ready for use.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_Init(const rba_AdcDs_ConfigType* configuration_pcst)
{
    Std_ReturnType retValue_uo = E_OK;
    uint32 syncStartChannels_u32 = 0;

    // Common settings
    ///////////////////
    rba_AdcDsJdp_Config_pcst = configuration_pcst;

    // Set the clock frequency to ADC <= 16MHz using CGM. PLL0 PHI as clock source is set
    // from boot loader (see rba_BootCtrl_Cfg.h), so do not touch MC_CGM.AC0_SC!
    // NOTE: 1.) There is an internal prescaler DIV2, so modulator clock is always <= 8MHz.
    //       2.) The Modulator clock is a global setting for  A L L  Jdp-SDADCs.
    ////////////////////////////////////////////////////////////////////////////////////////
    //MC_CGM.AC0_DC[1] = 0x80040000;       // Enable auxiliary clock 0 divider 2, DIV == 5 (80MHz / 5 ==> 16MHz / 2 ==> 8MHz)
    retValue_uo = rba_AdcDsJdp_Prv_SetModulatorClockDivider(configuration_pcst->globalConfig_pcst->clkDivider_uo);

    if (retValue_uo == E_OK)
    {
        rba_AdcDs_Cfg_UnitNumber_ten unitIndex_en;

        // Unit settings.
        //////////////////
        /* MR12 RULE 10.1 VIOLATION:
           It is ensured by enum definition that the enum constants start with 0.
           Increment operation therefore starts with 0 in this for-loop context. */
        for (unitIndex_en = RBA_ADCDS_CFG_RBA_ADCDSHWUNIT_FIRST_UNIT; (uint32)unitIndex_en < (uint32)configuration_pcst->numberOfUnits_u8; unitIndex_en++)
        {
            uint32 dmod_u32;
            Std_ReturnType tmpValue_uo;
            const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &configuration_pcst->unitConfig_pcst[unitIndex_en];
            rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

            // DMA stuff.
            uint8 dmaUnit_u8;
            uint8 dmaChannel_u8;

            // Copy configuration to local data.
            /////////////////////////////////////
            rba_AdcDsJdp_infoTable_st[hwUnit_en].unit_u32 = (uint32)unitIndex_en;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32 = configuration_pcst->bufferConfig_pcst[unitIndex_en].bufferSize_u32;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferPtr_st.adcValue_puo = configuration_pcst->bufferConfig_pcst[unitIndex_en].bufferPtr_st.adcValue_puo;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferPtr_st.gtmValue_puo = configuration_pcst->bufferConfig_pcst[unitIndex_en].bufferPtr_st.gtmValue_puo;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = RBA_ADCDS_GAIN_CALIBRATION_DIVIDER;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].offsetCorrection_s32 = 0;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_INITIALIZED;
            rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en = RBA_ADCDS_CALIB_DEFAULT;

            // Clear module configuration.
            // Negative input terminal is biased with VREFN.
            //////////////////////////////////////////////////////////////////////////////////////////
            // NOTE: JDP and IFX uses only 95% of the maximum value range to avoid overflow problems.
            //       The JDP has to be set to gain calibration mode permamently to get this.
            //////////////////////////////////////////////////////////////////////////////////////////
            SDADC.UNIT[hwUnit_en]->MCR = (1u << RBA_REG_SDADC_MCR_GECEN_POS);

            // Connect configured channels to half-scale bias through a 100k resistor.
            /* MR12 RULE 12.2 VIOLATION:
               Shift is ok because destination is 32 bit wide. */
            SDADC.UNIT[hwUnit_en]->CSR = ((uint8)unit_pcst->biasMask_u16) << RBA_REG_SDADC_CSR_BIASEN_POS;

            // No Trigger!!!!!
            // Clear module configuration and sample trigger on every rising edge.
            // SDADC.UNIT[hwUnit_en]->MCR =   (1u << RBA_REG_SDADC_MCR_TRIGEN_POS)
            //                             | (0x01u << RBA_REG_SDADC_MCR_TRIGEDSEL_POS);

            // Set complete configuration.
            ///////////////////////////////
            tmpValue_uo = rba_AdcDsJdp_SetInputSignal(unitIndex_en, unit_pcst->inputSignal_en, unit_pcst->inputReference_en)
                          | rba_AdcDsJdp_SetGain(unitIndex_en, unit_pcst->gain_en)
                          | rba_AdcDsJdp_SetFilterParameters(unitIndex_en, unit_pcst->filterParameters_pcst);

            // Do not evaluate return value, function is called for every unit.
            (void)rba_AdcDsJdp_SetMuxChannel(unitIndex_en, unit_pcst->muxChannel_en);

            if (tmpValue_uo != E_OK)
            {
                // Something went wrong.
                retValue_uo = E_NOT_OK;
                RBA_BSWSRV_DEBUG_HALT();
            }

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_OFF)
            // Disable data FIFO (use buffer mode) and enable data override feature.
            SDADC.UNIT[hwUnit_en]->FCR = 1uL << RBA_REG_SDADC_FCR_FOWEN_POS;

            // Use WDG threshold for event detection.
            SDADC.UNIT[hwUnit_en]->WTHHLR =   (0uL << RBA_REG_SDADC_WTHHLR_THRH_POS)
                                            | (1uL << RBA_REG_SDADC_WTHHLR_THRL_POS);

            // Data FIFO Full DMA/Interrupt Request Enable.
            SDADC.UNIT[hwUnit_en]->RSER = 1uL << RBA_REG_SDADC_RSER_WTHDIRE_POS;

            // Enable WDG.
            SDADC.UNIT[hwUnit_en]->MCR |= 1uL << RBA_REG_SDADC_MCR_WDGEN_POS;
#else
            // Enable data FIFO with depth 1.
            SDADC.UNIT[hwUnit_en]->FCR = (1uL << RBA_REG_SDADC_FCR_FTHLD_POS) | (1uL << RBA_REG_SDADC_FCR_FE_POS);

            // Data FIFO Full DMA/Interrupt Request Enable.
            SDADC.UNIT[hwUnit_en]->RSER = 1uL << RBA_REG_SDADC_RSER_DFFDIRE_POS;
#endif

            // Reset the complete SDADC status info.
            SDADC.UNIT[hwUnit_en]->SFR = (1uL << 4uL)                                  // RBA_REG_SDADC_SFR_WTHH_POS
                                          | (1uL << 3uL)                               // RBA_REG_SDADC_SFR_WTHL_POS
                                          | (1uL << RBA_REG_SDADC_SFR_DFORF_POS)
                                          | (1uL << RBA_REG_SDADC_SFR_DFFF_POS);

            // Set DMA for buffer mode.
            ////////////////////////////

            //#################################################################################################
            // NOTE: The DMA requires the dedicated "End Of Conversion" (EOC) trigger source in configuration!
            // There are 2 modes of operation:
            // 1.) Normal conversion:
            //       - DMA for value transfer connected to EOC
            // 2.) Conversion with time/angle detection:
            //       Connection of DMAs depends on whether workaround is active or not.
            //
            //       Without workaround:
            //       - primary DMA for value transfer linked to secondary DMA
            //       - secondary DMA for time/angle transfer connected to EOC
            //
            //       With workaround:
            //       - TIM trigger connected to EOC
            //       - primary DMA for time/angle transfer connected to TIM IRQ
            //       - secondary DMA for value transfer linked to primary DMA
            //#################################################################################################

            /* MR12 RULE 13.5 VIOLATION:
               Function free of side effects, returns internal information only. */
            if ((unit_pcst->outputMode_en != RBA_ADCDS_OUTPUT_NONE)
                 && (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK))
            {

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_OFF)
                // Use DMA for request handling.
                SDADC.UNIT[hwUnit_en]->RSER |= (1uL << RBA_REG_SDADC_RSER_WTHDIRS_POS);
#else
                // Use DMA for request handling.
                SDADC.UNIT[hwUnit_en]->RSER |= (1uL << RBA_REG_SDADC_RSER_DFFDIRS_POS);
#endif

                // Set gating mechanism if required.
                switch (unit_pcst->gateLine_en)
                {
                    case RBA_ADCDS_GATE_OFF:
                        break;

                    default:
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
#if (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)
                        rba_AdcDsJdp_Prv_InitializeGatingWorkaround(hwUnit_en, dmaUnit_u8, dmaChannel_u8);
#endif
#endif
                        SDADC.UNIT[hwUnit_en]->RSER |= 1uL << RBA_REG_SDADC_RSER_GDIGE_POS;
                        break;
                }

                // Source address for DMA is the result register, clear offset.
                // Note: The +2 comes from 16-bit read access to 32-bit register!
                //////////////////////////////////////////////////////////////////
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Pointer assignment to a register requires cast. */
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].SADDR = (uint32)&SDADC.UNIT[hwUnit_en]->CDRODA0 + 2u;

                // Do not increment source address.
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].SOFF = 0;

                // Set transfer attributes:
                // - source address 16-bit, fix, address modulo disabled
                // - destination address 16-bit, may change within the 2**n buffer size
                dmod_u32 = rba_AdcDsJdp_Prv_GetNumberOfTogglingDmaAddressBits(rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32, sizeof(rba_AdcDs_AdcValue_tuo));
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].ATTR = (uint16)( (RBA_ADCDSJDP_DMA_TCD_TSIZE_16 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                                                        | (dmod_u32 << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)
                                                                        | (RBA_ADCDSJDP_DMA_TCD_TSIZE_16  << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));

                // Destination is buffer.
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Pointer assignment to a register requires cast. */
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].DADDR = (uint32)rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferPtr_st.adcValue_puo;

                // Increment destination address with result width.
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].DOFF = sizeof(rba_AdcDs_AdcValue_tuo);

                // The minor loop counter holds the number of !!! B Y T E S !!! per DMA request.
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].NBYTES_MLX = sizeof(rba_AdcDs_AdcValue_tuo);

                // The major loop counter holds the number of DMA requests before SW interrupt will appear.
                // Load the beginning iteration count (BITER) register and the counter register.
                if (unit_pcst->eventCount_u32 > 0uL)
                {
                    // Interrupts depends on event counter setting.
                    eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].BITER_ELINKX = (uint16)(unit_pcst->eventCount_u32 << RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS);
                    eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CITER_ELINKX = (uint16)(unit_pcst->eventCount_u32 << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS);
                }
                else
                {
                    // Set counters to buffer wrap around.
                    eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].BITER_ELINKX = (uint16)(rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32 << RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS);
                    eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CITER_ELINKX = (uint16)(rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32 << RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS);
                }

                // For linear mode the channels ERQ bit is cleared when the major loop is complete.
                eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CSR = (unit_pcst->bufferMode_en == RBA_ADCDS_BUFFER_MODE_LINEAR) ? (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS) : (uint16)0uL;

                // Enable interrupt if either notification or runtime calibration is required.
                if (   (unit_pcst->unitNotification_pfct != NULL_PTR)
                    || (((uint32)unit_pcst->calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_TRIGGERED) > 0uL))
                {
                    // Interrupt after each major loop for CPUx, OS defined service requests will be used.
                    eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CSR |= (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
                }

                // Set GTM connection for angle/timer capture.
                ///////////////////////////////////////////////
                if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
                {
                    uint8 gtmModule_u8;
                    uint8 gtmChannel_u8;
                    uint8 gtmDmaUnit_u8;
                    uint8 gtmDmaChannel_u8;

                    // Grab the TIM before DMA settings will be done.
                    /* MR12 RULE 13.5 VIOLATION:
                       Function free of side effects, returns internal information only. */
                    if (    (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModule_u8, &gtmChannel_u8) == E_OK)
                         && (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &gtmDmaUnit_u8, &gtmDmaChannel_u8) == E_OK))
                    {
                        // Generate additional hardware event to be used at SoC level for TIM trigger.
                        SDADC.UNIT[hwUnit_en]->RSER |= (1uL << RBA_REG_SDADC_RSER_CDVEE_POS);

                        // First activate the TIM for the configured purpose.
                        //////////////////////////////////////////////////////
                        // - TIM_MODE is input event mode (TIEM)
                        // - GPR0_SEL is TBU_TS0 for time stamp
                        // - GPR0_SEL is TBU_TS1 for angle detection
                        // - GPR0_SEL is TBU_TS2 for time stamp 2
                        switch (unit_pcst->outputMode_en)
                        {
                            case RBA_ADCDS_OUTPUT_TRIGGER_TIMER:
                                GTM.TIM[gtmModule_u8].CH[gtmChannel_u8].CTRL =   (RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBU_TS0 << RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS) // TBU_TS0 on GPR0_SEL
                                                                               | (RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TIEM << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS);   // TIM mode is TIEM
                                break;

                            case RBA_ADCDS_OUTPUT_TRIGGER_ANGLE:
                                GTM.TIM[gtmModule_u8].CH[gtmChannel_u8].CTRL =   (RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBU_TS1 << RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS) // TBU_TS1 on GPR0_SEL
                                                                               | (RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TIEM << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS);   // TIM mode is TIEM
                                break;

                            case RBA_ADCDS_OUTPUT_TRIGGER_TIMER2:
                                GTM.TIM[gtmModule_u8].CH[gtmChannel_u8].CTRL =   (RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TBU_TS2 << RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS) // TBU_TS2 on GPR0_SEL
                                                                               | (RBA_ADCDSJDP_GTM_TIMx_CHy_CTRL_TIEM << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS);   // TIM mode is TIEM
                                break;

                            default:
                                break;
                        }

#ifndef RBA_ADCDS_TIM0_HIGHRES_ENABLED
                        // Select higher 24 bits of timebase unit always. This only affetcs TIM0 but can be applied to all other
                        // TIMs in general because bit 7 of CTRL register has no special function (is reserved) for all other
                        // TIMs. This is confirmed by the GTM development department.
                        GTM.TIM[gtmModule_u8].CH[gtmChannel_u8].CTRL |= (1uL << RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_POS);
#endif

                        // The TIM interrupt for new values has to be enabled to activate the output line to DMA.
                        // See note above.
                        GTM.TIM[gtmModule_u8].CH[gtmChannel_u8].IRQ_EN = 1u << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;

                        // Source address for DMA is the result register, clear offset.
                        /* MR12 RULE 11.4, 11.6 VIOLATION:
                           Pointer assignment to a register requires cast. */
                        eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].SADDR = (uint32)&GTM.TIM[gtmModule_u8].CH[gtmChannel_u8].GPR0;

                        // Do not increment source address.
                        eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].SOFF = 0;

                        // Set transfer attributes:
                        // - source address 32-bit, fix, address modulo disabled
                        // - destination address 32-bit, may change within the 2**n buffer size
                        dmod_u32 = rba_AdcDsJdp_Prv_GetNumberOfTogglingDmaAddressBits(rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32, sizeof(rba_AdcDs_GtmValue_tuo));
                        eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].ATTR = (uint16)( (RBA_ADCDSJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                                                                      | (dmod_u32 << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)
                                                                                      | (RBA_ADCDSJDP_DMA_TCD_TSIZE_32  << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));

                        // Destination is buffer.
                        /* MR12 RULE 11.4, 11.6 VIOLATION:
                           Pointer assignment to a register requires cast. */
                        eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].DADDR = (uint32)rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferPtr_st.gtmValue_puo;

                        // Increment destination address with result width.
                        eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].DOFF = sizeof(rba_AdcDs_GtmValue_tuo);

                        // The minor loop counter holds the number of !!! B Y T E S !!! per DMA request.
                        eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].NBYTES_MLX = sizeof(rba_AdcDs_GtmValue_tuo);

                        // The major loop counter holds the number of DMA requests before SW interrupt will appear.
                        // Load the beginning iteration count (BITER) register and the counter register.
                        if (unit_pcst->eventCount_u32 > 0uL)
                        {
                            // Interrupts depends on event counter setting.
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].BITER_ELINKX = (uint16)(unit_pcst->eventCount_u32 << RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS);
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].CITER_ELINKX = (uint16)(unit_pcst->eventCount_u32 << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS);
                        }
                        else
                        {
                            // Set counters to buffer wrap around.
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].BITER_ELINKX = (uint16)(rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32 << RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS);
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].CITER_ELINKX = (uint16)(rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferSize_u32 << RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS);
                        }

                        ///////////////////////////////////////////////////////////////////////////////////////////////
                        // NOTE: The link order has to been changed here depending on gate and workaround! This is
                        //       required because the TIM does not support the requested gating function.
                        //
                        // Trigger order for workaround without gating:
                        //       ADCDS --> TIM --> DMA(TIM) ==> DMA(DSADC)
                        //
                        // Trigger order for 1.) workaround with gating and 2.) normal function
                        //       ADCDS --> TIM
                        //         |
                        //         ------> DMA(DSADC) ==> DMA(TIM)
                        //
                        ///////////////////////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
                        if (unit_pcst->gateLine_en == RBA_ADCDS_GATE_OFF)
                        {
                            // Trigger order for workaround without gating
                            ///////////////////////////////////////////////

                            // Enables channel-to-channel linking on minor loop complete.
                            // The main loop counter is already set, the final interrupt will be raised by normal DMA channel.
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].BITER_ELINKX |=   (uint16)(1uL << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS)
                                                                                           | (uint16)((uint16)dmaChannel_u8 << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS);
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].CITER_ELINKX |=   (uint16)(1uL << RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_POS)
                                                                                           | (uint16)((uint16)dmaChannel_u8 << RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS);

                            // Major link stuff.
                            // NOTE: The minor link is supressed if a major link is coming up. Therefore
                            //       both links has to be enabled to ensure complete transmission.
                            // For linear mode the channels ERQ bit is cleared when the major loop is complete.
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].CSR =   (uint16)((uint16)dmaChannel_u8 << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS)
                                                                                 | (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)
                                                                                 | (uint16)((unit_pcst->bufferMode_en == RBA_ADCDS_BUFFER_MODE_LINEAR) ? (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS) : (uint16)0uL);

                        }
                        else
#endif
                        {
                            // Trigger order for 1.) workaround with gating and 2.) normal function
                            ////////////////////////////////////////////////////////////////////////

                            // Enables master for channel-to-channel linking on minor loop complete.
                            // The counters has already been set and must not be overridden here!
                            eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].BITER_ELINKX |=   (uint16)(1uL << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS)
                                                                                     | (uint16)((uint16)gtmDmaChannel_u8 << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS);
                            eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CITER_ELINKX |=   (uint16)(1uL << RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_POS)
                                                                                     | (uint16)((uint16)gtmDmaChannel_u8 << RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS);

                            // Major link stuff.
                            // NOTE: The minor link is supressed if a major link is coming up. Therefore
                            //       both links has to be enabled to ensure complete transmission.
                            // For linear buffer mode the DREQ bit has already been set and must not be overridden here!
                            eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CSR |=   (uint16)((uint16)gtmDmaChannel_u8 << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS)
                                                                            | (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS);
                        }

                        // Enable interrupt if either notification or runtime calibration is required.
                        if (   (unit_pcst->unitNotification_pfct != NULL_PTR)
                            || (((uint32)unit_pcst->calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_TRIGGERED) > 0uL))
                        {
                            // Interrupt after each major loop for CPUx, OS defined service requests will be used.
                            eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].CSR |= (uint16)(1uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
                        }

                        // Activate DMA by request flag enable.
                        eDMA_PTR(gtmDmaUnit_u8)->SERQ = gtmDmaChannel_u8 & 0x3Fu;
                    }
                }

                // Activate DMA by request flag enable.
                eDMA_PTR(dmaUnit_u8)->SERQ = dmaChannel_u8 & 0x3Fu;
            }

#if (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)
            if (((uint32)unit_pcst->calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_INIT) > 0uL)
            {
                rba_AdcDsJdp_StartupCalibration(unitIndex_en);
            }
#endif
            // Handling required for automatic start of selected channels
            //////////////////////////////////////////////////////////////
            if (unit_pcst->autoStartFlag_u8 == 0x01u)
            {
                // Mark all autostart channels here.
                syncStartChannels_u32 |= 1uL << (uint32)unit_pcst->hwUnit_en;
                rba_AdcDsJdp_infoTable_st[unit_pcst->hwUnit_en].state_en = RBA_ADCDS_STATE_RUNNING;

                // Handle TIM. Gtm initialization must run before this.
                if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
                {
                    uint8 gtmModuleNum_u8;
                    uint8 gtmChannelNum_u8;

                    // Start & enable the TIM.
                    if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
                    {
                        // Start.
                        GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_NOTIFY |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
                        GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_EN |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS;
                        // Enable.
                        GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL |= 1uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS;
                    }
                }
            }
        }

        // Finally do a synchronous start of the so configured channels.
        // Note: There is no normal way for absolute synchronous start of the converters. The little trick
        //       is to stop the global clock for all converters and restart after converter start.
        //       !!!!  This can be done  O N L Y   H E R E  !!!!
        ////////////////////////////////////////////////////////////////////////////////////////////////////
        if (syncStartChannels_u32 > 0uL)
        {
            // Disable auxiliary clock 0 divider 1.
            MC_CGM.AC0_DC[1] &= ~(1uL << RBA_REG_MC_CGM_AC0_DC1_DE_POS);
            /* MR12 RULE 10.1 VIOLATION:
               It is ensured by enum definition that the enum constants start with 0.
               Increment operation therefore starts with 0 in this for-loop context. */
            for (unitIndex_en = RBA_ADCDS_CFG_RBA_ADCDSHWUNIT_FIRST_UNIT; (uint32)unitIndex_en < (uint32)configuration_pcst->numberOfUnits_u8; unitIndex_en++)
            {
                const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &configuration_pcst->unitConfig_pcst[unitIndex_en];

                if (unit_pcst->autoStartFlag_u8 == 0x01u)
                {
                    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

                    // Enable modulator.
                    SDADC.UNIT[hwUnit_en]->MCR |= RBA_ADCDSJDP_MCR_MODULATOR_ON;
                    // Reset the SDADC to start a fresh conversion.
                    SDADC.UNIT[hwUnit_en]->RKR = RBA_ADCDSJDP_RESET_KEY;
                }
            }

            // Enable auxiliary clock 0 divider 1.
            MC_CGM.AC0_DC[1] |= (1uL << RBA_REG_MC_CGM_AC0_DC1_DE_POS);
        }

    }
    return retValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Unitialize driver specific stuff.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param none
//!
//! \return E_OK: if driver is set to uninitialized state
//!         E_NOT_OK: if driver is in uninitialized state already
//!
//! \pre none
//!
//! \post AdcDs is ready for use.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_DeInit(void)
{
    Std_ReturnType retValue_uo = E_NOT_OK;

    return retValue_uo;
}


///////////////////////////////////////////////////////////////////////////////
//! \brief Switch input to different signal line types. This will be used for
//! error detection (short circuit) of the input lines.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param inputSignalType_en: Select either single ended input or differential
//! line input.
//! \param inputReference_en: reference level for single ended inputs
//!
//! \return E_OK if the input has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post see note above
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_SetInputSignal(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_InputSignal_ten inputSignal_en, rba_AdcDs_InputReference_ten inputReference_en)
{
    Std_ReturnType returnValue_uo = E_OK;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    switch (inputSignal_en)
    {
        case RBA_ADCDS_SINGLE_ENDED_SIGNAL_POS:

            // Set input according to selected terminal. This line ensures compatibility with IFX.
            SDADC.UNIT[hwUnit_en]->CSR &= ~((uint32)RBA_ADCDS_CHANNEL_1);

            SDADC.UNIT[hwUnit_en]->MCR |= RBA_ADCDSJDP_MCR_SINGLE_ENDED;
            break;

        case RBA_ADCDS_DIFFERENTIAL_SIGNAL:

            // Set input according to even terminal number.
            SDADC.UNIT[hwUnit_en]->CSR &= ~((uint32)RBA_ADCDS_CHANNEL_1);

            // Input reference does not matter for differential mode.
            SDADC.UNIT[hwUnit_en]->MCR &= ~RBA_ADCDSJDP_MCR_SINGLE_ENDED;
            break;

        case RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG:

            /////////////////////////////////////////////////////////////////////////////////
            // Note: RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG
            //       JDP switches the related input terminal to the internal p-input always.
            //       This is different to IFX!
            /////////////////////////////////////////////////////////////////////////////////

            // Set input according to selected terminal. This line ensures compatibility with IFX.
            SDADC.UNIT[hwUnit_en]->CSR |= ((uint32)RBA_ADCDS_CHANNEL_1);

            SDADC.UNIT[hwUnit_en]->MCR |= RBA_ADCDSJDP_MCR_SINGLE_ENDED;
            break;

        default:
            returnValue_uo = E_NOT_OK;
            break;
    }

    // Select input reference voltage according to configuration
    if (inputReference_en == RBA_ADCDS_REFERENCE_VCM)
    {
        // Negative input terminal is biased with VREFP/2 (half-scale bias).
        SDADC.UNIT[hwUnit_en]->MCR |= 1uL << RBA_REG_SDADC_MCR_VCOMSEL_POS;
    }
    else
    {
        // Negative input terminal is biased with VREFN.
        SDADC.UNIT[hwUnit_en]->MCR &= ~(1uL << RBA_REG_SDADC_MCR_VCOMSEL_POS);
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Set modulator clock divider for all hardware units.
//!
//! \note <b>Note that the call of this function from application for JDP is
//! not allowed. The setting is central for all units.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param clkDivider_uo: Clock divider for the modulator.
//!
//! \return E_OK if the modulator clock has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Modulator clock of all HW units is changed.
//!
///////////////////////////////////////////////////////////////////////////////
static Std_ReturnType rba_AdcDsJdp_Prv_SetModulatorClockDivider(rba_AdcDs_Divider_tuo clkDivider_uo)
{
    Std_ReturnType returnValue_uo = E_OK;

    // The frequency range for the Modulator is 14.4...16MHz (which is a real frequency
    // of 7.2...8MHz internally, there is a fix 2:1 prescaler).
    // Setting depends on input multiplexer.
    switch (MC_CGM.AC0_SS >> RBA_REG_MC_CGM_AC0_SS_SELSTAT_POS)
    {
        // gum1lr 4.12.2013: BootCtrl initializes PLL0PHI always.
        //////////////////////////////////////////////////////////
#if 0   // start of unused code section
        case RBA_ADCDSJDP_CGM_CLOCK_OSCILLATOR:
            // 16MHz int. RC osc. (one valid scaler 16MHz/1)
            if (clkDivider_uo > (RBA_ADCDSJDP_CALC_DIVIDER(RBA_ADCDSJDP_FRQ_OSCILLATOR, RBA_ADCDSJDP_FRQ_MOD_MIN)))
            {
                // Frequency is 16MHz
                returnValue_uo = E_NOT_OK;
            }
            break;

        case RBA_ADCDSJDP_CGM_CLOCK_CRYSTAL:
            // 20MHz external crystal osc. (no valid scaler available)
            if (    (clkDivider_uo < (RBA_ADCDSJDP_CALC_DIVIDER(RBA_ADCDSJDP_FRQ_CRYSTAL, RBA_ADCDSJDP_FRQ_MOD_MAX)))
                 || (clkDivider_uo > (RBA_ADCDSJDP_CALC_DIVIDER(RBA_ADCDSJDP_FRQ_CRYSTAL, RBA_ADCDSJDP_FRQ_MOD_MIN))))
            {
                // Frequency is invalid always
                returnValue_uo = E_NOT_OK;
            }
            break;
#endif  // end of unused code section

        case RBA_ADCDSJDP_CGM_CLOCK_PLL0PHI:
            // PLL0 PHI (valid scaler depends on RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ)
            if (    (clkDivider_uo < (RBA_ADCDSJDP_CALC_DIVIDER(RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ, RBA_ADCDSJDP_FRQ_MOD_MAX)))
                 || (clkDivider_uo > (RBA_ADCDSJDP_CALC_DIVIDER(RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ, RBA_ADCDSJDP_FRQ_MOD_MIN))))
            {
                returnValue_uo = E_NOT_OK;
            }
            break;

        default:
            break;
    }

    if (returnValue_uo == E_OK)
    {
        // Enable auxiliary clock 0 divider 1.
        // Note that the modulator has fix divider by 2!
        MC_CGM.AC0_DC[1] = (1uL << RBA_REG_MC_CGM_AC0_DC1_DE_POS) | (clkDivider_uo << RBA_REG_MC_CGM_AC0_DC1_DIV_POS);
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Set gain for hardware unit.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param gain_en: Gain of the input.
//!
//! \return E_OK if the gain has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Gain is changed.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_SetGain(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Gain_ten gain_en)
{
    Std_ReturnType returnValue_uo = E_OK;
    uint32 mcrValue_u32;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Get MCR, modify without switching the gain twice.
    mcrValue_u32 = SDADC.UNIT[hwUnit_en]->MCR;
    mcrValue_u32 &= ~(((1uL << RBA_REG_SDADC_MCR_PGAN_LEN) - 1uL) << RBA_REG_SDADC_MCR_PGAN_POS);

    // Upper gain setting has different coding in JDP.
    if (gain_en == RBA_ADCDS_GAIN_16)
    {
        gain_en = RBA_ADCDSJDP_GAIN_16;
    }

    // New value for gain will be written.
    mcrValue_u32 |= (uint32)gain_en << RBA_REG_SDADC_MCR_PGAN_POS;
    SDADC.UNIT[hwUnit_en]->MCR = mcrValue_u32;

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Switch input to one of the multiplexer lines.
//!
//! \note <b>Note this function may be used for special units only.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param muxChannel_en: Select the MUX input.
//!
//! \return E_OK if the MUX has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Input line switched.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_SetMuxChannel(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_MuxChannel_ten muxChannel_en)
{
    Std_ReturnType returnValue_uo = E_OK;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Get cleared analog channel selection.
    uint32 csrValue_u32 = SDADC.UNIT[hwUnit_en]->CSR & ~(((1uL << RBA_REG_SDADC_CSR_ANCHSEL_LEN) - 1uL) << RBA_REG_SDADC_CSR_ANCHSEL_POS);

    switch (hwUnit_en)
    {

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
        // The Unit0 of K2-Device has the same MUX as implemented in Unit2.
        case RBA_ADCDS_HW_UNIT_0:
#endif

        case RBA_ADCDS_HW_UNIT_2:
#if (RBA_ADCDSJDP_NUM_UNITS > 6)
        case RBA_ADCDS_HW_UNIT_6:
        case RBA_ADCDS_HW_UNIT_7:
#endif
            switch (muxChannel_en)
            {
                // Unit2 channels for both signal types.
                case RBA_ADCDS_CHANNEL_0:
                case RBA_ADCDS_CHANNEL_1:
                case RBA_ADCDS_CHANNEL_2:
                case RBA_ADCDS_CHANNEL_3:
                    if ((SDADC.UNIT[hwUnit_en]->MCR & RBA_ADCDSJDP_MCR_SINGLE_ENDED) > 0uL)
                    {
                        csrValue_u32 |= (uint32)muxChannel_en;
                    }
                    else
                    {
                        // Special ANCHSEL setting for difference input.
                        csrValue_u32 |= (uint32)muxChannel_en / 2uL;
                    }
                    break;

                // Invalid channels for this unit.
                default:
                    returnValue_uo = E_NOT_OK;
                    break;
            }
            break;

        case RBA_ADCDS_HW_UNIT_3:
            // Unit3 has the maximum number of channels.
            if (muxChannel_en < RBA_ADCDS_CHANNEL_MAX)
            {
                if ((SDADC.UNIT[hwUnit_en]->MCR & RBA_ADCDSJDP_MCR_SINGLE_ENDED) > 0uL)
                {
                    csrValue_u32 |= (uint32)muxChannel_en;
                }
                else
                {
                    // Special ANCHSEL setting for difference input.
                    csrValue_u32 |= (uint32)muxChannel_en / 2uL;
                }
            }
            else
            {
                // Invalid channels for this unit.
                returnValue_uo = E_NOT_OK;
            }
            break;

        default:
            returnValue_uo = E_NOT_OK;
            break;
    }

    if (returnValue_uo == E_OK)
    {
        // Set input according to selected terminal.
        SDADC.UNIT[hwUnit_en]->CSR = csrValue_u32;
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Set filter parameters to HW unit. This is a requirement for testing
//! filter parameters without reconfiguration.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param filterParameters_st: The filter settings.
//!
//! \return E_OK if the MUX has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Different behaviour of the filters.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_SetFilterParameters(rba_AdcDs_Cfg_UnitNumber_ten unit_en, const rba_AdcDs_FilterParameters_tst* filterParameters_pcst)
{
    Std_ReturnType returnValue_uo = E_OK;
    uint32 index_u32;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Find the correct value from table.
    for (index_u32 = 0uL; index_u32 < RBA_ADCDSJDP_OSR_TAB_LENGTH; index_u32++)
    {
        if (rba_AdcDsJdp_OsrTable_auo[index_u32] == filterParameters_pcst->decimationRate_uo)
        {
            break;
        }
    }

    // If the previous loop has a natural end there is something strange...
    if (index_u32 < RBA_ADCDSJDP_OSR_TAB_LENGTH)
    {
        uint32 mcrValue_u32;
        // Get MCR, modify without switching the oversampling rate twice.
        mcrValue_u32 = SDADC.UNIT[hwUnit_en]->MCR;
        mcrValue_u32 &= ~(((1uL << RBA_REG_SDADC_MCR_PDR_LEN) - 1uL) << RBA_REG_SDADC_MCR_PDR_POS);

        // Write table offset which is the coded decimation rate.
        mcrValue_u32 |= index_u32 << RBA_REG_SDADC_MCR_PDR_POS;

        // Write new OSR.
        SDADC.UNIT[hwUnit_en]->MCR = mcrValue_u32;
    }
    else
    {
        // ... because the setting does not match the allowed values.
        returnValue_uo = E_NOT_OK;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Enable DS unit.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be enabled.
//!
//! \return E_OK if the unit is enabled, E_NOT_OK if it has already been enabled before.
//!
//! \pre Interrupts must be allowed to get results.
//!
//! \post Data will be written to buffer.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_EnableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;
    boolean errorDetected_b = FALSE;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        uint8 gtmModuleNum_u8;
        uint8 gtmChannelNum_u8;

        // Start & enable the TIM.
        if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
        {
            // Start.
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_NOTIFY |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_EN |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS;
            // Enable.
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL |= 1uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS;
        }
        else
        {
            // Must not enable ADCDS.
            errorDetected_b = TRUE;
        }
    }

    if (!errorDetected_b && ((SDADC.UNIT[hwUnit_en]->MCR & RBA_ADCDSJDP_MCR_MODULATOR_ON) == 0uL))
    {
        // Fix for ERR008039: digital filter and FIFO not disabled when MCR[EN] is cleared
        SDADC.UNIT[hwUnit_en]->MCR &= ~(1uL << RBA_REG_SDADC_MCR_EMSEL_POS);

        // Enable modulator.
        SDADC.UNIT[hwUnit_en]->MCR |= RBA_ADCDSJDP_MCR_MODULATOR_ON;

        // Reset the complete SDADC status info.
        SDADC.UNIT[hwUnit_en]->SFR = (1uL << 4uL)                                  // RBA_REG_SDADC_SFR_WTHH_POS
                                      | (1uL << 3uL)                               // RBA_REG_SDADC_SFR_WTHL_POS
                                      | (1uL << RBA_REG_SDADC_SFR_DFORF_POS)
                                      | (1uL << RBA_REG_SDADC_SFR_DFFF_POS);

        // Reset the SDADC to start a fresh conversion.
        SDADC.UNIT[hwUnit_en]->RKR = RBA_ADCDSJDP_RESET_KEY;

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        // Enable writing of next data.
        rba_AdcDsJdp_Prv_FreeBlockedResultWriting(unit_pcst);
#endif

        rba_AdcDsJdp_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_RUNNING;
        returnValue_uo = E_OK;
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Disable DS unit.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be disabled.
//!
//! \return E_OK if the unit is disabled, E_NOT_OK if it has already been disabled before.
//!
//! \pre none
//!
//! \post Data conversion is stopped.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_DisableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        uint8 gtmModuleNum_u8;
        uint8 gtmChannelNum_u8;

        // Disable the TIM.
        if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
        {
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL &= ~(1uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS);
        }
    }

    // Stop ADCDS.
    if ((SDADC.UNIT[hwUnit_en]->MCR & RBA_ADCDSJDP_MCR_MODULATOR_ON) > 0uL)
    {
        // Fix for ERR008039: digital filter and FIFO not disabled when MCR[EN] is cleared
        SDADC.UNIT[hwUnit_en]->MCR |= 1uL << RBA_REG_SDADC_MCR_EMSEL_POS;

        // Disable modulator.
        SDADC.UNIT[hwUnit_en]->MCR &= ~RBA_ADCDSJDP_MCR_MODULATOR_ON;

        // Re-Fix for HW ERR008039 workaround used in rba_AdcDsJdp_DisableUnit
        // Implementation of the workaround as described in errata sheet did not stop conversion.
        // The SDADC still produced conversion results which caused DMA events.
        // After clearing EMSEL again production of conversion results has stopped.
        // Clarification ongoing.
        SDADC.UNIT[hwUnit_en]->MCR &= ~(1uL << RBA_REG_SDADC_MCR_EMSEL_POS);

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        // Clear FIFO.
        rba_AdcDsJdp_Prv_FreeBlockedResultWriting(unit_pcst);
#endif

        rba_AdcDsJdp_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_STOPPED;
        returnValue_uo = E_OK;
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Restart DS unit. The all DMAs will be reset and the error flags are
//! cleared. Call this function after any error has been detected. A new
//! measurement cycle will be started if modulator is running.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Logical unit which should be restarted.
//!
//! \return E_OK always
//!
//! \pre none
//!
//! \post DMAs of unit restarted.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_RestartUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_OK;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    // Reset all errors
    (void)rba_AdcDsJdp_GetAndResetLastError(unit_en);
    (void)rba_AdcDsJdp_ClearCycleCounterOverflow(unit_en);

    // Restart all DMA channels (parameter TRUE)
    rba_AdcDsJdp_Prv_StartNewCycle(unit_pcst, TRUE);

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get output settling delay in nanoseconds. Use this value to get the
//! delay before the converter has stable conversion signal.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Output settling delay in nanoseconds.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsJdp_GetOutputSettlingDelay(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 delay_u32 = 0;

    // Take care for the divider.
    if ((MC_CGM.AC0_DC[1] & (1uL << RBA_REG_MC_CGM_AC0_DC1_DE_POS)) > 0uL)
    {
        rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

        // Get OSR, extract from MCR register.
        uint32 osr_u32 = SDADC.UNIT[hwUnit_en]->MCR & (((1uL << RBA_REG_SDADC_MCR_PDR_LEN) - 1uL) << RBA_REG_SDADC_MCR_PDR_POS);

        // Get fix delay from table via OSR offset.
        delay_u32 = rba_AdcDsJdp_GroupDelayTable_u32[osr_u32 >> RBA_REG_SDADC_MCR_PDR_POS];
    }

    return delay_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get output sample time in nanoseconds.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Output sample time in nanoseconds.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsJdp_GetOutputSampleTime(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // The output sample time has to be calculated because the decimation rate may be
    // different for each of the units.
    // The formula is:
    //          (DIV + 1) * 2 * OSR         DIV: auxiliary clock divider
    //     ts = -------------------         OSR: over-sampling ratio
    //                fclk                  fclk: internal clock source frequency
    //                                      ts:  output sample time

    uint32 factor_u32 = 0;
    uint32 frequency_u32 = 1;              // no zero division!

    // Take care for the divider.
    if ((MC_CGM.AC0_DC[1] & (1uL << RBA_REG_MC_CGM_AC0_DC1_DE_POS)) > 0uL)
    {
        // Get the hardware unit from logical unit.
        rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

        // Get OSR, extract from MCR register.
        factor_u32 = SDADC.UNIT[hwUnit_en]->MCR;
        factor_u32 &= ((1uL << RBA_REG_SDADC_MCR_PDR_LEN) - 1uL) << RBA_REG_SDADC_MCR_PDR_POS;
        factor_u32 = rba_AdcDsJdp_OsrTable_auo[factor_u32 >> RBA_REG_SDADC_MCR_PDR_POS];

        // The AUX clock divider (DIV + 1) * 2.
        factor_u32 *= ((MC_CGM.AC0_DC[1] & (~(1uL << RBA_REG_MC_CGM_AC0_DC1_DE_POS))) >> RBA_REG_MC_CGM_AC0_DC1_DIV_POS) + 1uL;
        factor_u32 *= 2uL;

        // Evaluate clock input multiplexer for frequency detection.
        switch (MC_CGM.AC0_SS >> RBA_REG_MC_CGM_AC0_SS_SELSTAT_POS)
        {
            // gum1lr 4.12.2013: BootCtrl initializes PLL0PHI always.
            //////////////////////////////////////////////////////////
#if 0       // start of unused code section
            case RBA_ADCDSJDP_CGM_CLOCK_OSCILLATOR:             // 16MHz int. RC osc.
                frequency_u32 = RBA_ADCDSJDP_FRQ_OSCILLATOR;
                break;

            case RBA_ADCDSJDP_CGM_CLOCK_CRYSTAL:                // 20MHz external crystal osc.
                frequency_u32 = RBA_ADCDSJDP_FRQ_CRYSTAL;
                break;
#endif      // end of unused code section

            case RBA_ADCDSJDP_CGM_CLOCK_PLL0PHI:                // PLL0 PHI (value see RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ)
                frequency_u32 = RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ;
                break;

            default:
                break;
        }
    }

    // The factor 1000 comes from conversion of microseconds in nanoseconds.
    return (factor_u32 * 1000uL) / frequency_u32;
}


///////////////////////////////////////////////////////////////////////////////
//! \brief Get the last detected error flags and clear all flags. This is
//! useful for the plausability test of the results.
//! For systems which use the workaround FIFO overflow is used for error
//! detection.
//! Without workaraound and therefore without FIFO overflow of DSADC is
//! not detectable. In this case the function always returns with
//! no error: RBA_ADCDS_ERROR_OK.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Error flags as bitfield if workaround is used, else RBA_ADCDS_ERROR_OK.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
rba_AdcDs_Error_ten rba_AdcDsJdp_GetAndResetLastError(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    rba_AdcDs_Error_ten rba_AdcDs_Error_en = RBA_ADCDS_ERROR_OK;

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Check result overflow.
    if ((SDADC.UNIT[hwUnit_en]->SFR & (1uL << RBA_REG_SDADC_SFR_DFORF_POS)) > 0uL)
    {
        rba_AdcDs_Error_en = RBA_ADCDS_ERROR_RESULT_OVERFLOW;

        // Enable writing of next data.
        rba_AdcDsJdp_Prv_FreeBlockedResultWriting(unit_pcst);
    }
#else
    // uint_en not used
    (void)unit_en;

    // For JDP without workaround and therefore without FIFO
    // it is not possible to detect data overflow of the SDADC.
    // Reason: FIFO cannot be used for DSADC due to several erratas.
    // Overwrite of data is explicitly enabled for SDADC during initialization.
    // Therefore this function always returns with "no error": RBA_ADCDS_ERROR_OK
    /////////////////////////////////////////////////////////////////////////////
#endif

    return rba_AdcDs_Error_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get the write pointer offset (array index) in buffer.
//! The calculation uses the DMA offset of the normal value buffer.
//! The write pointer offset is equal to the available data entries in buffer.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Write pointer offset to data buffer.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsJdp_GetWritePointerOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 pointerIndex_u32 = 0;

    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Get DMA configuration.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        // Get the hardware unit from logical unit.
        rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Pointer assignment to a register requires cast. */
        pointerIndex_u32 = (uint32)(((rba_AdcDs_AdcValue_tuo*)eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].DADDR) - rba_AdcDsJdp_infoTable_st[hwUnit_en].bufferPtr_st.adcValue_puo);
    }

    return pointerIndex_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Start of new measurement cycle.
//! RBA_ADCDS_BUFFER_MODE_CIRCULAR: The DMA destination address(es) will remain
//!     unchanged while the counter value for the interrupt generating DMA
//!     channel will be reinitialized.
//! RBA_ADCDS_BUFFER_MODE_LINEAR: The DMA destination address(es) will be set
//!     to the start of the buffer(s).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if the count/DMA is set, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_StartNewCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    // Restart all DMA channels if modulator is running
    if ((SDADC.UNIT[unit_pcst->hwUnit_en]->MCR & RBA_ADCDSJDP_MCR_MODULATOR_ON) != 0uL)
    {
        // Cast to boolean required to prevent MISRA warning 1306.
        rba_AdcDsJdp_Prv_StartNewCycle(unit_pcst, (boolean)(unit_pcst->bufferMode_en == RBA_ADCDS_BUFFER_MODE_LINEAR));
        returnValue_uo = E_OK;
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Internal start of new measurement cycle.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//! \param restartDmaFromTop_b: Indicates that all DMAs must start from top.
//!
//! \return none
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsJdp_Prv_StartNewCycle(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, boolean restartDmaFromTop_b)
{
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Get DMA configuration.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        boolean enablePrimaryDma_b = FALSE;
        uint8 gtmDmaUnit_u8 = 0;
        uint8 gtmDmaChannel_u8 = 0;
#endif
        // 1.) Disable DMA channel hardware requests.
        eDMA_PTR(dmaUnit_u8)->CERQ = dmaChannel_u8 & 0x3Fu;        // clear enable request flag;

        // 2.) Write new counter value.
        eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CITER_ELINKX = eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].BITER_ELINKX;

        // 3.) If the buffer mode is linear the destination address(es) has to be set
        //     to the top of the buffer(s) also.
        if (restartDmaFromTop_b)
        {
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               Pointer assignment to a register requires cast. */
            eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].DADDR = (uint32)rba_AdcDsJdp_infoTable_st[unit_pcst->hwUnit_en].bufferPtr_st.adcValue_puo;
        }

        // 4.) If this is a GTM channel the complete DMA stuff has to be reset also!
        if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
        {
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_OFF)
            uint8 gtmDmaUnit_u8;
            uint8 gtmDmaChannel_u8;
#endif
            if (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &gtmDmaUnit_u8, &gtmDmaChannel_u8) == E_OK)
            {
                // See comments 1) and 2) above and 4) below, it's just the same.
                eDMA_PTR(gtmDmaUnit_u8)->CERQ = (uint8)gtmDmaChannel_u8 & 0x3Fu;
                eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].CITER_ELINKX = eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].BITER_ELINKX;
            }

            // 4.a) If the buffer mode is linear the destination address(es) has to be set
            //      to the top of the buffer(s) also.
            if (restartDmaFromTop_b)
            {
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Pointer assignment to a register requires cast. */
                eDMA_PTR(gtmDmaUnit_u8)->TCD[gtmDmaChannel_u8].DADDR = (uint32)rba_AdcDsJdp_infoTable_st[unit_pcst->hwUnit_en].bufferPtr_st.gtmValue_puo;
            }

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
            if (unit_pcst->gateLine_en != RBA_ADCDS_GATE_OFF)
            {
                // If gating is used this is the secondary DMA and may be enabled here before eDMA_PTR(dmaUnit_u8)->
                eDMA_PTR(gtmDmaUnit_u8)->SERQ = gtmDmaChannel_u8 & 0x3Fu;
            }
            else
            {
                enablePrimaryDma_b = TRUE;
            }
#else
            eDMA_PTR(gtmDmaUnit_u8)->SERQ = gtmDmaChannel_u8 & 0x3Fu;
#endif
        }

        // 5.) Enable DMA channel hardware requests.
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        // 5.a) If there is a complete restart all possible errors must be cleared to continue conversion...
        // This must be done before DMA enable to ensure that old converted data will be thrown away completely.
        if (restartDmaFromTop_b)
        {
            // Enable writing of next data.
            // !!! Must be done for restart only, otherwise one data value may get lost. !!!
            rba_AdcDsJdp_Prv_FreeBlockedResultWriting(unit_pcst);
        }
#if (RBA_ADCDS_CFG_GATING_ACTIVE == STD_ON)

        ///////////////////////////////////////////////////////////////////////////////////////////////
        // Note:
        // If the gating mode is used and the related workaround is in progress the DMA must not be
        // enabled here. It is done by last workaround-DMA. If the code will be executed anyway there
        // may be 16 additional DMA transfers after the gate will become active (depending on the
        // priorities of the transferring and the workaround DMAs).
        ///////////////////////////////////////////////////////////////////////////////////////////////
        if ((unit_pcst->gateLine_en == RBA_ADCDS_GATE_OFF) || (unit_pcst->gateLevel_en == RBA_ADCDS_GATE_LEVEL_OFF))
#endif
#endif
        {
            // Enable DMA channel hardware requests.
            eDMA_PTR(dmaUnit_u8)->SERQ = dmaChannel_u8 & 0x3Fu;        // set enable request flag;
        }

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        if (enablePrimaryDma_b)
        {
            // If gating is not used this is the primary DMA and must be enabled here after eDMA_PTR(dmaUnit_u8)->
            eDMA_PTR(gtmDmaUnit_u8)->SERQ = gtmDmaChannel_u8 & 0x3Fu;
        }
#endif
    }
}

///////////////////////////////////////////////////////////////////////////////
//! \brief The last measurement cycle may be finalized. This may be required
//! for data which are inside memory if the gate signal is off and the DMA counter
//! has not reached 0. The dedicated interrupt will be forced.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if the interrupt has been forced, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_FinalizeLastCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    // Check if notification is required.
    if (unit_pcst->unitNotification_pfct != NULL_PTR)
    {
        // Get DMA configuration.
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;
        rba_Dma_Id_ten dmaTrig_en;

        // which DMA is triggering the interrupt?
        if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
        {
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
            if (unit_pcst->gateLine_en == RBA_ADCDS_GATE_OFF)
            {
                // conversion result DMA triggers interrupt
                dmaTrig_en = unit_pcst->dmaId_en;
            }
            else
#endif
            {
                // GTM DMA triggers interrupt
                dmaTrig_en = unit_pcst->dmaGtmId_en;
            }
        }
        else
        {
            // conversion result DMA triggers interrupt
            dmaTrig_en = unit_pcst->dmaId_en;
        }

        if (rba_Dma_GetIdx(dmaTrig_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Force interrupt.
            switch (dmaUnit_u8)
            {
                case 0u:
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
                    // ST Device3+ C1 has two interrupt controllers connected to the available cores.
                    // To trigger the correct ISR it is important to know on which core the ISR is located.
                    // The function FinalizeLastCycle has to be called at the end of the application callback.
                    // Therefore it runs in the same interrupt context and on the same core. In this case it is
                    // possible to get information about the currently used core by calling GetCoreID().
                    if (GetCoreID() == OS_CORE_ID_0)
                    {
                        INTC_1.PSR[RBA_ADCDSJDP_INTC_DMA0_IRQ + dmaChannel_u8] |= (uint16)(1uL << RBA_ADCDSJDP_INTC_PSRx_SWTA_POS);
                    }
                    else
                    {
                        INTC_0.PSR[RBA_ADCDSJDP_INTC_DMA0_IRQ + dmaChannel_u8] |= (uint16)(1uL << RBA_ADCDSJDP_INTC_PSRx_SWTA_POS);
                    }
#else
                    INTC.PSR[RBA_ADCDSJDP_INTC_DMA0_IRQ + dmaChannel_u8] |= (uint16)(1uL << RBA_ADCDSJDP_INTC_PSRx_SWTA_POS);
#endif
                    // Done.
                    returnValue_uo = E_OK;
                    break;

                case 1u:
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
                    if (GetCoreID() == OS_CORE_ID_0)
                    {
                        INTC_1.PSR[RBA_ADCDSJDP_INTC_DMA1_IRQ + dmaChannel_u8] |= (uint16)(1uL << RBA_ADCDSJDP_INTC_PSRx_SWTA_POS);
                    }
                    else
                    {
                        INTC_0.PSR[RBA_ADCDSJDP_INTC_DMA1_IRQ + dmaChannel_u8] |= (uint16)(1uL << RBA_ADCDSJDP_INTC_PSRx_SWTA_POS);
                    }
#else
                    INTC.PSR[RBA_ADCDSJDP_INTC_DMA1_IRQ + dmaChannel_u8] |= (uint16)(1uL << RBA_ADCDSJDP_INTC_PSRx_SWTA_POS);
#endif
                    // Done.
                    returnValue_uo = E_OK;
                    break;

                default:
                    // Must never happen!
                    break;
            }
        }
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check if there is a cycle counter overrun.
//! \note This function shall be executed before returning from ISR only. It
//! may be used to detect if there is a new event before ISR has been finished.
//! It may be used to detect if the configured eventCount_u32 is sufficient.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return TRUE if cycle counter interrupt has been detected, FALSE if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
boolean rba_AdcDsJdp_IsCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    boolean returnValue_b = FALSE;
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;
    rba_Dma_Id_ten dmaTrig_en;

    // which DMA is triggering the interrupt?
    if (((uint32)rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        if (rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].gateLine_en == RBA_ADCDS_GATE_OFF)
        {
            // conversion result DMA triggers interrupt
            dmaTrig_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].dmaId_en;
        }
        else
#endif
        {
            // GTM DMA triggers interrupt
            dmaTrig_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].dmaGtmId_en;
        }
    }
    else
    {
        // conversion result DMA triggers interrupt
        dmaTrig_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].dmaId_en;
    }

    if (rba_Dma_GetIdx(dmaTrig_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        // Check interrupt.

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)

        // K2 has limited DMA ressources.
        /* MR12 RULE 10.8 VIOLATION:
           Cast to wider type is ok because register INTL is 32 bit wide */
        returnValue_b = (boolean)((eDMA_PTR(dmaUnit_u8)->INTL & (uint32)(1u << dmaChannel_u8)) > 0uL);

#else
        switch (dmaChannel_u8 / 32)
        {
            case (uint8)0:
                /* MR12 RULE 10.8 VIOLATION:
                   Cast to wider type is ok because register INTL is 32 bit wide. */
                returnValue_b = (boolean)((eDMA_PTR(dmaUnit_u8)->INTL & (uint32)(1u << (dmaChannel_u8 % 32))) > 0uL);
                break;

            case (uint8)1:
                /* MR12 RULE 10.8 VIOLATION:
                   Cast to wider type is ok because register INTL is 32 bit wide. */
                returnValue_b = (boolean)((eDMA_PTR(dmaUnit_u8)->INTH & (uint32)(1u << (dmaChannel_u8 % 32))) > 0uL);
                break;

            default:
                break;
        }
#endif
    }

    return returnValue_b;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Clear cycle counter overrun interrupt.
//! \note This function shall be used carefully and only under well defined
//! circumstances. Otherwise interrupts may get lost.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return TRUE if cycle counter interrupt has been cleared, FALSE if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
boolean rba_AdcDsJdp_ClearCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    boolean returnValue_b = FALSE;
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;
    rba_Dma_Id_ten dmaTrig_en;

    // which DMA is triggering the interrupt?
    if (((uint32)rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        if (rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].gateLine_en == RBA_ADCDS_GATE_OFF)
        {
            // conversion result DMA triggers interrupt
            dmaTrig_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].dmaId_en;
        }
        else
#endif
        {
            // GTM DMA triggers interrupt
            dmaTrig_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].dmaGtmId_en;
        }
    }
    else
    {
        // conversion result DMA triggers interrupt
        dmaTrig_en = rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].dmaId_en;
    }

    if (rba_Dma_GetIdx(dmaTrig_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        // Clear DMA interrupt source.
        eDMA_PTR(dmaUnit_u8)->CINT = dmaChannel_u8 & 0x3Fu;        // clear interrupt request flag

        // Done!
        returnValue_b = TRUE;
    }

    return returnValue_b;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Perform offset and gain calibration.
//!
//! <b>Sync/Async:</b> Asynchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if calibration has been started successful, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
Std_ReturnType rba_AdcDsJdp_CalibrateGainAndOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    // Set DMA and calibration indicator. Uses ISR from here to call rba_AdcDsJdp_RuntimeCalibration() for
    // all required calibration steps.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    if (rba_AdcDsJdp_CalibStep_en == RBA_ADCDSJDP_STEP_IDLE)
    {
        rba_AdcDsJdp_CalibStep_en = RBA_ADCDSJDP_STEP_GAIN_I;
        if (rba_AdcDsJdp_PrepareCalibAndStartGainMeasurement(unit_pcst) == E_OK)
        {
            returnValue_uo = E_OK;
        }
        else
        {
            rba_AdcDsJdp_CalibStep_en = RBA_ADCDSJDP_STEP_IDLE;
        }
    }
    return returnValue_uo;
}
#endif

///////////////////////////////////////////////////////////////////////////////
//! \brief Perform startup offset and gain calibration.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return none
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)
static void rba_AdcDsJdp_StartupCalibration(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Step1:
    if (rba_AdcDsJdp_PrepareCalibAndStartGainMeasurement(unit_pcst) == E_OK)
    {
        // Wait for gain measurement (part I).
        {
            uint32 timeoutTicks_u32 = Mcu_Rb_GetSysTicks();
            while (rba_AdcDsJdp_Prv_IsMeasurementFinished() == E_NOT_OK)
            {
                /* MR12 RULE 10.4 VIOLATION:
                   ignore this for first time... must be changed outside this driver */
                if ((Mcu_Rb_GetSysTicks() - timeoutTicks_u32) > RBA_ADCDSJDP_CALIB_TIMEOUT_TICKS)
                {
                    /* MR12 RULE 10.1, 10.3 VIOLATION:
                       Enum variable calibState_en is used as bitfield with bit-coded information
                       about the state of calibration. The absolute value of the variable is not
                       of interest. */
                    rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_ERROR | RBA_ADCDS_CALIB_TIMEOUT;
                    break;
                }
            }
        }

        // Step2:
        rba_AdcDsJdp_EvaluateGainPAndStartGainNMeasurement(unit_pcst);

        // Wait for gain measurement (part II).
        {
            uint32 timeoutTicks_u32 = Mcu_Rb_GetSysTicks();
            while (rba_AdcDsJdp_Prv_IsMeasurementFinished() == E_NOT_OK)
            {
                /* MR12 RULE 10.4 VIOLATION:
                   ignore this for first time... must be changed outside this driver */
                if ((Mcu_Rb_GetSysTicks() - timeoutTicks_u32) > RBA_ADCDSJDP_CALIB_TIMEOUT_TICKS)
                {
                    /* MR12 RULE 10.1, 10.3 VIOLATION:
                       Enum variable calibState_en is used as bitfield with bit-coded information
                       about the state of calibration. The absolute value of the variable is not
                       of interest. */
                    rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_ERROR | RBA_ADCDS_CALIB_TIMEOUT;
                    break;
                }
            }
        }

        // Step3:
        rba_AdcDsJdp_EvaluateGainNAndStartOffsetMeasurement(unit_pcst);

        // Wait for offset measurement.
        {
            uint32 timeoutTicks_u32 = Mcu_Rb_GetSysTicks();
            while (rba_AdcDsJdp_Prv_IsMeasurementFinished() == E_NOT_OK)
            {
                /* MR12 RULE 10.4 VIOLATION:
                   ignore this for first time... must be changed outside this driver */
                if ((Mcu_Rb_GetSysTicks() - timeoutTicks_u32) > RBA_ADCDSJDP_CALIB_TIMEOUT_TICKS)
                {
                    /* MR12 RULE 10.1, 10.3 VIOLATION:
                       Enum variable calibState_en is used as bitfield with bit-coded information
                       about the state of calibration. The absolute value of the variable is not
                       of interest. */
                    rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_ERROR | RBA_ADCDS_CALIB_TIMEOUT;
                    break;
                }
            }
        }

        // Step4:
        rba_AdcDsJdp_EvaluateOffsetAndFinalizeMeasurement(unit_pcst);
    }
    else
    {
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en = RBA_ADCDS_CALIB_ERROR;
    }
}
#endif // (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)

///////////////////////////////////////////////////////////////////////////////
//! \brief Perform offset and gain calibration during runtime.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration results will be written.
//!
///////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
void rba_AdcDsJdp_Prv_RuntimeCalibrationCallback(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en];

    switch (rba_AdcDsJdp_CalibStep_en)
    {
        case RBA_ADCDSJDP_STEP_GAIN_I:
            rba_AdcDsJdp_EvaluateGainPAndStartGainNMeasurement(unit_pcst);
            rba_AdcDsJdp_CalibStep_en = RBA_ADCDSJDP_STEP_GAIN_II;
            break;

        case RBA_ADCDSJDP_STEP_GAIN_II:
            rba_AdcDsJdp_EvaluateGainNAndStartOffsetMeasurement(unit_pcst);
            rba_AdcDsJdp_CalibStep_en = RBA_ADCDSJDP_STEP_OFFSET;
            break;

        case RBA_ADCDSJDP_STEP_OFFSET:
            // Note: Calibration indicator is removed, the next ISR is for application measurement again.
            rba_AdcDsJdp_EvaluateOffsetAndFinalizeMeasurement(unit_pcst);
            rba_AdcDsJdp_CalibStep_en = RBA_ADCDSJDP_STEP_IDLE;
            // There is no lock required for reset, it is an atomic access.
            rba_AdcDs_Prv_CalibrationIsRunning_b = FALSE;
            break;

        case RBA_ADCDSJDP_STEP_IDLE:
        default:
            // Must never happen!
            RBA_BSWSRV_DEBUG_HALT();
            break;
    }
}
#endif // (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
///////////////////////////////////////////////////////////////////////////////
//! \brief Prepare and start gain calibration measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return E_OK if preparation of calibration was successful, else E_NOT_OK
//!
//! \pre none
//!
//! \post Current settings are saved, DMA prepared for measurement transfer.
//!
///////////////////////////////////////////////////////////////////////////////
static Std_ReturnType rba_AdcDsJdp_PrepareCalibAndStartGainMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;
    Std_ReturnType returnValue_uo = E_NOT_OK;
    uint8 dmaUnit_u8 = 0;
    uint8 dmaChannel_u8 = 0;

    ////////////////////////////
    // Prepare gain measurement
    ////////////////////////////

    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        uint8 dmaGtmUnit_u8 = 0;
        uint8 dmaGtmChannel_u8 = 0;

        // Time stamp for runtime measurement. The member of the structure currently holds the ticks of the internal timer.
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibTime_us_u32 = Mcu_Rb_GetSysTicks();

        // Prepare calibration, if the unit is currently running the unit will
        // be automatically restarted after end of calibration.
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        rba_AdcDsJdp_infoTable_st[hwUnit_en].restartUnit_b = (rba_AdcDsJdp_DisableUnit(RBA_ADCDSJDP_GET_LOGICAL_UNIT(hwUnit_en)) == E_OK) ? TRUE : FALSE;

        rba_AdcDsJdp_Prv_dmaUnit_u8 = dmaUnit_u8;
        rba_AdcDsJdp_Prv_dmaChannel_u8 = dmaChannel_u8;

        // Save all DMA register settings.
        rba_AdcDsJdp_Prv_dmaSave_st = eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8];

        // If additional TIM is used this is saved as well.
        // Because of poor trigger input connections and DMAMUX connections and compatibility to previous versions
        // the TIMs DMA must be used for calibration purpose.
        /* MR12 RULE 13.5 VIOLATION:
           Function free of side effects, returns internal information only. */
        if (    (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
             && (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaGtmUnit_u8, &dmaGtmChannel_u8) == E_OK))
        {
            uint8 gtmModuleNum_u8;
            uint8 gtmChannelNum_u8;

            rba_AdcDsJdp_Prv_dmaGtmSave_st = eDMA_PTR(dmaGtmUnit_u8)->TCD[dmaGtmChannel_u8];
            rba_AdcDsJdp_Prv_dmaGtmUnit_u8 = dmaGtmUnit_u8;
            rba_AdcDsJdp_Prv_dmaGtmChannel_u8 = dmaGtmChannel_u8;

            // Start & enable the TIM.
            if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
            {
                // Start.
                GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_NOTIFY |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
                GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_EN |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS;
                // Enable.
                GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL |= 1uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS;
            }
        }

        rba_AdcDsJdp_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_CALIBRATION;
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en = RBA_ADCDS_CALIB_RUN;

        // Safe all SDADC register settings.
        rba_AdcDsJdp_Prv_unitSettings_st = *SDADC.UNIT[hwUnit_en];

        /////////////////////////////
        // Prepare gain calibration
        /////////////////////////////

        // Calibration shall run as fast as possible. Therefore the output data rate must be set to its maximum.
        // To get the highest possible output data rate the programmable decimation rate must be set to 0 (PDR == 0).
        SDADC.UNIT[hwUnit_en]->MCR &= ~(((1uL << RBA_REG_SDADC_MCR_PDR_LEN) - 1uL) << RBA_REG_SDADC_MCR_PDR_POS);
        // Select differential mode, enable calibration (MODE == 0, GECEN == 1)
        SDADC.UNIT[hwUnit_en]->MCR |= (1uL << RBA_REG_SDADC_MCR_GECEN_POS);
        SDADC.UNIT[hwUnit_en]->MCR &= ~(1uL << RBA_REG_SDADC_MCR_MODE_POS);
        // Disable the high-pass filter (HPFEN == 0)
        SDADC.UNIT[hwUnit_en]->MCR &= ~(1uL << RBA_REG_SDADC_MCR_HPFEN_POS);
        // Use gain 1 always (PGAN == 0)
        SDADC.UNIT[hwUnit_en]->MCR &= ~(((1uL << RBA_REG_SDADC_MCR_PGAN_LEN) - 1uL) << RBA_REG_SDADC_MCR_PGAN_POS);

        // Switch off gating mode.
        SDADC.UNIT[hwUnit_en]->RSER &= ~(1uL << RBA_REG_SDADC_RSER_GDIGE_POS);

        // Stop workaround DMA chain - if workaround is used.
        {
            uint8 dmaUnitCDR_u8;
            uint8 dmaChannelCDR_u8;
            /* MR12 RULE 10.1, 10.3, 13.5 VIOLATION:
               Variable rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWAx_u8 is casted from enum to uint8 during initialization.
               Therefore it is possible here to use it here as an enum.
               Function free of side effects, returns internal information only, of interest only if pointer to gating DMA is valid. */
            if (    (rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst != NULL_PTR)
                 && (rba_Dma_GetIdx(rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWA1_u8, &dmaUnitCDR_u8, &dmaChannelCDR_u8) == E_OK))
            {
                eDMA_PTR(dmaUnitCDR_u8)->CERQ = dmaChannelCDR_u8 & 0x3Fu;
            }
        }

        // Put VREFP to P1 and VREFN to P2 input
        // Disconnect from half-scale bias through a 100k resistor.
        SDADC.UNIT[hwUnit_en]->CSR = (uint32)(  (0uL << RBA_REG_SDADC_CSR_BIASEN_POS)
                                              | (0x6uL << RBA_REG_SDADC_CSR_ANCHSEL_POS));

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
        // Enable writing of next data.
        rba_AdcDsJdp_Prv_FreeBlockedResultWritingInCalibration(unit_pcst);
#endif

        // Use DMA for calibration purpose and write to special buffer.
        rba_AdcDsJdp_StartDMAForCalibration(unit_pcst, RBA_ADCDSJDP_PRV_DMA_SAMPLE_COUNTER);

        // Re-Fix for HW ERR008039 workaround used in rba_AdcDsJdp_DisableUnit
        SDADC.UNIT[hwUnit_en]->MCR &= ~(1uL << RBA_REG_SDADC_MCR_EMSEL_POS);

        // Enable unit
        SDADC.UNIT[hwUnit_en]->MCR |= RBA_ADCDSJDP_MCR_MODULATOR_ON;
        SDADC.UNIT[hwUnit_en]->RKR = RBA_ADCDSJDP_RESET_KEY;

        returnValue_uo = E_OK;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate gain P calibration and start gain N measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration state modified.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsJdp_EvaluateGainPAndStartGainNMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Get upper calibration values.
    rba_AdcDsJdp_Prv_sumValues_s32 = rba_AdcDsJdp_Prv_GetCalibMeasurementSum();

    // Put VREFN to P1 and VREFP to P2 input and reset
    SDADC.UNIT[hwUnit_en]->CSR = (uint16)(0x7uL << RBA_REG_SDADC_CSR_ANCHSEL_POS);

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
    // Enable writing of next data.
    rba_AdcDsJdp_Prv_FreeBlockedResultWritingInCalibration(unit_pcst);
#endif

    // Start DMA from top of buffer.
    rba_AdcDsJdp_StartDMAForCalibration(unit_pcst, RBA_ADCDSJDP_PRV_DMA_SAMPLE_COUNTER);

    // Enable unit
    SDADC.UNIT[hwUnit_en]->RKR = RBA_ADCDSJDP_RESET_KEY;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate gain N calibration and start offset calibration measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration state modified.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsJdp_EvaluateGainNAndStartOffsetMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Substract lower calibration values.
    rba_AdcDsJdp_Prv_sumValues_s32 -= rba_AdcDsJdp_Prv_GetCalibMeasurementSum();
    rba_AdcDsJdp_Prv_sumValues_s32 = (rba_AdcDsJdp_Prv_sumValues_s32 + ((sint32)RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES/(sint32)2uL)) / (sint32)RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES;

    // Store gain factor (which is multiplied with RBA_ADCDS_GAIN_CALIBRATION_DIVIDER)
    // Note: The value RBA_ADCDSJDP_RANGE is the 95% value of 65536 which is the maximum available range from -32768...+32767.
    // Build factor first which guaratees that following division will round correct to LSB.
    /* MR12 RULE 10.8 VIOLATION:
       The content of rba_AdcDsJdp_Prv_sumValues_s32 is always positive.
       It is the absolute value of the difference between VREFP and VREFN (the range that can be measured).
       Therefore cast to uint32 is possible. */
    rba_AdcDsJdp_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = ((RBA_ADCDSJDP_RANGE * RBA_ADCDS_GAIN_CALIBRATION_DIVIDER) + (uint32)(rba_AdcDsJdp_Prv_sumValues_s32 / 2)) / (uint32)rba_AdcDsJdp_Prv_sumValues_s32;
    rba_AdcDsJdp_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = ((RBA_ADCDSJDP_RANGE * RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER) + (uint32)(rba_AdcDsJdp_Prv_sumValues_s32 / 2)) / (uint32)rba_AdcDsJdp_Prv_sumValues_s32;

    // Use the gain from actual setting, PGAN is 0 from previous gain calibration.
    SDADC.UNIT[hwUnit_en]->MCR |= rba_AdcDsJdp_Prv_unitSettings_st.MCR & ((RBA_REG_SDADC_MCR_PGAN_LEN - 1uL) << RBA_REG_SDADC_MCR_PGAN_POS);

    // Select correct CSR for calibration (depends on actual mode)
    {
        if ((rba_AdcDsJdp_Prv_unitSettings_st.MCR & (1uL << RBA_REG_SDADC_MCR_MODE_POS)) > 0uL)
        {
            // The original mode is single ended mode
            SDADC.UNIT[hwUnit_en]->CSR = (uint16)(0x4uL << RBA_REG_SDADC_CSR_ANCHSEL_POS);
        }
        else
        {
            // The original mode is differential mode
            SDADC.UNIT[hwUnit_en]->CSR = (uint16)(0x5uL << RBA_REG_SDADC_CSR_ANCHSEL_POS);
        }
    }

#if (RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING == STD_ON)
    // Enable writing of next data.
    rba_AdcDsJdp_Prv_FreeBlockedResultWritingInCalibration(unit_pcst);
#endif

    // Start DMA from top of buffer.
    rba_AdcDsJdp_StartDMAForCalibration(unit_pcst, RBA_ADCDSJDP_PRV_DMA_SAMPLE_COUNTER);

    // Enable unit
    SDADC.UNIT[hwUnit_en]->RKR = RBA_ADCDSJDP_RESET_KEY;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate offset calibration and return to normal measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration state modified.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsJdp_EvaluateOffsetAndFinalizeMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    rba_AdcDsJdp_Prv_sumValues_s32 = rba_AdcDsJdp_Prv_GetCalibMeasurementSum();
    if (rba_AdcDsJdp_Prv_sumValues_s32 > 0)
    {
        rba_AdcDsJdp_Prv_sumValues_s32 = (rba_AdcDsJdp_Prv_sumValues_s32 + ((sint32)RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES/(sint32)2uL)) / (sint32)RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES;
    }
    else
    {
        rba_AdcDsJdp_Prv_sumValues_s32 = (rba_AdcDsJdp_Prv_sumValues_s32 - ((sint32)RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES/(sint32)2uL)) / (sint32)RBA_ADCDSJDP_PRV_CALIB_NUMBER_OF_SAMPLES;
    }
    // Store offset value
    // The "0 - value" will ensure that the offset correction has to be added to result always to get the corrected value.
    rba_AdcDsJdp_infoTable_st[hwUnit_en].offsetCorrection_s32 = 0 - rba_AdcDsJdp_Prv_sumValues_s32;

    ////////////////////////
    // Finalize calibration
    ////////////////////////

    // disable Unit
    /* MR12 RULE 10.5 VIOLATION:
       Info-table unit_u32 is filled with enumeration constants during startup.
       These constants start with 0 for the first entry.
       Therefore it is possible to cast them back to their original type. */
    (void)rba_AdcDsJdp_DisableUnit(RBA_ADCDSJDP_GET_LOGICAL_UNIT(hwUnit_en));

    // Restore DSADC content.
    *SDADC.UNIT[hwUnit_en] = rba_AdcDsJdp_Prv_unitSettings_st;

    // Restore DMA content.
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CERQ = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;         // clear enable request flag
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CDNE = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;         // clear done flag
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8] = rba_AdcDsJdp_Prv_dmaSave_st;
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CINT = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;         // clear pending interrupt

    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        // Restore TIMs DMA content.
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->CERQ = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;   // clear enable request flag
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->CDNE = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;   // clear done flag
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaGtmChannel_u8] = rba_AdcDsJdp_Prv_dmaGtmSave_st;
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->CINT = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;      // clear pending interrupt
    }

    // Start next measurement from top. Restore original buffer addresses.
    rba_AdcDsJdp_Prv_StartNewCycle(unit_pcst, TRUE);
    rba_AdcDsJdp_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_STOPPED;

    // Calibration is over.
    rba_AdcDsJdp_EvaluateCalibrationResults(unit_pcst);
    /* MR12 RULE 10.1, 10.3 VIOLATION:
       Enum variable calibState_en is used as bitfield with bit-coded information
       about the state of calibration. The absolute value of the variable is not
       of interest. */
    rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en &= ~RBA_ADCDS_CALIB_RUN;

    // Restart workaround DMA chain - if workaround is used.
    {
        uint8 dmaUnitCDR_u8;
        uint8 dmaChannelCDR_u8;
        /* MR12 RULE 10.1, 10.3, 13.5 VIOLATION:
           Variable rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWAx_u8 is casted from enum to uint8 during initialization.
           Therefore it is possible here to use it here as an enum.
           Function free of side effects, returns internal information only, of interest only if pointer to gating DMA is valid. */
        if (    (rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst != NULL_PTR)
             && (rba_Dma_GetIdx(rba_AdcDsJdp_Config_pcst->rba_AdcDsJdp_DmaForGating_pcst[hwUnit_en].dmaWA1_u8, &dmaUnitCDR_u8, &dmaChannelCDR_u8) == E_OK))
        {
            eDMA_PTR(dmaUnitCDR_u8)->SERQ = dmaChannelCDR_u8 & 0x3Fu;
        }
    }

    // Finalize.2 Restart if required
    if (rba_AdcDsJdp_infoTable_st[hwUnit_en].restartUnit_b)
    {
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        (void)rba_AdcDsJdp_EnableUnit(RBA_ADCDSJDP_GET_LOGICAL_UNIT(hwUnit_en));
    }

    // Notice what time has been elapsed. The member of the structure currently holds the ticks of the internal timer.
    /* MR12 RULE 10.4 VIOLATION:
       ignore this for first time... must be changed outside this driver */
    rba_AdcDsJdp_infoTable_st[hwUnit_en].calibTime_us_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - rba_AdcDsJdp_infoTable_st[hwUnit_en].calibTime_us_u32);
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check result of calibration. If deviation is greater then 10% the
//! calibration is marked with error flag and default value is used.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration may be set to default values if deviation is > 10%.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsJdp_EvaluateCalibrationResults(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Check normal gain correction factor
    /* MR12 RULE 10.1, 10.3 VIOLATION:
       Enum variable calibState_en is used as bitfield with bit-coded information
       about the state of calibration. The absolute value of the variable is not
       of interest. */
    if (   (((uint32)rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en & (uint32)RBA_ADCDS_CALIB_GAIN_ERROR) > 0uL)
        || (rba_AdcDsJdp_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 > RBA_ADCDSJDP_GAIN_CALIBRATION_DIVIDER_MAX)
        || (rba_AdcDsJdp_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 < RBA_ADCDSJDP_GAIN_CALIBRATION_DIVIDER_MIN)
        || (rba_AdcDsJdp_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 > RBA_ADCDSJDP_IMPROVED_GAINCALIB_DIVIDER_MAX)
        || (rba_AdcDsJdp_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 < RBA_ADCDSJDP_IMPROVED_GAINCALIB_DIVIDER_MIN))
    {
        // Out of valid area, use default values and set error flag.
        rba_AdcDsJdp_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = RBA_ADCDS_GAIN_CALIBRATION_DIVIDER;
        rba_AdcDsJdp_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER;
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en &= ~RBA_ADCDS_CALIB_GAIN_DONE;
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_ERROR;
    }
    else
    {
        // Values ok.
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_DONE;
    }

    // Check offset within 1% area of nominal result range.
    /* MR12 RULE 10.1, 10.3 VIOLATION:
       Enum variable calibState_en is used as bitfield with bit-coded information
       about the state of calibration. The absolute value of the variable is not
       of interest. */
    if (   (((uint32)rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en & (uint32)RBA_ADCDS_CALIB_OFFSET_ERROR) > 0uL)
        || (rba_AdcDsJdp_infoTable_st[hwUnit_en].offsetCorrection_s32 > RBA_ADCDSJDP_OFFSET_CALIBRATION_MAX)
        || (rba_AdcDsJdp_infoTable_st[hwUnit_en].offsetCorrection_s32 < RBA_ADCDSJDP_OFFSET_CALIBRATION_MIN))
    {
        // Out of valid area, use default values and set error flag.
        rba_AdcDsJdp_infoTable_st[hwUnit_en].offsetCorrection_s32 = 0;
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en &= ~RBA_ADCDS_CALIB_OFFSET_DONE;
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_ERROR;
    }
    else
    {
        // Values ok.
        rba_AdcDsJdp_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_DONE;
    }
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Start DMA from top of buffer.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//! \param numberOfSamples_u32: Required samples for evaluation.
//!
//! \return none
//!
//! \pre none
//!
//! \post DMA starts transfer of calibration measurement.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsJdp_StartDMAForCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, uint32 numberOfSamples_u32)
{
    ///////////////////////////////////////////////////////////////////////////////////////////////
    // NOTE: The limitations of TIM use and DMAMUX and the compatibility to previous versions needs
    //       special handling of DMAs. The reason is, that some of the resources are limited to
    //       special DMA move engine and it is impossible to share one DMA to any of the resources.
    //       required because the TIM does not support the requested gating function.
    ///////////////////////////////////////////////////////////////////////////////////////////////

    // Make the link working for all workarounds.
    uint16 link_u16 = 0;

    // This 2-line-workaround prevents a possible internal DMA event coming from internal
    // FIFO. The disable and immediate enable will catch all pending events here. Otherwise
    // one DMA transfer is done immediately after reprogramming the DMA which will
    // stop the calibration.
    ////////////////////////////////////////////////////////////////////////////////////////
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CERQ = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;        // clear enable request flag;
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->SERQ = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;        // set enable request flag;

    ///////////////////////////////////////////////////////////////////////////////////////////
    // Redirect DSADC DMA to calibration result buffer.
    ///////////////////////////////////////////////////////////////////////////////////////////

    // Disable DMA channel hardware requests.
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CERQ = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;        // clear enable request flag;
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CDNE = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;        // clear done flag

    // Write new counter value.
    // Note: Keep link if it is used. This will work for all workarounds.
    if ((eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].BITER_ELINKX & (uint16)((uint16)1 << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS)) > (uint16)0)
    {
        /* MR12 RULE 10.8 VIOLATION:
           Cast to wider type is ok because target is 16 bit wide. */
        link_u16 = eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].BITER_ELINKX
                   & ((uint16)(((uint16)((uint16)1 << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_LEN) - (uint16)1) << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS)
                      | (uint16)((uint16)1 << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS));
    }

    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].BITER_ELINKX =   (uint16)(numberOfSamples_u32 << RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS)
                                                                                         | link_u16;
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].CITER_ELINKX =   (uint16)(numberOfSamples_u32 << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS)
                                                                                         | link_u16;

    // Set number of changable address bits according to calibration buffer size
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].ATTR = (uint16)(  (RBA_ADCDSJDP_DMA_TCD_TSIZE_16 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                                                                               | (RBA_ADCDSJDP_PRV_CALIBBUFFER_ADDRESSBITS << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)
                                                                                               | (RBA_ADCDSJDP_DMA_TCD_TSIZE_16  << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));

    /* MISRA RULE 11.3 VIOLATION: Pointer assignment to a register requires cast. */
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].DADDR = (uint32)rba_AdcDsJdp_Prv_calibBuffer_as16;

    // The channels ERQ bit is cleared when the major loop is complete.
    // Interrupt after major loop for CPUx, OS defined service requests will be used.
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].CSR |=   (uint16)((uint16)1 << RBA_REG_DMA_TCDx_CSR_DREQ_POS)
                                                                                      | (uint16)((uint16)1 << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);

    // Take care of the trigger chain.
    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        ///////////////////////////////////////////////////////////////////////////////////////////
        // Use TIM DMA in ring buffer mode always to ensure that all values will be transferred.
        // Trigger order:
        //       ADCDS --> TIM
        //         |
        //         ------> DMA(DSADC) ==> DMA(TIM)
        //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Disable DMA channel hardware requests.
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->CERQ = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;        // clear enable request flag;
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->CDNE = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;        // clear done flag

        // The channels ERQ bit must is cleared when the major loop is complete.
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaGtmChannel_u8].CSR |=   (uint16)((uint16)1 << RBA_REG_DMA_TCDx_CSR_DREQ_POS)
                                                                                                | (uint16)((uint16)1 << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
        // Write new counter value.
        // Enable channel-to-channel linking on minor loop complete.
        // Note: Keep link if it is used. This will work for all workarounds.
        if ((eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaGtmChannel_u8].BITER_ELINKX & (uint16)((uint16)1 << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS)) > (uint16)0)
        {
            /* MR12 RULE 10.8 VIOLATION:
               Cast to wider type is ok because target is 16 bit wide. */
            link_u16 = eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaGtmChannel_u8].BITER_ELINKX
                       & ((uint16)(((uint16)((uint16)1 << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_LEN) - (uint16)1) << RBA_REG_DMA_TCDx_BITER_ELINKYES_LINKCH_POS)
                          | (uint16)((uint16)1 << RBA_REG_DMA_TCDx_BITER_ELINKYES_ELINK_POS));
        }
        else
        {
            link_u16 = 0;
        }

        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaGtmChannel_u8].BITER_ELINKX =   (uint16)(numberOfSamples_u32 << RBA_REG_DMA_TCDx_BITER_ELINKYES_BITER_POS)
                                                                                                        | link_u16;
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaGtmChannel_u8].CITER_ELINKX =   (uint16)(numberOfSamples_u32 << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS)
                                                                                                        | link_u16;

        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->CINT = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;        // clear pending interrupt
        // Enable DMA channel hardware requests.
        eDMA_PTR(rba_AdcDsJdp_Prv_dmaGtmUnit_u8)->SERQ = rba_AdcDsJdp_Prv_dmaGtmChannel_u8 & 0x3Fu;        // set enable request flag;
    }

    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->CINT = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;        // clear pending interrupt
    // Enable DMA channel hardware requests.
    eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->SERQ = rba_AdcDsJdp_Prv_dmaChannel_u8 & 0x3Fu;        // set enable request flag;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check measurement state for measurements without interrupt use.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param none
//!
//! \return E_OK if measurement has been finished.
//!
//! \pre none
//!
//! \post none.
//!
///////////////////////////////////////////////////////////////////////////////
static Std_ReturnType rba_AdcDsJdp_Prv_IsMeasurementFinished(void)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // Check DMA if major count has reached zero.
    if ((eDMA_PTR(rba_AdcDsJdp_Prv_dmaUnit_u8)->TCD[rba_AdcDsJdp_Prv_dmaChannel_u8].CSR & (1uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)) > 0uL)
    {
        returnValue_uo = E_OK;
    }
    else
    {
        // Reduce bus/crossbar load for other CPUs.
        Mcu_Rb_WaitNop(8);
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Calculate sum of all measured and valid values of a calibration step
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param none
//!
//! \return sint32 sum of all valid measured values of a calibration step
//!
//! \pre none
//!
//! \post none.
//!
///////////////////////////////////////////////////////////////////////////////
static sint32 rba_AdcDsJdp_Prv_GetCalibMeasurementSum(void)
{
    uint32 calibBufferIndex_u32;
    sint32 sum_s32 = 0;

    // First values in calib buffer are invalid after converter start, buffer must contain >2 values for backward modification.
    for (calibBufferIndex_u32 = RBA_ADCDSJDP_PRV_INVALID_MEASUREMENTS; calibBufferIndex_u32 < RBA_ADCDSJDP_PRV_DMA_SAMPLES; calibBufferIndex_u32++)
    {
        sum_s32 += rba_AdcDsJdp_Prv_calibBuffer_as16[calibBufferIndex_u32];
    }
    return sum_s32;
}

#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

///////////////////////////////////////////////////////////////////////////////
//! \brief Get correction factor which has to be multiplied with raw results.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return The correction factor for results.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsJdp_GetGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsJdp_infoTable_st[rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].gainCorrectionFactor_u32;
}
uint32 rba_AdcDsJdp_GetImprovedGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsJdp_infoTable_st[rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].improvedGainCorrFactor_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get offset correction which has to be added to raw results.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return The offset correction for results.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
sint32 rba_AdcDsJdp_GetOffsetCorrection(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsJdp_infoTable_st[rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].offsetCorrection_s32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get the current state of the selected unit.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return The state.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
rba_AdcDs_State_ten rba_AdcDsJdp_GetState(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsJdp_infoTable_st[rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].state_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get current state of calibration.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return rba_AdcDs_CalibState_ten - the calibration state.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
rba_AdcDs_CalibState_ten rba_AdcDsJdp_GetCalibrationState(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsJdp_infoTable_st[rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].calibState_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check the pointer given to the initialization of the module against
//!        the pointer given as parameter to this function.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param configuration_pcst - Pointer to AdcDs configuration set (variant post-build)
//!
//! \return E_OK if pointer matches used configuration, otherwise E_NOT_OK
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsJdp_InitCheck(const rba_AdcDs_ConfigType* configuration_pcst)
{
    return (Std_ReturnType)((configuration_pcst == rba_AdcDsJdp_Config_pcst) ? E_OK : E_NOT_OK);
}


#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

//- End of Code ---------------------------------------------------------------

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
