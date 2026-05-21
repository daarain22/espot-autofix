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

#ifndef RBA_ADCIFX_ISR_H
#define RBA_ADCIFX_ISR_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_AdcIfx.h"

//- Macros --------------------------------------------------------------------


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Declarations --------------------------------------------------------------

#define ADC_START_SECTION_CODE_FAST
#include "Adc_MemMap.h"

void rba_AdcIfx_ConversionCompleteISR_Background(void);
void rba_AdcIfx_ConversionCompleteISR_Unit0_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit0_SR1(void);
void rba_AdcIfx_ConversionCompleteISR_Unit1_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit1_SR1(void);
void rba_AdcIfx_ConversionCompleteISR_Unit2_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit2_SR1(void);

#if (RBA_ADCIFX_NUM_UNITS > 3)

void rba_AdcIfx_ConversionCompleteISR_Unit3_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit3_SR1(void);

#if (RBA_ADCIFX_NUM_UNITS > 4)

void rba_AdcIfx_ConversionCompleteISR_Unit4_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit4_SR1(void);
void rba_AdcIfx_ConversionCompleteISR_Unit5_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit5_SR1(void);
void rba_AdcIfx_ConversionCompleteISR_Unit6_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit6_SR1(void);
void rba_AdcIfx_ConversionCompleteISR_Unit7_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit7_SR1(void);

#if (RBA_ADCIFX_NUM_UNITS > 8)

void rba_AdcIfx_ConversionCompleteISR_Unit8_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit8_SR1(void);

void rba_AdcIfx_ConversionCompleteISR_Unit9_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit9_SR1(void);

void rba_AdcIfx_ConversionCompleteISR_Unit10_SR0(void);
void rba_AdcIfx_ConversionCompleteISR_Unit10_SR1(void);

#endif
#endif
#endif

#define ADC_STOP_SECTION_CODE_FAST
#include "Adc_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#endif // RBA_ADCIFX_ISR_H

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
