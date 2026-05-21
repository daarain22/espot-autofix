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

#include "Adc.h"
#include "rba_AdcJdp_Isr.h"
#include "rba_AdcJdp_ExternalMux.h"
#include "Adc_Prv_Queue.h"
#include "SchM_Adc.h"
#include "rba_Reg.h"
#include RBA_REG_SARADC_H

//- Macros --------------------------------------------------------------------

// Applicable to registers MCR for all hardware units.
#define RBA_ADCJDP_PRV_xCDR_RESULT_MASK         0x00000FFFuL     // Mask value from the result register.

// Applicable to registers ISR for all hardware units.
#define RBA_ADCJDP_PRV_ISR_MASK_HW_INT          (1uL << RBA_REG_SARADC_ISR_JECH_POS)  // for injected conversion
#define RBA_ADCJDP_PRV_ISR_MASK_SW_INT          (1uL << RBA_REG_SARADC_ISR_NECH_POS)  // for normal conversion

#if (RBA_ADCJDP_TEST_ISR_CALL_RATE == STD_ON)
typedef struct
{
    uint32  startTicks_u32;
    uint32  counter_u32;
    uint32  countsPerSecond_u32;
} rba_AdcJdp_testCallRateItem_tst;

#define ADC_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
static rba_AdcJdp_testCallRateItem_tst rba_AdcJdp_testCallRateTable_st[ADC_RB_HW_UNIT_ENTRIES];
#define ADC_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
#endif

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#if 0
// Note: This is currently not used due to fix offset implementation in code.
// Lookup table for gray code. The table offset is the binary order, the position
// of the result in the internal buffer is the table entry.
#define ADC_START_SECTION_CONST_8
#include "Adc_MemMap.h"
static const uint8 rba_AdcJdp_lookupTableGray_u8[] =
{
    0,      // 111 <= Start code
    1,      // 110
    3,      // 010
    2,      // 011
    6,      // 001
    7,      // 000
    5,      // 100
    4,      // 101
};
#define ADC_STOP_SECTION_CONST_8
#include "Adc_MemMap.h"
#endif // 0

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
// The external MUXes may be connected to any of the inputs. The results will be mapped to register area in
// ascending order without gaps. The entries in this map are set according to MUX offset.
volatile uint32* rba_AdcJdp_muxResultRegisterMap_pvu32[ADC_CFG_EMUX_MAX_UNITS];
#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_FAST
#include "Adc_MemMap.h"

// Forward declarations.
static void rba_AdcJdp_ConversionCompleteIsr(Adc_Rb_HwUnitType hwUnit_en, rba_AdcJdp_IntSource_ten intSource_en);

//-----------------------------------------------------------------------------
//! \brief Function for interrupt distribution. Distinguish between Adc
//! hardware and software triggered events.
//!
//! \param hwUnit_en - ADC HW unit which the interrupt has driven.
//!
//! \pre None
//!
//! \post Interrupt requests reseted.
//!
//! \return None
//----------------------------------------------------------------------------
static void rba_AdcJdp_CallIsr(Adc_Rb_HwUnitType hwUnit_en)
{
    // Check occurrence of HW triggered interrupt and clear.
    if ((rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ISR & RBA_ADCJDP_PRV_ISR_MASK_HW_INT) > 0uL)
    {
        rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ISR = RBA_ADCJDP_PRV_ISR_MASK_HW_INT;
        rba_AdcJdp_ConversionCompleteIsr(hwUnit_en, RBA_ADCJDP_INT_HW);
    }
    // Check occurrence of SW triggered interrupt and clear.
    if ((rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ISR & RBA_ADCJDP_PRV_ISR_MASK_SW_INT) > 0uL)
    {
#if ((RBA_ADCJDP_PRV_MEASURE_CHIPTEMP == STD_ON) && (ADC_CFG_RESULT_DMA_TRANSFER == STD_OFF))
        if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
        {
            // If the dedicated mask register is not active this flag comes from temperature measurement only
            // and must not be processed in ISR. The temperature value is available in TCDR120 register only.
            if ((rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->IMR & (1uL << RBA_REG_SARADC_IMR_MSKNECH_POS)) > 0uL)
            {
                // This is a real SW interrupt.
                rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ISR = RBA_ADCJDP_PRV_ISR_MASK_SW_INT;
                rba_AdcJdp_ConversionCompleteIsr(hwUnit_en, RBA_ADCJDP_INT_SW);
            }
            else
            {
                // Start new temperature measurement, will be done before next background trigger.
                rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->MCR |= 1uL << RBA_REG_SARADC_MCR_NSTART_POS;
            }
        }
        else
#endif
        {
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)
            // Prohibit normal trigger from ISR execution.
            // If MUX line workaround is active the normal trigger is used for TCD controlled conversion instead of SW trigger.
            // The values will be added to buffer by DMA directly, there must be no separate handling which is not configured.
            if (hwUnit_en != ADC_RB_HW_UNIT_BKG)
#endif

            {
                rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ISR = RBA_ADCJDP_PRV_ISR_MASK_SW_INT;
                rba_AdcJdp_ConversionCompleteIsr(hwUnit_en, RBA_ADCJDP_INT_SW);
            }
        }
    }

