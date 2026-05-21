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

#include "Std_Types.h"
#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "Adc_Prv_Types.h"
#include "Adc.h"
#include "rba_AdcJdp.h"
#include "rba_AdcJdp_Isr.h"
#include "Adc_Prv_Queue.h"
#include "rba_Reg.h"
#include RBA_REG_SIUL2_H
#include RBA_REG_MC_CGM_H
#if (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON)
#include "rba_Dma.h"
#endif
#include "rba_AdcJdp_ExternalMux.h"

//- File checks ---------------------------------------------------------------

// Module checks to avoid integration of incompatible files
////////////////////////////////////////////////////////////
#if (!defined(ADC_AR_RELEASE_MAJOR_VERSION) || !defined(ADC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR version numbers of Adc.h undefined."
#endif
#if ((ADC_AR_RELEASE_MAJOR_VERSION != RBA_ADCJDP_AR_RELEASE_MAJOR_VERSION) \
    || (ADC_AR_RELEASE_MINOR_VERSION != RBA_ADCJDP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR version numbers of this header and Adc.h are different."
#endif

//- Macros --------------------------------------------------------------------

// For future use: Move to config! Implement in IFX as well.
#define ADC_CFG_ENABLE_INTERRUPTS               STD_ON

// Processor specific macros.
#if ((MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV4_ALL) || (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL))
#define RBA_ADCJDP_CFG_CHANNEL_REGISTERS        3uL             // Depends on processor type. 3 x 32Bit = 96 channels
#else
#define RBA_ADCJDP_CFG_CHANNEL_REGISTERS        2uL             // Depends on processor type. 2 x 32Bit = 64 channels
#endif
#define RBA_ADCJDP_CFG_EMUX_REGISTERS           2uL             // Depends on processor type. Value 2 is for devices 2, 3 and 4.
#define RBA_ADCJDP_CFG_CHANNELS_PER_UNIT        8uL             // This is for internal register offset calculations which must be independent of real existing channels (8 or 16).
#define RBA_ADCJDP_CFG_CTR_REGISTERS            4uL             // The number of CTR registers.

// Applicable to registers MCR for all hardware units.
#define RBA_ADCJDP_PRV_MCR_POWER_ON             (0uL << RBA_REG_SARADC_MCR_PWDN_POS)    // Clear will result in normal mode of MCR[31].
#define RBA_ADCJDP_PRV_MCR_POWER_OFF            (1uL << RBA_REG_SARADC_MCR_PWDN_POS)    // Set will result in normal mode of MCR[31].
#define RBA_ADCJDP_PRV_MCR_EDCSELF_GRAY         0x00000002uL    // Gray code selection MCR[30].
#define RBA_ADCJDP_PRV_MCR_ABORTCHAIN_ENABLE    0x00000080uL    // Abort the chain ongoing chain conversion MCR[24].
#define RBA_ADCJDP_PRV_MCR_NSTART_ENABLE        (1uL << RBA_REG_SARADC_MCR_NSTART_POS)  // Start the normal channel conversion.
#define RBA_ADCJDP_PRV_MCR_JSTART_ENABLE        (1uL << RBA_REG_SARADC_MCR_JSTART_POS)  // Start the injected channel conversion.
#define RBA_ADCJDP_PRV_MCR_SCANMODE_ENABLE      (1uL << RBA_REG_SARADC_MCR_MODE_POS)    // Autoscan mode selection MCR[2].
#define RBA_ADCJDP_PRV_MCR_SCANMODE_DISABLE     (~(RBA_ADCJDP_PRV_MCR_SCANMODE_ENABLE)) // Disable the autoscan mode MCR[2].

// Applicable to registers IMR for all hardware units.
#define RBA_ADCJDP_PRV_IMR_ENABLE_HW_INT        (1uL << RBA_REG_SARADC_IMR_MSKJECH_POS) // for injected conversion
#define RBA_ADCJDP_PRV_IMR_ENABLE_SW_INT        (1uL << RBA_REG_SARADC_IMR_MSKNECH_POS) // for normal conversion

// Applicable to registers MCR for all hardware units.
#define RBA_ADCJDP_PRV_ADCSTATUS_GET            0x00000007uL    // Get the status of SARADC module.
// Applicable to registers ECDSDR for all hardware units.
// The additional sample time is 0, the application has to use recommended
// external capacitor values for fast signal settling.
#define RBA_ADCJDP_PRV_ECDSDR_DELAY             0x00000000uL    // Setting up the delay [20:31] in clocks.

// Applicable to registers IMR, ICIMR, TCIMR and ECIMR for all hardware units.
#define RBA_ADCJDP_PRV_REG_CLEAR                0x00000000uL    // Clear the register.

// Applicable to registers MCR for HW trigger mode.
#define RBA_ADCJDP_PRV_MCR_JTRGEN               0x00400000uL    // Enable bit for triggered start of conversion.
#define RBA_ADCJDP_PRV_MCR_JEDGESEL_RISING      0x00100000uL
#define RBA_ADCJDP_PRV_MCR_JEDGESEL_FALLING     0x00000000uL
#define RBA_ADCJDP_PRV_MCR_JEDGESEL_BOTH        0x00200000uL

// Sample time for normal conversion >= 750ns
#define RBA_ADCJDP_PRV_CTR_12BIT                0x0000020BuL    // 12Bit, precharge 2 clocks, sample 11 clocks
#define RBA_ADCJDP_PRV_CTR_10BIT                0x8000020BuL    // 10Bit, precharge 2 clocks, sample 11 clocks
// Sample time for background conversion must be double.
#define RBA_ADCJDP_PRV_CTR_12BIT_B              0x00000216uL    // 12Bit, precharge 2 clocks, sample 22 clocks
#define RBA_ADCJDP_PRV_CTR_10BIT_B              0x80000216uL    // 10Bit, precharge 2 clocks, sample 22 clocks

#define RBA_ADCJDP_PRV_ICDR_PRECHARGE           0x08000000uL    // precharge enable
#define RBA_ADCJDP_PRV_ICDR_CTR12               0x00000000uL    // CTR0 with 12 bit resolution is used
#define RBA_ADCJDP_PRV_ICDR_CTR10               0x01000000uL    // CTR1 with 10 bit resolution is used
#define RBA_ADCJDP_PRV_ICDR_CTR12_B             0x02000000uL    // CTR2 with 12 bit resolution for background is used
#define RBA_ADCJDP_PRV_ICDR_CTR10_B             0x03000000uL    // CTR3 with 10 bit resolution for background is used

// External MUX settings.
// Note: JDP is for 8 channel MUX only, so use 0xFF as mask for external channels.
#define RBA_ADCJDP_PRV_EMUX_CHANNELMASK         0x000000FFuL    // ChannelMask.

// The safety check limits
// Data sheet: Test voltage may differ +- 0.2V (which is +-(164 + 16LSB) for 12-Bit converter @ Vref 5.0V)
#define RBA_ADCJDP_PRV_VAREF_DEVIATION          0xB4u           // 164 + 16LSB = 180
#define RBA_ADCJDP_PRV_VAREF_MIN                (0x0FFFu - (RBA_ADCJDP_PRV_VAREF_DEVIATION))
#define RBA_ADCJDP_PRV_VAREF_2d3_MAX            (0x0AABu + (RBA_ADCJDP_PRV_VAREF_DEVIATION))
#define RBA_ADCJDP_PRV_VAREF_2d3_MIN            (0x0AABu - (RBA_ADCJDP_PRV_VAREF_DEVIATION))
#define RBA_ADCJDP_PRV_VAREF_1d3_MAX            (0x0555u + (RBA_ADCJDP_PRV_VAREF_DEVIATION))
#define RBA_ADCJDP_PRV_VAREF_1d3_MIN            (0x0555u - (RBA_ADCJDP_PRV_VAREF_DEVIATION))
#define RBA_ADCJDP_PRV_VAGND_MAX                (RBA_ADCJDP_PRV_VAREF_DEVIATION)

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
// Check the number of channels, including of config header to types header should be prevented.
#if (RBA_ADCJDP_MAX_CHANNELS != ADC_CH_MAX)
#error "Macro definitions for RBA_ADCJDP_MAX_CHANNELS and ADC_CH_MAX must have equal values!"
#endif
#endif

//- Typedefs ------------------------------------------------------------------

typedef enum
{
    RBA_ADCJDP_PRV_NORMAL_CONVERSION,
    RBA_ADCJDP_PRV_INJECTED_CONVERSION
} rba_AdcJdp_Prv_ConvMode;

//- Variables -----------------------------------------------------------------

#define ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
// Table ensures index access to HW units. The reason for this is the fact that
// JDP ADC units are scattered over internal memory.
const rba_AdcJdp_SARADC_Dev2_Unit_tst rba_AdcJdp_Units_cst =
{
    {

    // Access must match Adc_Rb_HwUnitType definitions.
    &SARADC_0,
    NULL_PTR,
    &SARADC_2,
    NULL_PTR,
    &SARADC_4,
    NULL_PTR,
    &SARADC_6,
    NULL_PTR,
    &SARADC_B,      // Special unit: Background converter.
    NULL_PTR,

    },
};

#elif ((MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL) || (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV4_ALL))

// Table ensures index access to HW units. The reason for this is the fact that
// JDP ADC units are scattered over internal memory.
const rba_Reg_SARADC_Unit_tst rba_AdcJdp_Units_cst =
{
    {

    &SARADC_0,
    &SARADC_1,
    &SARADC_2,
    &SARADC_3,
    &SARADC_4,

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL)

    &SARADC_B,      // Special unit: Background converter.
    &SARADC_6,
    &SARADC_7,

#else

    &SARADC_5,      // Normal unit.
    &SARADC_6,
    &SARADC_7,
    &SARADC_8,
    &SARADC_9,
    &SARADC_10,

    &SARADC_B,      // Special unit: Background converter.

#endif

    },
};

