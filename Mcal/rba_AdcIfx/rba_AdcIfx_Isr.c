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
#include "rba_BswSrv.h"
#include "Adc.h"
#include "rba_AdcIfx_Isr.h"
#include "Adc_Prv_Queue.h"
#include "SchM_Adc.h"
#include "rba_Reg.h"
#include RBA_REG_CSFR_H

//- Macros --------------------------------------------------------------------

// Distinguish between the interrupt souces.
typedef enum
{
    RBA_ADCIFX_INT_HW,
    RBA_ADCIFX_INT_SW,
    RBA_ADCIFX_INT_BKG
} rba_AdcIfx_IntSource_ten;

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

#if (RBA_ADCIFX_TEST_ISR_CALL_RATE == STD_ON)
typedef struct
{
    uint32  startTicks_u32;
    uint32  counter_u32;
    uint32  countsPerSecond_u32;

    uint32  exeTimePureIsr_u32;     //!< Last execution time of ISR without callback in 탎.
    uint32  exeTimeComplete_u32;    //!< Last execution time of ISR and callback in 탎.

} rba_AdcIfx_testCallRateItem_tst;

#define ADC_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
rba_AdcIfx_testCallRateItem_tst rba_AdcIfx_testCallRateTable_st[ADC_PRV_MAX_GROUP_ENTRIES];
#define ADC_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
#endif


//- Variables -----------------------------------------------------------------

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
// Lookup table for gray code. The table offset is the binary order, the position
// of the result in the internal buffer is the table entry.
#define ADC_START_SECTION_CONST_8
#include "Adc_MemMap.h"
static const uint8 rba_AdcIfx_lookupTableGray_u8[] =
{
    0,      // <= Start code
    1,
    3,
    2,
    6,
    7,
    5,
    4,
};
#define ADC_STOP_SECTION_CONST_8
#include "Adc_MemMap.h"
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }
#endif

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_FAST
#include "Adc_MemMap.h"

// Forward declarations.
static void rba_AdcIfx_ConversionCompleteISR(Adc_Rb_HwUnitType hwUnit_en, rba_AdcIfx_IntSource_ten intSource_en);

//-----------------------------------------------------------------------------
//! \brief ISR called from AD conversion complete interrupt.
//! \note \bThis \bmust \bnot \bbe \bcalled \bfrom \bapplication \b!
//!
//! \param hwUnit_en - ADC HW unit for which interrupt has occurred.
//! \param intSource_en - The interrupt source.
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
static void rba_AdcIfx_ConversionCompleteISR(Adc_Rb_HwUnitType hwUnit_en, rba_AdcIfx_IntSource_ten intSource_en)
{
    Adc_GroupType group_uo;
    Adc_Rb_HwUnitType tmpUnit_uo = hwUnit_en;
    Adc_ValueGroupType* resultBuffer_puo;
    const Adc_Cfg_GroupConfigType* groupConfig_pcst;

#if (RBA_ADCIFX_TEST_ISR_CALL_RATE == STD_ON)
    // Measure execution time in 탎.
    uint32 timerTicks_u32 = Mcu_Rb_GetSysTicks();
#endif

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
    uint32 muxOriginalChannelField_u32 = 0;
    Adc_Rb_HwUnitType muxUnit_uo = ADC_RB_HW_UNIT_ENTRIES;  // start with invalid value
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF)
    uint32 muxOffset_u32 = 0;
