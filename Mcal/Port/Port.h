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

#ifndef PORT_H
#define PORT_H

/* Vendor and module identification */
#define PORT_VENDOR_ID   (6)
#define PORT_MODULE_ID   (124)
#define PORT_INSTANCE_ID (0)

/* Autosar version information */
#define PORT_AR_RELEASE_MAJOR_VERSION    (4)
#define PORT_AR_RELEASE_MINOR_VERSION    (0)
#define PORT_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define PORT_SW_MAJOR_VERSION (4)
#define PORT_SW_MINOR_VERSION (22)
#define PORT_SW_PATCH_VERSION (0)


/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Port_Types.h"
#include "Port_Cfg.h"
#include "Port_Conf.h"


/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#if (PORT_DEV_ERROR_DETECT == STD_ON)

/* Service IDs */
#define PORT_SERVICE_ID_INIT                    0x00
#define PORT_SERVICE_ID_SET_PIN_DIRECTION       0x01
#define PORT_SERVICE_ID_REFRESH_PORT_DIRECTION  0x02
#define PORT_SERVICE_ID_GET_VERSION_INFO        0x03
#define PORT_SERVICE_ID_SET_PIN_MODE            0x04
#define PORT_SERVICE_ID_GET_PIN_MODE            0x05
#define PORT_SERVICE_ID_RESET_PIN_MODE          0x06

/* Error codes reported to Det */
#define PORT_E_PARAM_PIN                        0x0A  //!< (10) An incorrect Pin ID was used
#define PORT_E_DIRECTION_UNCHANGEABLE           0x0B  //!< (11) Port_SetPinDirection() API called for a pin which is not configured as PortPinDirectionChangeable
#define PORT_E_DIRECTION_WRONG                  0x0C  //!< (12) Output Mode API called while direction is Input
#define PORT_E_PARAM_CONFIG                     0x0D  //!< (13) Incorrect configuration
#define PORT_E_PARAM_INVALID_MODE               0x0E  //!< (14) An invalid mode was used
#define PORT_E_MODE_UNCHANGEABLE                0x0F  //!< (15) The mode of a pin can not be changed
#define PORT_E_UNINIT                           0x10  //!< (16) The Port driver is not yet initialised
#define PORT_E_PROTECTION                       0x11  //!< (17) An internal, protection related error happened
#define PORT_E_PARAM_POINTER                    0x12  //!< (18) Null pointer given for Version Information in Port_GetVersionInfo(Std_VersionInfoType* VersionInfo)

#endif

#ifndef PORT_PARAM_UNUSED
#define PORT_PARAM_UNUSED(param) ((void)(param))
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Variables
 *-------------------------------------------------------------------------------------------------------------------*/

#ifdef PORT_DEBUG
extern uint8_least                  Port_Prv_Debug_PortIdx_qu8;
extern uint32                       Port_Prv_Debug_PortAdr_u32;
extern uint8                        Port_Prv_Debug_Trigger_u8;
extern uint8                        Port_Prv_Debug_serviceId_u8;
extern Port_PinType                 Port_Prv_Debug_pinId_uo;
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

#if (PORT_VERSION_INFO_API == STD_ON)
extern void Port_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
extern void Port_SetPinDirection(Port_PinType pinId_uo, Port_PinDirectionType dir_en);
#endif

#if (PORT_SET_PIN_MODE_API == STD_ON)
extern void Port_SetPinMode(Port_PinType pinId_uo, Port_PinModeType pinMode_u8);
#endif

#if (PORT_REFRESH_PORT_DIRECTION_API == STD_ON)
extern void Port_RefreshPortDirection(void);
#endif

extern Std_ReturnType Port_Rb_GetPinMode(Port_PinType pinId_uo, Port_PinModeType* pinMode_Pu8);
extern Std_ReturnType Port_Rb_ResetPinMode(Port_PinType pinId_uo);
extern void Port_Rb_SetPES(Port_PES_ten state_en);
extern Std_ReturnType Port_Rb_SetPinPES(Port_PinType pinId_uo, Port_PES_ten state_en);
extern Std_ReturnType Port_Rb_GetPES(Port_PES_ten state_en);
extern Std_ReturnType Port_Rb_MoInitCheck(const Port_ConfigType* xPbCfg_pcen);

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  PORT_START_SEC_SLOW_CODE
#include "Port_Cfg_MemMap.h"

extern void Port_Init(const Port_ConfigType* xPbCfg_pcen);

#define  PORT_STOP_SEC_SLOW_CODE
#include "Port_Cfg_MemMap.h"

#endif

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