#elif (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

// Table ensures index access to HW units. The reason for this is the fact that
// JDP ADC units are scattered over internal memory.
const rba_Reg_SARADC_Unit_tst rba_AdcJdp_Units_cst =
{
    {

    &SARADC_0,
    &SARADC_1,
    &SARADC_2,
    &SARADC_3,
    &SARADC_10BIT_0,
    &SARADC_10BIT_1,

    &SARADC_B,      // Special unit: Background converter.

#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    // Note: Cut1 has unused standby converter on board.
    NULL_PTR,
#endif

    },
};

#else
#error "Unknown MCU_RB_MACHINE_DEV!"
#endif
#define ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"

// Use IFX-like access.
#define SARADC rba_AdcJdp_Units_cst

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
#define ADC_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
// The result value of the converter check.
static Std_ReturnType rba_AdcJdp_safetyCheckResult_uo = E_NOT_OK;
#define ADC_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
#endif

//- Local functions -----------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
static void rba_AdcJdp_Prv_DoConverterSafetyCheck(Adc_Rb_HwUnitType hwUnit_en);
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
//-----------------------------------------------------------------------------
//! \brief Set workaround stuff to get more clean code. See errata for this.
//! \param None
//! \pre None
//! \post Workaround settings for special device revisions.
//! \return None
//-----------------------------------------------------------------------------
static void rba_AdcJdp_Prv_InitWorkaroundSettings(void)
{
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    /////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Errata Title:        ADCSAR: DNL higher than expected
    // Errata Description:  The ADCSAR modules are reporting a DNL higher than expected around mid-scale.
    //                      This is due to a test-only feature inside the ADC digital sequencer, which is
    //                      enabled by default and is altering the conversion sequence.
    // Errata Workaround:   The application should set all the below listed internal registers with default
    //                      data value of 0x80000000 in order to disable the test-only feature.
    /////////////////////////////////////////////////////////////////////////////////////////////////////////
    /* MISRA RULE 11.3 VIOLATION: Pointer assignment to a hardware address requires cast. */
    *(uint32*)0xF7DC0080uL = 0x80000000uL;
    *(uint32*)0xF7DE0020uL = 0x80000000uL;
    *(uint32*)0xF7DC4080uL = 0x80000000uL;
    *(uint32*)0xF7DF4020uL = 0x80000000uL;
    *(uint32*)0xF7DFC080uL = 0x80000000uL;
    *(uint32*)0xFBDE0020uL = 0x80000000uL;
    *(uint32*)0xFBDC0080uL = 0x80000000uL;
    *(uint32*)0xFBDC4080uL = 0x80000000uL;

#endif // (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
}
#endif // (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

//-----------------------------------------------------------------------------
//! \brief Remove conversion bits from the correct register position.
//! \param convMode_en - The conversion mode from configuration
//! \param hwUnit_en - Hardware unit
//! \pre None
//! \post Channels removed from EMUX/injected/normal conversion settings.
//! \return None
//-----------------------------------------------------------------------------
static void rba_AdcJdp_Prv_RemoveGroupChannelBits(Adc_Rb_HwUnitType hwUnit_en, rba_AdcJdp_Prv_ConvMode convMode_en)
{
#if (MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL)
    if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
#endif
        // Remove all available register content.
        if (convMode_en == RBA_ADCJDP_PRV_NORMAL_CONVERSION)
        {
            // Decide between the conversion modes.
            uint8 regIndex_u8;
            for (regIndex_u8 = 0; regIndex_u8 < RBA_ADCJDP_CFG_CHANNEL_REGISTERS; regIndex_u8++)
            {
                SARADC.UNIT[hwUnit_en]->ICNCMR[regIndex_u8] = 0;
            }

            // Clear EMUX stuff.
            for (regIndex_u8 = 0; regIndex_u8 < RBA_ADCJDP_CFG_EMUX_REGISTERS; regIndex_u8++)
            {
                SARADC.UNIT[hwUnit_en]->ECMICR[regIndex_u8] = RBA_ADCJDP_PRV_REG_CLEAR;
                SARADC.UNIT[hwUnit_en]->ECIMR[regIndex_u8] = RBA_ADCJDP_PRV_REG_CLEAR;
                SARADC.UNIT[hwUnit_en]->ECNCMR[regIndex_u8] = RBA_ADCJDP_PRV_REG_CLEAR;
            }
        }
        else
        {
            uint8 regIndex_u8;
            for (regIndex_u8 = 0; regIndex_u8 < RBA_ADCJDP_CFG_CHANNEL_REGISTERS; regIndex_u8++)
            {
                SARADC.UNIT[hwUnit_en]->ICJCMR[regIndex_u8] = 0;
            }

            // Clear EMUX stuff.
            for (regIndex_u8 = 0; regIndex_u8 < RBA_ADCJDP_CFG_EMUX_REGISTERS; regIndex_u8++)
            {
                SARADC.UNIT[hwUnit_en]->ECMICR[regIndex_u8] = RBA_ADCJDP_PRV_REG_CLEAR;
                SARADC.UNIT[hwUnit_en]->ECIMR[regIndex_u8] = RBA_ADCJDP_PRV_REG_CLEAR;
                SARADC.UNIT[hwUnit_en]->ECJCMR[regIndex_u8] = RBA_ADCJDP_PRV_REG_CLEAR;
            }
        }
#if (MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL)
    }
    else
    {
        // Remove available area only.
        uint32 regIndex_u32 = (uint32)hwUnit_en / 4u;
        uint32 shiftPosition_u32 = ((uint32)hwUnit_en % 4u) * 8u;

        // Decide between the conversion modes.
        if (convMode_en == RBA_ADCJDP_PRV_NORMAL_CONVERSION)
        {
            SARADC.UNIT[hwUnit_en]->ICNCMR[regIndex_u32] &= ~(0xFFuL << shiftPosition_u32);
        }
        else
        {
            SARADC.UNIT[hwUnit_en]->ICJCMR[regIndex_u32] &= ~(0xFFuL << shiftPosition_u32);
        }
    }
