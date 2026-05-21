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

#ifndef RBA_ADCJDP_EXTERNALMUX_H
#define RBA_ADCJDP_EXTERNALMUX_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) // {

#include "Adc.h"

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) // {

#include RBA_REG_SARADC_H
#include "rba_Dma.h"

//- Macros --------------------------------------------------------------------

#define RBA_ADCJDP_DMA_TCD_TSIZE_8      0uL     // Transfer size: 8-bit
#define RBA_ADCJDP_DMA_TCD_TSIZE_16     1uL     // Transfer size: 16-bit
#define RBA_ADCJDP_DMA_TCD_TSIZE_32     2uL     // Transfer size: 32-bit

// The TCD table dimensions and element positions.
#define RBA_ADCJDP_TCDTAB_ROWS          (uint32)ADC_CFG_EMUX_MAX_CHANNELS
#define RBA_ADCJDP_TCDTAB_COLS          (uint32)(ADC_CFG_EMUX_MAX_UNITS + 2u)
#define RBA_ADCJDP_TCDTAB_PORT_POS      8uL
#define RBA_ADCJDP_TCDTAB_START_POS     9uL

// Set transfer attributes:
// - Source/Destination: 8-bit, fix
#define RBA_ADCJDP_PORT_DMA_ATTR        ((uint16)(   (RBA_ADCJDP_DMA_TCD_TSIZE_8 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS) \
                                                   | (RBA_ADCJDP_DMA_TCD_TSIZE_8 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)))
// - Source/Destination: 16-bit, fix
#define RBA_ADCJDP_VALUE_DMA_ATTR       ((uint16)(   (RBA_ADCJDP_DMA_TCD_TSIZE_16 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS) \
                                                   | (RBA_ADCJDP_DMA_TCD_TSIZE_16 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)))
// - Source/Destination: 32-bit, fix
#define RBA_ADCJDP_REGISTER_ATTR        ((uint16)(   (RBA_ADCJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS) \
                                                   | (RBA_ADCJDP_DMA_TCD_TSIZE_32 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)))

// Set transfer control:
// SG_MODE: scatter/gather mode
#define RBA_ADCJDP_SG_MODE_CSR          ((uint16)(1uL << RBA_REG_DMA_TCDx_CSR_ESG_POS))

// Set transfer control:
// ASG_MODE: scatter/gather mode with automatic start
#define RBA_ADCJDP_ASG_MODE_CSR         ((uint16)(   (1uL << RBA_REG_DMA_TCDx_CSR_ESG_POS) \
                                                   | (1uL << RBA_REG_DMA_TCDx_CSR_START_POS)))

// DMA transfer for conversion results
#define RBA_ADCJDP_EMUX_DATA_COPY(row, column) \
    { \
        0,                                                  /* SADDR --> The result register will be filled during module initialization! */ \
        RBA_ADCJDP_VALUE_DMA_ATTR,                          /* ATTR */ \
        0,                                                  /* SOFF */ \
        sizeof(uint16),                                     /* NBYTES_MLX */ \
        0,                                                  /* SLAST */ \
        (uint32)&rba_AdcJdp_dummyDestination_u16,           /* DADDR --> The destination will be filled during module initialization! */ \
        1,                                                  /* CITER_ELINKX */ \
        0,                                                  /* DOFF */ \
        (uint32)&rba_AdcJdp_EmuxControlTcd_ast[row][(column)+1], /* DLASTSGA */ \
        1,                                                  /* BITER_ELINKX */ \
        RBA_ADCJDP_ASG_MODE_CSR,                            /* CSR --> The first triggered conversion in row must be non-automatic! */ \
    }

