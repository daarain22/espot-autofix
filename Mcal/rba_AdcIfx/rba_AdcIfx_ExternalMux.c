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

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) // {

#include "rba_AdcIfx_ExternalMux.h"

//#define ADC_CFG_EMUX_WA_ACTIVE          (STD_ON) // --> ZZZZZZ: move to configuration
#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

#include "rba_AdcIfx.h"
#include RBA_REG_SRC_H

//- File checks ---------------------------------------------------------------


//- Macros --------------------------------------------------------------------

// The position of the first entry in control block table row, is PB configuration dependend.
#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
#define RBA_ADCIFX_TCD_ENTRY_OFFSET             (RBA_ADCIFX_TCDTAB_PORT_POS - extMuxConfig_pcst->unitChannelNumber_u16)
#else
#define RBA_ADCIFX_TCD_ENTRY_OFFSET             (RBA_ADCIFX_TCDTAB_PORT_POS - extMuxConfig_pcst->unitChannelNumber_u16)
#endif

// The number of helper table entries (table is use to swaps the channels).
//#define RBA_ADCIFX_CHANNEL_SWAP_TCD_ENTRIES     4uL

//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#define ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
// The channel order of the Gray code output must be considered for DMA tranfer order.
static const uint32 rba_AdcIfx_EmuxChannelGray_acu32[RBA_ADCIFX_TCDTAB_ROWS] =
{
    0,
    1,
    3,
    2,
    6,
    7,
    5,
    4,
};
#define ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"

#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"

// Dummy address which "eats" all uninitialized TCD transfers.
static uint16 rba_AdcIfx_dummyDestination_u16;

// Mark the start of the rba_IoMcuAdc_rambuffer area here. The DMA destination will be filled with buffer address.
static Adc_ValueGroupType* rba_AdcIfx_valuePtr_apuo[ADC_CFG_EMUX_MAX_CHANNELS];
// The EMUX channel controls for the Gray code output.
static uint32 rba_AdcIfx_EmuxControlValue_au32[RBA_ADCIFX_TCDTAB_ROWS];

// Mark the address of the GxEMUXCTR register here.
static volatile uint32* rba_AdcIfx_emuxCtrlRegister_pvu32;

// Mark the channels for MUX/non-MUX conversions here.
static uint32 rba_AdcIfx_muxBRSSEL_au32[RBA_REG_VADC_NUM_REQST];
static uint32 rba_AdcIfx_nonMuxBRSSEL_au32[RBA_REG_VADC_NUM_REQST];

#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"


#define ADC_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
static uint32 rba_AdcIfx_startMuxConversion_u32 = RBA_ADCIFX_START_MUX_CONVERSION;
static uint32 rba_AdcIfx_repeatMuxConversion_u32 = RBA_ADCIFX_REPEAT_MUX_CONVERSION;
static uint32 rba_AdcIfx_clearPendingChannels_u32 = RBA_ADCIFX_CLEAR_PENDING_CHANNELS;
static uint32 rba_AdcIfx_startNonMuxConversion_u32 = RBA_ADCIFX_START_NONMUX_CONVERSION;
#define ADC_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"


