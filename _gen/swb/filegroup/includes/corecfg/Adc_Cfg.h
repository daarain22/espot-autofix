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

#ifndef ADC_CFG_H
#define ADC_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------
AdcPublishedInformation
-------------------------*/
#define ADC_CFG_CHANNEL_VALUESIGNED                   (STD_OFF)
#define ADC_CFG_GROUP_FIRST_CHANNEL_FIXED             (STD_OFF)
#define ADC_CFG_MAX_CHANNEL_RESOLUTION                (ADC_PRV_RESOLUTION_12BIT)

/*-------------------------
AdcGeneral
-------------------------*/
#define ADC_CFG_DEINIT_API                            (STD_ON)
#define ADC_CFG_DEV_ERROR_DETECT                      (STD_ON)
#define ADC_CFG_ENABLE_LIMIT_CHECK                    (STD_OFF)
#define ADC_CFG_ENABLE_QUEUING                        (STD_OFF)
#define ADC_CFG_ENABLE_START_STOP_GROUP_API           (STD_ON)
#define ADC_CFG_GRP_NOTIF_CAPABILITY                  (STD_ON)
#define ADC_CFG_HW_TRIGGER_API                        (STD_ON)
#define ADC_CFG_PRIORITY_IMPLEMENTATION               (ADC_PRV_PRIORITY_NONE)
#define ADC_CFG_READ_GROUP_API                        (STD_ON)
#define ADC_CFG_RESULT_ALIGNMENT                      (ADC_ALIGN_LEFT)
#define ADC_CFG_VERSION_INFO_API                      (STD_ON)

#define ADC_CFG_ENABLE_MEDC17_LEGACY                  (STD_ON)
#define ADC_CFG_ENABLE_MUX_USE                        (STD_OFF)
#define ADC_CFG_GETSTREAM_LASTPOINTER_API             (STD_ON)
#define ADC_CFG_ENABLE_SAFETY_CHECK                   (STD_ON)
#define ADC_CFG_POSTBUILD_SUPPORT                     (STD_ON)
#define ADC_CFG_CHECK_SW_VERSION                      (STD_ON)
#define ADC_CFG_CHECK_AUTOSAR_VERSION                 (STD_ON)
#define ADC_CFG_CHECK_VENDOR_ID                       (STD_ON)
#define ADC_CFG_PRESCALER                             (5u)

#define ADC_CFG_EMUX_CONTROL_UNITS                    (0u)
#define ADC_CFG_EMUX0_CONTROL                         (STD_OFF)
#define ADC_CFG_EMUX1_CONTROL                         (STD_OFF)
#define ADC_CFG_EMUX0_UNIT_CHANNELS                   (0u)
#define ADC_CFG_EMUX1_UNIT_CHANNELS                   (0u)
#define ADC_CFG_EMUX0_EXT_CHANNELS                    (0u)
#define ADC_CFG_EMUX1_EXT_CHANNELS                    (0u)
// The maximum number of channels per MUX unit.
#define ADC_CFG_EMUX_MAX_CHANNELS                     (8u)
// The maximum number of MUX units available in configuration.
#define ADC_CFG_EMUX_MAX_UNITS                        (8u)

// The next 2expN size of the used DMA channel block.
#define ADC_CFG_EMUX0_DMA_CHANNELS                    (0u)
#define ADC_CFG_EMUX1_DMA_CHANNELS                    (0u)

// MUX selection is controlled from internal hardware.
#define ADC_CFG_EMUX_WA_ACTIVE                        (STD_OFF)

// Special result access.
#define ADC_CFG_RESULT_REGISTER_ACCESS                (STD_OFF)
#define ADC_CFG_RESULT_DMA_TRANSFER                   (STD_OFF)

/*!
 ***************************************************************************************************
 \brief Numeric IDs of ADC channels.
 ***************************************************************************************************
 */
#define ADC_CH0                                       (0u)
#define ADC_CH1                                       (1u)
#define ADC_CH2                                       (2u)
#define ADC_CH3                                       (3u)
#define ADC_CH4                                       (4u)
#define ADC_CH5                                       (5u)
#define ADC_CH6                                       (6u)
#define ADC_CH7                                       (7u)
#define ADC_CH_MAX                                    (8u)



