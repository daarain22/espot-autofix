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

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) // {

#include "rba_AdcJdp_ExternalMux.h"

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

#include RBA_REG_SIUL2_H
#include RBA_REG_DMAMUX_H
#include "rba_AdcJdp.h"

//- File checks ---------------------------------------------------------------


//- Macros --------------------------------------------------------------------

// Use this SIUL2 registers default initialization.
#define RBA_ADCJDP_SIUL2_DUMMY_ADDRESS  1023    // does not exist

#if (ADC_CFG_EMUX0_CONTROL == STD_ON)
#define RBA_ADCJDP_TCD_ENTRY_OFFSET     (uint32)(RBA_ADCJDP_TCDTAB_PORT_POS - (uint32)ADC_CFG_EMUX0_UNIT_CHANNELS)
#else
#define RBA_ADCJDP_TCD_ENTRY_OFFSET     (uint32)(RBA_ADCJDP_TCDTAB_PORT_POS - (uint32)ADC_CFG_EMUX1_UNIT_CHANNELS)
#endif

//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#define ADC_START_SECTION_CONST_8
#include "Adc_MemMap.h"
// Write this code in consecutive order to the ports belonging to EMUX_ADDR_x to implement gray coding.
// Note: The switch is done AFTER conversion of the related channels.
const uint8 rba_AdcJdp_EmuxPortOutputGray_acu8[RBA_ADCJDP_TCDTAB_ROWS] =
{
    1,      // EMUX_ADDR_0 = 1 --> Code: 001
    1,      // EMUX_ADDR_1 = 1 --> Code: 011
    0,      // EMUX_ADDR_0 = 0 --> Code: 010
    1,      // EMUX_ADDR_2 = 1 --> Code: 110
    1,      // EMUX_ADDR_0 = 1 --> Code: 111
    0,      // EMUX_ADDR_1 = 0 --> Code: 101
    0,      // EMUX_ADDR_0 = 0 --> Code: 100
    0,      // EMUX_ADDR_2 = 0 --> Code: 000
};

// The port order of the Gray code output which is configured in Adc_Cfg_ExtMuxDmaType.
static const uint8 rba_AdcJdp_EmuxPortOffset_acu8[RBA_ADCJDP_TCDTAB_ROWS] =
{
    0,      // EMUX_ADDR_0 = 1 --> Code: 001
    1,      // EMUX_ADDR_1 = 1 --> Code: 011
    0,      // EMUX_ADDR_0 = 0 --> Code: 010
    2,      // EMUX_ADDR_2 = 1 --> Code: 110
    0,      // EMUX_ADDR_0 = 1 --> Code: 111
    1,      // EMUX_ADDR_1 = 0 --> Code: 101
    0,      // EMUX_ADDR_0 = 0 --> Code: 100
    2,      // EMUX_ADDR_2 = 0 --> Code: 000
};

// The channel order of the Gray code output must be considered for DMA tranfer order.
static const uint8 rba_AdcJdp_EmuxChannelGray_acu8[RBA_ADCJDP_TCDTAB_ROWS] =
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

#define ADC_STOP_SECTION_CONST_8
#include "Adc_MemMap.h"

#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"

// Dummy address which "eats" all uninitialized TCD transfers.
static uint16 rba_AdcJdp_dummyDestination_u16;

// Normal and injected conversion start.
static uint32 rba_AdcJdp_nstart_u32;
static uint32 rba_AdcJdp_jstart_u32;

// Mark the start of the rba_IoMcuAdc_rambuffer area here. The DMA destination will be filled with buffer address.
static Adc_ValueGroupType* rba_AdcJdp_valuePtr_apuo[ADC_CFG_EMUX_MAX_CHANNELS];

#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"


