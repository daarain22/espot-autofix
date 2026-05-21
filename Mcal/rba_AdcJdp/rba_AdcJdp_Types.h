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

#ifndef RBA_ADCJDP_TYPES_H
#define RBA_ADCJDP_TYPES_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_Reg.h"
#include RBA_REG_SARADC_H

//- Macros --------------------------------------------------------------------

// NOTE
// This is for debugging purpose only. The JDP device 4 has some trouble with
// Adc which performs EOC interrupt without real conversion.
// This always must be STD_OFF for delivery.
#define RBA_ADCJDP_TEST_ISR_CALL_RATE       STD_OFF         // Must be STD_OFF for delivery!

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
    // Use fix array for both single channels and background.
#define RBA_ADCJDP_MAX_CHANNELS             96              // Number of available ADC channels in the device.
#endif

//- Typedefs ------------------------------------------------------------------

//! \brief The hardware ID's of available ADC hardware units.
//! Different JDP derivatives may have different number of hardware units.
/* MISRA RULE 9.3 VIOLATION: Special definition of invalid unit is required for this type to get safer code. */
typedef enum
{
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
    //
    // Use correct channel offset for DEV2 (including the Background) for easier handling.
    // (Note: This ensures that register offset calculations will work without changes.)
    ADC_RB_HW_UNIT0,
    ADC_RB_HW_UNIT1_NOT_AVAILABLE,
    ADC_RB_HW_UNIT2,
    ADC_RB_HW_UNIT3_NOT_AVAILABLE,
    ADC_RB_HW_UNIT4,
    ADC_RB_HW_UNIT5_NOT_AVAILABLE,
    ADC_RB_HW_UNIT6,
    ADC_RB_HW_UNIT7_NOT_AVAILABLE,
    //
    ADC_RB_HW_UNIT_BKG,
    //
#else
    // Dev3, Dev4                   Dev3+
    //////////////////////////////////////////////////////////////////////
    ADC_RB_HW_UNIT0,
                                    ADC_RB_12B_UNIT0 = ADC_RB_HW_UNIT0,
    ADC_RB_HW_UNIT1,
                                    ADC_RB_12B_UNIT1 = ADC_RB_HW_UNIT1,
    ADC_RB_HW_UNIT2,
                                    ADC_RB_12B_UNIT2 = ADC_RB_HW_UNIT2,
    ADC_RB_HW_UNIT3,
                                    ADC_RB_12B_UNIT3 = ADC_RB_HW_UNIT3,
    ADC_RB_HW_UNIT4,
                                    ADC_RB_10B_UNIT0 = ADC_RB_HW_UNIT4,
    //
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
    //
    // Use the closest approximation to Dev3.
    ADC_RB_HW_UNIT5,
                                    ADC_RB_10B_UNIT1 = ADC_RB_HW_UNIT5,
    ADC_RB_HW_UNIT_BKG,
                                    ADC_RB_12B_UNIT_BKG = ADC_RB_HW_UNIT_BKG,
    //
#elif (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV3_ALL)
    //
    // There is no real HW unit, so let it point outside unit area.
    ADC_RB_HW_UNIT_BKG,
    ADC_RB_HW_UNIT6,
    ADC_RB_HW_UNIT7,
    //
#else
    //
    ADC_RB_HW_UNIT5,
    ADC_RB_HW_UNIT6,
    ADC_RB_HW_UNIT7,
    ADC_RB_HW_UNIT8,
    ADC_RB_HW_UNIT9,
    ADC_RB_HW_UNIT10,
    //
    ADC_RB_HW_UNIT_BKG,
    //
#endif
#endif
    //
    // The number of all existing hardware units.
    ADC_RB_HW_UNIT_ENTRIES,
    //
    // The null device is out of scope of real existing hardware units.
    ADC_RB_HW_UNIT_NULL,
    //
    // This is used for invalid entries in signal reference list.
    ADC_RB_HW_INVALID_UNIT = 255
    //
} Adc_Rb_HwUnitType;

//! \brief The hardware ID's of used channel groups inside one hardware unit.
//! JDP can handle 2 source event requests (indicates that group or background
//! conversion has been finished), so this number is limited by interrupt capability.
typedef enum
{
    ADC_RB_HW_CHANNELGROUP0,
    ADC_RB_HW_CHANNELGROUP1,
    ADC_RB_HW_CHANNELGROUP_ENTRIES
} Adc_Rb_HwChannelGroupType;

//! \brief The ports which can be used for the external MUX.
//! Not really needed for JDP, only one MUX output available!
//! Only used for compatibility with IFX configuration.
typedef enum
{
    ADC_PRV_EMUX0_P0,           // EMUX0..2 connected to pins 7/8/9 (BGA292 E1/F2/F1).
    ADC_PRV_EMUX0_P1,           // EMUX0..2 connected to LQFP pins 17/18/19 (BGA292 J4/K1/K4).
    ADC_PRV_EMUX0_P2,           // EMUX0..2 connected to LQFP pins 73/72/71 (BGA292 Y11/W11/Y10).
    ADC_PRV_EMUX_NO_PORT        // none of the predefined configurations is used
} Adc_Cfg_ExtMuxPortType;


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#endif // RBA_ADCJDP_TYPES_H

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

