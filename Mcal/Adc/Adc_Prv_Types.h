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

#ifndef ADC_PRV_TYPES_H
#define ADC_PRV_TYPES_H

///////////////////////////////////////////////////////////////////////////////
// This file encapsulates all Adc types.
///////////////////////////////////////////////////////////////////////////////

//- Includes ------------------------------------------------------------------

#include "Std_Types.h"
#include "rba_Dma.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_AdcIfx_Types.h"
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "rba_AdcJdp_Types.h"
#endif

//- Macros --------------------------------------------------------------------

// Note: Define following macros to ensure that preprocessor can handle the
// ADC_PRIORITY_IMPLEMENTATION without name clashes. The names without _PRV_
// are part of the Adc_PriorityImplementationType.
#define ADC_PRV_PRIORITY_NONE    0       // Priority mechanism is not available.
#define ADC_PRV_PRIORITY_HW      1       // Hardware priority mechanism is available only.
#define ADC_PRV_PRIORITY_HW_SW   2       // Hardware and software priority mechanism is available.


// The number of digital control lines for external MUX.
#define ADC_PRV_EMUX_CTRL_LINES     3

//- Typedefs ------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
// Types with ARREF.
///////////////////////////////////////////////////////////////////////////////

// ARREF: ADC398_Conf
//! \brief Numeric ID's of configured ADC channel groups.
typedef uint8 Adc_GroupType;

// ARREF: ADC392_Conf
//! \brief This parameter defines the assignment of the channel to the physical ADC hardware channel.
typedef uint8 Adc_ChannelType;

//! \brief Type for reading the converted values of a channel group (raw, without
//! further scaling, alignment according precompile switch ADC_RESULT_ALIGNMENT).
typedef uint16 Adc_ValueGroupType;

// ARREF: ADC088_Conf
//! \brief ADC module specific clock prescale factor.
typedef uint16 Adc_PrescaleType;

// ARREF: ADC019_Conf
//! \brief Type of channel resolution in number of bits.
//! \note The original AR implementation is uint8.
typedef enum
{
    ADC_PRV_RESOLUTION_8BIT     = 8,
    ADC_PRV_RESOLUTION_10BIT    = 10,
    ADC_PRV_RESOLUTION_12BIT    = 12
} Adc_ResolutionType;

//! \brief Current status of the conversion of the requested ADC Channel group.
typedef enum
{
    ADC_IDLE,                       //!< The conversion has not been started OR no result is available.
    ADC_BUSY,                       //!< The conversion has been started and is still going on OR no result is available.
    ADC_COMPLETED,                  //!< A conversion round (not the final one) of the specified group has been finished.
    ADC_STREAM_COMPLETED            //!< The result buffer is completely filled for each channel.
} Adc_StatusType;

// ARREF: ADC399_Conf
//! \brief Type for configuring the trigger source for an ADC Channel group
typedef enum
{
    ADC_TRIGG_SRC_SW,               //!< Group is triggered by a software API call.
    ADC_TRIGG_SRC_HW                //!< Group is triggered by a hardware event.
} Adc_TriggerSourceType;

// ARREF: ADC397_Conf
//! \brief Type for configuring the conversion mode of an ADC Channel group.
//! \note Note for IFX: The use of ADC_CONV_MODE_CONTINUOUS must not be used for groups
//! which ADC converters should be used for background conversion as well!
//! \note Note: Continuous conversion mode only available for software triggered groups.
typedef enum
{
    ADC_CONV_MODE_ONESHOT,          //!< One conversion of each channel is performed after trigger event
    ADC_CONV_MODE_CONTINUOUS        //!< Repeated conversions of each ADC channel are performed.
} Adc_GroupConvModeType;

