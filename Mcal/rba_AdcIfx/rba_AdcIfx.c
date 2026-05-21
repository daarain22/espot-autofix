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

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "Std_Types.h"
#include "Adc_Prv_Types.h"
#include "Adc.h"
#include "rba_Dma.h"
#include "rba_AdcIfx.h"
#include "Adc_Prv_Queue.h"
#include "rba_BswSrv.h"
#include "rba_MemLay.h"
#include "rba_Reg.h"
#include "rba_BswSrv.h"
#include RBA_REG_SRC_H
#include RBA_REG_VADC_H

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)
#include "rba_AdcIfx_ExternalMux.h"
#endif

// Spike workaround uses CCU6.
#include RBA_REG_CCU6_H

//- File checks ---------------------------------------------------------------

// Module checks to avoid integration of incompatible files
////////////////////////////////////////////////////////////
#if (!defined(ADC_AR_RELEASE_MAJOR_VERSION) || !defined(ADC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR version numbers of Adc.h undefined."
#endif
#if ((ADC_AR_RELEASE_MAJOR_VERSION != RBA_ADCIFX_AR_RELEASE_MAJOR_VERSION) \
    || (ADC_AR_RELEASE_MINOR_VERSION != RBA_ADCIFX_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR version numbers of this header and Adc.h are different."
#endif

//- Macros --------------------------------------------------------------------

// The next definition must be STD_OFF always!
// It is for debugging purpose only!
#define RBA_ADCIFX_TEST                         STD_OFF     // Must be STD_OFF always for delivery.


// Set the sample time control to 400ns (Note: STCS=0 takes 2 module clocks!)
// This is required to improve accuracy.
//////////////////////////////////////////////////////////////////////////////
// 400ns ==> 10 additional module clocks @ 25MHz
#define RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ  (10uL - 2u)    // some devices needs

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)
// Workaround for ADC-Spike-Bug
// 400ns ==> 10 additional module clocks @ 25MHz
#define RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES      RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ
#else
// 400ns ==> 8 additional module clocks @ 20MHz
#define RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES      (8uL - 2u)
#endif

// Number of maximal required queue entries for first channel handling
// See CSCRM00534784 and NOTE in rba_AdcIfx_FirstUnitChannelInQueue_cu16 array.
#define RBA_ADCIFX_FIRSTCHANNEL_STASH_DEPTH     4u

// The SRC register, build with macro to keep the code readable.
#define RBA_ADCIFX_CREATE_DMA_SRC(dmaChannel_u8, dmaUnit_u8) \
                                  ( (uint32)(dmaChannel_u8)                     /* service request priority nr. */ \
                                  | (3uL << RBA_REG_SRC_TOS_POS)                /* type of service (here: DMA) */ \
                                  | (1uL << RBA_REG_SRC_CLRR_POS)               /* clear pending request */ \
                                  | (1uL << RBA_REG_SRC_IOVCLR_POS)             /* clear interrupt overflow bit */ \
                                  | (1uL << RBA_REG_SRC_SWSCLR_POS)             /* clear SW sticky bit */ \
                                  | (1uL << RBA_REG_SRC_SRE_POS))               /* enable service */

// The EMUX control supports bitmasked channels from Step-A on.
// Set for the external multiplexer control:
// - bitwise coding of the MUX inputs
// - external sample time control
// - MUX coding (binary/gray)
// - sequence mode
// - number of channels connected to MUX, start with channel 0
#define RBA_ADCIFX_CREATE_GxEMUXCTR(extMuxConfig_pcst) \
                                ((1uL << RBA_REG_VADC_GxEMUXCTR_EMXWC_POS) \
                                | (1uL << RBA_REG_VADC_GxEMUXCTR_EMXCSS_POS) \
                                | (1uL << RBA_REG_VADC_GxEMUXCTR_EMXST_POS) \
                                | (3uL << RBA_REG_VADC_GxEMUXCTR_EMUXMODE_POS) \
                                | (((extMuxConfig_pcst)->extMuxCoding_en == ADC_PRV_EMUX_GRAY) ? (1uL << RBA_REG_VADC_GxEMUXCTR_EMXCOD_POS) : 0uL) \
                                | ((extMuxConfig_pcst)->unitChannelField_u32 << RBA_REG_VADC_GxEMUXCTR_EMUXCH_POS) \
                                | (((uint32)(extMuxConfig_pcst)->extChannelNumber_u16 - 1u) << RBA_REG_VADC_GxEMUXCTR_EMUXSET_POS))

// The safety check Pull-Devices select
#define RBA_ADCIFX_CDSEL_VAREF                  0uL
#define RBA_ADCIFX_CDSEL_VAGND                  1uL
#define RBA_ADCIFX_CDSEL_VAREF_1d3              2uL
#define RBA_ADCIFX_CDSEL_VAREF_2d3              3uL

// The safety check limits
// Resistor and measurement limits are +-10% which is 409 (0x199) from total range of 4096 for 12-bit conversions.
#define RBA_ADCIFX_PRV_VAREF_DEVIATION          0x199
#define RBA_ADCIFX_PRV_VAREF_MIN                (0x0FFF - (RBA_ADCIFX_PRV_VAREF_DEVIATION))
#define RBA_ADCIFX_PRV_VAREF_2d3_MAX            (0x0AAB + (RBA_ADCIFX_PRV_VAREF_DEVIATION))
#define RBA_ADCIFX_PRV_VAREF_2d3_MIN            (0x0AAB - (RBA_ADCIFX_PRV_VAREF_DEVIATION))
#define RBA_ADCIFX_PRV_VAREF_1d3_MAX            (0x0555 + (RBA_ADCIFX_PRV_VAREF_DEVIATION))
#define RBA_ADCIFX_PRV_VAREF_1d3_MIN            (0x0555 - (RBA_ADCIFX_PRV_VAREF_DEVIATION))
#define RBA_ADCIFX_PRV_VAGND_MAX                (RBA_ADCIFX_PRV_VAREF_DEVIATION)

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV2_B)
#define RBA_ADCIFX_PRV_TEST_CHANNEL             24uL        // safety test channel outside valid range ("unbonded channel")
#define RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL      15uL        // result output
#else
#define RBA_ADCIFX_PRV_TEST_CHANNEL             8uL         // safety test channel outside valid range ("unbonded channel")
#define RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL      8uL         // result output
#endif
#define RBA_ADCIFX_PRV_ALIAS_CHANNEL            0u          // real channel where safety test is performed


//- Typedefs ------------------------------------------------------------------

// Type of spike workaround for internal use.
typedef enum
{
    RBA_ADCIFX_PRV_SPIKE_WA_OFF,            // Device has no spike problem.
    RBA_ADCIFX_PRV_SPIKE_WA_25MHZ,          // Dev2_BA, Dev3_CA, Dev3_DA, Dev4_BA uses 25MHz workaround
    RBA_ADCIFX_PRV_SPIKE_WA_CCU6            // Dev2_BB,    -   , Dev3_DB, Dev4_BB uses CCU6 workaround
} rba_AdcIfx_SpikeWorkaround_ten;

// See CSCRM00534784.
// Stash channels in buffer.
typedef struct
{
    uint32  entryCount_u32;                                     // The number of valid entries in stash.
    uint32  stash_u32[RBA_ADCIFX_FIRSTCHANNEL_STASH_DEPTH];     // The stash.
} rba_AdcIfx_UnitChannelStash_tst;

//- Variables -----------------------------------------------------------------

// The DMA buffers for external multiplexers.
// Note: The used buffer is rba_AdcIfx_resBufExtMux#_au32[ADC_CFG_EMUX#_UNIT_CHANNELS][ADC_CFG_EMUX#_EXT_CHANNELS] only, but
//       the size definition guaratees that the access is within one memory area and alignment does not produce linker errors
//       that comes from gaps in memory use.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX0(uint32, rba_AdcIfx_resBufExtMux0_au32[ADC_CFG_EMUX0_DMA_CHANNELS][ADC_CFG_EMUX0_EXT_CHANNELS]);
#endif
#if (ADC_CFG_EMUX1_CONTROL == STD_ON)
RBA_ADCIFX_RBA_MEMLAY_USE_RAM_EMUX1(uint32, rba_AdcIfx_resBufExtMux1_au32[ADC_CFG_EMUX1_DMA_CHANNELS][ADC_CFG_EMUX1_EXT_CHANNELS]);
#endif
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }


//! \brief The one and only Background group.
//! (Inplementation is done in rba_AdcIfx.c, but do not declare in Adc.h)
#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
const Adc_Cfg_GroupConfigType* rba_AdcIfx_bkgGroupConfig_pcst;
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"

// Check configuration for external multiplexer and implement if found.
//static void rba_AdcIfx_InitExtMux(groupConfig_pcst, boolean* firstTriggerSet_b);

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"

// The result value of the converter check.
static Std_ReturnType rba_AdcIfx_safetyCheckResult_uo = E_NOT_OK;

// This struct has a bitcoded info which channels has to be checked.
static uint32 rba_AdcIfx_safetyCheckMarker_u32;

#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
#endif


///////////////////////////////////////////////////////////////////////////////////////////////////
// See CSCRM00534784.
// This table contains the first channels for every unit which may be converted by the unit
// itself - and not with background conversion. This is required to have a conversion as close
// as possible to a HW trigger without any delay. The configuration must take care that the
// lower priority (background) channels are connected to the same HW trigger. Background is
// not useable for these channels because virtual background conversion causes arbitration delay.
///////////////////////////////////////////////////////////////////////////////////////////////////
#define RBA_ADCDS_START_SECTION_CONST_16
#include "Adc_MemMap.h"
static const uint16 rba_AdcIfx_FirstUnitChannelInQueue_cu16[] =
{
   // offset: the number of the HW unit
   // value:  the bitcoded channel number of the first channel

   ///////////////////////////////////////////////////////////////////////////////////////////
   // NOTE: The highest first channel must not exceed RBA_ADCIFX_FIRSTCHANNEL_STASH_DEPTH !!!!
   ///////////////////////////////////////////////////////////////////////////////////////////
   1u << 4u,    // Unit0 Channel4, highest first channel
   1u,          // Unit1 Channel0
   1u,          // Unit2 Channel0
   1u << 2u,    // Unit3 Channel2
   1u,          // Unit4 Channel0
   1u,          // Unit5 Channel0
   1u,          // Unit6 Channel0
   1u,          // Unit7 Channel0
   1u,          // Unit8 Channel0
   1u,          // Unit9 Channel0
   1u,          // Unit10 Channel0
};
#define RBA_ADCDS_STOP_SECTION_CONST_16
#include "Adc_MemMap.h"

//- Declarations --------------------------------------------------------------

//LOCAL_INLINE void rba_AdcIfx_Prv_StartConversionImmediately(const Adc_Cfg_GroupConfigType* groupConfig_pcst);

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
// Check configuration for external multiplexer and implement if found.
static void rba_AdcIfx_Prv_InitExtMux(const Adc_Cfg_GroupConfigType* groupConfig_pcst, boolean* firstTriggerSet_pb);
#endif

// Start arbiter for converter events.
static void rba_AdcIfx_Prv_StartArbiter(Adc_Rb_HwUnitType hwUnit_en);

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
static void rba_AdcIfx_Prv_DoConverterSafetyCheck(void);
#endif

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