#endif
#endif

    // Distinguish between background and other groups.
    if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
        tmpUnit_uo = ADC_RB_HW_UNIT0;
        group_uo = Adc_Prv_actualConfig_pcst->indexOfBackgroundGroup_u8;
        groupConfig_pcst = rba_AdcIfx_bkgGroupConfig_pcst;
        resultBuffer_puo = Adc_GroupInfo_st[group_uo].resultBuffer_puo;
    }
    else
    {
        // To use a small number of interrupts due to OS limitation there
        // will only be distinguished between hardware and software triggers.
        // Note1: There is only one HW triggered group per unit allowed!
        // Note2: If triggered group has external multiplexers only there is one additional
        //        channel in register flags which drives this interrupt.
        if (intSource_en == RBA_ADCIFX_INT_HW)
        {
            // Interrupt comes from hardware trigger.
            group_uo = Adc_Prv_conversionInfo_st[hwUnit_en].hwGroup_uo;
            // Clear the channel event flags for next detection.
            VADC.UNIT[hwUnit_en].GxREFCLR = Adc_Prv_conversionInfo_st[hwUnit_en].hwChannels_u32;
        }
        else
        {
            // Get the group which has just been finished.
            group_uo = Adc_Prv_conversionInfo_st[hwUnit_en].runningGroup_uo;
        }

#if 0
        if (group_uo >= ADC_PRV_MAX_GROUP_ENTRIES)
        {
            // Test only, should never happen!
            RBA_BSWSRV_DEBUG_HALT();
        }
#endif

        // Get result buffer and short group access.
        resultBuffer_puo = Adc_GroupInfo_st[group_uo].resultBuffer_puo;
        groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[group_uo];
    }

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
    // Maybe that group has external multiplexer which needs extra handling.
    if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
    {
        muxOriginalChannelField_u32 = groupConfig_pcst->extMuxConfig_pcst->unitChannelField_u32;
        muxUnit_uo = groupConfig_pcst->extMuxConfig_pcst->hwUnit_en;
    }