// ARREF: ADC287_Conf
//! \brief Priority level of the AdcGroup. Depends on ADC_PRIORITY_IMPLEMENTATION.
//! \note The AR implementation is uint8.
typedef enum
{
    ADC_PRV_PRIORITY_BKG,           //!< Background conversion.
    ADC_PRV_PRIORITY_LOW,           //!< Group conversion with LOW priority.
    ADC_PRV_PRIORITY_HIGH           //!< Group conversion with HIGH priority.
} Adc_GroupPriorityType;

// ARREF: ADC292_Conf
//! \brief Number of ADC values to be acquired per channel in streaming access mode.
typedef uint8 Adc_StreamNumSampleType;

// ARREF: ADC316_Conf
//! \brief Type for configuring the streaming access mode buffer type.
typedef enum
{
    ADC_STREAM_BUFFER_LINEAR,       //!< The ADC Driver stops the conversion as soon as the stream buffer is full.
    ADC_STREAM_BUFFER_CIRCULAR      //!< The ADC Driver continues the conversion by wrapping around the stream buffer itself.
} Adc_StreamBufferModeType;

// ARREF: ADC317_Conf
//! \brief Type for configuring the access mode to group conversion results.
typedef enum
{
    ADC_ACCESS_MODE_SINGLE,         //!< Single value access mode.
    ADC_ACCESS_MODE_STREAMING       //!< Streaming access mode.
} Adc_GroupAccessModeType;

// ARREF: ADC400_Conf
//! \brief Configures on which edge of the hardware trigger signal the driver should react.
typedef enum
{
    ADC_HW_TRIG_RISING_EDGE,        //!< React on the rising edge of the hardware trigger signal (only if supported by the ADC hardware).
    ADC_HW_TRIG_FALLING_EDGE,       //!< React on the falling edge of the hardware trigger signal (only if supported by the ADC hardware).
    ADC_HW_TRIG_BOTH_EDGES          //!< React on both edges of the hardware trigger signal(only if supported by the ADC hardware
} Adc_HwTriggerSignalType;

// ARREF: ADC393_Conf
//! \brief Type for configuring the priority mechanism.
typedef enum
{
    ADC_PRIORITY_NONE,              //!< Priority mechanism is not available.
    ADC_PRIORITY_HW,                //!< Hardware priority mechanism is available only.
    ADC_PRIORITY_HW_SW              //!< Hardware and software priority mechanism is available.
} Adc_PriorityImplementationType;

// ARREF: ADC435_Conf
//! \brief Replacement mechanism, which is used on ADC group level, if a group conversion is interrupted
//! by a group which has a higher priority.
typedef enum
{
  ADC_GROUP_REPL_ABORT_RESTART,     //!< Abort/Restart: The complete conversion round of the interrupted group is
                                    //!< restarted after the higher priority group conversion is finished.
  ADC_GROUP_REPL_SUSPEND_RESUME     //!< Suspend/Resume: The conversion round of the interrupted group is completed
                                    //!< after the higher priority group conversion is finished.
} Adc_GroupReplacementType;

// ARREF: ADC444_Conf
//! \brief Alignment of ADC raw results in ADC result buffer (left/right alignment).
typedef enum
{
  ADC_ALIGN_LEFT,                   //!< Left alignment.
  ADC_ALIGN_RIGHT                   //!< Right alignment.
} Adc_ResultAlignmentType;

///////////////////////////////////////////////////////////////////////////////
// Unsupported types.
///////////////////////////////////////////////////////////////////////////////

// ARREF: ADC011_Conf
// Configuration of conversion time, i.e. the time during which the analogue value
// is converted into digital representation (in clock cycles).
// Note: This is not supported by hardware.
typedef uint8 Adc_ConversionTimeType;

// ARREF: ADC290_Conf
// Configuration of sampling time, in clock cycles.
// Note: This is not supported by hardware.
typedef uint8 Adc_SamplingTimeType;

// ARREF: ADC401_Conf
// Reload value of the ADC module embedded timer.
// Note: This is not supported by hardware.
typedef uint32 Adc_HwTriggerTimerType;

