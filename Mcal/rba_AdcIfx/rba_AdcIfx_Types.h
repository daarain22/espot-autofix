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

#ifndef RBA_ADCIFX_TYPES_H
#define RBA_ADCIFX_TYPES_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_Reg.h"
#include RBA_REG_VADC_H

//- Macros --------------------------------------------------------------------

// NOTE
// This is for debugging purpose only!
#define RBA_ADCIFX_TEST_ISR_CALL_RATE           STD_OFF         // Must be STD_OFF for delivery!

//- Typedefs ------------------------------------------------------------------

//! \brief The hardware ID's of available ADC hardware units.
//! Different IFX derivatives may have different number of hardware units.
typedef enum
{
    ADC_RB_HW_UNIT0 = 0,
    ADC_RB_HW_UNIT1 = 1,
    ADC_RB_HW_UNIT2 = 2,

#if (RBA_REG_VADC_NUM_UNIT > 3)

    ADC_RB_HW_UNIT3 = 3,

#if (RBA_REG_VADC_NUM_UNIT > 4)

    ADC_RB_HW_UNIT4 = 4,
    ADC_RB_HW_UNIT5 = 5,
    ADC_RB_HW_UNIT6 = 6,
    ADC_RB_HW_UNIT7 = 7,

#if (RBA_REG_VADC_NUM_UNIT > 8)

    ADC_RB_HW_UNIT8 = 8,
    ADC_RB_HW_UNIT9 = 9,
    ADC_RB_HW_UNIT10 = 10,

#endif
#endif
#endif

    ADC_RB_HW_UNIT_ENTRIES = RBA_REG_VADC_NUM_UNIT,

    // There is no real HW unit, so let it point outside unit area.
    ADC_RB_HW_UNIT_BKG = 100,

    // This is used for invalid entries in signal reference list.
    ADC_RB_HW_INVALID_UNIT = 255

} Adc_Rb_HwUnitType;

//! \brief The hardware ID's of used channel groups inside one hardware unit.
//! IFX can handle 2 source event requests (indicates that group or background
//! conversion has been finished), so this number is limited by interrupt capability.
typedef enum
{
    ADC_RB_HW_CHANNELGROUP0,
    ADC_RB_HW_CHANNELGROUP1,
    ADC_RB_HW_CHANNELGROUP_ENTRIES
} Adc_Rb_HwChannelGroupType;

//! \brief The ports which can be used for the external MUX.
//! IFX can handle 2 different port stages for each external multiplexer.
typedef enum
{
    ADC_PRV_EMUX0_P0,           // P02.6/7/8
    ADC_PRV_EMUX0_P1,           // P33.3/2/1
    ADC_PRV_EMUX1_P0,           // P00.6/7/8
    ADC_PRV_EMUX1_P1,           // P33.6/5/4
    ADC_PRV_EMUX_NO_PORT        // none of the predefined configurations is used
} Adc_Cfg_ExtMuxPortType;


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#endif // RBA_ADCIFX_TYPES_H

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