#endif

    // The following loop is executed:
    // - one time for a normal group
    // - for every hardware unit for the background group
    //////////////////////////////////////////////////////
    do
    {
        // Iterate over all channels and fill result buffer.
        uint8 channelIndex_u8;

        // For background handling there is an iteration over all channels.
        uint32 groupChannels_u32;

#if ((ADC_CFG_RESULT_REGISTER_ACCESS == STD_ON) || (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON))
        // Mask out the channels which use DMA transfer or direct register access.
        // This extended mode is available for non background channels only.
        uint32 excludeChannels_u32 = (uint32)(groupConfig_pcst->directAccessMask_u16 | groupConfig_pcst->dmaAccessMask_u16);
#endif

        if (hwUnit_en != ADC_RB_HW_UNIT_BKG)
        {
            groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[0];
        }
        else
        {
            groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[tmpUnit_uo];
        }

        // Fill the results for each configured channel to internal result buffer without gaps.
        for (channelIndex_u8 = 0; channelIndex_u8 < (uint8)RBA_ADCIFX_NUM_CHANNELS; channelIndex_u8++)
        {
            if ((groupChannels_u32 & 1uL) > 0uL)
            {
#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
                // Check is for background which iterates over all HW units.
                // If this has an external multiplexer use different handling.
                if ((tmpUnit_uo == muxUnit_uo) && ((muxOriginalChannelField_u32 & 1uL) > 0uL))
                {
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) // {
                    const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

                    // Normal handling for EMUX, Silicon Step-A required!
                    //////////////////////////////////////////////////////
                    // 8 MUX channels from channel 0 converted.
                    uint16 extChannelNumber_u16 = extMuxConfig_pcst->extChannelNumber_u16;
                    uint16 index_u16 = 0;
                    uint32* muxBuf_pu32;

#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
                    muxBuf_pu32 = &rba_AdcIfx_resBufExtMux0_au32[muxOffset_u32][0];
#endif
#if (ADC_CFG_EMUX1_CONTROL == STD_ON)
                    muxBuf_pu32 = &rba_AdcIfx_resBufExtMux1_au32[muxOffset_u32][0];
#endif
                    muxOffset_u32++;

                    // Do the copy.
                    if (extMuxConfig_pcst->extMuxCoding_en == ADC_PRV_EMUX_BINARY)
                    {
                        // Binary copy is simple.
                        for (index_u16 = 0; index_u16 < extChannelNumber_u16; index_u16++)
                        {
                            // *resultBuffer_puo++ = (Adc_ValueGroupType)*muxBuf_pu32++;
                            resultBuffer_puo[index_u16] = (Adc_ValueGroupType)muxBuf_pu32[index_u16];
                        }
                        // Increment pointer to start of next results in internal result buffer.
                        // remove: resultBuffer_puo += extChannelNumber_u16;
                        resultBuffer_puo = &resultBuffer_puo[extChannelNumber_u16];

                    }
                    else
                    {
                        // Gray code must be converted via lookup table.
                        for (index_u16 = 0; index_u16 < extChannelNumber_u16; index_u16++)
                        {
                            // *(resultBuffer_puo + rba_AdcIfx_lookupTableGray_u8[index_u16]) = (Adc_ValueGroupType)*muxBuf_pu32++;
                            resultBuffer_puo[rba_AdcIfx_lookupTableGray_u8[index_u16]] = (Adc_ValueGroupType)muxBuf_pu32[index_u16];
                        }
                        // Increment pointer to start of next results in internal result buffer.
                        // remove: resultBuffer_puo += extChannelNumber_u16;
                        resultBuffer_puo = &resultBuffer_puo[extChannelNumber_u16];
                    }
#else
                    // Skip gaps from external MUX which will be written directly.
                    resultBuffer_puo = &resultBuffer_puo[ADC_CFG_EMUX_MAX_CHANNELS];
#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_OFF) }
                }
                else
#endif
                {
#if ((ADC_CFG_RESULT_REGISTER_ACCESS == STD_ON) || (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON))
                    // Keep a gap for every channel which uses DMA transfer or direct access.
                    if ((excludeChannels_u32 & 1uL) == 0uL)
#endif
                    {
                        // Write channels which are not connected to multiplexer.
                        // Copy and convert data format from result.
                        *resultBuffer_puo = (Adc_ValueGroupType)VADC.UNIT[tmpUnit_uo].GxRES[channelIndex_u8];
                    }
                    resultBuffer_puo++;
                }
            }
            groupChannels_u32 >>= 1u;
#if ((ADC_CFG_RESULT_REGISTER_ACCESS == STD_ON) || (ADC_CFG_RESULT_DMA_TRANSFER == STD_ON))
            excludeChannels_u32 >>= 1u;
#endif

#if ((ADC_CFG_EMUX0_CONTROL == STD_ON) || (ADC_CFG_EMUX1_CONTROL == STD_ON))
            // WORKAROUND: Handle channel field for EMUX.
            if (tmpUnit_uo == muxUnit_uo)
            {
                muxOriginalChannelField_u32 >>= 1u;
            }
#endif
        }
        /* MR12 RULE 10.1 VIOLATION: Enum type is used as operand, consecutive handling of units is guaranteed. */
        // Prepare for loop break condition.
        tmpUnit_uo++;
    }
    while ((hwUnit_en == ADC_RB_HW_UNIT_BKG) && (tmpUnit_uo < ADC_RB_HW_UNIT_ENTRIES));

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)
    // For DMA driven MUX control the next sequence has to be enabled here. There is no automatic switch because the
    // channels which are connected to external MUX are not converted with common background channels. Therefore there
    // is no event on DMA. This is generated here:
    if (hwUnit_en == ADC_RB_HW_UNIT_BKG)
    {
        VADC.UNIT[groupConfig_pcst->extMuxConfig_pcst->hwUnit_en].GxREFLAG |= 1uL << groupConfig_pcst->extMuxConfig_pcst->muxChannelList_u8[0];
    }
#endif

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

        const Adc_Cfg_GroupConfigType* nextGroupConfig_pcst = Adc_Prv_Queue_Next(hwUnit_en);
        if (nextGroupConfig_pcst != NULL_PTR)
        {
            // Start next conversion.
            rba_AdcIfx_Prv_StartConversion(nextGroupConfig_pcst);
        }
    }