// ARREF: ADC456_Conf
// In case of active limit checking: defines which conversion values are taken into account
// related to the boardes defineed with AdcChannelLowLimit and AdcChannelHighLimit.
// Note: Channel limit check is not implemented in this ADC driver
// because hardware doesn't support this feature.
typedef enum
{
    ADC_RANGE_UNDER_LOW,            //!< Range below low limit - low limit value included
    ADC_RANGE_BETWEEN,              //!< Range between low limit and high limit - high limit value included
    ADC_RANGE_OVER_HIGH,            //!< Range above high limit
    ADC_RANGE_ALWAYS,               //!< Complete range - independent from channel limit settings
    ADC_RANGE_NOT_UNDER_LOW,        //!< Range above low limit
    ADC_RANGE_NOT_BETWEEN,          //!< Range above high limit or below low limit - low limit value included
    ADC_RANGE_NOT_OVER_HIGH         //!< Range below high limit - high limit value included
} Adc_ChannelRangeSelectType;

///////////////////////////////////////////////////////////////////////////////
// Non-AR types and values.
///////////////////////////////////////////////////////////////////////////////

//! \brief Type for external MUX line control.
typedef enum
{
    ADC_PRV_EMUX_GRAY,               //!< External multiplexer control uses Gray code.
    ADC_PRV_EMUX_BINARY              //!< External multiplexer control uses Binary code.
} Adc_Prv_ExtMuxCodingType;

//! \brief Type for sample time setting of the external MUX.
//! \note Possible values are 2...256 which are available for IFX and JDP.
typedef uint16 Adc_Cfg_ExtMuxDelayType;

//! \brief Group trigger type for background conversion.
typedef enum
{
    ADC_PRV_GROUP_TRIG_EMPTY = 0,   //!< No trigger.
    ADC_PRV_GROUP_TRIG0 = 1,        //!< Group trigger 0.
    ADC_PRV_GROUP_TRIG1 = 2         //!< Group trigger 1.
} Adc_Prv_GroupTriggerType;

//! \brief Group gate type for group conversion.
typedef enum
{
    ADC_PRV_GROUP_GATE_EMPTY,       //!< No gate.
    ADC_PRV_GROUP_GATE0,            //!< Group gate 0 (from GTM).
    ADC_PRV_GROUP_GATE1             //!< Group gate 1 (from GTM).
} Adc_Prv_GroupGateType;

//! \brief Numeric ID's of configured external multiplexers.
typedef uint8 Adc_Prv_ExtMuxType;

//! \brief Numeric ID's of configured ADC hardware units. The number must not
//! match to the real HW unit, it is a logical count without gaps.
typedef uint8 Adc_Prv_UnitType;

#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
//! \brief The channel access type.
typedef enum
{
    ADC_PRV_CHMODE_NORMAL = 0,      //!< Normal access.
    ADC_PRV_CHMODE_EMUX = 1,        //!< Channel has external MUX.
    ADC_PRV_CHMODE_DMA = 2,         //!< Channel is fetched via DMA.
    ADC_PRV_CHMODE_DIRECT = 4       //!< Channel is fetched via direct register access.
} Adc_Prv_ChannelModeType;
#endif

///////////////////////////////////////////////////////////////////////////////
// Helper structures.
///////////////////////////////////////////////////////////////////////////////

//! \brief Adc group configuration data in RAM which is/can be updated during runtime.
typedef struct
{
    Adc_ValueGroupType*             resultBuffer_puo;       //!< Pointer to result buffer to copy the AD conversion result.
    Adc_ValueGroupType*             streamBuffer_puo;       //!< Pointer to last stream inside result buffer.
    Adc_StreamNumSampleType         streamCount_uo;         //!< Counts valid samples in streaming mode.
    Adc_StatusType                  status_en;              //!< AD conversion status for the group.
    boolean                         notificationEnabled_b;  //!< State of callback notification.
    boolean                         hwTriggerEnabled_b;     //!< State of hardware trigger.
} Adc_Prv_GroupInfoType;

