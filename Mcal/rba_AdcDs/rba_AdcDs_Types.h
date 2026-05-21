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

#ifndef RBA_ADCDS_TYPES_H
#define RBA_ADCDS_TYPES_H

//- Includes ------------------------------------------------------------------

#include "rba_Dma.h"
#include "rba_Gtm.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_AdcDsIfx_Types.h"
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "rba_AdcDsJdp_Types.h"
#endif

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

//! \brief The bitcoded errorflags from the converter.
typedef enum
{
    RBA_ADCDS_ERROR_OK = 0uL,
    RBA_ADCDS_ERROR_RESULT_OVERFLOW = 1uL,                // Indicates that at least one result has not been collected in the right time.

    // Note: The next expression supresses MISRA warning "Value of integer constant expression is not representable in the signed result type."
    RBA_ADCDS_ERROR_INVALID_UNIT = 0x8000uL               // Indicates that the unit does not exist.

} rba_AdcDs_Error_ten;

//! \brief The result format of the ADCDS.
//! \note The result is signed because the upper bit of the result is set correct for JDP and IFX.
//! This ensures that negative values can be detected easily. Keep in mind the real IFX value has to be
//! evaluated from the data depending on internal settings.
typedef sint16 rba_AdcDs_AdcValue_tuo;

//! \brief The GTM result format.
typedef uint32 rba_AdcDs_GtmValue_tuo;

//! \brief The entry format for result table with GTM time/angle detection.
typedef struct
{
    rba_AdcDs_AdcValue_tuo*     adcValue_puo;
    rba_AdcDs_GtmValue_tuo*     gtmValue_puo;
} rba_AdcDs_GtmResult_tst;

//! \brief The state of the converter unit.
typedef enum
{
    RBA_ADCDS_STATE_UNUSED,
    RBA_ADCDS_STATE_INITIALIZED,
    RBA_ADCDS_STATE_RUNNING,
    RBA_ADCDS_STATE_STOPPED,
    RBA_ADCDS_STATE_CALIBRATION,
    RBA_ADCDS_STATE_INVALID
} rba_AdcDs_State_ten;

//! \brief The internal calibration state of the converter unit if state is RBA_ADCDS_STATE_CALIBRATION.
typedef enum
{
    RBA_ADCDS_CALIB_DEFAULT = 0,         // wait for first transition to enter RBA_ADCDSIFX_PRV_CALIB_RUN
    RBA_ADCDS_CALIB_RUN = 1,             // calibration measurement is just running
    RBA_ADCDS_CALIB_GAIN_DONE = 2,       // calibration has been finished
    RBA_ADCDS_CALIB_OFFSET_DONE = 4,     // calibration has been finished
    RBA_ADCDS_CALIB_OK = (uint32)RBA_ADCDS_CALIB_GAIN_DONE | (uint32)RBA_ADCDS_CALIB_OFFSET_DONE,

    RBA_ADCDS_CALIB_GAIN_ERROR = 0x10,   // error in gain calibration
    RBA_ADCDS_CALIB_OFFSET_ERROR = 0x20, // error in offset calibration
    RBA_ADCDS_CALIB_TIMEOUT = 0x40,      // timeout
    RBA_ADCDS_CALIB_GAIN_TIMEOUT = (uint32)RBA_ADCDS_CALIB_GAIN_ERROR | (uint32)RBA_ADCDS_CALIB_TIMEOUT,
    RBA_ADCDS_CALIB_OFFSET_TIMEOUT = (uint32)RBA_ADCDS_CALIB_OFFSET_ERROR | (uint32)RBA_ADCDS_CALIB_TIMEOUT,
    RBA_ADCDS_CALIB_ERROR = (uint32)RBA_ADCDS_CALIB_GAIN_ERROR | (uint32)RBA_ADCDS_CALIB_OFFSET_ERROR | (uint32)RBA_ADCDS_CALIB_TIMEOUT
} rba_AdcDs_CalibState_ten;

// Fix structure represents result area for one unit.
typedef struct
{
    uint32                      unit_u32;                   // logical unit number (order of configuration structure)
    uint32                      bufferSize_u32;             // size of result buffers
    rba_AdcDs_GtmResult_tst     bufferPtr_st;               // pointers to result buffers
    rba_AdcDs_State_ten         state_en;
    uint32                      gainCorrectionFactor_u32;   // the gain correction factor for result handling
    uint32                      improvedGainCorrFactor_u32; // the gain correction factor for result handling
    sint32                      offsetCorrection_s32;       // the offset correction for result handling
    uint32                      calibTime_us_u32;           // the time (in micro seconds) used for calibration
    rba_AdcDs_CalibState_ten    calibState_en;              // the calibration state/result
    boolean                     restartUnit_b;              // unit will be restarted if it was running before calibration
    uint16                      calibMeasurements_u16;      // the number of measurements for current calibration step
} rba_AdcDs_InfoEntry_tst;

//! \brief Structure represents result area for one unit.
typedef struct
{
    uint32                      hwUnit_u32;
    uint32                      bufferSize_u32;
    rba_AdcDs_GtmResult_tst     bufferPtr_st;
} rba_AdcDs_ResultEntry_tst;