//#define ADC_START_SECTION_VAR_INIT_TCD
//#include "Adc_MemMap.h"
// This is the complete control matrix for external MUX control.
// Due to post-build-requirements the maximum configuration is allocated and predefined here. The module
// initialization must set the final TCD (Transmission Control Descriptor) linking and the port offset.
//######################################################################################################################
// Table example for configuration: 3 MUX channels (0,1,5) in context of HW-Unit2
// Note: only first trigger
//
//  Adc_Timer_Trigger -------------------------.
//  ^                                          |
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-0   CH1-0   CH5-0   EMUX-001    START(MUX) ---.
//  |                                                                                             |
//  |                                          .------------ start of MUX1 conversion ------------'
//  |                                          |
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-1   CH1-1   CH5-1   EMUX-011    START(MUX) ---> next MUX channel 3
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-3   CH1-3   CH5-3   EMUX-010    START(MUX) ---> next MUX channel 2
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-2   CH1-2   CH5-2   EMUX-110    START(MUX) ---> next MUX channel 6
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-6   CH1-6   CH5-6   EMUX-111    START(MUX) ---> next MUX channel 7
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-7   CH1-7   CH5-7   EMUX-101    START(MUX) ---> next MUX channel 5
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-5   CH1-5   CH5-5   EMUX-100    START(MUX) ---> next MUX channel 4
//  |   EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-4   CH1-4   CH5-4   EMUX-000    LOAD_BRSSEL ->--.
//  |                                                                                               |
//  |   .-------------------<------------- end of MUX4 conversion ---------------<------------------'
//  |   |
//  |   '---> CLEAR_PENDING_CH ---> START(NONMUX) ---------------> channel conversion + ISR ->----.
//  |                                                                                             |
//  |   .------------------------------------------<----------------------------------------------'
//  |   |
//  |   '---> LOAD_BRSSEL ---> START(MUX) --->-.
//  |                                          |
//  '------------------------------------------'
//
//######################################################################################################################
/* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
ADC_TCD_SECTION_A32(static rba_Reg_DMA_ChanRegs_tst, rba_AdcIfx_EmuxControlTcd_ast[RBA_ADCIFX_TCDTAB_ROWS][RBA_ADCIFX_TCDTAB_COLS]) =
{
    // Get all channel 0 data and start channel 1 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(0, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(0, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(0),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(0),
    },
    // Get all channel 1 data and start channel 2 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(1, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(1, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(1),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(1),
    },
    // Get all channel 2 data and start channel 3 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(2, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(2, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(2),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(2),
    },
    // Get all channel 3 data and start channel 4 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(3, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(3, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(3),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(3),
    },
    // Get all channel 4 data and start channel 5 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(4, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(4, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(4),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(4),
    },
    // Get all channel 5 data and start channel 6 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(5, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(5, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(5),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(5),
    },
    // Get all channel 6 data and start channel 7 conversion
    {
            RBA_ADCIFX_EMUX_DATA_COPY(6, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(6, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(6),
            RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(6),
    },
    // Get all channel 7 data and prepare for conversion of common background channels
    {
            RBA_ADCIFX_EMUX_DATA_COPY(7, 0),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 1),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 2),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 3),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 4),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 5),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 6),
            RBA_ADCIFX_EMUX_DATA_COPY(7, 7),
            RBA_ADCIFX_EMUX_PORT_OUTPUT(7),
            RBA_ADCIFX_RELOAD_NONMUX_CHANNELS(),
    },
};

// The helper table which controls common channel conversion for background and swaps the channels back to MUX channels.
// Note that this is a separate table to save memory space.
/* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
ADC_TCD_SECTION_A32(rba_Reg_DMA_ChanRegs_tst, rba_AdcIfx_ChannelSwapTcd_ast[RBA_ADCIFX_CHANNEL_SWAP_TCD_ENTRIES]) =
{
    // Note: Enable ISR before conversion of the remaining channels is not required. The conversion event of the
    //       lowest channel is handled by DMA, this channel remains pending always and suppresses ISR.
    RBA_ADCIFX_REMOVE_PENDING_CHANNELS(),
    RBA_ADCIFX_CONVERT_NONMUX_CHANNELS(),
    //
    // Note: Disable ISR before start of new conversion cycle is not required. The conversion event of the
    //       lowest channel is handled by DMA, this channel remains pending always and suppresses ISR.
    // Next step will be kicked from ISR:
    RBA_ADCIFX_RELOAD_MUX_CHANNELS(),
    RBA_ADCIFX_CONVERT_MUX_CHANNELS(),
};

//#define ADC_STOP_SECTION_VAR_INIT_TCD
//#include "Adc_MemMap.h"

//- Local functions -----------------------------------------------------------

//- Functions -----------------------------------------------------------------

//----------------------------------------------------------------------------
//! \brief The startup initialization of the TCD section.
//! \note The control will be started in rba_AdcIfx_EnableHardwareTrigger().
//! \param groupConfig_pcst - Pointer to the group which is processed.
//! \pre None
//! \post Emux control table is updated to configured data.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_Prv_InitEmuxControlTcd(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    /* MR12 RULE 13.5 VIOLATION: Function call has no side effects. */
    if (    (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
         && (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
         && (rba_Dma_GetIdx(groupConfig_pcst->extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK))
    {
        uint32 index_u32;

        // Use faster access to configuration struct.
        const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

        // Avoid compiler complaint, variable is not used.
        (void)dmaUnit_u8;

        // The external MUX is now used in steady mode. Therefore it is no need to set the ports directly. The
        // existing connections will be used further.
        VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxEMUXCTR = (  (1uL << RBA_REG_VADC_GxEMUXCTR_EMXWC_POS)
                                                             | (1uL << RBA_REG_VADC_GxEMUXCTR_EMXCSS_POS)
                                                             | (1uL << RBA_REG_VADC_GxEMUXCTR_EMXST_POS)
                                                             | (0uL << RBA_REG_VADC_GxEMUXCTR_EMUXMODE_POS)  // Software control
                                                             | (0uL << RBA_REG_VADC_GxEMUXCTR_EMXCOD_POS)    // Must be binary for direct control!
                                                             | (extMuxConfig_pcst->unitChannelField_u32 << RBA_REG_VADC_GxEMUXCTR_EMUXCH_POS)
                                                             | (0uL << RBA_REG_VADC_GxEMUXCTR_EMUXSET_POS));

        // Write to this control register
        rba_AdcIfx_emuxCtrlRegister_pvu32 = &VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxEMUXCTR;

        // Copy found channels to BRSSEL markers and filter channels.
        /* MR12 RULE 11.3 VIOLATION: Cast to different object pointers required for MemCopy function. */
        /* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
        rba_BswSrv_MemCopy32((uint32*)&rba_AdcIfx_muxBRSSEL_au32[0],
                             (uint32*)(uint32)&VADC.CMN.BRSSEL[0],
                             sizeof(rba_AdcIfx_muxBRSSEL_au32));
        rba_BswSrv_MemCopy32((uint32*)&rba_AdcIfx_nonMuxBRSSEL_au32[0],
                             (uint32*)(uint32)&VADC.CMN.BRSSEL[0],
                             sizeof(rba_AdcIfx_nonMuxBRSSEL_au32));

        for (index_u32 = 0u; index_u32 < (uint32)RBA_REG_VADC_NUM_REQST; index_u32++)
        {
            if (index_u32 != (uint32)extMuxConfig_pcst->hwUnit_en)
            {
                // Not the MUX unit.
                rba_AdcIfx_muxBRSSEL_au32[index_u32] = 0u;
            }
            else
            {
                // Filter for MUX unit.
                rba_AdcIfx_muxBRSSEL_au32[index_u32] &= extMuxConfig_pcst->unitChannelField_u32;
                rba_AdcIfx_nonMuxBRSSEL_au32[index_u32] ^= extMuxConfig_pcst->unitChannelField_u32;
            }
        }

        // Modify TCD table entries according to configuration.
        ////////////////////////////////////////////////////////
        for (index_u32 = 0; index_u32 < (uint32)RBA_ADCIFX_TCDTAB_ROWS; index_u32++)
        {
            // Set the correct channel entry for result transfer.
            uint32 channels_u32;
            uint32 tcdOffset_u32 = RBA_ADCIFX_TCD_ENTRY_OFFSET;
            for (channels_u32 = 0; channels_u32 < extMuxConfig_pcst->unitChannelNumber_u16; channels_u32++)
            {
                uint32 channelOffset_u32 = extMuxConfig_pcst->muxChannelList_u8[channels_u32];
                rba_AdcIfx_EmuxControlTcd_ast[index_u32][tcdOffset_u32].SADR = (uint32)&VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxRES[channelOffset_u32];
                tcdOffset_u32++;
            }

            // Fill EMUX channel stuff.
            rba_AdcIfx_EmuxControlTcd_ast[index_u32][RBA_ADCIFX_TCDTAB_PORT_POS].DADR = (uint32)&VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxEMUXCTR;
            rba_AdcIfx_EmuxControlValue_au32[index_u32] =    (extMuxConfig_pcst->unitChannelField_u32 << RBA_REG_VADC_GxEMUXCTR_EMUXCH_POS)
                                                           | (rba_AdcIfx_EmuxChannelGray_acu32[index_u32] << RBA_REG_VADC_GxEMUXCTR_EMUXSET_POS);

            // Set the correct TCD entry for next end of conversion.
            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
            if (index_u32 == (RBA_ADCIFX_TCDTAB_ROWS - 1u))
            {
                // Last channel swap control must be linked to first TCD.
                rba_AdcIfx_ChannelSwapTcd_ast[RBA_ADCIFX_CHANNEL_SWAP_TCD_ENTRIES-1u].SHADR = (uint32)&rba_AdcIfx_EmuxControlTcd_ast[0][RBA_ADCIFX_TCD_ENTRY_OFFSET];
            }
            else
            {
                // Link MUX channel to next row.
                rba_AdcIfx_EmuxControlTcd_ast[index_u32][RBA_ADCIFX_TCDTAB_COLS-1u].SHADR = (uint32)&rba_AdcIfx_EmuxControlTcd_ast[index_u32+1u][RBA_ADCIFX_TCD_ENTRY_OFFSET];
            }

            // The first channel entry must wait for VADC trigger.
            rba_AdcIfx_EmuxControlTcd_ast[index_u32][RBA_ADCIFX_TCD_ENTRY_OFFSET].CHCSR = RBA_ADCIFX_SG_MODE_CHCSR;
        }

        // For the EMUX result register: enable service request, wait for read mode.
        // This is urgently required, it ensures that the next conversion keeps waiting until the DMA has transferred the complete result register area.
        // Note that the conversion is done from upper to lower channel, the lowest channel must provide the event.
        VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxRCR[extMuxConfig_pcst->muxChannelList_u8[0]] = (1u << RBA_REG_VADC_GxRCRy_SRGEN_POS);

        // Link DMA trigger to service request node SR3.
        SRC.VADCG[extMuxConfig_pcst->hwUnit_en].SR3 = (   (uint32)(dmaChannel_u8)                 // service request priority nr.
                                                        | (3uL << RBA_REG_SRC_TOS_POS)            // type of service (here: DMA)
                                                        | (1uL << RBA_REG_SRC_CLRR_POS)           // clear pending request
                                                        | (1uL << RBA_REG_SRC_IOVCLR_POS)         // clear interrupt overflow bit
                                                        | (1uL << RBA_REG_SRC_SWSCLR_POS)         // clear SW sticky bit
                                                        | (1uL << RBA_REG_SRC_SRE_POS));          // enable service

        // Activate the service request node according to first EMUX channel.
        if (extMuxConfig_pcst->muxChannelList_u8[0] < 8)
        {
            VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxREVNP0 |= 0x3uL << (extMuxConfig_pcst->muxChannelList_u8[0] * RBA_REG_VADC_GxREVNP0_REV0NP_LEN);
        }
        else
        {
            VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxREVNP1 |= 0x3uL << ((extMuxConfig_pcst->muxChannelList_u8[0] - 8) * RBA_REG_VADC_GxREVNP1_REV8NP_LEN);
        }

        // Set TCD start points for following conversion.
        rba_AdcIfx_Prv_SetMuxStartPoint(extMuxConfig_pcst, dmaUnit_u8, dmaChannel_u8);
    }
}

//----------------------------------------------------------------------------
//! \brief Set the start point of the MUX transmission to the used DMA.
//! \note -
//! \param extMuxConfig_pcst - The multiplexer configuration.
//! \param dmaUnit_u8 - DMA move engine.
//! \param dmaChannel_u8 - DMA channel number.
//! \pre None
//! \post DMA is updated for start of transfers.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_Prv_SetMuxStartPoint(const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst, uint8 dmaUnit_u8, uint8 dmaChannel_u8)
{
    (void)dmaUnit_u8;

    // Disable DMA channel hardware requests.
    DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);

    // Reset DMA-Channel.
    DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);

    // Set TCD start points for following conversion. Consider that the direct assignment of the complete TCD
    // block from memory will split up the write, load will fail and the ES register will be set.
    /* MR12 RULE 11.3 VIOLATION: Cast to different object pointers required for MemCopy function. */
    rba_BswSrv_MemCopy32((uint32*)&DMA.CH[dmaChannel_u8],
                         (uint32*)&rba_AdcIfx_ChannelSwapTcd_ast[2],
                         sizeof(rba_Reg_DMA_ChanRegs_tst));

    // Initialize all control lines to start.
    // Note: The configuration of all external 8:1 MUX are using the same 3 control lines.
    VADC.UNIT[extMuxConfig_pcst->hwUnit_en].GxEMUXCTR &= 0xFFFFFFF0uL;

    // Enable hardware triggered transfer
    DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
}

//----------------------------------------------------------------------------
//! \brief Write transfer destination addresses to DMA control blocks.
//! \note Must be called for every update of the result buffer address in Adc driver.
//! \param Group - Numeric ID of requested ADC channel group.
//! \pre None
//! \post Destination addresses for transfer of conversion results are written.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcIfx_Prv_SetMuxBufferAddresses(Adc_GroupType Group)
{
    uint16 index_u16;
    uint8 muxChannelEntry_u8 = 0;
    const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];
    const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;
    uint32 muxChannelField_u32 = extMuxConfig_pcst->unitChannelField_u32;
    Adc_Rb_HwUnitType muxUnit_uo = extMuxConfig_pcst->hwUnit_en;

    // Use this as unit iterator for background conversion.
    uint32 tmpUnit_u32 = (uint32)ADC_RB_HW_UNIT0;

    Adc_ValueGroupType* resultBuffer_puo = Adc_GroupInfo_st[Group].resultBuffer_puo;

    // The following loop is executed for every hardware unit for the background group.
    // It evaluates the RAM buffer address of the dedicated MUX channel.
    do
    {
        // For background handling there is an iteration over all channels.
        uint32 groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[tmpUnit_u32];

        // Iterate over all channels and fill result buffer.
        for (index_u16 = 0; (index_u16 < (uint16)RBA_ADCIFX_NUM_CHANNELS) && (groupChannels_u32 != 0u); index_u16++)
        {
            if ((groupChannels_u32 & 1u) > 0u)
            {
                // If this input has an external multiplexer use different handling.
                if ((tmpUnit_u32 == (uint32)muxUnit_uo) && ((muxChannelField_u32 & (0x01uL << index_u16)) > 0u))
                {
                    // Fill the found start address for each configured MUX to pointer buffer.
                    rba_AdcIfx_valuePtr_apuo[muxChannelEntry_u8] = resultBuffer_puo;
                    resultBuffer_puo += ADC_CFG_EMUX_MAX_CHANNELS;
                    muxChannelEntry_u8++;
                }
                else
                {
                    // This is a normal channel between 2 MUX channels.
                    resultBuffer_puo++;
                }
            }
            groupChannels_u32 >>= 1u;
        }
        tmpUnit_u32++;
    }
    while (tmpUnit_u32 < (uint32)ADC_RB_HW_UNIT_ENTRIES);

    // Finally set the addresses for the DMA transmission blocks.
    // The outer loop is for counting the rows
    for (index_u16 = 0; index_u16 < ADC_CFG_EMUX_MAX_CHANNELS; index_u16++)
    {
        // The offset of the first used column.
        uint32 tcdOffset_u32 = RBA_ADCIFX_TCD_ENTRY_OFFSET;

        // The inner loop is for counting the columns
        for (muxChannelEntry_u8 = 0; muxChannelEntry_u8 < extMuxConfig_pcst->unitChannelNumber_u16; muxChannelEntry_u8++)
        {
            // Consider the gray code order of the control lines for result transfer.
            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
            rba_AdcIfx_EmuxControlTcd_ast[index_u16][tcdOffset_u32].DADR = (uint32)(   rba_AdcIfx_valuePtr_apuo[muxChannelEntry_u8]
                                                                                     + rba_AdcIfx_EmuxChannelGray_acu32[index_u16]);
            tcdOffset_u32++;
        }
    }
}

//- End of Code ---------------------------------------------------------------

#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) }

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) }

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