#if (RBA_ADCJDP_TEST_ISR_CALL_RATE == STD_ON)
    // If 1 second is over the measured value will be transferred to result.
    if (MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - rba_AdcJdp_testCallRateTable_st[hwUnit_en].startTicks_u32) > 1000000)
    {
        rba_AdcJdp_testCallRateTable_st[hwUnit_en].startTicks_u32 = Mcu_Rb_GetSysTicks();
        rba_AdcJdp_testCallRateTable_st[hwUnit_en].countsPerSecond_u32 = rba_AdcJdp_testCallRateTable_st[hwUnit_en].counter_u32;
        rba_AdcJdp_testCallRateTable_st[hwUnit_en].counter_u32 = 1;
    }
    else
    {
        rba_AdcJdp_testCallRateTable_st[hwUnit_en].counter_u32++;
    }
#endif
}

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
//-----------------------------------------------------------------------------
//! \brief ISR implementation for device 3Plus.
//!
//! \param hwUnit_en - ADC HW id for which interrupt has occurred
//! \param intSource_en - interrupt source (HW or SW)
//!
//! \pre The interrupt vector of the channel group must be available and the priority
//! must be configured above the level of the running system.
//!
//! \post AD conversion results are copied to the configured result buffer and Adc
//! group status is set to ADC_STREAM_COMPLETED, so that the applications
//! can start reading the conversion results to the read buffer.
//! If there is a notification configured and enabled the dedicated function
//! will be called after the result buffer has been updated.
//!
//! \return Adc_GroupType
//----------------------------------------------------------------------------
LOCAL_INLINE Adc_GroupType rba_AdcJdp_ConversionCompleteIsrDevPlus(Adc_Rb_HwUnitType hwUnit_en, rba_AdcJdp_IntSource_ten intSource_en)
{
    uint8 channelIndex_u8 = 0;
    uint8 channelRegOffset_u8;
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
    uint8 muxChannelIndex_u8 = 0;
#endif
    uint32 shiftResultLeft_u32 = 0;
    Adc_ValueGroupType* resultBuffer_puo;
    const Adc_Cfg_GroupConfigType* groupConfig_pcst;

    // Distinguish between hardware and software triggered events. Hardware triggers may
    // appear for one group per hardware unit only, so it's easier to detect.
    Adc_GroupType group_uo;
    if (intSource_en == RBA_ADCJDP_INT_HW)
    {
        // Only one group allowed per HW unit.
        group_uo = Adc_Prv_conversionInfo_st[hwUnit_en].hwGroup_uo;
    }
    else
    {
        // Get the group which has just been finished.
        group_uo = Adc_Prv_conversionInfo_st[hwUnit_en].runningGroup_uo;
    }

    // Get result buffer and short group access.
    resultBuffer_puo = Adc_GroupInfo_st[group_uo].resultBuffer_puo;
    groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[group_uo];

    // For left alignment the result may be shifted for special units with resolution < 12-Bits.
    // This is required to get equal voltage calculations independend of resolution.
    if (ADC_CFG_RESULT_ALIGNMENT == ADC_ALIGN_LEFT)
    {
        switch (groupConfig_pcst->resolution_en)
        {
            case ADC_PRV_RESOLUTION_8BIT:
                shiftResultLeft_u32 = 4;
                break;

            case ADC_PRV_RESOLUTION_10BIT:
                shiftResultLeft_u32 = 2;
                break;

            default:
                break;
        }
    }

    // Fill the results for each configured channel to internal result buffer without gaps.
    // Terminator ends loop. Valid register offset is 0...95.
    channelRegOffset_u8 = groupConfig_pcst->channelList_u8[channelIndex_u8];
    while (channelRegOffset_u8 < RBA_ADCJDP_MAX_CHANNELS)
    {
        uint32 channelInfo_u32 = groupConfig_pcst->channelInfoList_u8[channelRegOffset_u8];

        // If this input has an external multiplexer use different handling.
        if ((channelInfo_u32 & (uint32)ADC_PRV_CHMODE_EMUX) > 0uL)
        {
            // For TCD controlled external MUX the converted values will be already copied by DMA.
            // (Note: The background converter is 12-Bit always, no shift is required.)
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {

            const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

            // Special for device 3+: The HW units are implemented with no gaps in register area so that the access
            // to the correct result area is mapped via table entries. This ensures that channel numbers from 0...95
            // not lead to invalid fix register access.
            volatile uint32* converterRegister_pvu32 = rba_AdcJdp_muxResultRegisterMap_pvu32[muxChannelIndex_u8];

#if (RBA_ADCJDP_DEBUG_ST_DEV3PLUS == STD_ON)
            // Check access outside rba_AdcJdp_muxResultRegisterMap_pvu32:
            if (muxChannelIndex_u8 >= ADC_CFG_EMUX_MAX_UNITS)
            {
                RBA_BSWSRV_DEBUG_HALT();
            }
#endif

            // Do the copy.
            if (extMuxConfig_pcst->extMuxCoding_en == ADC_PRV_EMUX_BINARY)
            {
                // Binary copy is simple.
                //for (index_u16 = 0; index_u16 < extChannelNumber_u16; index_u16++)
                //{
                //    resultBuffer_puo[index_u16] = (Adc_ValueGroupType)((converterRegister_pvu32[index_u16] & RBA_ADCJDP_PRV_xCDR_RESULT_MASK) << shiftResultLeft_u32);
                //}

                // Use code with smaller runtime:
                // Note: the bits 15...12 are filled with 0, therefore additional mask is not required.
                resultBuffer_puo[0] = (Adc_ValueGroupType)(converterRegister_pvu32[0] << shiftResultLeft_u32);
                resultBuffer_puo[1] = (Adc_ValueGroupType)(converterRegister_pvu32[1] << shiftResultLeft_u32);
                resultBuffer_puo[2] = (Adc_ValueGroupType)(converterRegister_pvu32[2] << shiftResultLeft_u32);
                resultBuffer_puo[3] = (Adc_ValueGroupType)(converterRegister_pvu32[3] << shiftResultLeft_u32);
                resultBuffer_puo[4] = (Adc_ValueGroupType)(converterRegister_pvu32[4] << shiftResultLeft_u32);
                resultBuffer_puo[5] = (Adc_ValueGroupType)(converterRegister_pvu32[5] << shiftResultLeft_u32);
                resultBuffer_puo[6] = (Adc_ValueGroupType)(converterRegister_pvu32[6] << shiftResultLeft_u32);
                resultBuffer_puo[7] = (Adc_ValueGroupType)(converterRegister_pvu32[7] << shiftResultLeft_u32);
            }
            else
            {
                // Gray code must be converted via lookup table.
                //for (index_u16 = 0; index_u16 < extChannelNumber_u16; index_u16++)
                //{
                //    resultBuffer_puo[rba_AdcJdp_lookupTableGray_u8[index_u16]] = (Adc_ValueGroupType)((converterRegister_pvu32[index_u16] & RBA_ADCJDP_PRV_xCDR_RESULT_MASK) << shiftResultLeft_u32);
                //}

                // Use code with smaller runtime:
                // Note: the bits 15...12 are filled with 0, therefore additional mask is not required.
                resultBuffer_puo[0] = (Adc_ValueGroupType)(converterRegister_pvu32[0] << shiftResultLeft_u32);
                resultBuffer_puo[1] = (Adc_ValueGroupType)(converterRegister_pvu32[1] << shiftResultLeft_u32);
                resultBuffer_puo[3] = (Adc_ValueGroupType)(converterRegister_pvu32[2] << shiftResultLeft_u32);
                resultBuffer_puo[2] = (Adc_ValueGroupType)(converterRegister_pvu32[3] << shiftResultLeft_u32);
                resultBuffer_puo[6] = (Adc_ValueGroupType)(converterRegister_pvu32[4] << shiftResultLeft_u32);
                resultBuffer_puo[7] = (Adc_ValueGroupType)(converterRegister_pvu32[5] << shiftResultLeft_u32);
                resultBuffer_puo[5] = (Adc_ValueGroupType)(converterRegister_pvu32[6] << shiftResultLeft_u32);
                resultBuffer_puo[4] = (Adc_ValueGroupType)(converterRegister_pvu32[7] << shiftResultLeft_u32);
            }

            // MUX channel info is in consecutive order.
            muxChannelIndex_u8++;

#endif // } (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)

            // Increment pointer to start of next results in internal result buffer.
            resultBuffer_puo = &resultBuffer_puo[ADC_CFG_EMUX_MAX_CHANNELS];
        }
        else
        {
            // Keep a gap for every channel which uses DMA transfer or direct access.
            if ((channelInfo_u32 & ((uint32)ADC_PRV_CHMODE_DMA | (uint32)ADC_PRV_CHMODE_DIRECT)) == 0uL)
            {
                // Write channels which are not connected to multiplexer.
                // Copy and convert data format from result. Note: the bits 15...12 are filled with 0, therefore additional mask is not required.
                *resultBuffer_puo = (Adc_ValueGroupType)(rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ICDR[channelRegOffset_u8] << shiftResultLeft_u32);
            }
            resultBuffer_puo++;
        }

        // Loop.
        channelIndex_u8++;
        channelRegOffset_u8 = groupConfig_pcst->channelList_u8[channelIndex_u8];
    }
    return group_uo;
}
#endif

//-----------------------------------------------------------------------------
//! \brief ISR called from AD conversion complete interrupt.
//! \note \bThis \bmust \bnot \bbe \bcalled \bfrom \bapplication \b!
//!
//! \param hwUnit_en - ADC HW id for which interrupt has occurred
//! \param intSource_en - interrupt source (HW or SW)
//!
//! \pre The interrupt vector of the channel group must be available and the priority
//! must be configured above the level of the running system.
//!
//! \post AD conversion results are copied to the configured result buffer and Adc
//! group status is set to ADC_STREAM_COMPLETED, so that the applications
//! can start reading the conversion results to the read buffer.
//! If there is a notification configured and enabled the dedicated function
//! will be called after the result buffer has been updated.
//!
//! \return None
//----------------------------------------------------------------------------
static void rba_AdcJdp_ConversionCompleteIsr(Adc_Rb_HwUnitType hwUnit_en, rba_AdcJdp_IntSource_ten intSource_en)
{
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

    Adc_GroupType group_uo = rba_AdcJdp_ConversionCompleteIsrDevPlus(hwUnit_en, intSource_en);
    const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[group_uo];

#else

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
    uint8 muxChannelIndex_u8 = 0;
#endif
    uint32 muxChannelField_u32 = 0;
    Adc_Rb_HwUnitType muxUnit_uo = ADC_RB_HW_UNIT_ENTRIES;      // start with invalid value
    Adc_ValueGroupType* resultBuffer_puo;
    const Adc_Cfg_GroupConfigType* groupConfig_pcst;

    // Use this as unit iterator for background conversion.
    Adc_Rb_HwUnitType tmpUnit_uo = (hwUnit_en == ADC_RB_HW_UNIT_BKG) ? ADC_RB_HW_UNIT0 : hwUnit_en;

    // Distinguish between hardware and software triggered events. Hardware triggers may
    // appear for one group per hardware unit only, so it's easier to detect.
    Adc_GroupType group_uo;
    if (intSource_en == RBA_ADCJDP_INT_HW)
    {
        // Only one group allowed per HW unit.
        group_uo = Adc_Prv_conversionInfo_st[hwUnit_en].hwGroup_uo;
    }
    else
    {
        // Get the group which has just been finished.
        group_uo = Adc_Prv_conversionInfo_st[hwUnit_en].runningGroup_uo;
    }

    // Get result buffer and short group access.
    resultBuffer_puo = Adc_GroupInfo_st[group_uo].resultBuffer_puo;
    groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[group_uo];

    // Maybe that group has external multiplexer which needs extra handling.
    if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
    {
        muxChannelField_u32 = groupConfig_pcst->extMuxConfig_pcst->unitChannelField_u32;
        muxUnit_uo = groupConfig_pcst->extMuxConfig_pcst->hwUnit_en;
    }

    // The following loop is executed:
    // - one time for a normal hardware unit which has 8 channels each which can be bitmap to unit16.
    // - for every hardware unit for the background group
    //////////////////////////////////////////////////////////////////////////////////////////////////
    do
    {
        // Iterate over all channels and fill result buffer.
        uint16 channelIndex_u16;

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
        // Special for device 2: The HW units are implemented with gaps so that the unit number
        // has modulo 2 count. But there are 16 channels for units without gaps. So the division
        // by 2 is required to get the right offset.
        uint16 registerOffset_u16 = (uint16)((uint32)tmpUnit_uo * (RBA_ADCJDP_NUM_CHANNELS / 2u));
#else
        uint16 registerOffset_u16 = (uint16)((uint32)tmpUnit_uo * RBA_ADCJDP_NUM_CHANNELS);
#endif

        // For background handling there is an iteration over all channels.
        uint32 groupChannels_u32;

        // Mask out the channels which use DMA transfer or direct register access.
        // This extended mode is available for non background channels only.
        uint32 excludeChannels_u32 = (uint32)(groupConfig_pcst->directAccessMask_u16 | groupConfig_pcst->dmaAccessMask_u16);

        if (hwUnit_en != ADC_RB_HW_UNIT_BKG)
        {
            groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[0];
        }
        else
        {
            groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[tmpUnit_uo];
        }

        // Fill the results for each configured channel to internal result buffer without gaps.
        for (channelIndex_u16 = 0; (channelIndex_u16 < RBA_ADCJDP_NUM_CHANNELS) && (groupChannels_u32 != 0uL); channelIndex_u16++)
        {
            if ((groupChannels_u32 & 1uL) > 0uL)
            {
                // If this input has an external multiplexer use different handling.
                /* MR12 RULE 10.7 VIOLATION: Ensure equal object code, register usage changes if 1u is substituted by 1uL in this line. */
                if ((tmpUnit_uo == muxUnit_uo) && ((muxChannelField_u32 & (0x01u << channelIndex_u16)) > 0uL))
                {

                    // For TCD controlled external MUX the converted values will be already copied by DMA.
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {

                    const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

                    // The HW units are implemented with no gaps in register area so that the access
                    // to the correct result area is mapped via table entries.
                    volatile uint32* converterRegister_pvu32 = rba_AdcJdp_muxResultRegisterMap_pvu32[muxChannelIndex_u8];

                    // Do the copy.
                    if (extMuxConfig_pcst->extMuxCoding_en == ADC_PRV_EMUX_BINARY)
                    {
                        // Binary copy is simple.
                        //for (index_u16 = 0; index_u16 < extChannelNumber_u16; index_u16++)
                        //{
                        //    resultBuffer_puo[index_u16] = (Adc_ValueGroupType)(converterRegister_pvu32[index_u16] & RBA_ADCJDP_PRV_xCDR_RESULT_MASK);
                        //}

                        // Use code with smaller runtime:
                        // Note: the bits 15...12 are filled with 0, therefore additional mask is not required.
                        resultBuffer_puo[0] = (Adc_ValueGroupType)converterRegister_pvu32[0];
                        resultBuffer_puo[1] = (Adc_ValueGroupType)converterRegister_pvu32[1];
                        resultBuffer_puo[2] = (Adc_ValueGroupType)converterRegister_pvu32[2];
                        resultBuffer_puo[3] = (Adc_ValueGroupType)converterRegister_pvu32[3];
                        resultBuffer_puo[4] = (Adc_ValueGroupType)converterRegister_pvu32[4];
                        resultBuffer_puo[5] = (Adc_ValueGroupType)converterRegister_pvu32[5];
                        resultBuffer_puo[6] = (Adc_ValueGroupType)converterRegister_pvu32[6];
                        resultBuffer_puo[7] = (Adc_ValueGroupType)converterRegister_pvu32[7];
                    }
                    else
                    {
                        // Gray code must be converted via lookup table.
                        //for (index_u16 = 0; index_u16 < extChannelNumber_u16; index_u16++)
                        //{
                        //    resultBuffer_puo[rba_AdcJdp_lookupTableGray_u8[index_u16]] = (Adc_ValueGroupType)(converterRegister_pvu32[index_u16] & RBA_ADCJDP_PRV_xCDR_RESULT_MASK);
                        //}

                        // Use code with smaller runtime:
                        // Note: the bits 15...12 are filled with 0, therefore additional mask is not required.
                        resultBuffer_puo[0] = (Adc_ValueGroupType)converterRegister_pvu32[0];
                        resultBuffer_puo[1] = (Adc_ValueGroupType)converterRegister_pvu32[1];
                        resultBuffer_puo[3] = (Adc_ValueGroupType)converterRegister_pvu32[2];
                        resultBuffer_puo[2] = (Adc_ValueGroupType)converterRegister_pvu32[3];
                        resultBuffer_puo[6] = (Adc_ValueGroupType)converterRegister_pvu32[4];
                        resultBuffer_puo[7] = (Adc_ValueGroupType)converterRegister_pvu32[5];
                        resultBuffer_puo[5] = (Adc_ValueGroupType)converterRegister_pvu32[6];
                        resultBuffer_puo[4] = (Adc_ValueGroupType)converterRegister_pvu32[7];
                    }
                    // MUX channel info is in consecutive order.
                    muxChannelIndex_u8++;

#endif // } (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)

                    // Increment pointer to start of next results in internal result buffer.
                    resultBuffer_puo = &resultBuffer_puo[ADC_CFG_EMUX_MAX_CHANNELS];
                }
                else
                {
                    // Keep a gap for every channel which uses DMA transfer or direct access.
                    if ((excludeChannels_u32 & 1uL) == 0uL)
                    {
                        // Write channels which are not connected to multiplexer.
                        // Copy and convert data format from result. Note: the bits 15...12 are filled with 0, therefore additional mask is not required.
                        *resultBuffer_puo = (Adc_ValueGroupType)rba_AdcJdp_Units_cst.UNIT[hwUnit_en]->ICDR[registerOffset_u16];
                    }
                    resultBuffer_puo++;
                }
            }
            groupChannels_u32 >>= 1u;
            excludeChannels_u32 >>= 1u;
            registerOffset_u16++;
        }

        /* MR12 RULE 10.1, 10.3 VIOLATION: Enum type is used as operand, consecutive handling of units is guaranteed. */
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
        // DEV2 uses even channels only.
        tmpUnit_uo += 2u;
#else
        tmpUnit_uo++;
#endif

    }
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL)
    while ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (tmpUnit_uo < ADC_RB_HW_UNIT_ENTRIES));
#else
    while ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (tmpUnit_uo < ADC_RB_HW_UNIT_BKG));