#endif
}

//-----------------------------------------------------------------------------
//! \brief Initialize the hardware unit channels according to configuration.
//! \param groupConfig_pst - Pointer to group configuration.
//! \param hwUnit_en - Hardware unit (safes code for LOCAL_INLINE).
//! \pre None
//! \post Conversion in HW unit for group is prepared.
//! \return None
//-----------------------------------------------------------------------------
static void rba_AdcJdp_Prv_InitUnitChannels(const Adc_Cfg_GroupConfigType* groupConfig_pcst, Adc_Rb_HwUnitType hwUnit_en)
{
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

    // Must step through complete channel list.
    uint8 channelIndex_u8;

    // Adc resolution marker.
    uint32 resolution_u32;

    // Build the resolution value of the group.
    if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
        resolution_u32 = (groupConfig_pcst->resolution_en == ADC_PRV_RESOLUTION_12BIT) ? RBA_ADCJDP_PRV_ICDR_CTR12_B : RBA_ADCJDP_PRV_ICDR_CTR10_B;
    }
    else
    {
        resolution_u32 = (groupConfig_pcst->resolution_en == ADC_PRV_RESOLUTION_12BIT) ? RBA_ADCJDP_PRV_ICDR_CTR12 : RBA_ADCJDP_PRV_ICDR_CTR10;
    }

    for (channelIndex_u8 = 0; channelIndex_u8 < RBA_ADCJDP_MAX_CHANNELS; channelIndex_u8++)
    {
        // Write dedicated bit to the right position.
        uint32 registerOffset_u32;
        uint32 shiftPosition_u32;

        uint8 channel_u8 = groupConfig_pcst->channelList_u8[channelIndex_u8];
        uint32 channelInfo_u32;

        // Terminator ends loop. Valid register offset is 0...95.
        if (channel_u8 >= RBA_ADCJDP_MAX_CHANNELS)
        {
            break;
        }

        // Set the result register.
        SARADC.UNIT[hwUnit_en]->ICDR[channel_u8] = RBA_ADCJDP_PRV_ICDR_PRECHARGE | resolution_u32;

        channelInfo_u32 = groupConfig_pcst->channelInfoList_u8[channel_u8];
        registerOffset_u32 = channel_u8 / 32u;
        shiftPosition_u32 = channel_u8 % 32u;

        if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
        {
            // Must enable normal trigger for group - but not for EMUX!
            if ((channelInfo_u32 & (uint32)ADC_PRV_CHMODE_EMUX) == 0uL)
            {
                // Hardware triggers uses the "injected conversion operating mode" - except EMUX channels.
                SARADC.UNIT[hwUnit_en]->ICJCMR[registerOffset_u32] |= 1uL << shiftPosition_u32;
            }
        }
        else
        {
            // Must enable normal trigger for group - but not for EMUX!
            if ((channelInfo_u32 & (uint32)ADC_PRV_CHMODE_EMUX) == 0uL)
            {
                // Software triggers uses the "normal conversion operating mode".
                SARADC.UNIT[hwUnit_en]->ICNCMR[registerOffset_u32] |= 1uL << shiftPosition_u32;
            }
        }
    }

#else

    // JDP has shifted inputs for every HW unit, start with correct position.
    uint32 unitOffset_u32 = (hwUnit_en == ADC_RB_HW_UNIT_BKG) ? 0u : (uint32)hwUnit_en;

    do
    {
        // Adc resolution marker.
        uint32 resolution_u32;

        // If this is not the background: the only access is done with unitOffset_u32 == 0.
        uint32 groupChannels_u32;

        // Build the resolution value of the group.
        if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            resolution_u32 = (groupConfig_pcst->resolution_en == ADC_PRV_RESOLUTION_12BIT) ? RBA_ADCJDP_PRV_ICDR_CTR12_B : RBA_ADCJDP_PRV_ICDR_CTR10_B;
            groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[unitOffset_u32];
        }
        else
        {
            resolution_u32 = (groupConfig_pcst->resolution_en == ADC_PRV_RESOLUTION_12BIT) ? RBA_ADCJDP_PRV_ICDR_CTR12 : RBA_ADCJDP_PRV_ICDR_CTR10;
            groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[0u];
        }

        {
            // Write dedicated bit to the right position.
            uint32 registerOffset_u32 = unitOffset_u32 / 4u;
            uint32 shiftPosition_u32 = (unitOffset_u32 % 4u) * RBA_ADCJDP_CFG_CHANNELS_PER_UNIT;

            if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
            {
                // Must enable normal trigger for group - but not for EMUX!
                if ((groupConfig_pcst->extMuxConfig_pcst != NULL_PTR) && (unitOffset_u32 == (uint32)groupConfig_pcst->extMuxConfig_pcst->hwUnit_en))
                {
                    // Hardware triggers uses the "injected conversion operating mode" - except EMUX channels.
                    SARADC.UNIT[hwUnit_en]->ICJCMR[registerOffset_u32] |= (groupChannels_u32 & ~(groupConfig_pcst->extMuxConfig_pcst->unitChannelField_u32)) << shiftPosition_u32;
                }
                else
                {
                    // Hardware triggers uses the "injected conversion operating mode".
                    SARADC.UNIT[hwUnit_en]->ICJCMR[registerOffset_u32] |= groupChannels_u32 << shiftPosition_u32;
                }
            }
            else
            {
                // Software triggers uses the "normal conversion operating mode".
                if ((groupConfig_pcst->extMuxConfig_pcst != NULL_PTR) && (unitOffset_u32 == (uint32)groupConfig_pcst->extMuxConfig_pcst->hwUnit_en))
                {
                    // Software triggers uses the "normal conversion operating mode" - except EMUX channels.
                    SARADC.UNIT[hwUnit_en]->ICNCMR[registerOffset_u32] |= (groupChannels_u32 & ~(groupConfig_pcst->extMuxConfig_pcst->unitChannelField_u32)) << shiftPosition_u32;
                }
                else
                {
                    // Software triggers uses the "normal conversion operating mode".
                    SARADC.UNIT[hwUnit_en]->ICNCMR[registerOffset_u32] |= groupChannels_u32 << shiftPosition_u32;
                }
            }

            // Set result width and precharge for used channels.
            // Note: Dev2 must use "virtual" RBA_ADCJDP_CFG_CHANNELS_PER_UNIT, too - unit offset has even values only.
            registerOffset_u32 = (uint32)(unitOffset_u32 * RBA_ADCJDP_CFG_CHANNELS_PER_UNIT);
            do
            {
                if ((groupChannels_u32 & 1uL) > 0uL)
                {
                    // Set the result register.
                    SARADC.UNIT[hwUnit_en]->ICDR[registerOffset_u32] = RBA_ADCJDP_PRV_ICDR_PRECHARGE | resolution_u32;
                }
                registerOffset_u32++;
                groupChannels_u32 >>= 1u;
            }
            while (groupChannels_u32 > 0uL);
        }

        // Iteration is used for background only.
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
        unitOffset_u32 += 2u;
