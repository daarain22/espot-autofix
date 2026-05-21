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

#ifndef DIO_H
#define DIO_H

/* Vendor and module identification */
#define DIO_VENDOR_ID                       (6)
#define DIO_MODULE_ID                       (120)
#define DIO_INSTANCE_ID                     (0)

/* Autosar version information */
#define DIO_AR_RELEASE_MAJOR_VERSION        (4)
#define DIO_AR_RELEASE_MINOR_VERSION        (0)
#define DIO_AR_RELEASE_REVISION_VERSION     (2)

/* Module version information */
#define DIO_SW_MAJOR_VERSION                (4)
#define DIO_SW_MINOR_VERSION                (22)
#define DIO_SW_PATCH_VERSION                (0)

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Std_Types.h"
#   if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != DIO_AR_RELEASE_MAJOR_VERSION))
#   error "AUTOSAR major version undefined or mismatched"
#endif
#   if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != DIO_AR_RELEASE_MINOR_VERSION))
#   error "AUTOSAR minor version undefined or mismatched"
#endif

#define DIO_MEMMAP_H                        "Dio_Cfg_MemMap.h"

#include "Dio_Types.h"
#include "Dio_Cfg.h"

#if (defined(DIO_MEDC17_LEGACY_HEADER) && (DIO_MEDC17_LEGACY_HEADER == STD_ON))
#   include "rba_IoSigIfAdapt_Dio.h"
#   include "rba_IoDiagAdapt_Dio.h"
#endif

/* MISRA RULE 19.15 VIOLATION: Include file code is not protected against repeated inclusion. Seems to be a parser problem in QAC */
#if (defined(DIO_DEV_ERROR_DETECT) && (DIO_DEV_ERROR_DETECT == STD_ON))

/* Service IDs */
#define DIO_SERVICE_ID_READ_CHANNEL         0x00
#define DIO_SERVICE_ID_WRITE_CHANNEL        0x01
#define DIO_SERVICE_ID_READ_PORT            0x02
#define DIO_SERVICE_ID_INIT                 0x10
#define DIO_SERVICE_ID_GET_VERSION_INFO     0x12

/* Bosch specific */
#define DIO_SERVICE_ID_GET_PIN_POS          0x80

/* Error codes reported to Det */
#define DIO_E_PARAM_INVALID_CHANNEL_ID      0x0A
#define DIO_E_PARAM_CONFIG                  0x10
#define DIO_E_PARAM_INVALID_PORT_ID         0x14
#define DIO_E_PARAM_POINTER                 0x20

/* Bosch specific */
#define DIO_E_PARAM_INVALID_PINPOS_ID       0x80

/* DIO_DEV_ERROR_DETECT */
#endif


#define  DIO_START_SEC_CODE
#include DIO_MEMMAP_H

#if (defined(DIO_VERSION_INFO_API) && (DIO_VERSION_INFO_API == STD_ON))
extern void                 Dio_GetVersionInfo  (Std_VersionInfoType *VersionInfo);
#endif

#if (defined(DIO_NUMBER_OF_SIGNALS) && (DIO_NUMBER_OF_SIGNALS > 0))
Std_ReturnType              Dio_Rb_MoInitCheck  (const Dio_ConfigType* ConfigPtr);
extern void                 Dio_Init            (const Dio_ConfigType* ConfigPtr);
extern Dio_LevelType        Dio_ReadChannel     (Dio_ChannelType ChannelId);
extern void                 Dio_WriteChannel    (Dio_ChannelType ChannelId, Dio_LevelType Level);
#endif

#if (defined(DIO_NUMBER_OF_PINPOS) && (DIO_NUMBER_OF_PINPOS > 0))
extern Std_ReturnType       Dio_Rb_GetPinPos    (uint8 PinPosId_u8, uint8* PinPos_pu8);
#endif

#if (defined(DIO_NUMBER_OF_PORTNAMES) && (DIO_NUMBER_OF_PORTNAMES > 0))
extern Dio_PortLevelType    Dio_ReadPort        (Dio_PortType PortId);
#endif

#define  DIO_STOP_SEC_CODE
#include DIO_MEMMAP_H

/* DIO_H */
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

