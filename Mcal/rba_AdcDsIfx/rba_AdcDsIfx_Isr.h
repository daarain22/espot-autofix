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

#ifndef RBA_ADCDSIFX_ISR_H
#define RBA_ADCDSIFX_ISR_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_AdcDsIfx.h"

//- Macros --------------------------------------------------------------------


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Declarations --------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"

void rba_AdcDsIfx_ConversionCompleteISR_Unit0_SRM(void);
void rba_AdcDsIfx_ConversionCompleteISR_Unit1_SRM(void);

#if (RBA_ADCDSIFX_NUM_UNITS > 2)

void rba_AdcDsIfx_ConversionCompleteISR_Unit2_SRM(void);

#if (RBA_ADCDSIFX_NUM_UNITS > 3)

void rba_AdcDsIfx_ConversionCompleteISR_Unit3_SRM(void);
void rba_AdcDsIfx_ConversionCompleteISR_Unit4_SRM(void);
void rba_AdcDsIfx_ConversionCompleteISR_Unit5_SRM(void);

#if (RBA_ADCDSIFX_NUM_UNITS > 6)

void rba_AdcDsIfx_ConversionCompleteISR_Unit6_SRM(void);
void rba_AdcDsIfx_ConversionCompleteISR_Unit7_SRM(void);
void rba_AdcDsIfx_ConversionCompleteISR_Unit8_SRM(void);
void rba_AdcDsIfx_ConversionCompleteISR_Unit9_SRM(void);

#endif
#endif
#endif

#define RBA_ADCDS_STOP_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#endif // RBA_ADCDSIFX_ISR_H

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