//! \brief Additional conversion info for evaluation in ISR.
//! If there is an entry in nextGroup_uo after the interrupt has been handled the conversion
//! of this group is started immediately. This implementation is only useable for SW triggered
//! conversions.
typedef struct
{
    Adc_GroupType                   runningGroup_uo;        //!< Indicates the group of the running conversion.
    Adc_GroupType                   hwGroup_uo;             //!< Indicates the hardware group to be converted.
    uint32                          hwChannels_u32;         //!< The bitcoded channels which must match to distinguish between HW and SW interrupts.
} Adc_Prv_ConversionInfoType;

//! \brief Enumerated values to set Adc initialization status
//! \note This enum is valid if ADC_CFG_DEV_ERROR_DETECT is enabled only!
typedef enum
{
    ADC_UNINIT,
    ADC_INIT
} Adc_Prv_InitStatusType;


///////////////////////////////////////////////////////////////////////////////
// Configuration structures.
///////////////////////////////////////////////////////////////////////////////

//! \brief Adc HW unit configuration parameters.
//! These parameters are specific for an ADC HW unit.
typedef struct
{
    Adc_PrescaleType                prescale_tuo;           //!< Adc clock prescaler to configure ADC clock.
} Adc_Cfg_GlobalConfigType;

//! \brief Adc external multiplexer DMA configuration parameters.
//! This must be available for every channel which has an external multiplexer.
typedef struct
{
    uint8           channel_u8;                             //!< The ADC channel which requires DMA.
    rba_Dma_Id_ten  dmaId_en;                               //!< The configured DMA resource (unit & channel).
    uint32          port_u32[ADC_PRV_EMUX_CTRL_LINES];      //!< JDP: The MSCR number which belongs to used Port, used for DMA controlled MUX.
                                                            //!< IFX: Currently unused.
} Adc_Cfg_ExtMuxDmaType;

//! \brief Adc external multiplexer configuration parameters.
typedef struct
{
    Adc_Prv_ExtMuxType              extMux_en;              //!< External multiplexer type.
    Adc_Prv_ExtMuxCodingType        extMuxCoding_en;        //!< External multiplexer coding type.
    Adc_Cfg_ExtMuxDelayType         extMuxDelay_uo;         //!< Delay of external MUX signals.
    Adc_Prv_UnitType                unit_uo;                //!< The unit which controls the external MUX.
    Adc_Rb_HwUnitType               hwUnit_en;              //!< Real physical HW ID of this unit.

    // Note: The use of external multiplexers is limited by IFX DMA channels. The JDP can connect
    // any pin to external MUX - but it is not used here. If it should be used the unitChannelField_u32
    // must be enlarged to unitChannelField_u32[ADC_PRV_MAX_CHANNEL_FIELD_ELEMENTS].
    uint32                          unitChannelField_u32;   //!< Bitfield for all channels connected to the external MUX.

    uint8                           muxChannelList_u8[8];   //!< Sorted list of the ADC channels with external MUX.
    uint16                          unitChannelNumber_u16;  //!< The number of unit channels which have external MUX.
    uint16                          extChannelNumber_u16;   //!< The number of channels connected to the external MUX.
    Adc_Cfg_ExtMuxPortType          extMuxPorts_en;         //!< The output lines of the external MUX.
    const Adc_Cfg_ExtMuxDmaType*    extMuxDma_pcst;         //!< Pointer to DMA configuration, every unitChannel requires one entry.
} Adc_Cfg_ExtMuxConfigType;