#endif

    // End of locked code section.
    SchM_Exit_Adc_Driver();
    //#########################################################################

#if (RBA_ADCIFX_TEST_ISR_CALL_RATE == STD_ON)
    // Measure execution time in 탎.
    rba_AdcIfx_testCallRateTable_st[group_uo].exeTimePureIsr_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - timerTicks_u32);
#endif

#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
    // call notification if enabled
    if (Adc_GroupInfo_st[group_uo].notificationEnabled_b == TRUE)
    {
        groupConfig_pcst->groupNotification_pfct();
    }
#endif

#if (RBA_ADCIFX_TEST_ISR_CALL_RATE == STD_ON)
    // Measure execution time in 탎.
    rba_AdcIfx_testCallRateTable_st[group_uo].exeTimeComplete_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - timerTicks_u32);

    // If 1 second is over the measured value will be transferred to result.
    if (MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - rba_AdcIfx_testCallRateTable_st[group_uo].startTicks_u32) > 1000000uL)
    {
        rba_AdcIfx_testCallRateTable_st[group_uo].startTicks_u32 = Mcu_Rb_GetSysTicks();
        rba_AdcIfx_testCallRateTable_st[group_uo].countsPerSecond_u32 = rba_AdcIfx_testCallRateTable_st[group_uo].counter_u32;
        rba_AdcIfx_testCallRateTable_st[group_uo].counter_u32 = 1uL;
    }
    else
    {
        rba_AdcIfx_testCallRateTable_st[group_uo].counter_u32++;
    }
#endif
}


void rba_AdcIfx_ConversionCompleteISR_Background(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT_BKG, RBA_ADCIFX_INT_BKG);
}

// Service interrupts for unit 0
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit0_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT0, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit0_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT0, RBA_ADCIFX_INT_SW);
}

// Service interrupts for unit 1
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit1_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT1, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit1_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT1, RBA_ADCIFX_INT_SW);
}

// Service interrupts for unit 2
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit2_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT2, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit2_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT2, RBA_ADCIFX_INT_SW);
}

#if (RBA_ADCIFX_NUM_UNITS > 3)

// Service interrupts for unit 3
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit3_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT3, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit3_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT3, RBA_ADCIFX_INT_SW);
}

#if (RBA_ADCIFX_NUM_UNITS > 4)

// Service interrupts for unit 4
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit4_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT4, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit4_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT4, RBA_ADCIFX_INT_SW);
}

// Service interrupts for unit 5
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit5_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT5, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit5_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT5, RBA_ADCIFX_INT_SW);
}

// Service interrupts for unit 6
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit6_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT6, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit6_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT6, RBA_ADCIFX_INT_SW);
}

// Service interrupts for unit 7
/////////////////////////////////
void rba_AdcIfx_ConversionCompleteISR_Unit7_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT7, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit7_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT7, RBA_ADCIFX_INT_SW);
}

#if (RBA_ADCIFX_NUM_UNITS > 8)

void rba_AdcIfx_ConversionCompleteISR_Unit8_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT8, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit8_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT8, RBA_ADCIFX_INT_SW);
}

void rba_AdcIfx_ConversionCompleteISR_Unit9_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT9, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit9_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT9, RBA_ADCIFX_INT_SW);
}

void rba_AdcIfx_ConversionCompleteISR_Unit10_SR0(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT10, RBA_ADCIFX_INT_HW);
}
void rba_AdcIfx_ConversionCompleteISR_Unit10_SR1(void)
{
    rba_AdcIfx_ConversionCompleteISR(ADC_RB_HW_UNIT10, RBA_ADCIFX_INT_SW);
}

#endif
#endif
#endif

#define ADC_STOP_SECTION_CODE_FAST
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