#endif

#endif // (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

    ////////////////////////////////////////////////////////////////////////////
    // Note: Start locked code section here if all API calling processes and
    //       ISR must be able to run on different cores. (CSCRM00596999)
    ////////////////////////////////////////////////////////////////////////////

    //#########################################################################
    // Start of locked code section.
    SchM_Enter_Adc_Driver();

    // Group conversion completed.
    Adc_GroupInfo_st[group_uo].status_en = ADC_STREAM_COMPLETED;

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)
    // Finally check if there is another group in the "queue" and start this conversion.
    // This can only happen for software triggers!!!!
    if (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_SW)
    {
        const Adc_Cfg_GroupConfigType* groupConfigType_pcst = Adc_Prv_Queue_Next(hwUnit_en);
        if (groupConfigType_pcst != NULL_PTR)
        {
            // Start next conversion.
            rba_AdcJdp_StartGroupConversion(groupConfigType_pcst);
        }
    }
#endif

    // End of locked code section.
    SchM_Exit_Adc_Driver();
    //#########################################################################

    ////////////////////////////////////////////////////////////////////////////
    // Note: End locked code section here if macro does not block interrupts.
    ////////////////////////////////////////////////////////////////////////////

#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
    // call notification if enabled
    if (Adc_GroupInfo_st[group_uo].notificationEnabled_b == TRUE)
    {
        groupConfig_pcst->groupNotification_pfct();
    }