//- Inline functions ----------------------------------------------------------

//LOCAL_INLINE void rba_AdcIfx_Prv_StartConversionImmediately(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
//{
//    Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;
//    VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_CLRPND;        // Clear pending bits.
//    VADC.UNIT[hwUnit_en].GxSEFCLR = RBA_ADCIFX_SEFCLR;          // Clear all result events.
//
//    // Start conversion, enable interrupt.
//    if (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_CONTINUOUS)
//    {
//        VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_AUTOSCAN | RBA_ADCIFX_SMR_LOAD_EVENT;
//    }
//    else
//    {
//        // One shot conversion.
//        VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_LOAD_EVENT;
//    }
//}

//- Local functions -----------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

// This is a helper function which extracts workaround information from chip.
// Returns type of needed workaround.
// See Infineon documentation for spike workaround.
LOCAL_INLINE rba_AdcIfx_SpikeWorkaround_ten rba_AdcIfx_Prv_GetSpikeWorkaroundType(void)
{
    //==================================================================================================
    // Device       CHIPID.CHREV    25MHz-WA    CCU6-WA     Remark
    //--------------------------------------------------------------------------------------------------
    // Dev2_BA      0x10            x           -           TC26x BA :  SCU_CHIPID.CHREV =  01_0000b
    // Dev2_BB      0x11            -           x           TC26x BB :  SCU_CHIPID.CHREV =  01_0001b
    // Dev3_CA      0x20            x           -           TC27x CA :  SCU_CHIPID.CHREV =  10_0000b
    // Dev3_CB      -               -           -           cancelled
    // Dev3_DA      0x30            x           -           TC27x DA :  SCU_CHIPID.CHREV =  11_0000b
    // Dev3_DB      0x31            -           x           TC27x DB :  SCU_CHIPID.CHREV =  11_0001b
    // Dev4_BA      0x10            x           -           TC29x BA :  SCU_CHIPID.CHREV =  01_0000b
    // Dev4_BB      0x11            -           x           TC29x BB :  SCU_CHIPID.CHREV =  01_0001b
    //==================================================================================================

    Mcu_Rb_ChipId_tst ChipId_st;
    Mcu_Rb_GetChipId(&ChipId_st);

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV2_B)
    return (ChipId_st.CHREV > 0x10u) ? RBA_ADCIFX_PRV_SPIKE_WA_CCU6 : RBA_ADCIFX_PRV_SPIKE_WA_25MHZ;
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B)
    return (ChipId_st.CHREV > 0x10u) ? RBA_ADCIFX_PRV_SPIKE_WA_CCU6 : RBA_ADCIFX_PRV_SPIKE_WA_25MHZ;
#elif (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL)
    {
        rba_AdcIfx_SpikeWorkaround_ten spikeWa_en;
        if ((ChipId_st.CHREV & 0x30u) == 0x20u)
        {
            // Dev3_C
            spikeWa_en = (ChipId_st.CHREV > 0x20u) ? RBA_ADCIFX_PRV_SPIKE_WA_CCU6 : RBA_ADCIFX_PRV_SPIKE_WA_25MHZ;
        }
        else if (ChipId_st.CHREV >= 0x30u)
        {
            // Dev3_D
            spikeWa_en = (ChipId_st.CHREV > 0x30u) ? RBA_ADCIFX_PRV_SPIKE_WA_CCU6 : RBA_ADCIFX_PRV_SPIKE_WA_25MHZ;
        }
        else
        {
            spikeWa_en = RBA_ADCIFX_PRV_SPIKE_WA_OFF;
        }
        return spikeWa_en;
    }
#else
    return RBA_ADCIFX_PRV_SPIKE_WA_OFF;
#endif
}

// This is a helper function which installs CCU6 workaround.
// Returns E_OK if CCU6 workaround has been installed, else E_NOT_OK.
// See Infineon documentation for spike workaround.
static uint32 rba_AdcIfx_Prv_InstallCCU6Workaround(void)
{
    uint32 retVal_u32 = E_NOT_OK;

    switch (rba_AdcIfx_Prv_GetSpikeWorkaroundType())
    {
        case RBA_ADCIFX_PRV_SPIKE_WA_25MHZ:
            // Must use 25MHz workaround for ADC-Spike-Bug
            VADC.CMN.GLOBCFG =   (1uL << RBA_REG_VADC_GLOBCFG_DIVWC_POS)                // GLOBCFG.DIVWC => 1 [Write DIVx allowed]
                               | (3uL << RBA_REG_VADC_GLOBCFG_DIVA_POS)                 // GLOBCFG.DIVA => 25 MHz because of ADC-Spike-Bug
                               | (3uL << RBA_REG_VADC_GLOBCFG_DIVD_POS);                // GLOBCFG.DIVD => 25 MHz because of ADC-Spike-Bug (tSlot = 40ns)
                                                                                        // GLOBCFG.DPCAL[0...3] => 0 [Enable post calibration]
            break;

        case RBA_ADCIFX_PRV_SPIKE_WA_CCU6:
            // Install CCU6 workaround and return info to caller.
            // Note: The CCU60 T13 is forbidden to use otherwise!
            //////////////////////////////////////////////////////

            // Register access requires supervisor mode and released endinit protection.
            Mcu_Rb_ResetEndInit();
            CCU60.CLC = 0;                                          // Start clocking of unit.
            // Switch register protection on.
            Mcu_Rb_SetEndInit();

            CCU60.T13PR = 4;                                        // T13 period register: results in 4+1 clock periods (100MHz) = 20MHz.
            CCU60.CC63SR = 4;                                       // T13 compare register: configures duty cycle of 40ns low and 10ns high.
            CCU60.MODCTR = 1uL << RBA_REG_CCU6_MODCTR_ECT13O_POS;   // Enable compare timer output: route CC63ST signals out to COUT63.
            CCU60.TCTR4 =   (1uL << RBA_REG_CCU6_TCTR4_T13STR_POS)  // T13: enable shadow transfer & start timer.
                          | (1uL << RBA_REG_CCU6_TCTR4_T13RS_POS);
            CCU60.MOSEL = 0x00000000uL;                             // CCU60_COUT63 routed to output signal CCU6061 TRIG1.

            // Switch on the workaround.
            // Note that this pin has a different meaning in this metal fix (do not trust description from manual).
            VADC.CMN.GLOBCFG |=   (1uL << RBA_REG_VADC_GLOBCFG_DIVWC_POS)               // GLOBCFG.DIVWC => 1 [Write DIVx allowed]
                                | (1uL << RBA_REG_VADC_GLOBCFG_DCMSB_POS);              // Switch on synchronization.

            retVal_u32 = E_OK;
            break;

        case RBA_ADCIFX_PRV_SPIKE_WA_OFF:
        default:
            // This case should not occur due to device specific covering of the function use.
            RBA_BSWSRV_DEBUG_HALT();
            break;
    }

    return retVal_u32;
}

// This is a helper function to start arbiter for converter events.
// StepA device must start synchronized.
// See ADC_AI.006 Asynchronous conversion start of VADC pairs for details.
static void rba_AdcIfx_Prv_StartArbiter(Adc_Rb_HwUnitType hwUnit_en)
{
    // Set arbitration priority.
    VADC.UNIT[hwUnit_en].GxARBPR = RBA_ADCIFX_GxARBPR;

    // Start arbiter for real hardware unit.
    switch (rba_AdcIfx_Prv_GetSpikeWorkaroundType())
    {
        case RBA_ADCIFX_PRV_SPIKE_WA_25MHZ:
            // Dev2_BA, Dev3_C, Dev3_DA and Dev4_BA must implement 25MHz spike workaround
            VADC.UNIT[hwUnit_en].GxARBCFG = RBA_ADCIFX_GxARBCFG_SPIKE_WA_25MHZ;
             break;

        case RBA_ADCIFX_PRV_SPIKE_WA_OFF:
        case RBA_ADCIFX_PRV_SPIKE_WA_CCU6:
        default:
            VADC.UNIT[hwUnit_en].GxARBCFG = RBA_ADCIFX_GxARBCFG;
            break;
    }
}

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
// This is a helper function which calculates the number of bits in address lines
// which may change for the given buffer size (buffer must be aligned correct).
static uint32 rba_AdcIfx_Prv_GetNumberOfTogglingBits(uint32 bufferSize_u32)
{
    uint32 togglingBits_u32 = 0uL;

    if (bufferSize_u32 > 0uL)
    {
        // Calculates the number of bits in source address which may change.
        while ((bufferSize_u32 & 1uL) == 0uL)
        {
            togglingBits_u32++;
            bufferSize_u32 >>= 1u;
        }
    }
    return togglingBits_u32;
}
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }
#endif

