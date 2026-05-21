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

#ifndef DIO_TYPES_H_
#define DIO_TYPES_H_

#include "Mcu.h"

/*-------------------------------------------------------------------------------------------------------------------*
 * Types
 *-------------------------------------------------------------------------------------------------------------------*/

/* Type for Dio Signal config data */
typedef struct {
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    const uint8 PortId_u8;
    const uint8 PinNumber_uo;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    const uint16 PinNumber_uo;
#else
    #error "Machine family not supported"
#endif
} Dio_SignalConfig_tst;

/* Type for identifying Dio channels */
typedef uint16 Dio_ChannelType;

/* Type for Dio channel level information */
typedef uint8 Dio_LevelType;

/* Type for identifying Dio ports */
typedef uint8 Dio_PortType;

/* Type for Dio port level information */
/* If this type is changed have a look at Dio_Rb_GetPinPos.c, since the size of Dio_PortLevelType is used there */
/* check if Dio_Rb_GetPinPos is still working as expected */
typedef uint16 Dio_PortLevelType;

/* Type for Dio_Init configuration */
typedef struct {
    const Dio_SignalConfig_tst* SignalConfig_pcst;
    const uint8*                PortName_pcu8;
    const uint8*                PinPos_pcu8;
} Dio_ConfigType;

/* DIO_TYPES_H_ */
#endif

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