//#define ADC_START_SECTION_VAR_INIT_TCD
//#include "Adc_MemMap.h"
// This is the complete control matrix for external MUX control.
// Due to post-build-requirements the maximum configuration is allocated and predefined here. The module
// initialization must set the final TCD linking and the port offset.
//######################################################################################################################
// Table example for configuration: 3 MUX channels (0,1,5) in context of HW-Unit2
// Note: only first trigger
//
//  Adc_Timer_Trigger -------------------------.
//                                             |
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-0   CH1-0   CH5-0   PORT0-1     NSTART ---.
//                                                                                            |
//                                             .---------- start of MUX1 conversion ----------'
//                                             |
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-1   CH1-1   CH5-1   PORT1-1     NSTART ---> next MUX channel 3
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-3   CH1-3   CH5-3   PORT0-0     NSTART ---> next MUX channel 2
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-2   CH1-2   CH5-2   PORT2-1     NSTART ---> next MUX channel 6
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-6   CH1-6   CH5-6   PORT0-1     NSTART ---> next MUX channel 7
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-7   CH1-7   CH5-7   PORT1-0     NSTART ---> next MUX channel 5
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-5   CH1-5   CH5-5   PORT0-0     NSTART ---> next MUX channel 4
//      EMPTY   EMPTY   EMPTY   EMPTY   EMPTY  >CH0-4   CH1-4   CH5-4   PORT2-0     JSTART ---> injected conversion + ISR
//
//######################################################################################################################
/* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
ADC_TCD_SECTION_A32(static rba_Reg_DMA_Tcd_Reg_tst, rba_AdcJdp_EmuxControlTcd_ast[RBA_ADCJDP_TCDTAB_ROWS][RBA_ADCJDP_TCDTAB_COLS]) =
{
    // Get all channel 0 data and start channel 1 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(0, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(0, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(0, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(0),
    },
    // Get all channel 1 data and start channel 2 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(1, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(1, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(1, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(1),
    },
    // Get all channel 2 data and start channel 3 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(2, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(2, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(2, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(2),
    },
    // Get all channel 3 data and start channel 4 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(3, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(3, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(3, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(3),
    },
    // Get all channel 4 data and start channel 5 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(4, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(4, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(4, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(4),
    },
    // Get all channel 5 data and start channel 6 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(5, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(5, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(5, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(5),
    },
    // Get all channel 6 data and start channel 7 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(6, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(6, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(6, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_NORMAL_CONVERSION(6),
    },
    // Get all channel 7 data and prepare for next channel 0 conversion
    {
            RBA_ADCJDP_EMUX_DATA_COPY(7, 0),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 1),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 2),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 3),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 4),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 5),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 6),
            RBA_ADCJDP_EMUX_DATA_COPY(7, 7),
            RBA_ADCJDP_EMUX_PORT_OUTPUT(7, RBA_ADCJDP_SIUL2_DUMMY_ADDRESS),
            RBA_ADCJDP_START_INJECTED_CONVERSION(),
    },
};
//#define ADC_STOP_SECTION_VAR_INIT_TCD
//#include "Adc_MemMap.h"

//- Local functions -----------------------------------------------------------

//- Functions -----------------------------------------------------------------

//----------------------------------------------------------------------------
//! \brief The startup initialization of the TCD section.
//! \note The control will be started in rba_AdcJdp_EnableHardwareTrigger().
//! \param groupConfig_pcst - Pointer to the group which is processed.
//! \pre None
//! \post Emux control table is updated to configured data.
//! \return None
//----------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Additional note for a very special case:
// If there are only MUX channels configured in background conversion the injected conversion will be started
// anyway. Because there is no configured channel the dedicated ISR bit is set immediately and the service is called.
// So there is no special handling required.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void rba_AdcJdp_Prv_InitEmuxControlTcd(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    if (    (groupConfig_pcst->hwUnit_en == ADC_RB_HW_UNIT_BKG)
         && (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR))
    {
        uint32 index_u32;
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;

        // Access to configuration struct.
        const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst = groupConfig_pcst->extMuxConfig_pcst;

        // Modify TCD table entries according to configuration.
        ////////////////////////////////////////////////////////
        for (index_u32 = 0; index_u32 < RBA_ADCJDP_TCDTAB_ROWS; index_u32++)
        {
            // Set the correct channel entry for result transfer.
            uint32 channels_u32;
            uint32 tcdOffset_u32 = RBA_ADCJDP_TCD_ENTRY_OFFSET;
            for (channels_u32 = 0; channels_u32 < extMuxConfig_pcst->unitChannelNumber_u16; channels_u32++)
            {
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
                uint32 channelOffset_u32 = extMuxConfig_pcst->muxChannelList_u8[channels_u32];
#else
                uint32 channelOffset_u32 = ((uint32)extMuxConfig_pcst->hwUnit_en * 8u) + extMuxConfig_pcst->muxChannelList_u8[channels_u32];
#endif
                rba_AdcJdp_EmuxControlTcd_ast[index_u32][tcdOffset_u32].SADDR = (uint32)&SARADC_B.ICDR[channelOffset_u32] + 2u;
                tcdOffset_u32++;
            }

            // Set the correct TCD entry for next end of conversion.
            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
            if (index_u32 == (RBA_ADCJDP_TCDTAB_ROWS - 1u))
            {
                // Last MUX channel row must be linked to first one.
                rba_AdcJdp_EmuxControlTcd_ast[index_u32][RBA_ADCJDP_TCDTAB_COLS-1u].DLASTSGA = (uint32)&rba_AdcJdp_EmuxControlTcd_ast[0][RBA_ADCJDP_TCD_ENTRY_OFFSET];
            }
            else
            {
                // Link MUX channel to next row.
                rba_AdcJdp_EmuxControlTcd_ast[index_u32][RBA_ADCJDP_TCDTAB_COLS-1u].DLASTSGA = (uint32)&rba_AdcJdp_EmuxControlTcd_ast[index_u32+1u][RBA_ADCJDP_TCD_ENTRY_OFFSET];
            }

            // The first channel entry must wait for SARADC trigger.
            rba_AdcJdp_EmuxControlTcd_ast[index_u32][RBA_ADCJDP_TCD_ENTRY_OFFSET].CSR = RBA_ADCJDP_SG_MODE_CSR;

            // Correct destination to configured Port.
            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for peripheral register access. */
            {
                uint32 gpdoOffset_u32 = extMuxConfig_pcst->extMuxDma_pcst->port_u32[rba_AdcJdp_EmuxPortOffset_acu8[index_u32]];
                rba_AdcJdp_EmuxControlTcd_ast[index_u32][RBA_ADCJDP_TCDTAB_PORT_POS].DADDR = (uint32)&SIUL2_PD.GPDO[gpdoOffset_u32];
            }
        }

        {
            // Copy edge detection from injected to normal trigger, disable injected trigger.
            uint32 mcr_u32 = SARADC_B.MCR;
            mcr_u32 &= ~(1uL << RBA_REG_SARADC_MCR_JTRGEN_POS);
            mcr_u32 |= ((mcr_u32 >> RBA_REG_SARADC_MCR_JEDGESEL_POS) & 3uL) << RBA_REG_SARADC_MCR_NEDGESEL_POS;
            SARADC_B.MCR = mcr_u32;
        }

        // Initialize the MCR start values for the used conversion modes.
        rba_AdcJdp_nstart_u32 = SARADC_B.MCR | (1uL << RBA_REG_SARADC_MCR_NSTART_POS);
        rba_AdcJdp_jstart_u32 = SARADC_B.MCR | (1uL << RBA_REG_SARADC_MCR_JSTART_POS) | (1uL << RBA_REG_SARADC_MCR_NTRGEN_POS);

        // Initialize DMA channel.
        if (rba_Dma_GetIdx(extMuxConfig_pcst->extMuxDma_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Disable trigger line.
            // (This is required for testing to ensure proper operation in case of multiple calls.)
            SARADC_B.MCR &= ~(1uL << RBA_REG_SARADC_MCR_NTRGEN_POS);

            // Set TCD start points for following conversion.
            rba_AdcJdp_Prv_SetMuxStartPoint(extMuxConfig_pcst, dmaUnit_u8, dmaChannel_u8);

            // Set the result register mapping.
            // The register area is selected according to the multiplexer offset within one unit. If the multiplexers should be
            // connected to different units (which is not possible for IFX) this must be changed.
            for (index_u32 = 0; index_u32 < extMuxConfig_pcst->unitChannelNumber_u16; index_u32++)
            {
                // Channel position has different meaning:
                // IFX/JDP: this is the channel position belonging to the related HW unit (0...7 or 0...15)
                // ST: this is the AN channel position (0...95)
                uint32 channelPosition_u32 = extMuxConfig_pcst->muxChannelList_u8[index_u32];

                // Calculate the right position for the dedicated bit.
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
                uint32 registerOffset_u32 = channelPosition_u32 / 32u;
                uint32 registerValue_u32 = 1uL << (channelPosition_u32 % 32u);
#else
                uint32 registerOffset_u32 = (uint32)extMuxConfig_pcst->hwUnit_en / 4u;
                uint32 registerValue_u32 = (1uL << channelPosition_u32) << (((uint32)extMuxConfig_pcst->hwUnit_en % 4u) * 8u);
#endif

                // Swap EMUX channel from injected to normal conversion.
                SARADC_B.ICJCMR[registerOffset_u32] &= ~(registerValue_u32);
                SARADC_B.ICNCMR[registerOffset_u32] |= registerValue_u32;

                // The last channel must be connected to the DMA to get end of conversion events.
                if (index_u32 == (extMuxConfig_pcst->unitChannelNumber_u16 - 1u))
                {
                    // Set DMA register mask and enable DMA.
                    SARADC_B.ICDSR[registerOffset_u32] = registerValue_u32;
                    SARADC_B.DMAE =   (1uL << RBA_REG_SARADC_DMAE_DMAEN_POS)        // enable DMA
                                    | (0uL << RBA_REG_SARADC_DMAE_DCLR_POS);        // request cleared by DMA acknowledge
                }
            }

            // Clear pending interrupts to prevent immediate reload.
            SARADC_B.ISR = (1uL << RBA_REG_SARADC_ISR_NECH_POS) | (1uL << RBA_REG_SARADC_ISR_NEOC_POS);

            // Note:
            // Enable DMA state machine in rba_AdcJdp_EnableHardwareTrigger().
            // Enable trigger line in rba_AdcJdp_EnableHardwareTrigger(), too.
        }
    }
}