// The enumerated name list of all signals.
typedef enum
{
    Adc_APP1_I_A,
    Adc_APP2_I_A,
    Adc_BattURaw_I_A,
    Adc_BrkMn_I_A,
    Adc_E_A_DSBKV,
    Adc_E_A_KND,
    Adc_E_A_LBK,
    Adc_E_A_LDF,
    Adc_E_A_WG,
    Adc_HEGO_adS2B1ADCSens,
    Adc_I_A_CTS,
    Adc_I_A_IATS1,
    Adc_I_A_IP1,
    Adc_I_A_IP2,
    Adc_I_A_RAILPS,
    ADC_CFG_LAST_SIGNAL_NUMBER
} Adc_Cfg_SignalNumber_ten;


#define ADC_PRV_MAX_UNIT_ENTRIES                      (1u)
#define ADC_PRV_MAX_GROUP_ENTRIES                     (1u)
// The maximum number of used internal MUX control units.
#define ADC_PRV_MAX_EMUX_ENTRIES                      (0u)

//! \brief The names of the configured MUX.


/*!
 ***************************************************************************************************
 \brief Definitions for group identifiers.
 ***************************************************************************************************
 */
#define Adc_AdcGroup_Id00                             ((uint16)0)

#define ADC_MAX_GROUPS                                ((uint16)0)


/*!
 ***************************************************************************************************
 \brief Controller specific function mapping.
 ***************************************************************************************************
 */
#define Adc_Cfg_InitImpl(ConfigPtr)                   (rba_AdcIfx_Init(ConfigPtr))
#define Adc_Cfg_SetupResultBufferImpl(Group,DataBufferPtr) ((void)(0))
#define Adc_Cfg_DeInitImpl()                          (rba_AdcIfx_DeInit())
#define Adc_Cfg_StartGroupConversionImpl(Group)       (rba_AdcIfx_StartGroupConversion(Group))
#define Adc_Cfg_StopGroupConversionImpl(Group)        (rba_AdcIfx_StopGroupConversion(Group))
#define Adc_Cfg_ReadGroupImpl(Group,DataBufferPtr)    ((void)(0))
#define Adc_Cfg_EnableHardwareTriggerImpl(Group)      (rba_AdcIfx_EnableHardwareTrigger(Group))
#define Adc_Cfg_DisableHardwareTriggerImpl(Group)     (rba_AdcIfx_DisableHardwareTrigger(Group))
#define Adc_Cfg_EnableGroupNotificationImpl(Group)    ((void)(0))
#define Adc_Cfg_DisableGroupNotificationImpl(Group)   ((void)(0))
#define Adc_Cfg_GetGroupStatusImpl(Group)             ((void)(0))
#define Adc_Cfg_GetStreamLastPointerImpl(Group,PtrToSamplePtr) (rba_AdcIfx_GetStreamLastPointer(Group,PtrToSamplePtr))
#define Adc_Cfg_SetChannelConversionImpl(SigRefPtr,Val) (rba_AdcIfx_SetChannelConversion(SigRefPtr,Val))
#define Adc_Cfg_SetupDmaChannelImpl(SigNum,Val)       (rba_AdcIfx_SetupDmaChannel(SigNum,Val))
#define Adc_Cfg_SetMuxBufferAddressesImpl(Group)      (rba_AdcIfx_Prv_SetMuxBufferAddresses(Group))

// Safety check interface
#define Adc_Cfg_GetSafetyCheckResultImpl()            (rba_AdcIfx_GetSafetyCheckResult())

// Medc17 kegacy interface
#define Adc_Cfg_StartForceLowImpl(Signal)             (rba_AdcIfx_StartForceLow(Signal))
#define Adc_Cfg_StopForceLowImpl()                    (rba_AdcIfx_StopForceLow())


/*!
 ***************************************************************************************************
 \brief Declarations of Adc_ConfigType for each post build variant
 ***************************************************************************************************
 */

#define Adc_Config                                    (AdcConfigSet_4Cyl)

#define RBA_ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
extern const Adc_ConfigType AdcConfigSet_4Cyl;
#define RBA_ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"



// Include for Medc17 legacy interface
#include "rba_IoSigIfAdapt_Adc.h"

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