//! \brief The channels of the ADCDS input multiplexer.
typedef enum
{
    RBA_ADCDS_CHANNEL_0,
    RBA_ADCDS_CHANNEL_1,
    RBA_ADCDS_CHANNEL_2,
    RBA_ADCDS_CHANNEL_3,
    RBA_ADCDS_CHANNEL_4,
    RBA_ADCDS_CHANNEL_5,
    RBA_ADCDS_CHANNEL_6,
    RBA_ADCDS_CHANNEL_7,
    RBA_ADCDS_CHANNEL_MAX
} rba_AdcDs_MuxChannel_ten;


//! \brief The signal type of the ADCDS input.
typedef enum
{
    RBA_ADCDS_DIFFERENTIAL_SIGNAL,
    RBA_ADCDS_SINGLE_ENDED_SIGNAL_POS,
    RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG
} rba_AdcDs_InputSignal_ten;

//! \brief The reference where the signal is measured against. Thhis is valid for single ended signals only.
// Note: The IFX supports GND and 3 common mode voltages, the JDP has only one common mode voltage (2.5V).
typedef enum
{
    RBA_ADCDS_REFERENCE_GND,            //!< Reference ground.
    RBA_ADCDS_REFERENCE_VCM,            //!< Reference is common mode voltage (2.5V).
    RBA_ADCDS_REFERENCE_VCM_2V0         //!< IFX only! Reference is 2.0V! Produces incompatible results in single ended mode!
} rba_AdcDs_InputReference_ten;

//! \brief The input frequency of the modulator.
//! \note Not used for JDP which allows general setting only (done in boot process).
typedef uint32 rba_AdcDs_ModulatorClock_tuo;

//! \brief The modulator clock divider values.
typedef uint32 rba_AdcDs_Divider_tuo;

//! \brief The input amplification.
typedef enum
{
    RBA_ADCDS_GAIN_1,
    RBA_ADCDS_GAIN_2,
    RBA_ADCDS_GAIN_4,
    RBA_ADCDS_GAIN_8,
    RBA_ADCDS_GAIN_16
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    , RBA_ADCDSJDP_GAIN_16 = 7
#endif
} rba_AdcDs_Gain_ten;

//! \brief The intergration triggers.
typedef enum
{
    RBA_ADCDS_GATE_OFF,                 // IFX: no gating
    RBA_ADCDS_GATE_LINE_0,              // IFX: dsadc_x_trig0
    RBA_ADCDS_GATE_LINE_1,              // IFX: dsadc_x_trig1
    RBA_ADCDS_GATE_EXT_0,               // IFX: port
    RBA_ADCDS_GATE_EXT_1                // IFX: port
} rba_AdcDs_GateLine_ten;

//! \brief The gate level of the channel for service request generation.
typedef enum
{
    RBA_ADCDS_GATE_LEVEL_OFF,           // no service is generated
    RBA_ADCDS_GATE_LEVEL_LOW,           // service request generated on low gate level
    RBA_ADCDS_GATE_LEVEL_HIGH,          // service request generated on high gate level
    RBA_ADCDS_GATE_LEVEL_CONTINUOUS     // service request generated permanently
} rba_AdcDs_GateLevel_ten;

//! \brief The gate source of the channel.
typedef uint32 rba_AdcDs_DecimationRate_tuo;

//! \brief The buffer mode of the result buffers.
typedef enum
{
    RBA_ADCDS_BUFFER_MODE_CIRCULAR,     // Use ring buffer.
    RBA_ADCDS_BUFFER_MODE_LINEAR        // Stop when buffer is full.
} rba_AdcDs_BufferMode_ten;

//! \brief The output mode of the unit.
typedef enum
{
    RBA_ADCDS_OUTPUT_NONE               = 0,    // output not used
    RBA_ADCDS_OUTPUT_DMA                = 1,    // stand alone mode (no GTM use) with DMA
    RBA_ADCDS_OUTPUT_TRIGGER_TIMER      = 2,    // output used for timer trigger TBU_TSU0
    RBA_ADCDS_OUTPUT_TRIGGER_ANGLE      = 4,    // output used for angle trigger TBU_TSU1
    RBA_ADCDS_OUTPUT_TRIGGER_TIMER2     = 8,    // output used for timer trigger TBU_TSU2

    RBA_ADCDS_OUTPUT_TRIGGER_MASK       =   (uint32)RBA_ADCDS_OUTPUT_TRIGGER_TIMER
                                          | (uint32)RBA_ADCDS_OUTPUT_TRIGGER_ANGLE
                                          | (uint32)RBA_ADCDS_OUTPUT_TRIGGER_TIMER2

} rba_AdcDs_OutputMode_ten;

//! \brief The calibration mode of the selected unit(s).
typedef enum
{
    RBA_ADCDS_CALIBRATION_NONE = 0,             // calibration not used
    RBA_ADCDS_CALIBRATION_INIT = 1,             // automatic calibration after end of initialization
    RBA_ADCDS_CALIBRATION_TRIGGERED = 2,        // customer triggered calibration via API call during runtime
    RBA_ADCDS_CALIBRATION_ALL = ((uint32)RBA_ADCDS_CALIBRATION_INIT | (uint32)RBA_ADCDS_CALIBRATION_TRIGGERED)
} rba_AdcDs_CalibrationMode_ten;