#endif
}

void rba_AdcJdp_ConversionCompleteIsr_UnitB(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT_BKG);
}

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

void rba_AdcJdp_ConversionCompleteIsr_Unit0_12Bit(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_12B_UNIT0);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit1_12Bit(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_12B_UNIT1);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit2_12Bit(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_12B_UNIT2);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit3_12Bit(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_12B_UNIT3);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit0_10Bit(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_10B_UNIT0);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit1_10Bit(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_10B_UNIT1);
}


#else

void rba_AdcJdp_ConversionCompleteIsr_Unit0(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT0);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit1(void)
{
#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL)
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT1);
#else
    // Must never happen for K2 device.
    RBA_BSWSRV_DEBUG_HALT();
#endif
}

void rba_AdcJdp_ConversionCompleteIsr_Unit2(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT2);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit3(void)
{
#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL)
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT3);
#else
    // Must never happen for K2 device.
    RBA_BSWSRV_DEBUG_HALT();
#endif
}

void rba_AdcJdp_ConversionCompleteIsr_Unit4(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT4);
}

#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV3_ALL)
void rba_AdcJdp_ConversionCompleteIsr_Unit5(void)
{
#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL)
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT5);
#else
    // Must never happen for K2 device.
    RBA_BSWSRV_DEBUG_HALT();
#endif
}
#endif

void rba_AdcJdp_ConversionCompleteIsr_Unit6(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT6);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit7(void)
{
#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL)
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT7);
#else
    // Must never happen for K2 device.
    RBA_BSWSRV_DEBUG_HALT();
#endif
}

#if (RBA_REG_SARADC_NUM_UNIT > 8)

void rba_AdcJdp_ConversionCompleteIsr_Unit8(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT8);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit9(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT9);
}

void rba_AdcJdp_ConversionCompleteIsr_Unit10(void)
{
    rba_AdcJdp_CallIsr(ADC_RB_HW_UNIT10);
}

#endif

#endif // (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

#define ADC_STOP_SECTION_CODE_FAST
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