//-----------------------------------------------------------------------------
//! \brief Build source control register for HW trigger mode.
//! Note: Function is for single implementation of equal code parts.
//! \param groupConfig_pcst - Pointer to group configuration.
//! \pre There must be some checks before. Call for ADC_CONV_MODE_ONESHOT only.
//! \post None
//! \return Source control register content.
//-----------------------------------------------------------------------------
static uint32 rba_AdcIfx_Prv_CreateSourceControlRegister(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    uint32 register_u32 = 0;

    // If trigger source is HW and there is no group trigger we have a configuration problem!
    if (groupConfig_pcst->groupTrigger_en != ADC_PRV_GROUP_TRIG_EMPTY)
    {
        // There are 2 connections to GTM in IFX.
        uint32 gateSource_u32 = (groupConfig_pcst->groupTrigger_en == ADC_PRV_GROUP_TRIG0) ? RBA_ADCIFX_GATE_LINE0 : RBA_ADCIFX_GATE_LINE1;

        // Set trigger mode for hardware trigger.
        // The gate input is used as trigger line.
        switch (groupConfig_pcst->triggerSignal_en)
        {
            case ADC_HW_TRIG_RISING_EDGE:
                register_u32 = gateSource_u32 | RBA_ADCIFX_TRIGGER_RISING_EDGE;
                break;

            case ADC_HW_TRIG_FALLING_EDGE:
                register_u32 = gateSource_u32 | RBA_ADCIFX_TRIGGER_FALLING_EDGE;
                break;

            case ADC_HW_TRIG_BOTH_EDGES:
            default:
                register_u32 = gateSource_u32 | RBA_ADCIFX_TRIGGER_BOTH_EDGES;
                break;
        }
    }

    return register_u32;
}

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
//-----------------------------------------------------------------------------
//! \brief Initialize use of single DMA. This version supports up to 8 EMUX
//! per hardware unit.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post Conversion for external MUX is prepared.
//! \return None
//-----------------------------------------------------------------------------
static void rba_AdcIfx_Prv_InitExtMuxQueueAndDma(const Adc_Cfg_GroupConfigType* groupConfig_pcst, Adc_Rb_HwUnitType hwUnit_en, boolean* firstTriggerSet_pb)
{
    // Use faster access to configuration struct.
    const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

    // Check if non MUX channels are used in this group. If not an interrupt must be generated after conversion of last queue element.
    boolean mustGenerateInterrupt_b = (boolean)(((uint32)groupConfig_pcst->channelMask_u16[0] ^ extMuxConfig_pcst->unitChannelField_u32) == 0uL);

    // The number of channels with connected MUX.
    const uint16 eMuxNumber_u16 = extMuxConfig_pcst->unitChannelNumber_u16;
    uint32 eMuxChannel_u32 = extMuxConfig_pcst->unitChannelField_u32;
    uint16 eMuxIndex_u16;
    uint8 ePosChannel_u8 = 0;

    uint8 posChannel_au8[ADC_CFG_EMUX0_EXT_CHANNELS];
    uint8* posChannel_pu8 = posChannel_au8;

    // Use initialized memory.
    rba_BswSrv_MemSet8(posChannel_au8, 0xFF, ADC_CFG_EMUX0_EXT_CHANNELS);

    // Get all EMUX channel positions first and store in an array. This is required to
    // reverse the order in conversion queue to get the same result order like the previous versions
    // of this driver. The ISR must not be changed.
    while (eMuxChannel_u32 > 0uL)
    {
        if ((eMuxChannel_u32 & 1uL) == 1uL)
        {
            *posChannel_pu8 = ePosChannel_u8;
            posChannel_pu8++;
        }
        ePosChannel_u8++;
        eMuxChannel_u32 >>= 1u;
    }

    /////////////////////////////////////////////////////////////////////////////////////
    // DMA
    // Note: It is urgently requested that the buffers are aligned to a
    //       ADC_CFG_EMUX0_DMA_CHANNELS alignment, the DMA transfer will fail otherwise.
    /////////////////////////////////////////////////////////////////////////////////////

    {
        // Iterate over all channels which have external multiplexer connected.
        // Note: The entries in the configuration must match the bitcoded channels above.
        for (eMuxIndex_u16 = 0; eMuxIndex_u16 < eMuxNumber_u16; eMuxIndex_u16++)
        {
            // Pointer ends behind valid entry in preparation loop.
            posChannel_pu8--;
            ePosChannel_u8 = *posChannel_pu8;

            // The results for the EMUX conversions are moved  A L L  to the channel result register of the first EMUX channel.
            VADC.UNIT[hwUnit_en].GxCHCTR[ePosChannel_u8] = ((uint32)posChannel_au8[0]) << RBA_REG_VADC_GxCHCTRy_RESREG_POS;

            // Multiplexers which belongs to a HW unit (except background) and which are connected
            // to hardware triggers must have a queue entry like "normal" hardware triggered channels.
            if (groupConfig_pcst->hwUnit_en != ADC_RB_HW_UNIT_BKG)
            {
                uint32 queueRegister_u32 = 0;

                // For the last queue entry a request source event interrupt is generated upon a request
                // source event (if the related conversion is finished) - if no other channel is linked to queue.
                if (mustGenerateInterrupt_b && (posChannel_pu8 == &posChannel_au8[0]))
                {
                    queueRegister_u32 = RBA_ADCIFX_GxQINR0_ENSI;
                }

                // HW trigger must automatic refill the queue. For SW triggers the entries must be
                // in the queue only one time.
                if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
                {
                    queueRegister_u32 |= RBA_ADCIFX_GxQINR0_RF;
                }

                if (!(*firstTriggerSet_pb))
                {
                    // Only the first trigger must be set, other conversions
                    // must run without any condition.
                    queueRegister_u32 |= RBA_ADCIFX_GxQINR0_EXTR;
                    *firstTriggerSet_pb = TRUE;
                }

                // Link queue entry.
                VADC.UNIT[hwUnit_en].GxQBUR0_QINR0 = queueRegister_u32 | (ePosChannel_u8 & RBA_ADCIFX_GxQINR0_CH_MASK);
            }
        }

        // For the EMUX result register: enable service request, wait for read mode.
        // This is urgently required, it ensures that the next conversion keeps waiting
        // until the DMA has transferred the complete result register area.
        VADC.UNIT[hwUnit_en].GxRCR[posChannel_au8[0]] = (1uL << RBA_REG_VADC_GxRCRy_SRGEN_POS) | (1uL << RBA_REG_VADC_GxRCRy_WFR_POS);

    }

    // Create one DMA trigger for all result registers to the last queue entry.
    ////////////////////////////////////////////////////////////////////////////
    {
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;

        // Initialize DMA channel.
        if (rba_Dma_GetIdx(extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Source address for DMA is the first found EMUX channel where all results will be put to.
            /* MISRA RULE 11.3 VIOLATION: Pointer assignment to a register requires cast. */
            DMA.CH[dmaChannel_u8].SADR = (uint32)&VADC.UNIT[hwUnit_en].GxRES[posChannel_au8[0]];

            switch (extMuxConfig_pcst->extMux_en)
            {
#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
                case ADC_PRV_EMUX0:
                    {
                        // Use maximal number of toggling bits to limit DMA area additionally.
                        uint32 cbld_u32 = rba_AdcIfx_Prv_GetNumberOfTogglingBits(sizeof(uint32) * ADC_CFG_EMUX0_DMA_CHANNELS * ADC_CFG_EMUX0_EXT_CHANNELS);

                        // Set address write handling:
                        // - source address fix, decrement destination only (see DADR setting)
                        // - use shadow address for destination address load, start writing access
                        // - enable circular buffers
                        DMA.CH[dmaChannel_u8].ADICR =   (cbld_u32 << RBA_REG_DMA_ADICRx_CBLD_POS)
                                                       | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)
                                                       | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)
                                                       | (6uL << RBA_REG_DMA_ADICRx_SHCT_POS);

                        /* MISRA RULE 11.3 VIOLATION: Pointer assignment to a register requires cast. */
                        DMA.CH[dmaChannel_u8].DADR = (uint32)&rba_AdcIfx_resBufExtMux0_au32[ADC_CFG_EMUX0_UNIT_CHANNELS-1u][ADC_CFG_EMUX0_EXT_CHANNELS-1u];

                        // Set DMA transfer mode and transfer counter:
                        // - transfer 1 block with 1 move, 32 bit
                        // - continuous mode operation
                        // - transfer counter loaded with number of all transfers
                        DMA.CH[dmaChannel_u8].CHCFGR =   (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)           // 2u => 32 bit
                                                        | (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)
                                                        | (((uint32)ADC_CFG_EMUX0_UNIT_CHANNELS * ADC_CFG_EMUX0_EXT_CHANNELS) << RBA_REG_DMA_CHCFGRx_TREL_POS);

                        // Enable hardware triggered transfer
                        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
                    }
                    break;
#endif

#if (ADC_CFG_EMUX1_CONTROL == STD_ON)
                    case ADC_PRV_EMUX1:
                    {
                        // Use maximal number of toggling bits to limit DMA area additionally.
                        uint32 cbld_u32 = rba_AdcIfx_Prv_GetNumberOfTogglingBits(sizeof(uint32) * ADC_CFG_EMUX1_DMA_CHANNELS * ADC_CFG_EMUX1_EXT_CHANNELS);

                        // Set address write handling:
                        // - source address fix, decrement destination only (see DADR setting)
                        // - use shadow address for destination address load, start writing access

                        // Circular buffer must be enabled now. Check and add for desired functionality.
                        DMA.CH[dmaChannel_u8].ADICR =   (cbld_u32 << RBA_REG_DMA_ADICRx_CBLD_POS)
                                                       | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)
                                                       | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)
                                                       | (6uL << RBA_REG_DMA_ADICRx_SHCT_POS);

                        /* MISRA RULE 11.3 VIOLATION: Pointer assignment to a register requires cast. */
                        DMA.CH[dmaChannel_u8].DADR = (uint32)&rba_AdcIfx_resBufExtMux1_au32[ADC_CFG_EMUX1_UNIT_CHANNELS-1u][ADC_CFG_EMUX1_EXT_CHANNELS-1u];

                        // Set DMA transfer mode and transfer counter:
                        // - enable hardware triggered transfer
                        // - transfer 1 block with 1 move, 32 bit
                        // - continuous mode operation
                        // - transfer counter loaded with number of all transfers
                        DMA.CH[dmaChannel_u8].CHCFGR =   (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)           // 2u => 32 bit
                                                        | (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)
                                                        | (((uint32)ADC_CFG_EMUX1_UNIT_CHANNELS * ADC_CFG_EMUX1_EXT_CHANNELS) << RBA_REG_DMA_CHCFGRx_TREL_POS);

                        // Enable hardware triggered transfer
                        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
                    }
                    break;
#endif

                default:
                    break;
            }

            // Use shadow address for destination address reload on start of new transfer.
            // This will work as long as the SHADR is in "Direct Write Mode".
            DMA.CH[dmaChannel_u8].SHADR = DMA.CH[dmaChannel_u8].DADR;

            // Link DMA trigger to service request node SR3.
            SRC.VADCG[hwUnit_en].SR3 = RBA_ADCIFX_CREATE_DMA_SRC(dmaChannel_u8, dmaUnit_u8);

            // Activate the service request node according to first EMUX channel.
            if (posChannel_au8[0] < 8u)
            {
                VADC.UNIT[hwUnit_en].GxREVNP0 |= 0x3uL << (posChannel_au8[0] * RBA_REG_VADC_GxREVNP0_REV0NP_LEN);
            }
            else
            {
                VADC.UNIT[hwUnit_en].GxREVNP1 |= 0x3uL << ((posChannel_au8[0] - 8) * RBA_REG_VADC_GxREVNP1_REV8NP_LEN);
            }
       }
    }
}
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }

//-----------------------------------------------------------------------------
//! \brief Initialize external multiplexer handling.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post Conversion for external MUX is prepared.
//! \return None
//-----------------------------------------------------------------------------
/* MR12 RULE 8.13 VIOLATION: Parameter firstTriggerSet_pb is not constant in all variants. */
static void rba_AdcIfx_Prv_InitExtMux(const Adc_Cfg_GroupConfigType* groupConfig_pcst, boolean* firstTriggerSet_pb)
{
    if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
    {
        // Use faster access to configuration struct.
        const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

        // Real physical HW unit required.
        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;
        if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            hwUnit_en = extMuxConfig_pcst->hwUnit_en;
        }

        ///////////////////////////////////////////////////////////////////////
        // EMUX
        ///////////////////////////////////////////////////////////////////////

        // Link the unit to the MUX output pins.
#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
        if (extMuxConfig_pcst->extMux_en == ADC_PRV_EMUX0)
        {
            // EMUX0 output on P02.6/7/8 (ADC_PRV_EMUX0_P1) or P33.3/2/1 (ADC_PRV_EMUX0_P0)
            VADC.CMN.EMUXSEL |= (uint32)hwUnit_en << RBA_REG_VADC_EMUXSEL_EMUXGRP0_POS;
        }
#endif
#if (ADC_CFG_EMUX1_CONTROL == STD_ON)
        if (extMuxConfig_pcst->extMux_en == ADC_PRV_EMUX1)
        {
            // EMUX1 output on P00.6/7/8 (ADC_PRV_EMUX1_P1) or P33.6/5/4 (ADC_PRV_EMUX1_P0)
            VADC.CMN.EMUXSEL |= (uint32)hwUnit_en << RBA_REG_VADC_EMUXSEL_EMUXGRP1_POS;
        }
#endif

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
        // See footnote GxEMUXCTR description:
        // "For single-step mode and sequence mode: Select the start value before selecting the respective mode."
        // This sets the active counter to the correct start value.
        VADC.UNIT[hwUnit_en].GxEMUXCTR =   (1uL << RBA_REG_VADC_GxEMUXCTR_EMXWC_POS)
                                         | ((uint32)(extMuxConfig_pcst->extChannelNumber_u16 - 1u) << RBA_REG_VADC_GxEMUXCTR_EMUXSET_POS);

        // The register content depends on silicon step. Encapsulated in macro therefore.
        VADC.UNIT[hwUnit_en].GxEMUXCTR = RBA_ADCIFX_CREATE_GxEMUXCTR(extMuxConfig_pcst);

        // Link all EMUX channels to internal queue.
        rba_AdcIfx_Prv_InitExtMuxQueueAndDma(groupConfig_pcst, hwUnit_en, firstTriggerSet_pb);
#else
        (void)firstTriggerSet_pb;
        rba_AdcIfx_Prv_InitEmuxControlTcd(groupConfig_pcst);
#endif
    }
}

