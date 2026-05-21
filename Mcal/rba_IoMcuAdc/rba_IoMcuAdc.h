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

#ifndef RBA_IOMCUADC_H
#define RBA_IOMCUADC_H

// Module IDs
#define RBA_IOMCUADC_VENDOR_ID                   (6u)
#define RBA_IOMCUADC_MODULE_ID                   (255u)
#define RBA_IOMCUADC_INSTANCE_ID                 (0u)

// Autosar versions
#define RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION    (4u)
#define RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION    (0u)
#define RBA_IOMCUADC_AR_RELEASE_REVISION_VERSION (2u)

// Software versions
#define RBA_IOMCUADC_SW_MAJOR_VERSION            (4u)
#define RBA_IOMCUADC_SW_MINOR_VERSION            (22u)
#define RBA_IOMCUADC_SW_PATCH_VERSION            (0u)

// Constant values used
// RBA_IOMCUADC_OLD - For compatibility with IoSrv version lesser than or equal to BC : IoSrv / 5.5.0; 0
#define RBA_IOMCUADC_OLD                         (0u)
#define RBA_IOMCUADC_NEW                         (1u)

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigAdc.h"
#include "rba_IoMcuAdc_Types.h"
#if (!defined(RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION != RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuAdc_PBcfg.h"
#include "rba_IoMcuAdc_Inl.h"

#include "Adc.h"

//-------------------------------------------------------------------------------------------------------------------
// Macros
//-------------------------------------------------------------------------------------------------------------------
#define RBA_IOMCUADC_DUMMY_NOTUSED                       0u
#define RBA_IOMCUADC_DEFAULT_VALUE                       0xFFFFu

// Service IDs
#define RBA_IOMCUADC_SERVICE_ID_GET_VERSION_INFO         0x01u //Service ID of rba_IoMcuAdc_GetVersionInfo API
#define RBA_IOMCUADC_SERVICE_ID_INIT                     0x02u //Service ID of rba_IoMcuAdc_Init API
#define RBA_IOMCUADC_SERVICE_ID_SETUPRESULTBUFFER        0x03u //Service ID of rba_IoMcuAdc_SetResultBuffer API
#define RBA_IOMCUADC_SERVICE_ID_STARTGROUPCONVERSION     0x04u //Service ID of rba_IoMcuAdc_StartGroupConversion API
#define RBA_IOMCUADC_SERVICE_ID_STOPGROUPCONVERSION      0x05u //Service ID of rba_IoMcuAdc_StopGroupConversion API
#define RBA_IOMCUADC_SERVICE_ID_READGROUP                0x06u //Service ID of rba_IoMcuAdc_ReadGroup API
#define RBA_IOMCUADC_SERVICE_ID_ENABLEHARDWARETRIGGER    0x07u //Service ID of rba_IoMcuAdc_EnableHardwareTrigger API
#define RBA_IOMCUADC_SERVICE_ID_DISENABLEHARDWARETRIGGER 0x08u //Service ID of rba_IoMcuAdc_DisableHardwareTrigger API
#define RBA_IOMCUADC_SERVICE_ID_ENABLEGROUPNOTIFICATION  0x09u //Service ID of rba_IoMcuAdc_EnableGroupNotification API
#define RBA_IOMCUADC_SERVICE_ID_DISABLEGROUPNOTIFICATION 0x10u //Service ID of rba_IoMcuAdc_DiableGroupNotification API
#define RBA_IOMCUADC_SERVICE_ID_GETGROUPSTATUS           0x11u //Service ID of rba_IoMcuAdc_GetGroupStatus API
#define RBA_IOMCUADC_SERVICE_ID_GETSTREAMLASTPOINTER     0x12u //Service ID of rba_IoMcuAdc_GetStreamLastPointer API
#define RBA_IOMCUADC_SERVICE_ID_STARTCONVERSION          0x15u //Service ID of rba_IoMcuAdc_StartConversion API
#define RBA_IOMCUADC_SERVICE_ID_GETRATIO                 0x16u //Service ID of rba_IoMcuAdc_GetRatio API

#if (RBA_IOMCUADC_CFG_DEV_ERROR_DETECT == STD_ON)
#define RBA_IOMCUADC_E_PARAM_CONFIG                      0x13u //Parameter error:invalid pointer to configuration data
#define RBA_IOMCUADC_E_SEQ_REINIT                        0x14u //Initialisation sequence error
#define RBA_IOMCUADC_E_NORESULTBUFFER                    0x16u //Parameter error:Set up of RAM Buffer doesn't took place
#define RBA_IOMCUADC_E_NOTASOFTWARETRIGGER               0x17u //Parameter error:Input Signal is not Software Triggered
#endif

