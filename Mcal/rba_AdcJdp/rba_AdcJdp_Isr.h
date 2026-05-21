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

#ifndef RBA_ADCJDP_ISR_H
#define RBA_ADCJDP_ISR_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_AdcJdp.h"

//- Macros --------------------------------------------------------------------

// Must be STD_ON if chip temperature should be measured.
// Note that this feature is not allowed in conjunction with workaround ADC_CFG_RESULT_DMA_TRANSFER == STD_ON!
#define RBA_ADCJDP_PRV_MEASURE_CHIPTEMP         STD_OFF

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

// Distinguish between the interrupt souces.
typedef enum
{
    RBA_ADCJDP_INT_HW,
    RBA_ADCJDP_INT_SW
} rba_AdcJdp_IntSource_ten;

//- Declarations --------------------------------------------------------------

#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
// The external MUXes may be connected to any of the inputs. The results will be mapped to register area in
// ascending order without gaps. The entries in this map are set according to MUX offset.
extern volatile uint32* rba_AdcJdp_muxResultRegisterMap_pvu32[ADC_CFG_EMUX_MAX_UNITS];
#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"


#define ADC_START_SECTION_CODE_FAST
#include "Adc_MemMap.h"

void rba_AdcJdp_ConversionCompleteIsr_UnitB(void);

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

void rba_AdcJdp_ConversionCompleteIsr_Unit0_12Bit(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit1_12Bit(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit2_12Bit(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit3_12Bit(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit0_10Bit(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit1_10Bit(void);

#else

void rba_AdcJdp_ConversionCompleteIsr_Unit0(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit1(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit2(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit3(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit4(void);
#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV3_ALL)
void rba_AdcJdp_ConversionCompleteIsr_Unit5(void);
#endif
void rba_AdcJdp_ConversionCompleteIsr_Unit6(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit7(void);

#if (RBA_REG_SARADC_NUM_UNIT > 8)

void rba_AdcJdp_ConversionCompleteIsr_Unit8(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit9(void);
void rba_AdcJdp_ConversionCompleteIsr_Unit10(void);

#endif // (RBA_REG_SARADC_NUM_UNIT > 8)
#endif // (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)

#define ADC_STOP_SECTION_CODE_FAST
#include "Adc_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#endif // RBA_ADCJDP_ISR_H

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