#else
        unitOffset_u32++;
#endif
    }
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL)
    // Background unit is common with UNIT 5, iterate over all units.
    while ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (unitOffset_u32 < (uint32)ADC_RB_HW_UNIT_ENTRIES));
#else
    // Background unit is separate, iterate over all units except background unit.
    while ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (unitOffset_u32 < (uint32)ADC_RB_HW_UNIT_BKG));
#endif

#endif
}

//-----------------------------------------------------------------------------
//! \brief Initialize external multiplexer handling.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post Conversion for external MUX is prepared.
//! \return None
//-----------------------------------------------------------------------------
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
static void rba_AdcJdp_Prv_InitExtMux(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
    {
        uint32 channelIndex_u32;

        // Use faster access to configuration struct.
        const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

        // Real hardware unit.
        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

        // Set a delay of clock periods (value x 1/Frequency of SARADC clock).
        SARADC.UNIT[hwUnit_en]->ECDSD = RBA_ADCJDP_PRV_ECDSDR_DELAY;

        // Set either binary (default) or gray code.
        if (extMuxConfig_pcst->extMuxCoding_en == ADC_PRV_EMUX_GRAY)
        {
            SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_EDCSELF_GRAY;
        }

        // Set the result register mapping.
        // The register area is selected according to the multiplexer offset within one unit. If the multiplexers should be
        // connected to different units (which is not possible for IFX) this must be changed.
        for (channelIndex_u32 = 0; channelIndex_u32 < extMuxConfig_pcst->unitChannelNumber_u16; channelIndex_u32++)
        {
            // Channel position has different meaning:
            // IFX/JDP: this is the channel position belonging to the related HW unit (0...7 or 0...15)
            // ST: this is the AN channel position (0...95)
            // Note: Channels must be handled in ascending order always (must match rba_IoMcuAdc_rambuffer order).
            uint32 channelPosition_u32 = extMuxConfig_pcst->muxChannelList_u8[channelIndex_u32];

            // Write dedicated bit to the ascending position.
            uint32 registerOffset_u32 = channelIndex_u32 / 4u;
            uint32 shiftPosition_u32 = (channelIndex_u32 % 4u) * 8u;

            // Fill table entry to get a fast access to consecutive area of registers for configured channels.
            rba_AdcJdp_muxResultRegisterMap_pvu32[channelIndex_u32] = &SARADC.UNIT[hwUnit_en]->ECDR128_255[channelIndex_u32 * ADC_CFG_EMUX_MAX_CHANNELS];

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

            // The channel position is correct for Dev3+ (0...95)
            SARADC.UNIT[hwUnit_en]->ECMICR[registerOffset_u32] |= channelPosition_u32 << shiftPosition_u32;

#else

            // Note: There are maximal 8 external multiplexers on 1 unit available (restriction comes from IFX register area).
            // The mapping uses 8 register groups in external register area which are inside the first and the second ECMICR
            // registers with offset 0 and 1.
            SARADC.UNIT[hwUnit_en]->ECMICR[registerOffset_u32] |= (((uint32)extMuxConfig_pcst->hwUnit_en * ADC_CFG_EMUX_MAX_CHANNELS) + channelPosition_u32) << shiftPosition_u32;

#endif

            // Set the bitmask for the external multiplexer.
            // Note: Normally the background can use any channel with the external multiplexer.
            //       !!! This is NOT implemented here because this feature is not available in IFX. !!!
            if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
            {
                // Hardware uses "External Channel Injected Conversion Mask Registers"
                SARADC.UNIT[hwUnit_en]->ECJCMR[registerOffset_u32] |= RBA_ADCJDP_PRV_EMUX_CHANNELMASK << shiftPosition_u32;
            }
            else
            {
                // Software uses "External Channel Normal Conversion Mask Registers"
                SARADC.UNIT[hwUnit_en]->ECNCMR[registerOffset_u32] |= RBA_ADCJDP_PRV_EMUX_CHANNELMASK << shiftPosition_u32;
            }

            // Preset used external channel data registers to the correct timing.
            {
                uint32 ecdrIndex_u32;
                uint32 ecdrOffset_u32;
                uint32 timing_u32 = RBA_ADCJDP_PRV_ICDR_PRECHARGE;

                if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
                {
                    timing_u32 |= (groupConfig_pcst->resolution_en == ADC_PRV_RESOLUTION_12BIT) ? RBA_ADCJDP_PRV_ICDR_CTR12_B : RBA_ADCJDP_PRV_ICDR_CTR10_B;
                }
                else
                {
                    timing_u32 |= (groupConfig_pcst->resolution_en == ADC_PRV_RESOLUTION_12BIT) ? RBA_ADCJDP_PRV_ICDR_CTR12 : RBA_ADCJDP_PRV_ICDR_CTR10;
                }

                // Write to consecutive result registers.
                ecdrOffset_u32 = channelIndex_u32 * (uint32)extMuxConfig_pcst->extChannelNumber_u16;
                for (ecdrIndex_u32 = 0; ecdrIndex_u32 < ADC_CFG_EMUX_MAX_CHANNELS; ecdrIndex_u32++)
                {
                    SARADC.UNIT[hwUnit_en]->ECDR128_255[ecdrOffset_u32 + ecdrIndex_u32] = timing_u32;
                }
            }
        }

        // Note:
        // The multiplexer control outputs are set via Port components. Configured
        // outputs will be pushed in configuration build.
    }
}
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }

#if (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON)
//-----------------------------------------------------------------------------
//! \brief Initialize DMA transfer mode for channels.
//! \param groupConfig_pst - Pointer to group configuration.
//! \pre None
//! \post DMA is linked to EOC of the dedicated channel.
//! \return None
//-----------------------------------------------------------------------------
static void rba_AdcJdp_Prv_InitDmaChannelProcessing(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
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

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
            uint8 channelIndex_u8;

            // Fill the results for each configured channel to internal result buffer without gaps.
            for (channelIndex_u8 = 0; channelIndex_u8 < RBA_ADCJDP_MAX_CHANNELS; channelIndex_u8++)
            {
                uint8 channelRegOffset_u8 = groupConfig_pcst->channelList_u8[channelIndex_u8];
                boolean breakLoop_b = FALSE;

                // Terminator ends loop.
                if (channelRegOffset_u8 >= RBA_ADCJDP_MAX_CHANNELS)
                {
                    // No normal channel found.
                    breakLoop_b = TRUE;
                }
                else
                {
                    uint32 channelInfo_u32 = groupConfig_pcst->channelInfoList_u8[channelRegOffset_u8];
                    if (channelInfo_u32 == (uint32)ADC_PRV_CHMODE_DMA)
                    {
                        // Write dedicated DMA mask to the right register on the right position.
                        uint32 maskRegOffset_u32 = (uint32)channelRegOffset_u8 / 32u;
                        uint32 maskShiftPosition_u32 = (uint32)channelRegOffset_u8 % 32u;

                        // Source address for DMA is the result register, clear offset.
                        // The "+2" for SADDR comes from word address offset in big endian format.
                        eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].SADDR = ((uint32)&SARADC.UNIT[hwUnit_en]->ICDR[channelRegOffset_u8]) + 2u;

                        // Set DMA register mask and enable DMA.
                        SARADC.UNIT[hwUnit_en]->ICDSR[maskRegOffset_u32] = 1uL << maskShiftPosition_u32;
                        SARADC.UNIT[hwUnit_en]->DMAE = (1uL << RBA_REG_SARADC_DMAE_DMAEN_POS) | (1uL << RBA_REG_SARADC_DMAE_DCLR_POS);

                        breakLoop_b = TRUE;
                    }
                }

                // Terminator or existing normal channel will end loop.
                // (Note: This code prevents MISRA warnings, multiple break will lead to warning.)
                if (breakLoop_b)
                {
                    break;
                }
            }
#else
            // Need access mask as variable for later shift operation.
            uint32 dmaAccessMask_u32 = (uint32)groupConfig_pcst->dmaAccessMask_u16;

            // Write dedicated DMA mask to the right register on the right position.
            uint32 maskRegOffset_u32 = (uint32)hwUnit_en / 4u;
            uint32 maskShiftPosition_u32 = ((uint32)hwUnit_en % 4u) * RBA_ADCJDP_CFG_CHANNELS_PER_UNIT;

            // Result register base offset.
            uint16 resultRegOffset_u16 = (uint16)((uint32)hwUnit_en * RBA_ADCJDP_CFG_CHANNELS_PER_UNIT);

            // The position of the dedicated channel register.
            uint32 resRegCount_u32 = 0;
            if ((dmaAccessMask_u32 & 0xFFuL) > 0uL)
            {
                /* MR12 RULE 10.7 VIOLATION: Ensure equal object code, register usage changes if 1u is substituted by 1uL in this line. */
                while ((dmaAccessMask_u32 & (1u << resRegCount_u32)) == 0uL)
                {
                    resRegCount_u32++;
                }
            }

            // Source address for DMA is the result register, clear offset.
            // The "+2" for SADDR comes from word address offset in big endian format.
            eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].SADDR = ((uint32)&SARADC.UNIT[hwUnit_en]->ICDR[resultRegOffset_u16 + resRegCount_u32]) + 2u;

            // Set DMA register mask and enable DMA.
            SARADC.UNIT[hwUnit_en]->ICDSR[maskRegOffset_u32] = dmaAccessMask_u32 << maskShiftPosition_u32;
            SARADC.UNIT[hwUnit_en]->DMAE = (1uL << RBA_REG_SARADC_DMAE_DMAEN_POS) | (1uL << RBA_REG_SARADC_DMAE_DCLR_POS);
#endif
        }
    }
}
#endif

//- Functions -----------------------------------------------------------------

//-----------------------------------------------------------------------------
//! \brief This function initializes JDP specific ADC hardware units.
//! \param actualConfig_pcst - Pointer to Adc configuration set.
//! \pre Autosar checks must be passed.
//! \post Hardware is initialized according to configuration settings.
//! \return None
//-----------------------------------------------------------------------------
void rba_AdcJdp_Init(const Adc_ConfigType* actualConfig_pcst)
{
    // ARREF: ADC056, ADC246, ADC247, ADC248, ADC249, ADC250
    /////////////////////////////////////////////////////////

    // Iterator.
    uint8 index_u8;

    // Common setting:
    // Set the clock frequency to ADC as 14,28MHz using CGM. PLL0 PHI as clock source is set
    // from boot loader (see rba_BootCtrl_Cfg.h), so do nnot touch MC_CGM.AC0_SC!
    ////////////////////////////////////////////////////////////////////////////////////////
    MC_CGM.AC0_DC[2] = 0x80000000uL | ((uint32)(actualConfig_pcst->globalConfig_pcst->prescale_tuo & 0x3Fu) << 16u); // Enable auxiliary clock 0 divider 2


    // e5583 SARADC: ADC0 should always be enabled to use other SAR ADCn modules.
    //////////////////////////////////////////////////////////////////////////////
    SARADC.UNIT[0]->MCR &= ~(1uL << RBA_REG_SARADC_MCR_PWDN_POS);

    // Configuration setting:
    // Init loop: iterate over all configured groups.
    for (index_u8 = 0; index_u8 < actualConfig_pcst->numberOfGroups_u8; index_u8++)
    {
        const Adc_Cfg_GroupConfigType* groupConfig_pcst = &actualConfig_pcst->groupConfig_pcst[index_u8];
        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

        // To turn on the corresponding ADC device.
        SARADC.UNIT[hwUnit_en]->MCR = RBA_ADCJDP_PRV_MCR_POWER_ON;

        // Set the overwrite enable and align the result as per the configuration.
        SARADC.UNIT[hwUnit_en]->MCR |= (1uL << RBA_REG_SARADC_MCR_OWREN_POS);                   // Overwrite results by every conversion

        // Use all timing registers to control normal 10/12 bit conversion for groups/background.
        SARADC.UNIT[hwUnit_en]->CTR[0] = RBA_ADCJDP_PRV_CTR_12BIT;
        SARADC.UNIT[hwUnit_en]->CTR[1] = RBA_ADCJDP_PRV_CTR_10BIT;                              // ###### NOTE: Does not work in first silicon!!! #####
        SARADC.UNIT[hwUnit_en]->CTR[2] = RBA_ADCJDP_PRV_CTR_12BIT_B;
        SARADC.UNIT[hwUnit_en]->CTR[3] = RBA_ADCJDP_PRV_CTR_10BIT_B;                            // ###### NOTE: Does not work in first silicon!!! #####

        // Do basic setting for channels.
        rba_AdcJdp_Prv_InitUnitChannels(groupConfig_pcst, hwUnit_en);

        // Iterate over all hardware units in case of background hardware unit.
        // Single loop pass for hardware units other than background unit.
        if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)
        {
            // Set the hardware trigger source.
            if (groupConfig_pcst->groupTrigger_en != ADC_PRV_GROUP_TRIG_EMPTY)
            {
                switch (groupConfig_pcst->triggerSignal_en)
                {
                    case ADC_HW_TRIG_RISING_EDGE:
                        SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_JEDGESEL_RISING;
                        break;

                    case ADC_HW_TRIG_FALLING_EDGE:
                        SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_JEDGESEL_FALLING;
                        break;

                    case ADC_HW_TRIG_BOTH_EDGES:
                    default:
                        SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_JEDGESEL_BOTH;
                        break;
                }
            }

#if (ADC_CFG_ENABLE_INTERRUPTS == STD_ON)
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
            {
                uint8 channelIndex_u8;

                // Fill the results for each configured channel to internal result buffer without gaps.
                for (channelIndex_u8 = 0; channelIndex_u8 < RBA_ADCJDP_MAX_CHANNELS; channelIndex_u8++)
                {
                    uint8 channelRegOffset_u8 = groupConfig_pcst->channelList_u8[channelIndex_u8];
                    boolean breakLoop_b = FALSE;

                    // Terminator ends loop.
                    if (channelRegOffset_u8 >= RBA_ADCJDP_MAX_CHANNELS)
                    {
                        breakLoop_b = TRUE;
                    }
                    else
                    {
                        uint32 channelInfo_u32 = groupConfig_pcst->channelInfoList_u8[channelRegOffset_u8];
                        if (channelInfo_u32 == (uint32)ADC_PRV_CHMODE_NORMAL)
                        {
                            // At least one channel is normal handling,
                            // Enable hardware trigger interrupts (do not override SW trigger mask from other groups).
                            SARADC.UNIT[hwUnit_en]->IMR |= RBA_ADCJDP_PRV_IMR_ENABLE_HW_INT;
                            breakLoop_b = TRUE;
                        }
                    }

                    // Terminator or existing normal channel will end loop.
                    // (Note: This code prevents MISRA warnings, multiple break will lead to warning.)
                    if (breakLoop_b)
                    {
                        break;
                    }
                }
            }
#else
            // For HW triggers the interrupt is enabled if this is the background or the channel mask
            // contains channels which are not excluded.
            if (    (hwUnit_en == ADC_RB_HW_UNIT_BKG)
                 || (((uint32)(groupConfig_pcst->directAccessMask_u16 | groupConfig_pcst->dmaAccessMask_u16) ^ groupConfig_pcst->channelMask_u16[0]) != 0uL))
            {
                // Enable hardware trigger interrupts (do not override SW trigger mask from other groups).
                SARADC.UNIT[hwUnit_en]->IMR |= RBA_ADCJDP_PRV_IMR_ENABLE_HW_INT;
            }
#endif
#endif

            // Put the group to conversion info for use in ISR.
            Adc_Prv_conversionInfo_st[hwUnit_en].hwGroup_uo = index_u8;
        }
        else
        {
#if (ADC_CFG_ENABLE_INTERRUPTS == STD_ON)
            // Enable software trigger interrupts (do not override HW trigger mask from other groups).
            SARADC.UNIT[hwUnit_en]->IMR |= RBA_ADCJDP_PRV_IMR_ENABLE_SW_INT;
#endif
        }

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
        // Check configuration for external multiplexer and implement if found.
        rba_AdcJdp_Prv_InitExtMux(groupConfig_pcst);
#endif

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
        // Safety check.
        // NOTE1: The JDP can only check the background converter. Different test voltages can't
        // be connected to the normal converter pins!
        // NOTE2: The check must be done BEFORE external MUX control with DMA via TCD will be initialized. Correct entry
        // to TCD queue must be reset otherwise.
        if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            rba_AdcJdp_Prv_DoConverterSafetyCheck(hwUnit_en);
        }