//----------------------------------------------------------------------------
//! \brief Set the start point of the MUX transmission to the used DMA.
//! \note DONE bit must be handled, too. See manual.
//! \param extMuxConfig_pcst - The multiplexer configuration.
//! \param dmaUnit_u8 - DMA move engine.
//! \param dmaChannel_u8 - DMA channel number.
//! \pre None
//! \post DMA is updated for start of transfers.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_Prv_SetMuxStartPoint(const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst, uint8 dmaUnit_u8, uint8 dmaChannel_u8)
{
    // Disable DMA state machine.
    eDMA_PTR(dmaUnit_u8)->CERQ = dmaChannel_u8 & 0x3Fu;

    // Clear DONE bit which will prevent correct setting of ESG if set.
    eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8].CSR = 0;

    // Set TCD start points for following conversion. Consider that the direct assignment of the complete TCD
    // block from memory will split up the write, load will fail and the ES register will be set.
    /* MR12 RULE 11.3 VIOLATION: Cast to different object pointers required for MemCopy function. */
    rba_BswSrv_MemCopy32((uint32*)&eDMA_PTR(dmaUnit_u8)->TCD[dmaChannel_u8],
                         (uint32*)&rba_AdcJdp_EmuxControlTcd_ast[0][RBA_ADCJDP_TCD_ENTRY_OFFSET],
                         sizeof(rba_Reg_DMA_Tcd_Reg_tst));

    // Initialize all control lines to start.
    // Note: The configuration of all external 8:1 MUX are using the same 3 control lines.
    {
        SIUL2_PD.GPDO[extMuxConfig_pcst->extMuxDma_pcst->port_u32[0]] = 0;
        SIUL2_PD.GPDO[extMuxConfig_pcst->extMuxDma_pcst->port_u32[1]] = 0;
        SIUL2_PD.GPDO[extMuxConfig_pcst->extMuxDma_pcst->port_u32[2]] = 0;
    }
}