//! \brief Type of assignment of channels to a channel group.
typedef struct
{
    uint16                          portNumber_u16;         //!< Number of used ADC ports. If there is no external MUX
                                                            //!< this number is equal to the number of channels in the group.
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
    // Use fix array for both single channels and background.
    uint8                           channelList_u8[RBA_ADCJDP_MAX_CHANNELS];        // List of the ADC ports/channels in the group.
    uint8                           channelInfoList_u8[RBA_ADCJDP_MAX_CHANNELS];    // Contains MUX and access information.
#else
    // Use fix array for both single channels and background.
    uint16                          channelMask_u16[ADC_RB_HW_UNIT_ENTRIES];    //!< Bit mask of the ADC ports/channels in the group.
#endif
    Adc_ResolutionType              resolution_en;          //!< Resolution of AD conversion results(10bits/12bits).
    Adc_TriggerSourceType           triggerSource_en;       //!< Trigger source(SW or HW) for AD conversion.
    Adc_HwTriggerSignalType         triggerSignal_en;       //!< Specify the trigger edges.

    Adc_Prv_UnitType                unit_uo;                //!< Logical Unit ID where this group belongs to.
    Adc_Rb_HwUnitType               hwUnit_en;              //!< HW ID of this unit.

    Adc_GroupPriorityType           priority_en;            //!< Group priority.
    Adc_PriorityImplementationType  priorityImpl_en;        //!< Group priority implementation.
    Adc_GroupReplacementType        groupReplacement_en;    //!< Group replacement if conversion is interrupted.
    Adc_GroupAccessModeType         groupAccessMode_en;     //!< Single value or streaming access mode.
    Adc_GroupConvModeType           groupConvMode_en;       //!< Conversion mode : One shot / Continuous.
    Adc_StreamBufferModeType        streamBufferMode_en;    //!< Linear or circular buffer mode.
    Adc_StreamNumSampleType         streamNumSamples_uo;    //!< Number of samples in streaming access mode.

    Adc_Prv_GroupGateType           groupGate_en;           //!< Group gate signal.
    Adc_Prv_GroupTriggerType        groupTrigger_en;        //!< Group trigger signal.

    const Adc_Cfg_ExtMuxConfigType* extMuxConfig_pcst;      //!< External multiplexer configuration.

    void                            (*groupNotification_pfct)(void); //!< Pointer to the function which should be called on end of an AD conversion of the group.

#if (MCU_RB_MACHINE_DEV != MCU_RB_ST_UC1_DEV3PLUS_ALL)
    uint16                          directAccessMask_u16;   //!< Bitmask for direct accessed channels.
    uint16                          dmaAccessMask_u16;      //!< Bitmask for DMA handled channels.
#endif
    rba_Dma_Id_ten                  dmaId_en;               //!< Shortname for DMA

} Adc_Cfg_GroupConfigType;

// The structure for unit and channel entry in signal overview.
typedef struct
{
    Adc_Rb_HwUnitType               hwUnit_en;
    uint8                           baseUnit_u8;            //!< Base unit where the signal is connected to (for background converted signals)
    uint8                           channel_u8;
    Adc_ValueGroupType*             result_puo;
    Adc_GroupType                   groupId_uo;
} Adc_Cfg_SignalEntry_tst;

//! \brief Structure contains the set of post-build configuration parameters.\n
//! These parameters are required for initializing the ADC Driver and ADC HW Unit(s).
typedef struct
{
    const Adc_Cfg_GlobalConfigType* globalConfig_pcst;         //!< Global configuration for all units.
    const Adc_Cfg_GroupConfigType*  groupConfig_pcst;          //!< Pointer to group specific configuration.
    uint8                           numberOfUnits_u8;          //!< Total number of configured units.
    uint8                           numberOfGroups_u8;         //!< Total number of configured groups.
    uint8                           indexOfBackgroundGroup_u8; //!< Index of background group.
    const Adc_Cfg_SignalEntry_tst*  signalReference_pcst;      //!< Pointer to signal reference table.
} Adc_ConfigType;


#endif // ADC_PRV_TYPES_H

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