#endif

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)
        // Use DMA driven workaround for external MUX. The internal
        // NOTE: Converter safety check must be done before, the used normal conversion will have influence to TCD
        // queue handling otherwise.
        rba_AdcJdp_Prv_InitEmuxControlTcd(groupConfig_pcst);
#endif

#if (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON)
        // Initialize DMA transfer mode for channels.
        rba_AdcJdp_Prv_InitDmaChannelProcessing(groupConfig_pcst);
#endif

    }

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
    // Don't forget to clear the queue.
    Adc_Prv_Queue_Init();
#endif

#if ((RBA_ADCJDP_PRV_MEASURE_CHIPTEMP == STD_ON) && (ADC_CFG_RESULT_DMA_TRANSFER == STD_OFF))
    // Prepare measurement of test channel 120 and 121 which is kicked again after every background conversion.
    SARADC.UNIT[ADC_RB_HW_UNIT_BKG]->TCNCMR = 0x03000000;
    // Start first temperature measurement immediately.
    rba_AdcJdp_Units_cst.UNIT[ADC_RB_HW_UNIT_BKG]->MCR |= 1uL << RBA_REG_SARADC_MCR_NSTART_POS;
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
    rba_AdcJdp_Prv_InitWorkaroundSettings();
#endif
}

//----------------------------------------------------------------------------
//! \brief This function resets all JDP specific ADC hardware registers.
//! \param None
//! \pre Autosar checks must be passed.
//! \post Hardware is in reset state.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_DeInit(void)
{
    // ARREF: ADC110, ADC111
    /////////////////////////

    // Iterate over all used HW units that are available in the package.
    Adc_Rb_HwUnitType hwUnit_en;

    /* MR12 RULE 10.1, 10.3 VIOLATION: Enum type is used as operand, consecutive handling of units is guaranteed. */
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
    // DEV2 uses even channels only.
    for (hwUnit_en = ADC_RB_HW_UNIT0; hwUnit_en < ADC_RB_HW_UNIT_ENTRIES; hwUnit_en += 2u)
#else
    for (hwUnit_en = ADC_RB_HW_UNIT0; hwUnit_en < ADC_RB_HW_UNIT_ENTRIES; hwUnit_en++)
#endif
    {
        uint8 regIndex_u8;

        // Clear channel stuff.
        ////////////////////////
        rba_AdcJdp_Prv_RemoveGroupChannelBits(hwUnit_en, RBA_ADCJDP_PRV_NORMAL_CONVERSION);
        rba_AdcJdp_Prv_RemoveGroupChannelBits(hwUnit_en, RBA_ADCJDP_PRV_INJECTED_CONVERSION);

        // Clear conversion timing registers.
        for (regIndex_u8 = 0; regIndex_u8 < RBA_ADCJDP_CFG_CTR_REGISTERS; regIndex_u8++)
        {
            SARADC.UNIT[hwUnit_en]->CTR[regIndex_u8] = 0;
        }

        // Clear interrupt mask.
        SARADC.UNIT[hwUnit_en]->IMR = RBA_ADCJDP_PRV_REG_CLEAR;

        // Some registers dedicated to background group.
        if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            // No further test conversion.
            SARADC.UNIT[hwUnit_en]->TCIMR = RBA_ADCJDP_PRV_REG_CLEAR;

            // Clear EMUX decode delay.
            SARADC.UNIT[hwUnit_en]->ECDSD = RBA_ADCJDP_PRV_REG_CLEAR;
        }

        // Clearing finished, power off unit.
        SARADC.UNIT[hwUnit_en]->MCR = RBA_ADCJDP_PRV_MCR_POWER_OFF;
    }

    // Remove EMUX outputs: Not done here, configured via port.
    // Remove analog pad control from SIUL2_PD.MSCR[]: Not done here, configured via port.

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
    // Don't forget to clear the queue.
    Adc_Prv_Queue_Init();
#endif

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
    // The converter check must be performed after next initialization.
    rba_AdcJdp_safetyCheckResult_uo = E_NOT_OK;
#endif
}

//----------------------------------------------------------------------------
//! \brief Start group conversion. Shall be be called for software triggered groups only.
//! \note Software triggers uses the "injected channel conversion".
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre Group shall be SW triggered.
//! \post None
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_StartGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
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
        // - Adc_GroupReplacementType is ADC_GROUP_REPL_SUSPEND_RESUME for JDP always.

        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

        // Create load event to start conversion.
        // Software triggers uses the "injected channel conversion".
        if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
            // The background channels must not be reprogrammed, simple start.
            // Not allowed for external MUX control via DMA.
            SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_NSTART_ENABLE;
