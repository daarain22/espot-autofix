/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef PORT_TYPES_H_
#define PORT_TYPES_H_

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/* Include Controller Family specifics */
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "Port_IfxUc1.h"
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "Port_JdpUc1.h"
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Types
 *-------------------------------------------------------------------------------------------------------------------*/

/* Type for identifying a single pin */
// ToDo: Could be a Machine Type specific typedef. I.e uint8 for low end controllers
typedef uint16 Port_PinType;                                    // Naming according to AUTOSAR convention

/* Type that reflects the possible pin directions */
typedef enum
{
    PORT_PIN_IN,        //!< Pin is Input
    PORT_PIN_OUT        //!< Pin is Output
} Port_PinDirectionType;                                        // Naming according to AUTOSAR convention

/* Type that reflects the possible PES state */
typedef enum
{
    PORT_PES_ENABLE,    //!< Port Emergency Stop is enabled (SMC bit = 0)
    PORT_PES_DISABLE    //!< Port Emergency Stop is disabled (SMC bit = 1)
} Port_PES_ten;

/* Type that reflects the mode of a pin */
typedef uint8 Port_PinModeType;                                 // Naming according to AUTOSAR convention

/* Type restricts maximum port number to 255 */
typedef uint8 Port_PortIndex_tuo;

#endif
/* #endif PORT_TYPES_H_ */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
