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

#ifndef ADC_H
#define ADC_H

///////////////////////////////////////////////////////////////////////////////
// Adc - Driver interface for ADC
///////////////////////////////////////////////////////////////////////////////

//- Includes ------------------------------------------------------------------

#include "Std_Types.h"
#include "Adc_Prv_Types.h"
#include "Adc_Cfg.h"

//- Macros --------------------------------------------------------------------

//! \brief Vendor ID
#define ADC_VENDOR_ID                       6

//! \brief Module ID
#define ADC_MODULE_ID                       123

//! \name AUTOSAR version 4.02
//! The version of this non-AUTOSAR component is equivalent to AUTOSAR 4.02.
//! @{
#define ADC_AR_RELEASE_MAJOR_VERSION        4 //!< Major version
#define ADC_AR_RELEASE_MINOR_VERSION        0 //!< Minor version
#define ADC_AR_RELEASE_REVISION_VERSION     2 //!< Revision version
//! @}

//! \name Software version
//! Version of the vendor specific implementation of the module.
//! @{
#define ADC_SW_MAJOR_VERSION                4  //!< Software major version
#define ADC_SW_MINOR_VERSION                22 //!< Software minor version
#define ADC_SW_PATCH_VERSION                0  //!< Software patch version
//! @}

// ARREF: ADC065
//! \name DET error Id's for development errors that the ADC module can raise
//! @{
#define ADC_E_UNINIT                        0x0A //!< Function called prior to initialization.
#define ADC_E_BUSY                          0x0B //!< Function called while any group is not in state ADC_IDLE
#define ADC_E_IDLE                          0x0C //!< Function called while group is in state ADC_IDLE
#define ADC_E_ALREADY_INITIALIZED           0x0D //!< ADC driver and hardware already initialized.
#define ADC_E_PARAM_CONFIG                  0x0E //!< ADC initialization API called with incorrect config pointer
#define ADC_E_PARAM_POINTER                 0x14 //!< GetVersionInfo called with null parameter pointer.
#define ADC_E_PARAM_GROUP                   0x15 //!< Function called with non existing group
#define ADC_E_WRONG_CONV_MODE               0x16 //!< Function called for a group configured for Cont conv mode
#define ADC_E_WRONG_TRIGG_SRC               0x17 //!< Function called for a group configured for sw API trig source
#define ADC_E_NOTIF_CAPABILITY              0x18 //!< Function called and notification function pointer is NULL
#define ADC_E_BUFFER_UNINIT                 0x19 //!< Function called while result buffer pointer is not initialized
//! @}

//! \name Adc module API service ID's for DET
//! @{
#define ADC_APIID_INIT                      0x00 //!< Id - Adc_Init
#define ADC_APIID_DEINIT                    0x01 //!< Id - Adc_DeInit
#define ADC_APIID_STARTGROUPCONVERSION      0x02 //!< Id - Adc_StartGroupConversion
#define ADC_APIID_STOPGROUPCONVERSION       0x03 //!< Id - Adc_StopGroupConversion
#define ADC_APIID_READGROUP                 0x04 //!< Id - Adc_ReadGroup
#define ADC_APIID_ENABLEHARDWARETRIGGER     0x05 //!< Id - Adc_EnableHardwareTrigger
#define ADC_APIID_DISBALEHARDWARETRIGGER    0x06 //!< Id - Adc_DisableHardwareTrigger
#define ADC_APIID_ENABLEGROUPNOTIFICATION   0x07 //!< Id - Adc_EnableGroupNotification
#define ADC_APIID_DISABLEGROUPNOTIFICATION  0x08 //!< Id - Adc_DisableGroupNotification
#define ADC_APIID_GETGROUPSTATUS            0x09 //!< Id - Adc_GetGroupStatus
#define ADC_APIID_GETVERSIONINFO            0x0A //!< Id - Adc_GetVersionInfo
#define ADC_APIID_GETSTREAMLASTPOINTER      0x0B //!< Id - Adc_GetStreamLastPointer
#define ADC_APIID_SETUPRESULTBUFFER         0x0C //!< Id - Adc_SetupResultBuffer
//! @}

//- File checks ---------------------------------------------------------------

