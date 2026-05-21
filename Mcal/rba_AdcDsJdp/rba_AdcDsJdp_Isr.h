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

#ifndef RBA_ADCDSJDP_ISR_H
#define RBA_ADCDSJDP_ISR_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_AdcDsJdp.h"

//- Macros --------------------------------------------------------------------


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Declarations --------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"

void rba_AdcDsJdp_ConversionCompleteIsr_Unit0(void);

// Note: Unit1 is not available for K2 device (keep for test to have equal OS configuration).
void rba_AdcDsJdp_ConversionCompleteIsr_Unit1(void);

void rba_AdcDsJdp_ConversionCompleteIsr_Unit2(void);
void rba_AdcDsJdp_ConversionCompleteIsr_Unit3(void);

#if (RBA_ADCDSJDP_NUM_UNITS > 4)

void rba_AdcDsJdp_ConversionCompleteIsr_Unit4(void);
void rba_AdcDsJdp_ConversionCompleteIsr_Unit5(void);


#if (RBA_ADCDSJDP_NUM_UNITS > 6)

void rba_AdcDsJdp_ConversionCompleteIsr_Unit6(void);
void rba_AdcDsJdp_ConversionCompleteIsr_Unit7(void);
void rba_AdcDsJdp_ConversionCompleteIsr_Unit8(void);
void rba_AdcDsJdp_ConversionCompleteIsr_Unit9(void);

#endif
#endif

#define RBA_ADCDS_STOP_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#endif // RBA_ADCDSJDP_ISR_H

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