#endif

#if (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON)
//-----------------------------------------------------------------------------
//! \brief Initialize DMA transfer mode for channels to SRN2.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post DMA is linked to EOC of the dedicated channel.
//! \return None
//-----------------------------------------------------------------------------
static void rba_AdcIfx_Prv_InitDmaChannelProcessing(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    if (groupConfig_pcst->dmaId_en != RBA_DMA_NUM_IDS_E)
    {
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;

        // Initialize DMA channel.
        if (rba_Dma_GetIdx(groupConfig_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Real physical HW unit required.
            Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

            // Need access mask as variable for later shift operation.
            uint32 dmaAccessMask_u32 = (uint32)groupConfig_pcst->dmaAccessMask_u16;

            // The position of the dedicated result register.
            uint32 resRegCount_u32 = 0;

            // REVNP value for SRN2.
            uint32 srnREVNP_u32 = 2;
            boolean useUpperREVNP_b = FALSE;

            if ((dmaAccessMask_u32 & 0xFFuL) > 0uL)
            {
                while ((dmaAccessMask_u32 & 1uL) == 0uL)
                {
                    srnREVNP_u32 <<= RBA_REG_VADC_GxREVNP0_REV0NP_LEN;
                    dmaAccessMask_u32 >>= 1u;
                    resRegCount_u32++;
                }
            }
            else
            {
                if ((dmaAccessMask_u32 & 0xFF00uL) > 0uL)
                {
                    // Modify start values for upper byte evaluation.
                    useUpperREVNP_b = TRUE;
                    dmaAccessMask_u32 >>= 8u;
                    resRegCount_u32 = 8;

                    while ((dmaAccessMask_u32 & 1uL) == 0uL)
                    {
                        srnREVNP_u32 <<= RBA_REG_VADC_GxREVNP1_REV8NP_LEN;
                        dmaAccessMask_u32 >>= 1u;
                        resRegCount_u32++;
                    }
                }
            }

            // Set source address to the appended DMA
            DMA.CH[dmaChannel_u8].SADR = (uint32)&VADC.UNIT[hwUnit_en].GxRES[resRegCount_u32];

            // Link DMA trigger to service request node SR2.
            SRC.VADCG[hwUnit_en].SR2 = RBA_ADCIFX_CREATE_DMA_SRC(dmaChannel_u8, dmaUnit_u8);

            // Activate the service request node 2 via Result Event Node Pointer Register.
            if (useUpperREVNP_b == FALSE)
            {
                VADC.UNIT[hwUnit_en].GxREVNP0 |= srnREVNP_u32;
            }
            else
            {
                VADC.UNIT[hwUnit_en].GxREVNP1 |= srnREVNP_u32;
            }

            // Enable generation of service request
            VADC.UNIT[hwUnit_en].GxRCR[resRegCount_u32] = 1uL << RBA_REG_VADC_GxRCRy_SRGEN_POS;
        }
    }
}
#endif

//- Functions -----------------------------------------------------------------

//-----------------------------------------------------------------------------
//! \brief This function initializes IFX specific ADC hardware units.
//! \param actualConfig_pcst - Pointer to Adc configuration set.
//! \pre Autosar checks must be passed.
//! \post Hardware is initialized according to configuration settings.
//! \return None
//-----------------------------------------------------------------------------
void rba_AdcIfx_Init(const Adc_ConfigType* actualConfig_pcst)
{
    // ARREF: ADC056, ADC246, ADC247, ADC248, ADC249, ADC250
    /////////////////////////////////////////////////////////

    uint32 channelIndex_u32;
    uint8 groupIndex_u8;

    // Register access requires supervisor mode and released endinit protection.
    Mcu_Rb_ResetEndInit();

    // Common settings
    VADC.CMN.CLC = 0x00000008;      // CLC.DISR => 0 [enable module], CLC.EDIS => 1 [disregard sleep mode control]
    VADC.CMN.OCS = 0x00000000;      // OCS => 0 [no trigger, no suspend]

    VADC.CMN.GLOBCFG =   (1uL << RBA_REG_VADC_GLOBCFG_DIVWC_POS)                // GLOBCFG.DIVWC => 1 [Write DIVx allowed]
                       | (((uint32)actualConfig_pcst->globalConfig_pcst->prescale_tuo & 0x1Fu)  << RBA_REG_VADC_GLOBCFG_DIVA_POS)
                       | (0uL << RBA_REG_VADC_GLOBCFG_DIVD_POS);                // GLOBCFG.DIVD => 0 [Arbiter clock = ADC clock]
                                                                                // GLOBCFG.DPCAL[0...7] => 0 [Enable post calibration]

    // Switch register protection on.
    Mcu_Rb_SetEndInit();

//    // Safety register settings (currently not required).
//    Mcu_Rb_ResetEndInitSfty();
//    VADC.CMN.ACCEN0 = 0xFFFFFFFF;   // ACCEN0 => 0xFFFFFFFF [access from everywhere]
//    // NOT for TC27D:
//    VADC.CMN.ACCPROT0 = 0x00000000;   // ACCPROT0 => 0x00000000 [full access to channels and EMUX]
//    VADC.CMN.ACCPROT1 = 0x00000000;   // ACCPROT1 => 0x00000000 [full access to service and results]
//    Mcu_Rb_SetEndInitSfty();

    // Init loop: iterate over all configured groups.
    for (groupIndex_u8 = 0; groupIndex_u8 < actualConfig_pcst->numberOfGroups_u8; groupIndex_u8++)
    {
        boolean firstTriggerSet_b = FALSE;

        const Adc_Cfg_GroupConfigType* groupConfig_pcst = &actualConfig_pcst->groupConfig_pcst[groupIndex_u8];

        // Add conversion mode, triggers and other stuff.
        //////////////////////////////////////////////////
        if (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            // Fill all bitmasked background channels.
            ///////////////////////////////////////////
            Adc_Rb_HwUnitType hwUnit_en;
            /* MR12 RULE 10.1 VIOLATION: Enum is used as operand, consecutive handling of units is guaranteed. */
            for (hwUnit_en = ADC_RB_HW_UNIT0; hwUnit_en < ADC_RB_HW_UNIT_ENTRIES; hwUnit_en++)
            {
                uint32 channelMask_u32 = (uint32)groupConfig_pcst->channelMask_u16[hwUnit_en];
                VADC.CMN.BRSSEL[hwUnit_en] = channelMask_u32;

                if (channelMask_u32 > 0uL)
                {
                    // Store all results with the channel offset.
                    for (channelIndex_u32 = 0; channelIndex_u32 < (uint32)RBA_ADCIFX_NUM_CHANNELS; channelIndex_u32++)
                    {
                        // Select only channels which belongs to the group. Must not override other channels
                        // in groups which are moved to other result registers (MUX channels, for instance).
                        if (((channelMask_u32 >> channelIndex_u32) & 1uL) > 0uL)
                        {
                            VADC.UNIT[hwUnit_en].GxCHCTR[channelIndex_u32] = channelIndex_u32 << RBA_REG_VADC_GxCHCTRy_RESREG_POS;
                        }
                    }

                    // Set the group arbitration for this unit.
                    rba_AdcIfx_Prv_StartArbiter(hwUnit_en);

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
                    // Mark all units used in background.
                    rba_AdcIfx_safetyCheckMarker_u32 |= 1uL << (uint32)hwUnit_en;
#endif
                }
            }

            // Clear all pending bits.
            VADC.CMN.BRSMR = RBA_ADCIFX_SMR_CLRPND;

            // Assign control and source mode registers.
            switch (groupConfig_pcst->groupConvMode_en)
            {
                case ADC_CONV_MODE_ONESHOT:
                    // Note that software trigger must not have additional settings.
                    if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
                    {
                        // Note: HW trigger must not be enabled by default
                        //VADC.CMN.BRSCTRL = RBA_ADCIFX_CreateSourceControlRegister(groupConfig_pcst);

                        // Source mode is trigger.
                        VADC.CMN.BRSMR = RBA_ADCIFX_SMR_TRIGGER;
                    }
                    break;

                case ADC_CONV_MODE_CONTINUOUS:
                    // Source mode is auto scan.
                    VADC.CMN.BRSMR = RBA_ADCIFX_SMR_AUTOSCAN;
                    break;

                default:
                    break;
            }

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
            // Check configuration for external multiplexer and implement if found.
            rba_AdcIfx_Prv_InitExtMux(groupConfig_pcst, &firstTriggerSet_b);
#endif

            // Mark this group for processing in ISR.
            rba_AdcIfx_bkgGroupConfig_pcst = groupConfig_pcst;

            // Enable service request for background group interrupt.
            VADC.CMN.GLOBEVNP = 0x00000000;                     // SEV0NP selects service request line 0 (is equal to reset value).
            VADC.CMN.BRSMR |= RBA_ADCIFX_SMR_ENSI;              // Source interrupt is generated after last pending channel has been converted.

            // Enable interrupts for CPU0, clear IOV, SWS and SRR.
            // (OS defined service requests will be completed.)
            SRC.VADCCG[0].SR0 |= 0x52000400uL;                  // Keep OS priority.

            // Add sample time clocks to improve accuracy.
            switch (rba_AdcIfx_Prv_GetSpikeWorkaroundType())
            {
                case RBA_ADCIFX_PRV_SPIKE_WA_25MHZ:
                    // Dev2_BA, Dev3_C, Dev3_DA and Dev4_BA must implement 25MHz spike workaround
                    VADC.CMN.GLOBICLASS0 =   (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GLOBICLASS0_STCS_POS)
                                           | (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GLOBICLASS0_STCE_POS);
                    VADC.CMN.GLOBICLASS1 =   (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GLOBICLASS1_STCS_POS)
                                           | (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GLOBICLASS1_STCE_POS);
                     break;

                case RBA_ADCIFX_PRV_SPIKE_WA_OFF:
                case RBA_ADCIFX_PRV_SPIKE_WA_CCU6:
                default:
                    VADC.CMN.GLOBICLASS0 =   (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GLOBICLASS0_STCS_POS)
                                           | (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GLOBICLASS0_STCE_POS);
                    VADC.CMN.GLOBICLASS1 =   (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GLOBICLASS1_STCS_POS)
                                           | (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GLOBICLASS1_STCE_POS);
                   break;
            }
        }
        else // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
        {
            Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

            // Assign bitcoded channels to group and take it away from background.
            VADC.UNIT[hwUnit_en].GxCHASS |= (uint32)groupConfig_pcst->channelMask_u16[0];

            // Store all results with the channel offset.
            for (channelIndex_u32 = 0uL; channelIndex_u32 < (uint32)RBA_ADCIFX_NUM_CHANNELS; channelIndex_u32++)
            {
                // Select only channels which belongs to the group. Some channels which are connected to
                // external multiplexers will be modified later.
                uint16 channelMask_u16 = groupConfig_pcst->channelMask_u16[0];
                /* MR12 RULE 10.1 VIOLATION: Ensure equal object code, assembler instruction changes if 1 is substituted by 1u in this line. */
                if (((channelMask_u16 >> channelIndex_u32) & 1) > 0)
                {
                    VADC.UNIT[hwUnit_en].GxCHCTR[channelIndex_u32] = channelIndex_u32 << RBA_REG_VADC_GxCHCTRy_RESREG_POS;
                }
            }

            if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
            {
                uint32 channelField_u32;
                uint8 chIndex_u8;

                // Must enable interrupts if non background group has channels which are not excluded.
                uint32 excludeChannels_u32 = (uint32)(groupConfig_pcst->directAccessMask_u16 | groupConfig_pcst->dmaAccessMask_u16);

                // 1.) If group has only multiplexer channels, the ADC interrupt must be created by DMA after last transfer.
                // 2.) If there are multiplexer channels and additional channels, the last channel has to generate the interrupt.
                // 3.) If there are normal channels only, the last channel has to generate the interrupt.

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
                // Check configuration for external multiplexer and implement if found.
                rba_AdcIfx_Prv_InitExtMux(groupConfig_pcst, &firstTriggerSet_b);
#endif

                // Iterate over all channels and add to queue - exept those which have
                // external multiplexer connected.
                ///////////////////////////////////////////////////////////////////////

                // Get the channels.
                channelField_u32 = groupConfig_pcst->channelMask_u16[0];

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
                // Exclude external MUX channels from processing
                if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
                {
                    channelField_u32 ^= groupConfig_pcst->extMuxConfig_pcst->unitChannelField_u32;
                }
#endif

                {
                    // See CSCRM00534784.
                    // Use stash for all channels below the first priority channel.
                    rba_AdcIfx_UnitChannelStash_tst unitChannelStash_st;
                    uint32 firstChannelInQueue_u32 = (uint32)rba_AdcIfx_FirstUnitChannelInQueue_cu16[groupConfig_pcst->hwUnit_en];
                    uint32 count_u32;
                    // Use initialized memory.
                    /* MR12 RULE 11.3 VIOLATION: Cast required for use of memory initialization API. */
                    rba_BswSrv_MemSet8((uint8*)&unitChannelStash_st, 0, sizeof(unitChannelStash_st));

                    for (chIndex_u8 = 0; (chIndex_u8 < ADC_CH_MAX) && (channelField_u32 != 0uL); chIndex_u8++)
                    {
                        if ((channelField_u32 & 1uL) > 0uL)
                        {
                            uint32 registerValue_u32 = RBA_ADCIFX_GxQINR0_RF | ((uint32)chIndex_u8 & RBA_ADCIFX_GxQINR0_CH_MASK);

                            // The first channel which has to be used in queue or one of the following channels
                            // must be the first queue entry....
                            if (firstChannelInQueue_u32 <= 1uL)
                            {
                                // If there is something in stash the last channel has to be added from there.
                                if (   (channelField_u32 == 1uL)
                                    && (unitChannelStash_st.entryCount_u32 == 0uL))
                                {
                                    // This is the last channel, add interrupt here.
                                    // See 2.) and 3.) in the above implementation list.
                                    registerValue_u32 |= RBA_ADCIFX_GxQINR0_ENSI;
                                }
                                if (!firstTriggerSet_b)
                                {
                                    // Only the first trigger must be set, other conversions must run without any condition.
                                    registerValue_u32 |= RBA_ADCIFX_GxQINR0_EXTR;
                                    firstTriggerSet_b = TRUE;
                                }
                                // Link queue entry permanent to queue.
                                VADC.UNIT[hwUnit_en].GxQBUR0_QINR0 = registerValue_u32;
                            }

                            // ...lower priority channels will be stashed first.
                            else
                            {
                                unitChannelStash_st.stash_u32[unitChannelStash_st.entryCount_u32] = registerValue_u32;
                                unitChannelStash_st.entryCount_u32++;
                            }
                        }
                        channelField_u32 >>= 1u;
                        firstChannelInQueue_u32 >>= 1u;
                    }

#if (RBA_ADCIFX_TEST == STD_ON)
                    // For debugging purpose only:
                    if (unitChannelStash_st.entryCount_u32 >= RBA_ADCIFX_FIRSTCHANNEL_STASH_DEPTH)
                    {
                        // Should never happen!
                        RBA_BSWSRV_DEBUG_HALT();
                    }
#endif

                    // Finally add stashed channels to queue.
                    for (count_u32 = 0uL; count_u32 < unitChannelStash_st.entryCount_u32; count_u32++)
                    {
                        uint32 registerValue_u32 = unitChannelStash_st.stash_u32[count_u32];

                        // Last entry?
                        if (count_u32 == (unitChannelStash_st.entryCount_u32 - 1u))
                        {
                            // This is the last entry, add interrupt here.
                            registerValue_u32 |= RBA_ADCIFX_GxQINR0_ENSI;
                        }
                        // First entry?
                        if (!firstTriggerSet_b)
                        {
                            // Only the first trigger must be set, other conversions must run without any condition.
                            registerValue_u32 |= RBA_ADCIFX_GxQINR0_EXTR;
                            firstTriggerSet_b = TRUE;
                        }
                        // Link queue entry permanent to queue.
                        VADC.UNIT[hwUnit_en].GxQBUR0_QINR0 = registerValue_u32;
                    }
                }

                // Put the group to conversion info for use in ISR
                Adc_Prv_conversionInfo_st[hwUnit_en].hwGroup_uo = groupIndex_u8;
                Adc_Prv_conversionInfo_st[hwUnit_en].hwChannels_u32 = groupConfig_pcst->channelMask_u16[0];
                // Clear the channel event flags for interrupt source detection.
                VADC.UNIT[hwUnit_en].GxREFCLR = Adc_Prv_conversionInfo_st[hwUnit_en].hwChannels_u32;

                // For HW triggers the interrupt is enabled if this is the background or the channel mask
                // contains channels which are not excluded.
                if ((excludeChannels_u32 ^ groupConfig_pcst->channelMask_u16[0]) == 0uL)
                {
                    // Disable HW triggered interrupts, not allowed for excluded channels.
                    SRC.VADCG[hwUnit_en].SR0 &= ~(1uL << RBA_REG_SRC_SRE_POS);
                }
                else
                {
                    // Enable HW triggered interrupts.
                    // SEV0NP - used for hardware triggered conversions, use SR0 line
                    // IMPORTANT:
                    // The service requests will be used on line SR0. So there is no conflict with EMUX DMA
                    // interrupts which will be filled to topmost SR3.
                    /////////////////////////////////////////////////////////////////////////////////////////
                    SRC.VADCG[hwUnit_en].SR0 |= 0x52000400uL;                   // CPU0, clear IOV, SWS and SRR; keep OS priority.
                }
            }
            else
            {
                // Enable SW triggered interrupts.
                // SEV1NP - used for software triggered conversions, use SR1 line
                // IMPORTANT:
                // The service requests will be used on line SR1. So there is no conflict with EMUX DMA
                // interrupts which will be filled to topmost SR3.
                /////////////////////////////////////////////////////////////////////////////////////////
                SRC.VADCG[hwUnit_en].SR1 |= 0x52000400uL;                   // CPU0, clear IOV, SWS and SRR; keep OS priority.
                VADC.UNIT[hwUnit_en].GxSEVNP |= 0x00000001uL << 4u;         // SEV1NP linked with SR1 now.
            }

            // Set the group arbitration for this unit.
            rba_AdcIfx_Prv_StartArbiter(hwUnit_en);

            // Add sample time clocks to improve accuracy.
            switch (rba_AdcIfx_Prv_GetSpikeWorkaroundType())
            {
                case RBA_ADCIFX_PRV_SPIKE_WA_25MHZ:
                    // Dev2_BA, Dev3_C, Dev3_DA and Dev4_BA must implement 25MHz spike workaround
                    VADC.UNIT[hwUnit_en].GxICLASS0 =   (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GxICLASSx_STCS_POS)
                                                     | (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GxICLASSx_STCE_POS);
                    VADC.UNIT[hwUnit_en].GxICLASS1 =   (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GxICLASSx_STCS_POS)
                                                     | (RBA_ADCIFX_ADDITIONAL_CLK_CYCLES_25MHZ << RBA_REG_VADC_GxICLASSx_STCE_POS);
                    break;

                case RBA_ADCIFX_PRV_SPIKE_WA_OFF:
                case RBA_ADCIFX_PRV_SPIKE_WA_CCU6:
                default:
                    VADC.UNIT[hwUnit_en].GxICLASS0 =   (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GxICLASSx_STCS_POS)
                                                     | (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GxICLASSx_STCE_POS);
                    VADC.UNIT[hwUnit_en].GxICLASS1 =   (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GxICLASSx_STCS_POS)
                                                     | (RBA_ADCIFX_ADDITIONAL_CLOCK_CYCLES << RBA_REG_VADC_GxICLASSx_STCE_POS);
                    break;
            }

#if (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON)
            // Initialize DMA transfer mode for channels.
            rba_AdcIfx_Prv_InitDmaChannelProcessing(groupConfig_pcst);
#endif

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
            // Mark all units used for normal conversion.
            rba_AdcIfx_safetyCheckMarker_u32 |= 1uL << (uint32)hwUnit_en;
#endif

        }
    }

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
    // Don't forget to clear the queue.
    Adc_Prv_Queue_Init();
#endif

    // Try to install CCU6 workaround if possible
    if (rba_AdcIfx_Prv_InstallCCU6Workaround() == E_NOT_OK)
    {
        // 25MHz-Workaround for ADC-Spike-Bug => disable/re-enable ADC-Clock to synchronize all ADCs.
        Mcu_Rb_ResetEndInit();

        VADC.CMN.CLC = 1uL << RBA_REG_VADC_CLC_DISR_POS;                    // Request to turn off VADC clock.
        /* MR12 RULE 14.2 VIOLATION: Use register content as loop control. */
        while ((VADC.CMN.CLC & (1uL << RBA_REG_VADC_CLC_DISS_POS)) == 0uL)  // Wait until module clock is off.
        {
            // Reduce bus/crossbar load for other CPUs.
            Mcu_Rb_WaitNop(8);
        }
        VADC.CMN.CLC = 1uL << RBA_REG_VADC_CLC_EDIS_POS;                    // Request to turn on VADC clock; disable sleep mode.

        Mcu_Rb_SetEndInit();
        /* MR12 RULE 14.2 VIOLATION: Use register content as loop control. */
        while ((VADC.CMN.CLC & (1uL << RBA_REG_VADC_CLC_DISS_POS)) != 0uL)  // Wait until module clock is enabled.
        {
            // Reduce bus/crossbar load for other CPUs.
            Mcu_Rb_WaitNop(8);
        }
    }

    // Finally do startup calibration and let switched on the Post-Calibration.
    // Start conversions only after the start-up calibration phase is complete.
    // The startup calibration will take about 4300 clocks:
    //    StepA,D - about 215us @ 20MHz
    //    StepB - about 33us @ 133MHz
    //    StepC - about 172us @ 25MHz
    // Note that the startup calibration is done in parallel for all converters.
    VADC.CMN.GLOBCFG |= (1uL << RBA_REG_VADC_GLOBCFG_SUCAL_POS);

    for (groupIndex_u8 = 0; groupIndex_u8 < RBA_ADCIFX_CALIBRATED_UNITS; groupIndex_u8++)
    {
        // Indicate working unit by converters control status and check calibration flag.
        if (   (((VADC.UNIT[groupIndex_u8].GxARBCFG >> RBA_REG_VADC_GxARBCFG_ANONS_POS) & 3uL) == 3uL)
            && ((VADC.CMN.GLOBCFG & (1uL << (RBA_REG_VADC_GLOBCFG_DPCAL0_POS + groupIndex_u8))) == 0uL))
        {

            // CAL = CALS = 0 indicates that the start-up calibration was requested but has not yet begun.
            // CAL = CALS = 1 indicates an ongoing calibration phase.
            // CAL = 0 AND CALS = 1 indicates the completion of the start-up calibration

            // Note:
            // From StepB on the start-up calibration phase is marked in CAL and is set one clock cycle
            // after setting bit SUCAL. CALS is cleared immediately after setting SUCAL and set together with CAL.
            while ((VADC.UNIT[groupIndex_u8].GxARBCFG & (1uL << RBA_REG_VADC_GxARBCFG_CALS_POS)) == 0uL)
            {
               // Reduce bus/crossbar load for other CPUs.
               Mcu_Rb_WaitNop(8);
            }

            // Wait until calibration is ready.
            while ((VADC.UNIT[groupIndex_u8].GxARBCFG & (1uL << RBA_REG_VADC_GxARBCFG_CAL_POS)) > 0uL)
            {
                // Reduce bus/crossbar load for other CPUs.
                Mcu_Rb_WaitNop(8);
            }
        }
    }

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
    rba_AdcIfx_Prv_DoConverterSafetyCheck();
#endif
}

//----------------------------------------------------------------------------
//! \brief This function resets all IFX specific ADC hardware registers.
//! \param None
//! \pre Autosar checks must be passed.
//! \post Hardware is in reset state.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_DeInit(void)
{
    // ARREF: ADC110, ADC111
    /////////////////////////

    uint8 groupIndex_u8;

    // Timeout counter for reset execution.
    sint32 cntTimeout_s32 = 1000000;

    // DeInit loop: iterate over all configured groups and reset interrupts and DMA resources used with external MUX.
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (Adc_Prv_actualConfig_pcst != NULL_PTR)
    {
        for (groupIndex_u8 = 0; groupIndex_u8 < Adc_Prv_actualConfig_pcst->numberOfGroups_u8; groupIndex_u8++)
        {
            const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[groupIndex_u8];
            if (groupConfig_pcst != NULL_PTR)
            {
                Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

                if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
                {
                    uint8 dmaUnit_u8;
                    uint8 dmaChannel_u8;

                    // Remove used DMA channel.
                    if (rba_Dma_GetIdx(groupConfig_pcst->extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
                    {
                        // 1.) Disable DMA channel hardware requests.
                        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);

                        // 2.) Reset DMA-Channel.
                        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);
                    }

                    // Disable unit service requests.
                    SRC.VADCG[groupConfig_pcst->extMuxConfig_pcst->hwUnit_en].SR3 &= ~(RBA_REG_SRC_SRE_MSK);
                }

                if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
                {
                    // Disable background service request.
                    SRC.VADCCG[0].SR0 &= ~(RBA_REG_SRC_SRE_MSK);
                }
                else
                {
                    // Disable unit service requests.
                    // Must not be done with background unit which has an offset outside area.
                    SRC.VADCG[hwUnit_en].SR0 &= ~(RBA_REG_SRC_SRE_MSK);
                    SRC.VADCG[hwUnit_en].SR1 &= ~(RBA_REG_SRC_SRE_MSK);
                    // SRN2 is used for DMA transfer to complex drivers.
                    SRC.VADCG[hwUnit_en].SR2 &= ~(RBA_REG_SRC_SRE_MSK);
                    // SRN3 is used for EMUX handling, see above code where it is disabled.
                }
            }
        }
    }

    //==================================================
    // Use Kernel registers for complete hardware reset
    //==================================================

    // Register access requires supervisor mode and released endinit protection.
    // (Note that unprotected time is limited to 2 us!)
    Mcu_Rb_ResetEndInit();

    // Clear reset status.
    // KRSTCLR.CLR = 1; [clear KRST0.RSTSTAT]
    ////////////////////////////////////////////////////
    VADC.CMN.KRSTCLR = 0x00000001;

    // ARREF: ADC110, ADC111
    // KRST0.RST = 1; [step1: start reset, automatically cleared after reset]
    // KRST1.RST = 1; [step2: start reset, automatically cleared after reset]
    // All interrupt node pointer registers are cleared as well.
    //////////////////////////////////////////////////////////////////////////
    VADC.CMN.KRST0 = 0x00000001;
    VADC.CMN.KRST1 = 0x00000001;

    // Switch register protection on.
    Mcu_Rb_SetEndInit();

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
    // Don't forget to clear the queue.
    Adc_Prv_Queue_Init();
#endif

    // Return after reset execution in KRST0.RSTSTAT has been done.
    ////////////////////////////////////////////////////////////////
    while ((VADC.CMN.KRST0 != 0x00000002uL) && (cntTimeout_s32 >= 0)) { cntTimeout_s32--; }

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
    // The converter check must be performed after next initialization.
    rba_AdcIfx_safetyCheckResult_uo = E_NOT_OK;
#endif
}

//----------------------------------------------------------------------------
//! \brief Start group conversion.
//! Shall be be called for software triggered groups only.
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre Group shall be SW triggered.
//! \post None
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_StartGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC061
    /////////////////

    // ARREF: ADC431
    // Result buffer pointer not used here, reset to base address is done in ISR.

    // ARREF: ADC146
    // Function shall be called from groups with trigger source software only.
    if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_SW)
    {
        // Adc_GroupPriorityType and Adc_GroupReplacementType handling
        ///////////////////////////////////////////////////////////////
        // Due to common implementation requirements in JDP (missing HW trigger line for normal conversion in first device,
        // smaller functions in design) and IFX the implementation is nearly fix.
        // - Adc_GroupPriorityType: ADC_PRV_PRIORITY_HIGH for HW triggers, ADC_PRV_PRIORITY_LOW for SW triggers,
        //   ADC_PRV_PRIORITY_BKG for background
        // - Adc_GroupReplacementType is ADC_GROUP_REPL_ABORT_RESTART for IFX always.

        // Create load event to start conversion.
        if (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            rba_AdcIfx_Prv_StartBackgroundConversion(groupConfig_pcst);
        }
        else
        {

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
            // Note that nothing has to be done if the entry has been removed from queue.
            if (Adc_Prv_Queue_AddEntry(groupConfig_pcst) == ADC_PRV_QUEUE_ACTION_START)
#endif
            {
                rba_AdcIfx_Prv_StartConversion(groupConfig_pcst);
            }
        }
    }
}