// Module checks to avoid integration of incompatible files
////////////////////////////////////////////////////////////
#if (ADC_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    #if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || !defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR version numbers of Std_Types.h undefined."
    #endif
    #if ((ADC_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) \
        || (ADC_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR version numbers of this header and Std_Types.h are different."
    #endif
#endif

//- Typedefs ------------------------------------------------------------------
// See file "Adc_Prv_Types.h"

// Macro for access to result
#define ADC_RB_GET_RAW_VALUE(ShortName)     (*(Adc_Rb_GetResultPointer(ShortName)))

// Provide coding guideline compatible function names
#define Adc_RbStartForceLow                 Adc_Rb_StartForceLow
#define Adc_RbStopForceLow                  Adc_Rb_StopForceLow
#define Adc_RbGetUnitAndChannel             Adc_Rb_GetUnitAndChannel
#define Adc_RbGetResultPointer              Adc_Rb_GetResultPointer
#define Adc_RbGetResultPointer              Adc_Rb_GetResultPointer
#define Adc_RbGetSafetyCheckResult          Adc_Rb_GetSafetyCheckResult
#define Adc_RbEnableChannelConversion       Adc_Rb_EnableChannelConversion
#define Adc_RbDisableAllChannelsFromUnit    Adc_Rb_DisableAllChannelsFromUnit
#define Adc_RbEnableDmaChannel              Adc_Rb_EnableDmaChannel
#define Adc_RbDisableDmaChannel             Adc_Rb_DisableDmaChannel

// map the requirements name to implementation name
#define Adc_RbMoInitCheck               Adc_Rb_MoInitCheck

//- Variables -----------------------------------------------------------------

#define ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
//! \brief Configuration data
extern const Adc_ConfigType ADC_CFG_CONFIGURATION;
#define ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"

#define ADC_START_SEC_DEFAULT_PBS_CLEARED_32
#include "Adc_MemMap.h"
extern const Adc_ConfigType* Adc_Prv_actualConfig_pcst;
#define ADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include "Adc_MemMap.h"

#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
extern volatile Adc_Prv_GroupInfoType Adc_GroupInfo_st[];
#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

// Initialize driver.
extern void Adc_Init(const Adc_ConfigType* ConfigPtr);

// Initializes the group specific ADC result buffer pointer.
extern Std_ReturnType Adc_SetupResultBuffer(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr);

// De-initialize driver.
#if (ADC_CFG_DEINIT_API == STD_ON)
    extern void Adc_DeInit(void);
#endif

// Start conversion of channel group, mode depends on configuration.
#if (ADC_CFG_ENABLE_START_STOP_GROUP_API == STD_ON)
    extern void Adc_StartGroupConversion(Adc_GroupType Group);
#endif

// Stop conversion of channel group.
#if (ADC_CFG_ENABLE_START_STOP_GROUP_API == STD_ON)
    extern void Adc_StopGroupConversion(Adc_GroupType Group);
#endif

// Read conversion result to buffer.
#if (ADC_CFG_READ_GROUP_API == STD_ON)
    extern Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr);
#endif

// Enable/disable configured HW trigger.
#if (ADC_CFG_HW_TRIGGER_API == STD_ON)
    extern void Adc_EnableHardwareTrigger(Adc_GroupType Group);
    extern void Adc_DisableHardwareTrigger(Adc_GroupType Group);
#endif

// Enable/disable configured callback after group conversion has been finished.
#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
    extern void Adc_EnableGroupNotification(Adc_GroupType Group);
    extern void Adc_DisableGroupNotification(Adc_GroupType Group);
#endif

// Readout current group state.
extern Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group);

// Readout version info.
#if (ADC_CFG_VERSION_INFO_API == STD_ON)
    extern void Adc_GetVersionInfo(Std_VersionInfoType* versioninfo);
#endif

// Get pointer to latest result of the first group channel.
#if (ADC_CFG_GETSTREAM_LASTPOINTER_API == STD_ON)
    extern Adc_StreamNumSampleType Adc_GetStreamLastPointer(Adc_GroupType Group, Adc_ValueGroupType** PtrToSamplePtr);
#endif

#if (ADC_CFG_ENABLE_MEDC17_LEGACY == STD_ON)
    extern Std_ReturnType Adc_Rb_StartForceLow(Adc_Cfg_SignalNumber_ten signalNumber_en);
    extern void Adc_Rb_StopForceLow(void);
#endif

// Function for detection of the signals hardware alignment.
extern Std_ReturnType Adc_Rb_GetUnitAndChannel(Adc_Cfg_SignalNumber_ten signalNumber_en, Adc_Rb_HwUnitType* const hwUnit_cpen, uint8* const channel_cpu8);
extern Adc_ValueGroupType* Adc_Rb_GetResultPointer(Adc_Cfg_SignalNumber_ten signalNumber_en);
// Make the name correction of the
#define Adc_Rb_GetResultAddress Adc_Rb_GetResultPointer

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
    extern Std_ReturnType Adc_Rb_GetSafetyCheckResult(void);
#endif

// Special functions for complex drivers.
extern Std_ReturnType Adc_Rb_EnableChannelConversion(Adc_Cfg_SignalNumber_ten signalNumber_en);
extern Std_ReturnType Adc_Rb_DisableAllChannelsFromUnit(Adc_Cfg_SignalNumber_ten signalNumber_en);
extern Std_ReturnType Adc_Rb_EnableDmaChannel(Adc_Cfg_SignalNumber_ten signalNumber_en);
extern Std_ReturnType Adc_Rb_DisableDmaChannel(Adc_Cfg_SignalNumber_ten signalNumber_en);

// Special function validates given pointer to PB-config
extern Std_ReturnType Adc_Rb_MoInitCheck(const Adc_ConfigType* ConfigPtr);

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"


#endif // ADC_H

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
