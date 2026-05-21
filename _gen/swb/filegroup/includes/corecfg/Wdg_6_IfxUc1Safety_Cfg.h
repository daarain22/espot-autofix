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

#ifndef WDG_6_IFXUC1SAFETY_CFG_H
#define WDG_6_IFXUC1SAFETY_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Defines
//---------------------------------------------------------------------------------------------------------------------

// Name of the file containing the memory mapping for this module

// Enables/disables the development error detection functionality
#define WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT STD_ON

// Compile switch to allow/forbid disabling the watchdog driver during runtime
#define WDG_6_IFXUC1SAFETY_CFG_DISABLE_ALLOW STD_OFF

// Index of the WDG driver
#define WDG_6_IFXUC1SAFETY_CFG_ID 3

// Initial timeout of the Wdg Driver in milliseconds
#define WDG_6_IFXUC1SAFETY_CFG_INIT_TIMEOUT ((uint16)500)

// Max timeout of the Wdg Driver in milliseconds
#define WDG_6_IFXUC1SAFETY_CFG_MAX_TIMEOUT ((uint16)10700)

// Execution area of the Wdg Driver
#define WDG_6_IFXUC1SAFETY_CFG_RUN_AREA ROM

// ISR Name of the Wdg Driver
#define WDG_6_IFXUC1SAFETY_CFG_ISR Wdg_6_IfxUc1SafetyIsr

// Enables/disables the version info API
#define WDG_6_IFXUC1SAFETY_CFG_VERSION_INFO_API STD_ON

// Published Information
#define WDG_6_IFXUC1SAFETY_TRIGGER_MODE WDG_TOGGLE

// Enables/disables the Mx17 legacy Interface
#define WDG_6_IFXUC1SAFETY_MEDC17_API STD_ON

// Enables/disables the Mx17 legacy Servicing
#define WDG_6_IFXUC1SAFETY_LEGACY_SERVICE STD_ON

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