//-------------------------------------------------------------------------------------------------------------------
// Constants
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUADC_START_SECTION_CONST_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

// Structure containing all interface functions for Adc MCAL access
extern const rba_IoSigAdc_DeviceInterface_tst rba_IoMcuAdc_DeviceInterface_cst;

#define  RBA_IOMCUADC_STOP_SECTION_CONST_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H


#define  RBA_IOMCUADC_START_SEC_DEFAULT_PBS_CLEARED_32
#include RBA_IOMCUADC_MEMMAP_H

extern const rba_IoMcuAdc_ConfigType* rba_IoMcuAdc_Prv_PbConfig_pcst;

#define  RBA_IOMCUADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include RBA_IOMCUADC_MEMMAP_H


#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

extern const rba_IoMcuAdc_ConfigType * rba_IoMcuAdc_GrpInfoConfigSetList_acpcst[];

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

//-------------------------------------------------------------------------------------------------------------------
// Code
//-------------------------------------------------------------------------------------------------------------------
#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

#if (RBA_IOMCUADC_CFG_VERSION_INFO_API == STD_ON)
    // Returns the version information of this module
    extern void rba_IoMcuAdc_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

// Initializes the ADC hardware units and driver
extern void rba_IoMcuAdc_Init(const rba_IoMcuAdc_ConfigType* PbConfig_pcst );
// Checks the Initialisation Status this module
extern Std_ReturnType rba_IoMcuAdc_MoInitCheck(const rba_IoMcuAdc_ConfigType* PbConfig_pcst );
// Initializes ADC driver with the group specific result buffer start address
extern Std_ReturnType rba_IoMcuAdc_SetupResultBuffer(rba_IoMcuAdc_GroupType_tu8 Group_uo,
        rba_IoMcuAdc_ValueGroupType_tu16* DataBufferPtr);
// Returns all ADC HW Units to a state comparable to their power on reset state.
// void Adc_DeInit( void );
// Starts the conversion of all channels of the requested ADC Channel group.
extern void rba_IoMcuAdc_StartGroupConversion(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Stops the conversion of the requested ADC Channel group.
extern void rba_IoMcuAdc_StopGroupConversion(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Reads the group conversion result of the last completed conversion round
extern Std_ReturnType rba_IoMcuAdc_ReadGroup(rba_IoMcuAdc_GroupType_tu8 Group_uo,
        rba_IoMcuAdc_ValueGroupType_tu16* DataBufferPtr);
// Enables the hardware trigger for the requested ADC Channel group.
extern void rba_IoMcuAdc_EnableHardwareTrigger(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Disables the hardware trigger for the requested ADC Channel group.
extern void rba_IoMcuAdc_DisableHardwareTrigger(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Enables the notification mechanism for the requested ADC Channel group.
extern void rba_IoMcuAdc_EnableGroupNotification(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Disables the notification mechanism for the requested ADC Channel group.
extern void rba_IoMcuAdc_DisableGroupNotification(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Returns the conversion status of the requested ADC Channel group.
extern rba_IoMcuAdc_StatusType_ten rba_IoMcuAdc_GetGroupStatus(rba_IoMcuAdc_GroupType_tu8 Group_uo);
// Reads a pointer, pointing to a position in the group result buffer by which results of all group channels
// of the last completed conversion round can be accessed.
extern rba_IoMcuAdc_StreamNumSample_tu8 rba_IoMcuAdc_GetStreamLastPointer(rba_IoMcuAdc_GroupType_tu8 Group_uo,
        rba_IoMcuAdc_ValueGroupType_tu16** PtrToSamplePtr);

// Declaration of interface functions of the device driver
#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_OLD)
extern rba_IoMcuAdc_stSignal_tu16 rba_IoMcuAdc_GetRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
extern rba_IoMcuAdc_stSignal_tu16 rba_IoMcuAdc_GetRawRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
extern void rba_IoMcuAdc_ForceLow(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
extern void rba_IoMcuAdc_Release(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
#else
extern Std_ReturnType rba_IoMcuAdc_GetRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16,
                                            rba_IoMcuAdc_stSignal_ts16 *stRetVal_ps16);
extern Std_ReturnType rba_IoMcuAdc_GetRawRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16,
                                            rba_IoMcuAdc_stSignal_ts16 *stRetVal_ps16);
extern Std_ReturnType rba_IoMcuAdc_ForceLow(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoMcuAdc_Release(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
#endif

// Starts the Conversion for Software Triggered Signals
extern Std_ReturnType rba_IoMcuAdc_StartConversion(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);
// Reads the group in which channel belongs
extern rba_IoMcuAdc_GroupType_tu8 rba_IoMcuAdc_GetGroup(rba_IoMcuAdc_idSignal_tu16 idSignal_u16);

#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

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
