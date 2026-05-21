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

#ifndef RBA_ADCDSIFX_TYPES_H
#define RBA_ADCDSIFX_TYPES_H


//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_Reg.h"
#include RBA_REG_DSADC_H

//- Macros --------------------------------------------------------------------

// Use human readable names instead of abbreviations from register definition.
#define RBA_ADCDSIFX_NUM_UNITS                      RBA_REG_DSADC_NUM_UNIT

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

//! \brief The HW unit type of the ADCDS.
typedef enum
{
    RBA_ADCDS_HW_UNIT_0,
    RBA_ADCDS_HW_UNIT_1,

#if (RBA_ADCDSIFX_NUM_UNITS > 2)

    RBA_ADCDS_HW_UNIT_2,

#if (RBA_ADCDSIFX_NUM_UNITS > 3)

    RBA_ADCDS_HW_UNIT_3,
    RBA_ADCDS_HW_UNIT_4,
    RBA_ADCDS_HW_UNIT_5,

#if (RBA_ADCDSIFX_NUM_UNITS > 6)

    RBA_ADCDS_HW_UNIT_6,
    RBA_ADCDS_HW_UNIT_7,
    RBA_ADCDS_HW_UNIT_8,
    RBA_ADCDS_HW_UNIT_9,

#endif
#endif
#endif

    RBA_ADCDS_HW_UNIT_MAX

} rba_AdcDs_HwUnitType;


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#endif // RBA_ADCDSIFX_TYPES_H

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