//----------------------------------------------------------------------------
//! \brief Stop group conversion.
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre Group shall be SW triggered.
//! \post None
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_StopGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC385, ADC386
    /////////////////////////

    // ARREF: ADC283
    // Function shall be called from groups with trigger source software only.
    if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_SW)
    {
        // Must stop running conversion regardless of current state.
        if (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            // Stop background by removing the pending channels.
            VADC.CMN.BRSMR = RBA_ADCIFX_SMR_CLRPND;
            // Clear interrupts if conversion has been finished in the meanwhile.
            SRC.VADCCG[0].SR0 |= 0x52000400uL;                              // CPU0, clear IOV, SWS and SRR; keep OS priority.
        }
        else
        {

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
            // Note that nothing has to be done if the entry has been removed from queue.
            if (Adc_Prv_Queue_RemoveEntry(groupConfig_pcst) == ADC_PRV_QUEUE_ACTION_STOP)
#endif
            {
                // Stop conversion by removing the pending channels.
                Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;
                VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_CLRPND;
                // Clear interrupts if conversion has been finished in the meanwhile.
                SRC.VADCG[hwUnit_en].SR1 |= 0x52000400uL;                   // CPU0, clear IOV, SWS and SRR; keep OS priority.

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
                // The conversion of the next group in the queue has to be started - if there is one.
                groupConfig_pcst = Adc_Prv_Queue_Next(hwUnit_en);
                if (groupConfig_pcst != NULL_PTR)
                {
                    rba_AdcIfx_Prv_StartConversion(groupConfig_pcst);
                }
#endif
            }
        }
    }
}