//----------------------------------------------------------------------------
//! \brief Write transfer destination addresses to DMA control blocks.
//! \note Must be called for every update of the result buffer address in Adc driver.
//! \param Group - Numeric ID of requested ADC channel group.
//! \pre None
//! \post Destination addresses for transfer of conversion results are written.
//! \return None
//----------------------------------------------------------------------------
void rba_AdcJdp_Prv_SetMuxBufferAddresses(Adc_GroupType Group)
{
    uint16 index_u16;
    uint8 muxChannelEntry_u8 = 0;

    const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];
    Adc_ValueGroupType* resultBuffer_puo = Adc_GroupInfo_st[Group].resultBuffer_puo;

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
    // Iterate over the background group until channel terminator.
    for (index_u16 = 0; index_u16 < RBA_ADCJDP_MAX_CHANNELS; index_u16++)
    {
        uint32 channelInfo_u8;
        uint8 channel_u8 = groupConfig_pcst->channelList_u8[index_u16];

        // Terminator ends loop. Valid register offset is 0...95.
        if (channel_u8 >= RBA_ADCJDP_MAX_CHANNELS)
        {
            break;
        }

        channelInfo_u8 = groupConfig_pcst->channelInfoList_u8[channel_u8];
        if (channelInfo_u8 == (uint8)ADC_PRV_CHMODE_EMUX)
        {
            // Fill the found start address for each configured MUX to pointer buffer.
            rba_AdcJdp_valuePtr_apuo[muxChannelEntry_u8] = resultBuffer_puo;
            resultBuffer_puo += ADC_CFG_EMUX_MAX_CHANNELS;
            muxChannelEntry_u8++;
        }
        else
        {
            // This is a normal channel between 2 MUX channels.
            resultBuffer_puo++;
        }
    }