#endif
        }
        else
        {

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
            // Note that nothing has to be done if the entry has been removed fron queue.
            if (Adc_Prv_Queue_AddEntry(groupConfig_pcst) == ADC_PRV_QUEUE_ACTION_START)
#endif
            {
                // Clear channels coming from previous conversion.
                rba_AdcJdp_Prv_RemoveGroupChannelBits(hwUnit_en, RBA_ADCJDP_PRV_NORMAL_CONVERSION);

                // Add the channels which have to be converted next.
                rba_AdcJdp_Prv_InitUnitChannels(groupConfig_pcst, hwUnit_en);

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
                // Check configuration for external multiplexer and implement if found.
                rba_AdcJdp_Prv_InitExtMux(groupConfig_pcst);
#endif

                // Kick start.
                SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_NSTART_ENABLE;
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
void rba_AdcJdp_StopGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC385, ADC386
    /////////////////////////

    // ARREF: ADC283
    // Function shall be called from groups with trigger source software only.
    if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_SW)
    {
        /*
        /////////////////////////////////////////////////////////////////////////////////////////
        // This is not usable because any running conversion is stopped regardless of HW/SW!!!!
        /////////////////////////////////////////////////////////////////////////////////////////
        Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;
        SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_ABORTCHAIN_ENABLE;
        SARADC.UNIT[hwUnit_en]->MCR &= ~RBA_ADCJDP_PRV_MCR_ABORTCHAIN_ENABLE;       // Note: errata for cut1 required!
        */

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
        // Note that nothing has to be done if the entry has been removed from queue.
        if (Adc_Prv_Queue_RemoveEntry(groupConfig_pcst) == ADC_PRV_QUEUE_ACTION_STOP)
        {
            ; // ok.
        }
#endif
    }
}

//----------------------------------------------------------------------------
//! \brief Enable configured hardware trigger.
//! \note Hardware triggers uses the "normal conversion operating mode".
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre None
//! \post Group trigger starts sampling, conversion freed.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_EnableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC114, ADC144, ADC432
    /////////////////////////////////
    Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

    // Special for workaround: start DMA.
    if ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR))
    {
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;

        // Remove old ISR requests.
        SARADC_B.ISR = 0x0FuL;

        if (rba_Dma_GetIdx(groupConfig_pcst->extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Restore TCD start point for upcoming conversion.
            rba_AdcJdp_Prv_SetMuxStartPoint(groupConfig_pcst->extMuxConfig_pcst, dmaUnit_u8, dmaChannel_u8);

            eDMA_PTR(dmaUnit_u8)->SERQ = dmaChannel_u8 & 0x3Fu;
        }

        // Start trigger.
        SARADC_B.MCR |= 1uL << RBA_REG_SARADC_MCR_NTRGEN_POS;
    }
    else

#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) }
    {
        if (groupConfig_pcst->groupTrigger_en != ADC_PRV_GROUP_TRIG_EMPTY)
        {
            // Start.
            SARADC.UNIT[hwUnit_en]->MCR |= RBA_ADCJDP_PRV_MCR_JTRGEN;
        }
    }
}

//----------------------------------------------------------------------------
//! \brief Disable hardware trigger.
//! \param groupConfig_pcst - Pointer to the group which requires the action.
//! \pre None
//! \post Group is not longer triggered, conversion has been stopped.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_DisableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // ARREF: ADC116, ADC145
    /////////////////////////
    // Disable the hardware trigger conversion and do not abort the ongoing conversion.
    Adc_Rb_HwUnitType hwUnit_en = groupConfig_pcst->hwUnit_en;

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

    // Special for workaround: stop trigger & DMA.
    if ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR))
    {
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;

        // Stop trigger.
        SARADC_B.MCR &= ~(1uL << RBA_REG_SARADC_MCR_NTRGEN_POS);

        if (rba_Dma_GetIdx(groupConfig_pcst->extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Stop DMA.
            eDMA_PTR(dmaUnit_u8)->CERQ = dmaChannel_u8 & 0x3Fu;
        }
    }
    else

#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) }
    {
        if (groupConfig_pcst->groupTrigger_en != ADC_PRV_GROUP_TRIG_EMPTY)
        {
            // Stop.
            SARADC.UNIT[hwUnit_en]->MCR &= ~RBA_ADCJDP_PRV_MCR_JTRGEN;
        }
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
Std_ReturnType rba_AdcJdp_StartForceLow(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

    // The channel number is directly contained in signal table.
    switch (Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].channel_u8)
    {
        case 7u:
            // Pull down PE[14]/AN[7]
            SIUL2_PD.MSCR[78] |= 1uL << RBA_REG_SIUL2_MSCRx_WPDE_POS;
            returnValue_uo = E_OK;
            break;

        case 35u:
            // Pull down PB[5]/AN[35]
            SIUL2_PD.MSCR[21] |= 1uL << RBA_REG_SIUL2_MSCRx_WPDE_POS;
            returnValue_uo = E_OK;
            break;

        default:
            break;
    }

#else

    // The pull-down channel has invalid startup value.
    /* MR12 RULE 10.5 VIOLATION: Cast to enum is working due to configuration settings. */
    Adc_Rb_HwUnitType hwUnit_en = (Adc_Rb_HwUnitType)Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].baseUnit_u8;

    // The forceable channel depends on hardware unit.
    // The MSCR WPDE bits for PB[5]/AN[35] and PE[14]/AN[7] control the 300ohm strong pull down on the pin.
    // These ports have a weak pull up and strong pull down only, no weak pull down.
    switch (hwUnit_en)
    {
        case ADC_RB_HW_UNIT0:
            if (Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].channel_u8 == 7)
            {
                // Pull down ANP[7]
                SIUL2_PD.MSCR[78] |= 1uL << RBA_REG_SIUL2_MSCRx_WPDE_POS;
                returnValue_uo = E_OK;
            }
            break;

        case ADC_RB_HW_UNIT4:
            if (Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].channel_u8 == 3)
            {
                // Pull down ANP[35]
                SIUL2_PD.MSCR[21] |= 1uL << RBA_REG_SIUL2_MSCRx_WPDE_POS;
                returnValue_uo = E_OK;
            }
            break;

        default:
            break;
    }

#endif

    return returnValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Normal operation of all analog inputs.
//! \param None
//! \pre None
//! \post Force low operation is stopped..
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_StopForceLow(void)
{
    // Normal operation of all analog inputs.
    SIUL2_PD.MSCR[78] &= ~(1uL << RBA_REG_SIUL2_MSCRx_WPDE_POS);
    SIUL2_PD.MSCR[21] &= ~(1uL << RBA_REG_SIUL2_MSCRx_WPDE_POS);
}

#endif // ADC_CFG_ENABLE_MEDC17_LEGACY


#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)

//----------------------------------------------------------------------------
//! \brief Get safety check result.
//! \param None
//! \pre None
//! \post None
//! \return E_OK if check was successful, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType rba_AdcJdp_GetSafetyCheckResult(void)
{
    return rba_AdcJdp_safetyCheckResult_uo;
}