//----------------------------------------------------------------------------
//! \brief Enable configured hardware trigger.
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre None
//! \post Group trigger starts sampling, conversion freed.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_EnableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC114, ADC144, ADC432
    /////////////////////////////////

    // Enable external trigger.
    if (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

        // Special for workaround: start DMA.
        if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
        {
            uint8 dmaUnit_u8;
            uint8 dmaChannel_u8;

            if (rba_Dma_GetIdx(groupConfig_pcst->extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
            {
                // Restore TCD start point for upcoming conversion.
                rba_AdcIfx_Prv_SetMuxStartPoint(groupConfig_pcst->extMuxConfig_pcst, dmaUnit_u8, dmaChannel_u8);
            }
        }

#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) }

        VADC.CMN.BRSCTRL = rba_AdcIfx_Prv_CreateSourceControlRegister(groupConfig_pcst);
        VADC.CMN.BRSMR = RBA_ADCIFX_SMR_ENABLE_HW_TRIGGER;
    }
    else
    {
        // The hardware trigger uses internal queue always.
        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;
        VADC.UNIT[hwUnit_en].GxQCTRL0 = rba_AdcIfx_Prv_CreateSourceControlRegister(groupConfig_pcst);
        VADC.UNIT[hwUnit_en].GxQMR0 = RBA_ADCIFX_GxQMR0_ENGT | RBA_ADCIFX_GxQMR0_ENTR | RBA_ADCIFX_GxQMR0_CEV;
    }
}

//----------------------------------------------------------------------------
//! \brief Disable hardware trigger.
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre None
//! \post Group is not longer triggered, conversion has been stopped.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_DisableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC116, ADC145
    /////////////////////////

    // Remove external trigger.
    if (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
        VADC.CMN.BRSCTRL = 1uL << RBA_REG_VADC_BRSCTRL_XTWC_POS;
        VADC.CMN.BRSMR = RBA_ADCIFX_SMR_CLRPND;
        // Clear interrupts if conversion has been finished in the meanwhile.
        SRC.VADCCG[0].SR0 |=    (1uL << RBA_REG_SRC_IOVCLR_POS)
                              | (1uL << RBA_REG_SRC_SWSCLR_POS)
                              | (1uL << RBA_REG_SRC_CLRR_POS);         // clear IOV, SWS and SRR; keep OS priority.
    }
    else
    {
        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;
        VADC.UNIT[hwUnit_en].GxQCTRL0 = 1uL << RBA_REG_VADC_GxQCTRL0_XTWC_POS;
        VADC.UNIT[hwUnit_en].GxQMR0 = RBA_ADCIFX_GxQMR0_CEV;
        // Clear interrupts if conversion has been finished in the meanwhile.
        SRC.VADCG[hwUnit_en].SR0 |=   (1uL << RBA_REG_SRC_IOVCLR_POS)
                                    | (1uL << RBA_REG_SRC_SWSCLR_POS)
                                    | (1uL << RBA_REG_SRC_CLRR_POS);   // clear IOV, SWS and SRR; keep OS priority.
    }
}