//! \brief The FIR filter chain settings.
typedef uint32 rba_AdcDs_FirFilterSettings_tuo;

//! \brief The COMB filter chain settings.
typedef uint32 rba_AdcDs_CombFilterSettings_tuo;

//! \brief Global configuration stuff for ADCDS.
typedef struct
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    rba_AdcDs_ModulatorClock_tuo    clock_uo;               //!< The global clock source.
#else
    rba_AdcDs_Divider_tuo           clkDivider_uo;          //!< The modulator clock divider.
#endif
} rba_AdcDs_Cfg_Global_tst;

//! \brief The configuration parameters of the AdcDs.
typedef struct
{
    rba_AdcDs_DecimationRate_tuo        decimationRate_uo;      //!< The over all decimation rate.

    // !!! JDP: does NOT support separate filter settings at all !!!
    // !!! Setting is relevant for IFX only !!!
    rba_AdcDs_FirFilterSettings_tuo     filterSettingsFir_uo;   //!< The FIR filter settings.
    rba_AdcDs_CombFilterSettings_tuo    filterSettingsComb_uo;  //!< The COMB filter settings.

    uint8                               shiftSettingsFir_u8;    //! Selects the displacement caused by the data shifter at the FIR filter output.
    uint8                               shiftSettingsComb_u8;   //! Selects the displacement caused by the data shifter at the main Comb filter output.

} rba_AdcDs_FilterParameters_tst;

//! \brief The configuration parameters of the AdcDs.
typedef struct
{
    rba_AdcDs_HwUnitType            hwUnit_en;              //!< HW unit ID

    // This entry must contain all ever used channels (bitcoded). It is required for setting the SIUL2 registers to
    // ADC input. The setting has to be pushed to port in configuration run in the future.
    uint16                          channelMask_u16;        //!< Bit mask of the used input channels for this unit.

    uint16                          biasMask_u16;           //!< Bit mask of the biased input channels for this unit (JDP only).

    rba_AdcDs_InputSignal_ten       inputSignal_en;         //!< configured input type
    rba_AdcDs_InputReference_ten    inputReference_en;      //!< configured input reference for single ended signals

    // !!! JDP: does NOT support modulator clock prescaler for each unit !!!
    // !!! Setting is relevant for IFX only !!!
    rba_AdcDs_Divider_tuo           clkDivider_uo;          //!< the modulator clock divider

    uint8                           autoStartFlag_u8;       //!< the flag indicates that this unit has to be started synchronous
    rba_AdcDs_Gain_ten              gain_en;                //!< configured gain
    rba_AdcDs_MuxChannel_ten        muxChannel_en;          //!< channel which is connected to unit per default
    const rba_AdcDs_FilterParameters_tst* filterParameters_pcst;  //!< the filter settings for the Comb/FIR filter

    rba_AdcDs_BufferMode_ten        bufferMode_en;          //!< indicates circular or linear conversion
    rba_AdcDs_GateLine_ten          gateLine_en;            //!< the gate line for generation of service requests
    rba_AdcDs_GateLevel_ten         gateLevel_en;           //!< the gate level for generation of service requests
    uint32                          eventCount_u32;         //!< number of counts between SRN event triggers

    rba_AdcDs_OutputMode_ten        outputMode_en;          //!< trigger and DMA output mode
    rba_Gtm_TimId_ten               gtmTimId_en;            //!< the configured in GTM TIM resource (unit & channel)
    rba_Dma_Id_ten                  dmaGtmId_en;            //!< the configured DMA resource (unit & channel) for GTM result handling.
    rba_Dma_Id_ten                  dmaId_en;               //!< the configured DMA resource (unit & channel) for ADC-DS result handling.

    void                            (*unitNotification_pfct)(void); //!< Pointer to the function which should be called if buffer has been filled.

    // The calibration stuff.
    rba_AdcDs_CalibrationMode_ten   calibrationMode_en;     //!< calibration mode

} rba_AdcDs_Cfg_Unit_tst;


//! \brief The configuration parameters of the AdcDs.
typedef struct
{
    const rba_AdcDs_Cfg_Global_tst*     globalConfig_pcst;
    const rba_AdcDs_Cfg_Unit_tst*       unitConfig_pcst;
    const rba_AdcDs_ResultEntry_tst*    bufferConfig_pcst;
    uint8                               numberOfUnits_u8;
    const uint8*                        indexOfUnits_pcu8;

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    // WORKAROUND for gating of JDP cut1 devices:
    const rba_AdcDsJdp_DmaForGating_tst* rba_AdcDsJdp_DmaForGating_pcst;
#endif

} rba_AdcDs_ConfigType;

// For compatibility to previous versions where the name was incompatible with EcuM.
#define rba_AdcDs_Config_tst        rba_AdcDs_ConfigType;

//- Variables -----------------------------------------------------------------



#endif // RBA_ADCDS_TYPES_H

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
