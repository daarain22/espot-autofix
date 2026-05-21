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

#ifndef RBA_ADCDSJDP_TYPES_H
#define RBA_ADCDSJDP_TYPES_H


//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_Reg.h"
#include RBA_REG_SDADC_H

//- Macros --------------------------------------------------------------------

// Use human readable names instead of abbreviations from register definition.
#define RBA_ADCDSJDP_NUM_UNITS                      RBA_REG_SDADC_NUM_UNIT

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

//! \brief The HW unit type of the ADCDS.
typedef enum
{
    RBA_ADCDS_HW_UNIT_0,

#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL)
    RBA_ADCDS_HW_UNIT_1,
#else
    // Unit1 is not available for K2 device. Use as placeholder so that the
    // enumeration numbers equals to the avalable hardware.
    RBA_ADCDS_HW_UNIT_1_NOT_AVAILABLE,
#endif

    RBA_ADCDS_HW_UNIT_2,
    RBA_ADCDS_HW_UNIT_3,

#if (RBA_ADCDSJDP_NUM_UNITS > 4)

    RBA_ADCDS_HW_UNIT_4,
    RBA_ADCDS_HW_UNIT_5,

#if (RBA_ADCDSJDP_NUM_UNITS > 6)

    RBA_ADCDS_HW_UNIT_6,
    RBA_ADCDS_HW_UNIT_7,
    RBA_ADCDS_HW_UNIT_8,
    RBA_ADCDS_HW_UNIT_9,

#endif
#endif

    RBA_ADCDS_HW_UNIT_MAX

} rba_AdcDs_HwUnitType;


// For cut1 devices:
// This is required for the gating workaround with DMA.
typedef struct
{
    // Linked channels requires unique move engine!!!
    uint8       dmaWA1_u8;       // DMA triggered from gating TOM (short name from DMA)
    uint8       dmaWA2_u8;       // triggered via link from dmaWA1_u8
    uint8       dmaWA3_u8;       // triggered via link from dmaWA2_u8
} rba_AdcDsJdp_DmaForGating_tst;


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#endif // RBA_ADCDSJDP_TYPES_H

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