#else
    uint32 muxChannelField_u32 = groupConfig_pcst->extMuxConfig_pcst->unitChannelField_u32;
    Adc_Rb_HwUnitType muxUnit_uo = groupConfig_pcst->extMuxConfig_pcst->hwUnit_en;

    // Use this as unit iterator for background conversion.
    uint32 tmpUnit_u32 = (uint32)ADC_RB_HW_UNIT0;

    // The following loop is executed for every hardware unit for the background group.
    do
    {
        // For background handling there is an iteration over all channels.
        uint32 groupChannels_u32 = (uint32)groupConfig_pcst->channelMask_u16[tmpUnit_u32];

        // Iterate over all channels and fill result buffer.
        for (index_u16 = 0; (index_u16 < RBA_ADCJDP_NUM_CHANNELS) && (groupChannels_u32 != 0u); index_u16++)
        {
            if ((groupChannels_u32 & 1u) > 0u)
            {
                // If this input has an external multiplexer use different handling.
                if ((tmpUnit_u32 == (uint32)muxUnit_uo) && ((muxChannelField_u32 & (0x01uL << index_u16)) > 0u))
                {
                    // Fill the found start address for each configured MUX to pointer buffer.
                    rba_AdcJdp_valuePtr_apuo[muxChannelEntry_u8] = resultBuffer_puo;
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

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
        // DEV2 uses even channels only.
        tmpUnit_u32 += 2;
#else
        tmpUnit_u32++;
#endif
    }
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL)
    while (tmpUnit_u32 < (uint32)ADC_RB_HW_UNIT_ENTRIES);
#else
    while (tmpUnit_u32 < (uint32)ADC_RB_HW_UNIT_BKG);
#endif
#endif

    // Finally set the addresses for the DMA transmission blocks.
    // The outer loop is for counting the rows
    for (index_u16 = 0; index_u16 < ADC_CFG_EMUX_MAX_CHANNELS; index_u16++)
    {
        // The offset of the first used column.
        uint32 tcdOffset_u32 = RBA_ADCJDP_TCD_ENTRY_OFFSET;

        // The inner loop is for counting the columns
        for (muxChannelEntry_u8 = 0; muxChannelEntry_u8 < groupConfig_pcst->extMuxConfig_pcst->unitChannelNumber_u16; muxChannelEntry_u8++)
        {
            // Consider the gray code order of the control lines for result transfer.
            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast required for correct DMA source buffer access. */
            rba_AdcJdp_EmuxControlTcd_ast[index_u16][tcdOffset_u32].DADDR = (uint32)(   rba_AdcJdp_valuePtr_apuo[muxChannelEntry_u8]
                                                                                      + rba_AdcJdp_EmuxChannelGray_acu8[index_u16]);
            tcdOffset_u32++;
        }
    }
}

//- End of Code ---------------------------------------------------------------

#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) }

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) }

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
