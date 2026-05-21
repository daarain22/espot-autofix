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

#ifndef RBA_ADCIFX_EXTERNALMUX_H
#define RBA_ADCIFX_EXTERNALMUX_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) // {

#include "Adc.h"

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

#include RBA_REG_VADC_H
#include "rba_Dma.h"

//- Macros --------------------------------------------------------------------

// The TCD table dimensions and element positions.
#define RBA_ADCIFX_TCDTAB_ROWS              (uint32)ADC_CFG_EMUX_MAX_CHANNELS
#define RBA_ADCIFX_TCDTAB_COLS              (uint32)((uint32)ADC_CFG_EMUX_MAX_UNITS + 2u)
#define RBA_ADCIFX_TCDTAB_PORT_POS          8uL
#define RBA_ADCIFX_TCDTAB_START_POS         9uL

// The number of helper table entries (table is use to swaps the channels).
#define RBA_ADCIFX_CHANNEL_SWAP_TCD_ENTRIES     4uL

// Setings for request source mode
#define RBA_ADCIFX_START_MUX_CONVERSION     ((uint32)(   (1uL << RBA_REG_VADC_BRSMR_CLRPND_POS) \
                                                       | (1uL << RBA_REG_VADC_BRSMR_ENTR_POS) \
                                                       | (1uL << RBA_REG_VADC_BRSMR_ENGT_POS)))
#define RBA_ADCIFX_REPEAT_MUX_CONVERSION    ((uint32)(   (1uL << RBA_REG_VADC_BRSMR_LDEV_POS) \
                                                       | (1uL << RBA_REG_VADC_BRSMR_ENGT_POS)))
#define RBA_ADCIFX_CLEAR_PENDING_CHANNELS   ((uint32)(1uL << RBA_REG_VADC_BRSMR_CLRPND_POS))
#define RBA_ADCIFX_START_NONMUX_CONVERSION  ((uint32)(   (1uL << RBA_REG_VADC_BRSMR_LDEV_POS) \
                                                       | (1uL << RBA_REG_VADC_BRSMR_ENSI_POS) \
                                                       | (1uL << RBA_REG_VADC_BRSMR_ENGT_POS)))


// Set operation mode: Accumulated Linked List
#define RBA_ADCIFX_DMA_OP_MODE_SINGLE       ((uint32)(0xDuL << RBA_REG_DMA_ADICRx_SHCT_POS))     // ADICRz.SHCT = 1101B
#define RBA_ADCIFX_DMA_OP_MODE_BLOCK        ((uint32)(   (0xDuL << RBA_REG_DMA_ADICRx_SHCT_POS)  /* ADICRz.SHCT = 1101B */ \
                                                       | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)    /* increment DADR */ \
                                                       | (1uL << RBA_REG_DMA_ADICRx_INCS_POS)))  /* increment SADR */

// Set DMA transfer mode and transfer counter:
// - transfer 1 block with 1 move, 16/32 bit, channel mode single
#define RBA_ADCIFX_DMA_SINGLE_TRANSFER_16   (   (1uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)        /* 1u => 16 bit */ \
                                              | (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)      /* enable next HW trigger */ \
                                              | (1uL << RBA_REG_DMA_CHCFGRx_TREL_POS))       /* 1 transfer */
#define RBA_ADCIFX_DMA_SINGLE_TRANSFER_32   (   (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)        /* 2u => 32 bit */ \
                                              | (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)      /* enable next HW trigger */ \
                                              | (1uL << RBA_REG_DMA_CHCFGRx_TREL_POS))       /* 1 transfer */
#define RBA_ADCIFX_DMA_TRANSFER_32(x)       (   (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)        /* 2u => 32 bit */ \
                                              | (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)      /* enable next HW trigger */ \
                                              | (1uL << RBA_REG_DMA_CHCFGRx_RROAT_POS)       /* TCOUNT must reach 0 */ \
                                              | ((x) << RBA_REG_DMA_CHCFGRx_TREL_POS))       /* x transfers */

// Set transfer control:
// SG_MODE: scatter/gather mode waits for trigger
#define RBA_ADCIFX_SG_MODE_CHCSR            (0uL << RBA_REG_DMA_CHCSRx_SCH_POS)
// ASG_MODE: scatter/gather mode with automatic start
#define RBA_ADCIFX_ASG_MODE_CHCSR           (1uL << RBA_REG_DMA_CHCSRx_SCH_POS)


// DMA transfer for conversion results
#define RBA_ADCIFX_EMUX_DATA_COPY(row, column) \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        0,                                                  /* SADR --> The result register will be filled during module initialization! */ \
        (uint32)&rba_AdcIfx_dummyDestination_u16,           /* DADR --> The destination will be filled during module initialization! */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_16,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_EmuxControlTcd_ast[row][(column)+1], /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR ---> The first MUX channel must wait for finished conversion, do in initialization! */ \
    }

// DMA transfer for Port output (via GxEMUXCTR register)
#define RBA_ADCIFX_EMUX_PORT_OUTPUT(row) \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_EmuxControlValue_au32[((row) >= 7) ? 0 : ((row)+1)], /* SADR */ \
        0,                                                  /* DADR --> The destination will be filled during module initialization! */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_EmuxControlTcd_ast[row][RBA_ADCIFX_TCDTAB_START_POS], /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }

// DMA transfer for start of next EMUX channel
#define RBA_ADCIFX_CONVERT_NEXT_MUX_CHANNEL(row) \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_repeatMuxConversion_u32,        /* SADR */ \
        (uint32)&VADC.CMN.BRSMR,                            /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_EmuxControlTcd_ast[((row) >= 7) ? 0 : ((row)+1)][0], /* SHADR --> First item is filled during module initialization! */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }

// DMA block transfer for reload of non-MUX channels
#define RBA_ADCIFX_RELOAD_NONMUX_CHANNELS() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_nonMuxBRSSEL_au32,              /* SADR */ \
        (uint32)&VADC.CMN.BRSSEL,                           /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_BLOCK,                       /* ADICR */ \
        RBA_ADCIFX_DMA_TRANSFER_32((uint32)RBA_REG_VADC_NUM_REQST), /* CHCFGR */ \
        (uint32)&rba_AdcIfx_ChannelSwapTcd_ast[0],          /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }

// Enable/disable ISR before conversion of the remaining channels.
// Note: Next 2 macros are unused.
//       Enable/disable ISR before conversion is not required. If the conversion event of the
//       lowest MUX channel is handled by DMA, this channel remains pending always and suppresses ISR.
#define RBA_ADCIFX_ENABLE_ISR() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_nonMuxSRN_u32,                  /* SADR - variable is undefined, see comment above */ \
        (uint32)&SRC.VADCCG[0].SR0,                         /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_ChannelSwapTcd_ast[1],          /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }
#define RBA_ADCIFX_DISABLE_ISR() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_muxSRN_u32,                     /* SADR - variable is undefined, see comment above */ \
        (uint32)&SRC.VADCCG[0].SR0,                         /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_ChannelSwapTcd_ast[1],          /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }

// This action is required to clear the internal ADC state before the conversion of the remaining background channels
// will be started. Otherwise the load event will not work (if this action is not present) or the interrupt will come
// up immediately without conversion (if this action is merged with the following).
#define RBA_ADCIFX_REMOVE_PENDING_CHANNELS() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_clearPendingChannels_u32,       /* SADR */ \
        (uint32)&VADC.CMN.BRSMR,                            /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_ChannelSwapTcd_ast[1],          /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }

// DMA transfer for start of background channels without MUX
#define RBA_ADCIFX_CONVERT_NONMUX_CHANNELS() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_startNonMuxConversion_u32,      /* SADR */ \
        (uint32)&VADC.CMN.BRSMR,                            /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_ChannelSwapTcd_ast[2],          /* SHADR */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }

// DMA block transfer for reload of MUX channels
#define RBA_ADCIFX_RELOAD_MUX_CHANNELS() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_muxBRSSEL_au32,                 /* SADR */ \
        (uint32)&VADC.CMN.BRSSEL,                           /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_BLOCK,                       /* ADICR */ \
        RBA_ADCIFX_DMA_TRANSFER_32((uint32)RBA_REG_VADC_NUM_REQST), /* CHCFGR */ \
        (uint32)&rba_AdcIfx_ChannelSwapTcd_ast[3],          /* SHADR */ \
        RBA_ADCIFX_SG_MODE_CHCSR,                           /* CHCSR ---> Wait for ISR to continue. */ \
    }

// DMA transfer for start of next EMUX channel
#define RBA_ADCIFX_CONVERT_MUX_CHANNELS() \
    { \
        0,                                                  /* RDCRCR */ \
        0,                                                  /* SDCRCR*/ \
        (uint32)&rba_AdcIfx_startMuxConversion_u32,         /* SADR */ \
        (uint32)&VADC.CMN.BRSMR,                            /* DADR */ \
        RBA_ADCIFX_DMA_OP_MODE_SINGLE,                      /* ADICR */ \
        RBA_ADCIFX_DMA_SINGLE_TRANSFER_32,                  /* CHCFGR */ \
        (uint32)&rba_AdcIfx_EmuxControlTcd_ast[0][0],       /* SHADR --> First item is filled during module initialization! */ \
        RBA_ADCIFX_ASG_MODE_CHCSR,                          /* CHCSR */ \
    }


//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#define ADC_START_SECTION_CONST_8
#include "Adc_MemMap.h"
// Write this code in consecutive order to the ports belonging to EMUX_ADDR_x to implement gray coding.
extern const uint8 rba_AdcIfx_EmuxPortOutputGray_acu8[RBA_ADCIFX_TCDTAB_ROWS];
#define ADC_STOP_SECTION_CONST_8
#include "Adc_MemMap.h"

//#define ADC_START_SECTION_VAR_INIT_TCD
//#include "Adc_MemMap.h"
// This external declaration of this only static used structure is required to prevent MISRA warning which comes along
// with the forward declaration of the structure (interpreted as tentative definition instead of declaration).
ADC_TCD_SECTION_A32(extern rba_Reg_DMA_ChanRegs_tst, rba_AdcIfx_ChannelSwapTcd_ast[RBA_ADCIFX_CHANNEL_SWAP_TCD_ENTRIES]);
//#define ADC_STOP_SECTION_VAR_INIT_TCD
//#include "Adc_MemMap.h"

//- Functions -----------------------------------------------------------------

// The startup initialization of the TCD section.
extern void rba_AdcIfx_Prv_InitEmuxControlTcd(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
// Set the start point of the MUX transmission to the used DMA.
extern void rba_AdcIfx_Prv_SetMuxStartPoint(const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst, uint8 dmaUnit_u8, uint8 dmaChannel_u8);
// Write transfer destination addresses to DMA control blocks.
extern void rba_AdcIfx_Prv_SetMuxBufferAddresses(Adc_GroupType Group);



#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) {

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) {

#endif // RBA_ADCIFX_EXTERNALMUX_H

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

