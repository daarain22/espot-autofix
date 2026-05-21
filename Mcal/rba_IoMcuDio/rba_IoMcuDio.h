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

#ifndef RBA_IOMCUDIO_H
#define RBA_IOMCUDIO_H

// Module IDs
#define RBA_IOMCUDIO_VENDOR_ID   (6)
#define RBA_IOMCUDIO_MODULE_ID   (255)
#define RBA_IOMCUDIO_INSTANCE_ID (0)

// Autosar versions
#define RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOMCUDIO_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOMCUDIO_SW_MAJOR_VERSION (3)
#define RBA_IOMCUDIO_SW_MINOR_VERSION (22)
#define RBA_IOMCUDIO_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuDio_Cfg.h"

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Service IDs
#define RBA_IOMCUDIO_SERVICE_ID_GET_VERSION_INFO 0x01 // Service ID of the rba_IoMcuDio_GetVersionInfo API
#define RBA_IOMCUDIO_SERVICE_ID_GET              0x03 // Service ID of the rba_IoMcuDio_Get API
#define RBA_IOMCUDIO_SERVICE_ID_SET              0x04 // Service ID of the rba_IoMcuDio_Set API
#define RBA_IOMCUDIO_SERVICE_ID_SWITCH_OFF       0x05 // Service ID of the rba_IoMcuDio_SwitchOff API
#define RBA_IOMCUDIO_SERVICE_ID_SET_DIR          0x06 // Service ID of the rba_IoMcuDio_SetDir API

#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
#define RBA_IOMCUDIO_E_FUNC_SWITCH_OFF_CALL 0x01 // Function error: Switch off function was called (this should never happen, because it is just a dummy)
#define RBA_IOMCUDIO_E_PARAM_SIGNAL         0x02 // Parameter error: invalid signal index
#define RBA_IOMCUDIO_E_PARAM_DIRECTION      0x03 // Parameter error: invalid direction value
#define RBA_IOMCUDIO_E_PARAM_RANGE          0x04 // Parameter error: invalid parameter range
#define RBA_IOMCUDIO_E_PARAM_NULL           0x05 // Parameter error: NULL pointer
#define RBA_IOMCUDIO_E_PORT_PIN_ID_UNKNOWN  0x06 // Internal error: the Port pin ID for this Dio channel is unknown
#endif

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CONST_UNSPECIFIED
#include "rba_IoMcuDio_Cfg_MemMap.h"

// Structure containing all interface functions for Dio MCAL access
extern const rba_IoSigDio_DeviceInterface_tst rba_IoMcuDio_DeviceInterface_cst;

#define  RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_UNSPECIFIED
#include "rba_IoMcuDio_Cfg_MemMap.h"

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

#if (RBA_IOMCUDIO_CFG_VERSION_INFO_API == STD_ON)
// Returns the version information of this module
extern void rba_IoMcuDio_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

// Returns the state of the specified digital input
extern Std_ReturnType rba_IoMcuDio_Get(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                      rba_IoSigDio_stSignal_ten  *stSignal_pen);

// Sets the state of the specified digital output
extern Std_ReturnType rba_IoMcuDio_Set(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                       rba_IoSigDio_stSignal_ten  stSignal_en);

// Brings the specified digital output into a safe state
extern Std_ReturnType rba_IoMcuDio_SwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16);

// Set the direction of the specified digital signal
extern Std_ReturnType rba_IoMcuDio_SetDir(rba_IoSigDio_idSignal_tu16   idSignal_u16,
                                          rba_IoSigDio_stDirection_ten stDirection_en);

#define  RBA_IOMCUDIO_STOP_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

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