#if (ADC_CFG_ENABLE_MEDC17_LEGACY == STD_ON)

//----------------------------------------------------------------------------
//! \brief Force low dedicated analog inputs.
//! \param signalNumber_en - the enumerated signal name
//! \pre None
//! \post If the signal is a forceable signal it low after this call.
//! \return E_OK if force low has been done.
//----------------------------------------------------------------------------
Std_ReturnType rba_AdcIfx_StartForceLow(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // The pull-down channel has invalid startup value.
    // Note: Do not use 0xFF which is configured for unuseable EMUX channels!
    uint32 pdChannel_u8 = 0xFE;
    /* MR12 RULE 10.5 VIOLATION: Cast to enum is working due to configuration settings. */
    Adc_Rb_HwUnitType hwUnit_en = (Adc_Rb_HwUnitType)Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].baseUnit_u8;

    // The forceable channel depends on hardware unit.
    switch (hwUnit_en)
    {
        case ADC_RB_HW_UNIT0:
            pdChannel_u8 = 7;
            break;

        case ADC_RB_HW_UNIT1:
            pdChannel_u8 = 3;
            break;

        case ADC_RB_HW_UNIT2:
            pdChannel_u8 = 3;
            break;

#if (RBA_ADCIFX_NUM_UNITS > 3)

        case ADC_RB_HW_UNIT3:
            pdChannel_u8 = 3;
            break;

#if (RBA_ADCIFX_NUM_UNITS > 4)

        case ADC_RB_HW_UNIT4:
            pdChannel_u8 = 3;
            break;

        case ADC_RB_HW_UNIT5:
            pdChannel_u8 = 3;
            break;

        // Groups without force function follow.
        case ADC_RB_HW_UNIT6:
            break;

        case ADC_RB_HW_UNIT7:
            break;

#if (RBA_ADCIFX_NUM_UNITS > 8)

        case ADC_RB_HW_UNIT8:
            break;

        case ADC_RB_HW_UNIT9:
            break;

        case ADC_RB_HW_UNIT10:
            break;

#endif
#endif
#endif

        default:
            break;
    }

    // The forceable channel must be inside group to start channel force.
    if (pdChannel_u8 == (uint8)Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].channel_u8)
    {
        // Enable pull down.
        VADC.CMN.GLOBTF = 0x00818000uL | (((uint32)hwUnit_en << 4u) & 0x000000F0uL);
        returnValue_uo = E_OK;
    }

    return returnValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Normal operation of all analog inputs.
//! \param None
//! \pre None
//! \post Force low operation is stopped..
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_StopForceLow(void)
{
    // Disable all pull down resistors.
    VADC.CMN.GLOBTF = 0x00800000;
}

#endif // ADC_CFG_ENABLE_MEDC17_LEGACY


//-----------------------------------------------------------------------------
//! \brief Start unit conversion for background.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post Conversion interrupt will come next time.
//! \return None
//-----------------------------------------------------------------------------
void rba_AdcIfx_Prv_StartBackgroundConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    VADC.CMN.BRSMR = RBA_ADCIFX_SMR_CLRPND;                      // Clear pending bits.
    VADC.CMN.GLOBEFLAG = 0x01010000;                                // Clear all result events.

    // Start conversion, enable interrupt.
    if (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_CONTINUOUS)
    {
        VADC.CMN.BRSMR = RBA_ADCIFX_SMR_AUTOSCAN | RBA_ADCIFX_SMR_LOAD_EVENT;
    }
    else
    {
        // One shot conversion.
        VADC.CMN.BRSMR = RBA_ADCIFX_SMR_LOAD_EVENT;
    }
}

//-----------------------------------------------------------------------------
//! \brief Start unit conversion for group.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post Conversion interrupt will come next time.
//! \return None
//-----------------------------------------------------------------------------
void rba_AdcIfx_Prv_StartConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    Adc_Rb_HwUnitType hwUnit_en;

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
    {
        boolean firstTriggerSet_b = FALSE;

        // Check configuration for external multiplexer and implement if found.
        rba_AdcIfx_Prv_InitExtMux(groupConfig_pcst, &firstTriggerSet_b);
    }
#endif

    hwUnit_en = groupConfig_pcst->hwUnit_en;
    VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_CLRPND;        // Clear pending bits.
    VADC.UNIT[hwUnit_en].GxSEFCLR = RBA_ADCIFX_SEFCLR;          // Clear all result events.
    VADC.UNIT[hwUnit_en].GxASSEL = (uint32)groupConfig_pcst->channelMask_u16[0];

    // Start conversion, enable interrupt.
    if (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_CONTINUOUS)
    {
        VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_AUTOSCAN | RBA_ADCIFX_SMR_LOAD_EVENT;
    }
    else
    {
        // One shot conversion.
        VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_LOAD_EVENT;
    }
}

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)

//----------------------------------------------------------------------------
//! \brief Get safety check result.
//! \param None
//! \pre None
//! \post None
//! \return E_OK if check was successful, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType rba_AdcIfx_GetSafetyCheckResult(void)
{
    return rba_AdcIfx_safetyCheckResult_uo;
}

//----------------------------------------------------------------------------
//! \brief Perform safety check for converter units.
//! \param hwUnit_en - The HW unit number to be checked.
//! \pre None
//! \post rba_AdcJdp_safetyCheckResult_uo may be modified
//! \return E_OK if check was successful, otherwise E_NOT_OK
//----------------------------------------------------------------------------
static void rba_AdcIfx_Prv_DoConverterSafetyCheck(void)
{
    ///////////////////////////////////////////////////////////////////////////////////////////////
    // NOTE:
    // This check works but has influence to other conversion results. It is only allowed to use
    // on end of initialization of the driver.
    ///////////////////////////////////////////////////////////////////////////////////////////////

    // Iterate over all units of the device.
    Adc_Rb_HwUnitType hwUnit_en;

    // Assume that all is ok.
    rba_AdcIfx_safetyCheckResult_uo = E_OK;

    /* MR12 RULE 10.1 VIOLATION: Enum type is used as operand, consecutive handling of units is guaranteed. */
    for (hwUnit_en = ADC_RB_HW_UNIT0; (hwUnit_en < ADC_RB_HW_UNIT_ENTRIES) && (rba_AdcIfx_safetyCheckResult_uo == E_OK); hwUnit_en++)
    {
        // Check initialized units only.
        if ((rba_AdcIfx_safetyCheckMarker_u32 & (1uL << hwUnit_en)) > 0uL)
        {
            uint32 iclass0Marker_u32;
            uint32 aliasMarker_u32;

            // Use autoscan registers for detection.
            uint32 chctrMarker_u32 = VADC.UNIT[hwUnit_en].GxCHCTR[RBA_ADCIFX_PRV_ALIAS_CHANNEL];

            // Prevent service request of DMAs and EMUX handling.
            uint32 vadcg2Marker_u32 = SRC.VADCG[hwUnit_en].SR2;
            uint32 vadcg3Marker_u32 = SRC.VADCG[hwUnit_en].SR3;
            uint32 emuxctrMarker_u32 = VADC.UNIT[hwUnit_en].GxEMUXCTR;
            SRC.VADCG[hwUnit_en].SR2 &= ~(1uL << RBA_REG_SRC_SRE_POS);
            SRC.VADCG[hwUnit_en].SR3 &= ~(1uL << RBA_REG_SRC_SRE_POS);
            // Must not be cleared completely. Disconnect test channel only, see hint in initialisation.
            VADC.UNIT[hwUnit_en].GxEMUXCTR &= ~((1uL << RBA_ADCIFX_PRV_ALIAS_CHANNEL) << RBA_REG_VADC_GxEMUXCTR_EMUXCH_POS);

            // It is urgently requested to increase the sample time because of poor resistor coupling.
            iclass0Marker_u32 = VADC.UNIT[hwUnit_en].GxICLASS0;
            VADC.UNIT[hwUnit_en].GxICLASS0 = 0x17uL << RBA_REG_VADC_GxICLASSx_STCS_POS;   // Sample time is fADCI / 130

            // Set the ALIAS0 register
            aliasMarker_u32 = VADC.UNIT[hwUnit_en].GxALIAS;
            VADC.UNIT[hwUnit_en].GxALIAS = RBA_ADCIFX_PRV_TEST_CHANNEL << RBA_REG_VADC_GxALIAS_ALIAS0_POS;

            // Prepare conversion and result processing.
            VADC.UNIT[hwUnit_en].GxCHCTR[RBA_ADCIFX_PRV_ALIAS_CHANNEL] = RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL << RBA_REG_VADC_GxCHCTRy_RESREG_POS;
            VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] = 0;                // Clear valid flag.
            VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_CLRPND;                        // Clear pending bits.
            VADC.UNIT[hwUnit_en].GxSEFCLR = RBA_ADCIFX_SEFCLR;                          // Clear all result events.
            VADC.UNIT[hwUnit_en].GxASSEL = 1uL << RBA_ADCIFX_PRV_ALIAS_CHANNEL;         // Select channel

            // Start diagnosis on channel 0 with VAref
            VADC.CMN.GLOBTF =   (1uL << RBA_REG_VADC_GLOBTF_CDWC_POS)
                              | (RBA_ADCIFX_CDSEL_VAREF << RBA_REG_VADC_GLOBTF_CDSEL_POS)
                              | (1uL << RBA_REG_VADC_GLOBTF_CDEN_POS)
                              | ((uint32)hwUnit_en << RBA_REG_VADC_GLOBTF_CDGR_POS)
                              | (RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL << RBA_REG_VADC_GLOBTF_CDCH_POS);
            // One shot conversion.
            VADC.UNIT[hwUnit_en].GxASMR =   (1uL << RBA_REG_VADC_GxASMR_LDEV_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_LDM_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_ENGT_POS);
            while ((VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] & (1uL << RBA_REG_VADC_GxRESy_VF_POS)) == 0uL)
            {
                // Reduce bus/crossbar load for other CPUs.
                Mcu_Rb_WaitNop(8);
            }
            if ((uint16)VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] < RBA_ADCIFX_PRV_VAREF_MIN)
            {
                rba_AdcIfx_safetyCheckResult_uo = E_NOT_OK;
            }

            // Start diagnosis on channel 0 with VAgnd
            VADC.CMN.GLOBTF =   (1uL << RBA_REG_VADC_GLOBTF_CDWC_POS)
                              | (RBA_ADCIFX_CDSEL_VAGND << RBA_REG_VADC_GLOBTF_CDSEL_POS)
                              | (1uL << RBA_REG_VADC_GLOBTF_CDEN_POS)
                              | ((uint32)hwUnit_en << RBA_REG_VADC_GLOBTF_CDGR_POS)
                              | (RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL << RBA_REG_VADC_GLOBTF_CDCH_POS);
            // One shot conversion.
            VADC.UNIT[hwUnit_en].GxASMR =   (1uL << RBA_REG_VADC_GxASMR_LDEV_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_LDM_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_ENGT_POS);
            while ((VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] & (1uL << RBA_REG_VADC_GxRESy_VF_POS)) == 0uL)
            {
                // Reduce bus/crossbar load for other CPUs.
                Mcu_Rb_WaitNop(8);
            }
            if ((uint16)VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] > RBA_ADCIFX_PRV_VAGND_MAX)
            {
                rba_AdcIfx_safetyCheckResult_uo = E_NOT_OK;
            }

            // Start diagnosis on channel 0 with 1/3 VAref
            VADC.CMN.GLOBTF =   (1uL << RBA_REG_VADC_GLOBTF_CDWC_POS)
                              | (RBA_ADCIFX_CDSEL_VAREF_1d3 << RBA_REG_VADC_GLOBTF_CDSEL_POS)
                              | (1uL << RBA_REG_VADC_GLOBTF_CDEN_POS)
                              | ((uint32)hwUnit_en << RBA_REG_VADC_GLOBTF_CDGR_POS)
                              | (RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL << RBA_REG_VADC_GLOBTF_CDCH_POS);
            // One shot conversion.
            VADC.UNIT[hwUnit_en].GxASMR =   (1uL << RBA_REG_VADC_GxASMR_LDEV_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_LDM_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_ENGT_POS);
            while ((VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] & (1uL << RBA_REG_VADC_GxRESy_VF_POS)) == 0uL)
            {
                // Reduce bus/crossbar load for other CPUs.
                Mcu_Rb_WaitNop(8);
            }
            if (    ((uint16)VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] > RBA_ADCIFX_PRV_VAREF_1d3_MAX)
                 && ((uint16)VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] < RBA_ADCIFX_PRV_VAREF_1d3_MIN))
            {
                rba_AdcIfx_safetyCheckResult_uo = E_NOT_OK;
            }

            // Start diagnosis on channel 0 with 2/3 VAref
            VADC.CMN.GLOBTF =   (1uL << RBA_REG_VADC_GLOBTF_CDWC_POS)
                              | (RBA_ADCIFX_CDSEL_VAREF_2d3 << RBA_REG_VADC_GLOBTF_CDSEL_POS)
                              | (1uL << RBA_REG_VADC_GLOBTF_CDEN_POS)
                              | ((uint32)hwUnit_en << RBA_REG_VADC_GLOBTF_CDGR_POS)
                              | (RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL << RBA_REG_VADC_GLOBTF_CDCH_POS);
            // One shot conversion.
            VADC.UNIT[hwUnit_en].GxASMR =   (1uL << RBA_REG_VADC_GxASMR_LDEV_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_LDM_POS)
                                          | (1uL << RBA_REG_VADC_GxASMR_ENGT_POS);
            while ((VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] & (1uL << RBA_REG_VADC_GxRESy_VF_POS)) == 0uL)
            {
                // Reduce bus/crossbar load for other CPUs.
                Mcu_Rb_WaitNop(8);
            }
            if (    ((uint16)VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] > RBA_ADCIFX_PRV_VAREF_2d3_MAX)
                 && ((uint16)VADC.UNIT[hwUnit_en].GxRES[RBA_ADCIFX_PRV_TEST_OUTPUT_CHANNEL] < RBA_ADCIFX_PRV_VAREF_2d3_MIN))
            {
                rba_AdcIfx_safetyCheckResult_uo = E_NOT_OK;
            }

            // Restore normal operation
            VADC.CMN.GLOBTF =   (1uL << RBA_REG_VADC_GLOBTF_CDWC_POS)
                              | (0uL << RBA_REG_VADC_GLOBTF_CDSEL_POS)
                              | (0uL << RBA_REG_VADC_GLOBTF_CDEN_POS)
                              | (0uL << RBA_REG_VADC_GLOBTF_CDGR_POS)
                              | (0uL << RBA_REG_VADC_GLOBTF_CDCH_POS);

            VADC.UNIT[hwUnit_en].GxCHCTR[RBA_ADCIFX_PRV_ALIAS_CHANNEL] = chctrMarker_u32;
            VADC.UNIT[hwUnit_en].GxICLASS0 = iclass0Marker_u32;
            VADC.UNIT[hwUnit_en].GxALIAS = aliasMarker_u32;
            VADC.UNIT[hwUnit_en].GxASSEL = 0;
            VADC.UNIT[hwUnit_en].GxASMR = RBA_ADCIFX_SMR_CLRPND;

            // Restore service request of DMAs.
            SRC.VADCG[hwUnit_en].SR2 = vadcg2Marker_u32;
            SRC.VADCG[hwUnit_en].SR3 = vadcg3Marker_u32;
            VADC.UNIT[hwUnit_en].GxEMUXCTR = emuxctrMarker_u32;

        }
    }
}