//----------------------------------------------------------------------------
//! \brief Perform safety check for converter unit. Conversion must be executed
//! multiple times to ensure that the S&H stage is completely loaded via the
//! serial resistor.
//! \param hwUnit_en - The HW unit number to be checked.
//! \pre None
//! \post rba_AdcJdp_safetyCheckResult_uo may be modified
//! \return E_OK if check was successful, otherwise E_NOT_OK
//----------------------------------------------------------------------------
static void rba_AdcJdp_Prv_DoConverterSafetyCheck(Adc_Rb_HwUnitType hwUnit_en)
{
    // The JDP supports test of background only.
    if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
        // For JDP dev3: loopCount_u32 has value 5 before valid results appear in registers.
        uint32 loopCount_u32 = 0;

        // For testing purpose only: Get time stamp for runtime measurement.
        //volatile uint32 calibTicks_u32 = Mcu_Rb_GetSysTicks();

        while ((rba_AdcJdp_safetyCheckResult_uo == E_NOT_OK) && (loopCount_u32 < 100uL))
        {
            // Prepare conversion for TCDR124-127 which are connected to test voltages.
            SARADC.UNIT[hwUnit_en]->TCNCMR = 0xF0000000uL;

            // Start single conversion. Use normal chain for this.
            SARADC.UNIT[hwUnit_en]->IMR |= 1uL << RBA_REG_SARADC_IMR_MSKNECH_POS;
            SARADC.UNIT[hwUnit_en]->ISR |= 1uL << RBA_REG_SARADC_ISR_NECH_POS;
            SARADC.UNIT[hwUnit_en]->MCR |= 1uL << RBA_REG_SARADC_MCR_NSTART_POS;

            // Wait until conversion has been finished.
            while ((SARADC.UNIT[hwUnit_en]->ISR & (1uL << RBA_REG_SARADC_ISR_NECH_POS)) == 0uL)
            {
                // Reduce bus/crossbar load for other CPUs.
                Mcu_Rb_WaitNop(8);
            }

            // Stop conversion.
            SARADC.UNIT[hwUnit_en]->TCNCMR = 0uL;
            SARADC.UNIT[hwUnit_en]->IMR &= ~(1uL << RBA_REG_SARADC_IMR_MSKNECH_POS);
            SARADC.UNIT[hwUnit_en]->ISR |= 1uL << RBA_REG_SARADC_ISR_NECH_POS;

            // Evaluate results.
            if (    ((uint16)SARADC.UNIT[hwUnit_en]->TCDR96_127[31] >= RBA_ADCJDP_PRV_VAREF_MIN)        // SAR BIAS 3 - VDD_HV_ADR_S
                 && ((uint16)SARADC.UNIT[hwUnit_en]->TCDR96_127[30] <= RBA_ADCJDP_PRV_VAREF_2d3_MAX)    // SAR BIAS 2 - 2/3 (VDD_HV_ADR_S - VSS_HV_ADR_S)
                 && ((uint16)SARADC.UNIT[hwUnit_en]->TCDR96_127[30] >= RBA_ADCJDP_PRV_VAREF_2d3_MIN)
                 && ((uint16)SARADC.UNIT[hwUnit_en]->TCDR96_127[29] <= RBA_ADCJDP_PRV_VAREF_1d3_MAX)    // SAR BIAS 1 - 1/3 (VDD_HV_ADR_S - VSS_HV_ADR_S)
                 && ((uint16)SARADC.UNIT[hwUnit_en]->TCDR96_127[29] >= RBA_ADCJDP_PRV_VAREF_1d3_MIN)
                 && ((uint16)SARADC.UNIT[hwUnit_en]->TCDR96_127[28] <= RBA_ADCJDP_PRV_VAGND_MAX))       // SAR BIAS 0 - VSS_HV_ADR_S
            {
                // For testing purpose only: See what time has been elapsed.
                // JDP Dev3: For 5 loops the measured time is 76us.
                //calibTicks_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - calibTicks_u32);

                rba_AdcJdp_safetyCheckResult_uo = E_OK;
                break;
            }

            // Try multiple times. This is required because of high serial resistor.
            loopCount_u32++;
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
Std_ReturnType rba_AdcJdp_SetChannelConversion(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_OK;

    Adc_Rb_HwUnitType hwUnit_en = signalEntry_pcst->hwUnit_en;

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

    // Write dedicated bit to the right position.
    uint32 registerOffset_u32 = signalEntry_pcst->channel_u8 / 32u;
    uint32 registerValue_u32 = 1uL << (signalEntry_pcst->channel_u8 % 32u);

#else

    // Write dedicated bit to the right position.
    uint32 registerOffset_u32 = (uint32)hwUnit_en / 4u;
    uint32 registerValue_u32 = (1uL << signalEntry_pcst->channel_u8) << (((uint32)hwUnit_en % 4u) * RBA_ADCJDP_CFG_CHANNELS_PER_UNIT);

#endif

    // Hardware triggers uses the "injected conversion operating mode" on normal units.
    switch (value_u8)
    {
        case STD_ON:
            // Enable conversion of a single channel, ensure that no other channel of unit is active.
            // This is necessray for having the same behaviour between JDP and IFX.
            // With IFX only one channel can be enabled during runtime because queue is used.
            // We can compare the register content directly to 0 because without any channel enabled the register
            // is read back as 0.
            if (SARADC.UNIT[hwUnit_en]->ICJCMR[registerOffset_u32] == 0uL)
            {
                SARADC.UNIT[hwUnit_en]->ICJCMR[registerOffset_u32] = registerValue_u32;
            }
            else
            {
                // One channel is still active.
                retValue_uo = E_NOT_OK;
            }
            break;

        case STD_OFF:
            // Disable conversion of all channels of the whole unit.
            // There is no need for masking special bits because we want to disable the whole unit.
            SARADC.UNIT[hwUnit_en]->ICJCMR[registerOffset_u32] = 0;
            break;

        default:
            retValue_uo = E_NOT_OK;
            break;
    }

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
Std_ReturnType rba_AdcJdp_SetupDmaChannel(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8)
{
    // Assume that the function will be successful.
    Std_ReturnType retValue_uo = E_OK;

    // Get hardware unit.
    Adc_Rb_HwUnitType hwUnit_en = signalEntry_pcst->hwUnit_en;

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

    // Write dedicated bit to the right position.
    uint32 registerOffset_u32 = signalEntry_pcst->channel_u8 / 32u;
    uint32 registerValue_u32 = 1uL << (signalEntry_pcst->channel_u8 % 32u);

#else

    // Write dedicated bit to the right position.
    uint32 registerOffset_u32 = (uint32)hwUnit_en / 4u;
    uint32 registerValue_u32 = (1uL << signalEntry_pcst->channel_u8) << (((uint32)hwUnit_en % 4u) * RBA_ADCJDP_CFG_CHANNELS_PER_UNIT);

#endif

    // Enable/disable hardware triggered transfer.
    switch (value_u8)
    {
        case STD_ON:
            // Enable channel transmission.
            SARADC.UNIT[hwUnit_en]->ICDSR[registerOffset_u32] |= registerValue_u32;
            break;

        case STD_OFF:
            // Disable channel transmission.
            SARADC.UNIT[hwUnit_en]->ICDSR[registerOffset_u32] &= ~registerValue_u32;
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

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