// DMA transfer for Port output
#define RBA_ADCJDP_EMUX_PORT_OUTPUT(row, gpdo_offset) \
    { \
        (uint32)&rba_AdcJdp_EmuxPortOutputGray_acu8[row],   /* SADDR */ \
        RBA_ADCJDP_PORT_DMA_ATTR,                           /* ATTR */ \
        0,                                                  /* SOFF */ \
        sizeof(uint8),                                      /* NBYTES_MLX */ \
        0,                                                  /* SLAST */ \
        (uint32)&SIUL2_PD.GPDO[gpdo_offset],                /* DADDR */ \
        1,                                                  /* CITER_ELINKX */ \
        0,                                                  /* DOFF */ \
        (uint32)&rba_AdcJdp_EmuxControlTcd_ast[row][RBA_ADCJDP_TCDTAB_START_POS], /* DLASTSGA */ \
        1,                                                  /* BITER_ELINKX */ \
        RBA_ADCJDP_ASG_MODE_CSR,                            /* CSR */ \
    }

// DMA transfer for start of next EMUX channel
#define RBA_ADCJDP_START_NORMAL_CONVERSION(row) \
    { \
        (uint32)&rba_AdcJdp_nstart_u32,                     /* SADDR */ \
        RBA_ADCJDP_REGISTER_ATTR,                           /* ATTR */ \
        0,                                                  /* SOFF */ \
        sizeof(uint32),                                     /* NBYTES_MLX */ \
        0,                                                  /* SLAST */ \
        (uint32)&SARADC_B.MCR,                              /* DADDR */ \
        1,                                                  /* CITER_ELINKX */ \
        0,                                                  /* DOFF */ \
        (uint32)&rba_AdcJdp_EmuxControlTcd_ast[((row) >= 7) ? 0 : ((row)+1)][0], /* DLASTSGA --> MUX link will be filled during module initialization! */ \
        1,                                                  /* BITER_ELINKX */ \
        RBA_ADCJDP_ASG_MODE_CSR,                            /* CSR */ \
    }

// DMA transfer for start of channels without external MUX
#define RBA_ADCJDP_START_INJECTED_CONVERSION() \
    { \
        (uint32)&rba_AdcJdp_jstart_u32,                     /* SADDR */ \
        RBA_ADCJDP_REGISTER_ATTR,                           /* ATTR */ \
        0,                                                  /* SOFF */ \
        sizeof(uint32),                                     /* NBYTES_MLX */ \
        0,                                                  /* SLAST */ \
        (uint32)&SARADC_B.MCR,                              /* DADDR */ \
        1,                                                  /* CITER_ELINKX */ \
        0,                                                  /* DOFF */ \
        (uint32)&rba_AdcJdp_EmuxControlTcd_ast[0][0],       /* DLASTSGA --> MUX link will be filled during module initialization! */ \
        1,                                                  /* BITER_ELINKX */ \
        RBA_ADCJDP_ASG_MODE_CSR,                            /* CSR */ \
    }

//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#define ADC_START_SECTION_CONST_8
#include "Adc_MemMap.h"
// Write this code in consecutive order to the ports belonging to EMUX_ADDR_x to implement gray coding.
extern const uint8 rba_AdcJdp_EmuxPortOutputGray_acu8[RBA_ADCJDP_TCDTAB_ROWS];
#define ADC_STOP_SECTION_CONST_8
#include "Adc_MemMap.h"


//- Functions -----------------------------------------------------------------

// The startup initialization of the TCD section.
extern void rba_AdcJdp_Prv_InitEmuxControlTcd(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
// Set the start point of the MUX transmission to the used DMA.
extern void rba_AdcJdp_Prv_SetMuxStartPoint(const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst, uint8 dmaUnit_u8, uint8 dmaChannel_u8);
// Write transfer destination addresses to DMA control blocks.
extern void rba_AdcJdp_Prv_SetMuxBufferAddresses(Adc_GroupType Group);



#endif // (ADC_CFG_EMUX_WA_ACTIVE == STD_ON) {

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) {

#endif // RBA_ADCJDP_EXTERNALMUX_H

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