#endif // ADC_CFG_ENABLE_SAFETY_CHECK

//----------------------------------------------------------------------------
//! \brief This is a special function for use in complex drivers.
//! If ON is selected for a given signal the conversion for this channel will
//! be enabled if no other channel is active.
//! If OFF is selected for a given signal the conversion of all channels of
//! the HW unit where this signal is connected to will be disabled.
//! \param signalEntry_pcst - pointer to HW unit and channel
//! \param value_u8 - STD_ON or STD_OFF
//! \pre None
//! \post Channel added/removed from conversion
//! \return E_OK
//----------------------------------------------------------------------------
Std_ReturnType rba_AdcIfx_SetChannelConversion(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8)
{
    // Assume that the function will be successful.
    Std_ReturnType retValue_uo = E_OK;

    // Get hardware unit.
    Adc_Rb_HwUnitType hwUnit_en = signalEntry_pcst->hwUnit_en;

    // Get state of QMR0 for further usage.
    uint32 regQMR0_u32 = VADC.UNIT[hwUnit_en].GxQMR0;

    // Reload or empty queue stage.
    switch (value_u8)
    {
        case STD_ON:
        {
            // Reload queue stage with channel of requested signal, ensure that no other channel is active.
            // This is necessray for having the same behaviour between JDP and IFX.
            // With IFX only one channel can be enabled during runtime because queue is used.
            // Managing a queue with more than one entry during runtime needs a lot of code
            // and therefore a lot of runtime ressources.
            if ((VADC.UNIT[hwUnit_en].GxQSR0 & (0x01uL << RBA_REG_VADC_GxQSR0_EMPTY_POS)) != 0uL)
            {
                // Queue is empty, generate register content and load it into queue.
                VADC.UNIT[hwUnit_en].GxQBUR0_QINR0 =   RBA_ADCIFX_GxQINR0_RF
                                                     | RBA_ADCIFX_GxQINR0_ENSI
                                                     | RBA_ADCIFX_GxQINR0_EXTR
                                                     | signalEntry_pcst->channel_u8;
            }
            else
            {
                // One channel is still active.
                retValue_uo = E_NOT_OK;
            }
        }
        break;

        case STD_OFF:
        {
            // Empty and disable the queue.

            // The following sequence is taken from the TC27x C-Step manual:

            // - disable the queued source by clearing bitfield ENGT = 0
            VADC.UNIT[hwUnit_en].GxQMR0 &= ~(RBA_ADCIFX_GxQMR0_ENGT);

            // - invalidate next pending queue entry by setting bit GxQMR0.CLRV = 1
            VADC.UNIT[hwUnit_en].GxQMR0 |= RBA_ADCIFX_GxQMR0_CLRV;

            // - remove all entries from the queue by setting bit GxQMR0.FLUSH = 1
            VADC.UNIT[hwUnit_en].GxQMR0 |= RBA_ADCIFX_GxQMR0_FLUSH;

            // Now the queue is empty
        }
        break;

        default:
            retValue_uo = E_NOT_OK;
            break;
    }

    // Enable the queued source by setting bitfield ENGT = 1 again if it was set before entering this function.
    VADC.UNIT[hwUnit_en].GxQMR0 |= (RBA_ADCIFX_GxQMR0_ENGT & regQMR0_u32);

    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief This is a special function for use in complex drivers. A single
//! DMA channel can be enabled or disabled for conversion result data transfer.
//! \param signalNumber_en - the signal from signal list
//! \param value_u8 - STD_ON or STD_OFF
//! \pre None
//! \post DMA channel conversion result data transfer enabled/disable
//! \return E_OK
//----------------------------------------------------------------------------
Std_ReturnType rba_AdcIfx_SetupDmaChannel(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8)
{
    // Assume that the function will be successful.
    Std_ReturnType retValue_uo = E_OK;

    // get hardware unit
    Adc_Rb_HwUnitType hwUnit_en = signalEntry_pcst->hwUnit_en;

    // enable/disable hardware triggered transfer
    switch (value_u8)
    {
        case STD_ON:
            // enable channel transmission by enabling generation of service request
            VADC.UNIT[hwUnit_en].GxRCR[signalEntry_pcst->channel_u8] |= 1uL << RBA_REG_VADC_GxRCRy_SRGEN_POS;

            // set Service Request Node Pointer to Service Request Node 2
            if (signalEntry_pcst->channel_u8 < 8)
            {
                // for channel 0 ... 7 use lower register
                VADC.UNIT[hwUnit_en].GxREVNP0 |= 0x2uL << (signalEntry_pcst->channel_u8 * RBA_REG_VADC_GxREVNP0_REV0NP_LEN);
            }
            else
            {
                // for channel 8 ... 15 use upper register
                VADC.UNIT[hwUnit_en].GxREVNP1 |= 0x2uL << ((signalEntry_pcst->channel_u8 - 8u) * RBA_REG_VADC_GxREVNP1_REV8NP_LEN);
            }

            break;

        case STD_OFF:
            // disable channel transmission by disabling generation of service request
            VADC.UNIT[hwUnit_en].GxRCR[signalEntry_pcst->channel_u8] &= ~(1uL << RBA_REG_VADC_GxRCRy_SRGEN_POS);

            // set Service Request Node Pointer to Service Request Node 0
            if (signalEntry_pcst->channel_u8 < 8)
            {
                // for channel 0 ... 7 use lower register
                VADC.UNIT[hwUnit_en].GxREVNP0 &= ~(0x2uL << (signalEntry_pcst->channel_u8 * RBA_REG_VADC_GxREVNP0_REV0NP_LEN));
            }
            else
            {
                // for channel 8 ... 15 use upper register
                VADC.UNIT[hwUnit_en].GxREVNP1 &= ~(0x2uL << ((signalEntry_pcst->channel_u8 - 8u) * RBA_REG_VADC_GxREVNP1_REV8NP_LEN));
            }

            break;

        default:
            retValue_uo = E_NOT_OK;
            break;
    }

    return retValue_uo;
}

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

//- End of Code ---------------------------------------------------------------

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
