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

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "Std_Types.h"
#include "rba_AdcDs.h"
#include "rba_BswSrv.h"
#include "rba_Dma.h"
#include "rba_Gtm.h"
#include "rba_AdcDsIfx_Prv.h"
#include "rba_AdcDs_Cfg.h"
#include "rba_Reg.h"
#include RBA_REG_SRC_H

//- Macros --------------------------------------------------------------------

#define RBA_ADCDSIFX_PRV_INIT_DONE          0x01uL
#define RBA_ADCDSIFX_PRV_BUFFER_OK          0x02uL
#define RBA_ADCDSIFX_PRV_IS_INITIALIZED     (RBA_ADCDSIFX_PRV_INIT_DONE | RBA_ADCDSIFX_PRV_BUFFER_OK)

// Common Mode Voltage Selection
// Defines the common mode voltage for the input buffers of a twin-modulator.
#define RBA_ADCDSIFX_PRV_VMVS_1V65          0x00uL    // Voltage A (1.65 V)
#define RBA_ADCDSIFX_PRV_VMVS_2V0           0x01uL    // Voltage B (2.0 V)
#define RBA_ADCDSIFX_PRV_VMVS_2V5           0x02uL    // Voltage C (2.5 V)
#define RBA_ADCDSIFX_PRV_VMVS_MASK          0x03uL

#define RBA_REG_DSADC_MODCFGx_INCFG_INPUT   0x00uL    // Input pin
#define RBA_REG_DSADC_MODCFGx_INCFG_OPEN    0x01uL    // Disconnected (StepA), supply voltage VDDM (from StepB on)
#define RBA_REG_DSADC_MODCFGx_INCFG_VCM     0x02uL    // Common mode voltage VCM
#define RBA_REG_DSADC_MODCFGx_INCFG_RGND    0x03uL    // Reference ground

// Run control for HW unit.
#define RBA_ADCDSIFX_PRV_GLOBRC(unit)       (0x00010001uL << (uint32)(unit))

#define RBA_ADCDSIFX_PRV_MODCFG_MWC         (1uL << RBA_REG_DSADC_MODCFGx_MWC_POS)       // Write control for mode selection.
#define RBA_ADCDSIFX_PRV_MODCFG_DWC         (1uL << RBA_REG_DSADC_MODCFGx_DWC_POS)       // Write control for divider selection.
#define RBA_ADCDSIFX_PRV_MODCFG_INCWC       (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS)     // Write control for input parameters.

#define RBA_ADCDSIFX_PRV_MODCFG_INSEL_MASK      (((1uL << RBA_REG_DSADC_MODCFGx_INSEL_LEN) - 1uL) << RBA_REG_DSADC_MODCFGx_INSEL_POS)
#define RBA_ADCDSIFX_PRV_MODCFG_GAINSEL_MASK    (((1uL << RBA_REG_DSADC_MODCFGx_GAINSEL_LEN) - 1uL) << RBA_REG_DSADC_MODCFGx_GAINSEL_POS)
#define RBA_ADCDSIFX_PRV_MODCFGx_DIVM_MASK      (((1uL << RBA_REG_DSADC_MODCFGx_DIVM_LEN) - 1uL) << RBA_REG_DSADC_MODCFGx_DIVM_POS)
#define RBA_ADCDSIFX_PRV_MODCFGx_INCFGN_MASK    (((1uL << RBA_REG_DSADC_MODCFGx_INCFGN_LEN) - 1uL) << RBA_REG_DSADC_MODCFGx_INCFGN_POS)
#define RBA_ADCDSIFX_PRV_MODCFGx_INCFGP_MASK    (((1uL << RBA_REG_DSADC_MODCFGx_INCFGP_LEN) - 1uL) << RBA_REG_DSADC_MODCFGx_INCFGP_POS)
#define RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK     (RBA_ADCDSIFX_PRV_MODCFGx_INCFGN_MASK | RBA_ADCDSIFX_PRV_MODCFGx_INCFGP_MASK)

// Note that the comb filter mask includes the enable flag.
// If this will not work due to register change an error message is shown.
#if (RBA_REG_DSADC_FCFGCx_CFEN_POS != (RBA_REG_DSADC_FCFGCx_CFMC_POS + 2))
#error "The next defines does not work, change comb filter macros."
#endif
#define RBA_ADCDSIFX_PRV_FGFGCx_CFEN            (1uL << RBA_REG_DSADC_FCFGCx_CFEN_POS)
#define RBA_ADCDSIFX_PRV_FGFGCx_CFMC_MASK       ((((1uL << RBA_REG_DSADC_FCFGCx_CFMC_LEN) - 1uL) << RBA_REG_DSADC_FCFGCx_CFMC_POS) \
                                                | (RBA_ADCDSIFX_PRV_FGFGCx_CFEN))

#define RBA_ADCDSIFX_PRV_FGFGCx_CFMDF_MASK      (((1uL << RBA_REG_DSADC_FCFGCx_CFMDF_LEN) - 1uL) << RBA_REG_DSADC_FCFGCx_CFMDF_POS)
#define RBA_ADCDSIFX_PRV_FCFGMx_FIR0EN          (1uL << RBA_REG_DSADC_FCFGMx_FIR0EN_POS)
#define RBA_ADCDSIFX_PRV_FCFGMx_FIR1EN          (1uL << RBA_REG_DSADC_FCFGMx_FIR1EN_POS)
#define RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK        (RBA_ADCDSIFX_PRV_FCFGMx_FIR0EN | RBA_ADCDSIFX_PRV_FCFGMx_FIR1EN)

#define RBA_ADCDSIFX_PRV_GATE_LINE0         0x00008000uL     // TRSEL == 0 in register DICFGx + write flag
#define RBA_ADCDSIFX_PRV_GATE_LINE1         0x00009000uL     // TRSEL == 1 in register DICFGx + write flag
#define RBA_ADCDSIFX_PRV_GATE_LINE2         0x0000C000uL     // TRSEL == 4 in register DICFGx + write flag
#define RBA_ADCDSIFX_PRV_GATE_LINE3         0x0000D000uL     // TRSEL == 5 in register DICFGx + write flag

#define RBA_ADCDSIFX_PRV_ENABLE_TIM         0x00000001uL     // Enable TIM operation.

// The SRC register, build with macro to keep the code readable.
#define RBA_ADCDSIFX_CREATE_DMA_SRC(dmaChannel_u8, dmaUnit_u8) \
                                  ( (uint32)(dmaChannel_u8)                     /* service request priority nr. */ \
                                  | (3uL << RBA_REG_SRC_TOS_POS)                  /* type of service (here: DMA) */ \
                                  | (1uL << RBA_REG_SRC_CLRR_POS)                 /* clear pending request */ \
                                  | (1uL << RBA_REG_SRC_IOVCLR_POS)               /* clear interrupt overflow bit */ \
                                  | (1uL << RBA_REG_SRC_SWSCLR_POS)               /* clear SW sticky bit */ \
                                  | (1uL << RBA_REG_SRC_SRE_POS))                 /* enable service */

// Macro for clearing all the error notifications inside SRN.
#define RBA_ADCDSIFX_CLEAR_SRN_ERRORS  (  (1uL << RBA_REG_SRC_CLRR_POS) \
                                        | (1uL << RBA_REG_SRC_IOVCLR_POS) \
                                        | (1uL << RBA_REG_SRC_SWSCLR_POS))

// Macro for evaluating error flags inside SRN.
#define RBA_ADCDSIFX_SRN_ERROR_MASK    (  (1uL << RBA_REG_SRC_IOV_POS) \
                                        | (1uL << RBA_REG_SRC_SRR_POS))

// Values of modulator frequency from data sheet.
#define RBA_ADCDSIFX_FRQ_MOD_MIN                        10uL      // Minimum of modulator frequency (MHz).
#define RBA_ADCDSIFX_FRQ_MOD_MAX                        20uL      // Maximum of modulator frequency (MHz), based on internal information from Infineon.
#define RBA_ADCDSIFX_FRQ_CRYSTAL                        20uL      // The frequency of the quartz (MHz).
#define RBA_ADCDSIFX_FRQ_FLEXRAY                        80uL      // The frequency of the FlexRay (MHz).

// Calculate modulator clock divider for compare.
// If the divider has a remainder the value is ok, otherwise subtract 1. This is required because
// the resultant sigma delta ADC clock will have a period ((DIV + 1) * 2) times of auxiliary clock.
#define RBA_ADCDSIFX_CALC_DIVIDER(frqIn, frqMod)        ((((frqIn) / (frqMod)) - ((((frqIn) % (frqMod)) != 0uL) ? 0uL : 1uL)) / 2uL)

// There is a special gain calibration divider for IFX which scales the results
// to the 95% range of the JDP. The uncalibrated factor is 31129/RANGE.
// See calibration rba_AdcDsIfx_Prv_GainCorrection_st (RANGE) and docs.
#define RBA_ADCDSIFX_GAIN_CALC_CORRECTION(value)        (((RBA_ADCDS_GAIN_CALIBRATION_DIVIDER * 31129uL) + ((value)/2uL)) / (value))
#define RBA_ADCDSIFX_IMPROVED_GAIN_CALC_CORR(value)     (((RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER * 31129uL) + ((value)/2uL)) / (value))

// The absolute maximum of sample time before timeout error will break calibration part.
#define RBA_ADCDSIFX_CALIB_TIMEOUT_TICKS                (MCU_RB_US_TO_TICKS(2000uL))

// The upper and lower bound of the gain factor
#define RBA_ADCDSIFX_GAIN_CALIBRATION_DEVIATION         10uL // in %
#define RBA_ADCDSIFX_GAIN_CALIBRATION_DIVIDER_MIN(val)  ((val) - ((val)/RBA_ADCDSIFX_GAIN_CALIBRATION_DEVIATION))
#define RBA_ADCDSIFX_GAIN_CALIBRATION_DIVIDER_MAX(val)  ((val) + ((val)/RBA_ADCDSIFX_GAIN_CALIBRATION_DEVIATION))

// The upper and lower bound of the offset is 1% (uncalibrated accuracy is 0.4%)
#define RBA_ADCDSIFX_RANGE_MAX                          (2uL * 22663uL)             // take care that result is -22663...+22663 --> multiply with 2
#define RBA_ADCDSIFX_OFFSET_CALIBRATION_MIN(value)      ((sint16)(value) - (sint16)(RBA_ADCDSIFX_RANGE_MAX / 100uL))
#define RBA_ADCDSIFX_OFFSET_CALIBRATION_MAX(value)      ((sint16)(value) + (sint16)(RBA_ADCDSIFX_RANGE_MAX / 100uL))

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

// The steps of the internal calibration state machine driven by ISR callback.
typedef enum
{
    RBA_ADCDSIFX_STEP_IDLE,
    RBA_ADCDSIFX_STEP_GAIN,
    RBA_ADCDSIFX_STEP_OFFSET
} rba_AdcDsIfx_CalibStep_ten;

//- Variables -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

// Local pointer to configuration.
const rba_AdcDs_ConfigType* rba_AdcDsIfx_Config_pcst;

// The info table where values should be written to.
// This will be created and it's length must match all available hardware units.
rba_AdcDs_InfoEntry_tst rba_AdcDsIfx_infoTable_st[RBA_ADCDSIFX_NUM_UNITS];

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
static rba_AdcDsIfx_CalibStep_ten rba_AdcDsIfx_CalibStep_en = RBA_ADCDSIFX_STEP_IDLE;
#endif

#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"


//- Local functions ------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

#if (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)
static void rba_AdcDsIfx_StartupCalibration(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
#endif

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
static Std_ReturnType rba_AdcDsIfx_PrepareAndStartCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsIfx_PrepareAndStartGainMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsIfx_PrepareAndStartOffsetMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsIfx_EvaluateGainMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsIfx_EvaluateOffsetMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsIfx_FinalizeCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
static void rba_AdcDsIfx_EvaluateCalibrationResults(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);

// Switch to next calibration step. Desired step depends on uc-step.
// @p: unit_pcst - pointer to configuration
// @r: none
LOCAL_INLINE void rba_AdcDsIfx_Prv_SwitchToNextCalibStep(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

    rba_AdcDsIfx_EvaluateOffsetMeasurement(unit_pcst);
    rba_AdcDsIfx_PrepareAndStartGainMeasurement(unit_pcst);

#else

    rba_AdcDsIfx_EvaluateGainMeasurement(unit_pcst);
    rba_AdcDsIfx_PrepareAndStartOffsetMeasurement(unit_pcst);

#endif
}

// Perfom timeout measurement.
// @p: none
// @r: none
LOCAL_INLINE void rba_AdcDsIfx_Prv_WaitForMeasurement(rba_AdcDs_HwUnitType hwUnit_en)
{
    uint32 timeoutTicks_u32 = Mcu_Rb_GetSysTicks();
    while (rba_AdcDsIfx_Prv_IsMeasurementFinished() == E_NOT_OK)
    {
        /* MR12 RULE 10.4 VIOLATION:
           ignore this for first time... must be changed outside this driver */
        if ((Mcu_Rb_GetSysTicks() - timeoutTicks_u32) > RBA_ADCDSIFX_CALIB_TIMEOUT_TICKS)
        {
            /* MR12 RULE 10.1, 10.3 VIOLATION:
               Enum variable calibState_en is used as bitfield with bit-coded information
               about the state of calibration. The absolute value of the variable is not
               of interest. */
            if (rba_AdcDsIfx_CalibStep_en == RBA_ADCDSIFX_STEP_OFFSET)
            {
                rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_TIMEOUT;
            }
            else
            {
                rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_TIMEOUT;
            }
            break;
        }
    }
}
#endif

// For DMA transfers the number of toggling address bits will be limited for safe operation.
// This helper function calculates the changing bits next to following 2**n buffer size.
// @p: bufferLength_u32 - the length of the DMA buffer
// @p: dataWidth_u32 - the transfer data width (8Bit -> 1; 16Bit -> 2; 32Bit -> 4) given by sizeof operator
// @r: the number of toggling address bits
LOCAL_INLINE uint32 rba_AdcDsIfx_Prv_GetNumberOfTogglingDmaAddressBits(const uint32 bufferLength_u32, const uint32 dataWidth_u32)
{
    uint32 tmpBufferLength_u32 = 1;

    // The number of toggling bits to represent one transfer in format of data width.
    uint32 togglingBits_u32 = dataWidth_u32 >> 1uL;

    // Calculates the number of bits which may change. Note that check for overflow is not required,
    // there is not enough RAM available on devices.
    while (bufferLength_u32 > tmpBufferLength_u32)
    {
        togglingBits_u32++;
        tmpBufferLength_u32 <<= 1uL;
    }

    return togglingBits_u32;
}

//- Functions -----------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//! \brief Initialize processor specific stuff.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param configuration_pcst: Pointer to post-build configuration.
//!
//! \return E_OK if the initialization was successful, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post AdcDsIfx is ready for use.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Init(const rba_AdcDs_ConfigType* configuration_pcst)
{
    Std_ReturnType retValue_uo = E_OK;
    rba_AdcDs_Cfg_UnitNumber_ten unitIndex_en;
    uint32 syncStartChannels_u32 = 0;

    // Common settings
    ///////////////////
    rba_AdcDsIfx_Config_pcst = configuration_pcst;

    // Register access requires supervisor mode and released endinit protection.
    Mcu_Rb_ResetEndInit();
    ADCDS.CMN.CLC = 0x00000008;             // CLC.DISR => 0 [enable module], CLC.EDIS => 1 [disregard sleep mode control]
    Mcu_Rb_SetEndInit();                    // Switch register protection on.

    // Select the clock according to configuration.
    ADCDS.CMN.GLOBCFG = configuration_pcst->globalConfig_pcst->clock_uo;

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

    // Dithering setting in IGCFG available from DEV2_B, DEV3_D and DEV4_B on
    ADCDS.CMN.IGCFG =   (1uL << RBA_REG_DSADC_IGCFG_WREN_POS)
                      | (3uL << RBA_REG_DSADC_IGCFG_DITRIM_POS);
#endif

    // Unit settings.
    //////////////////
    /* MR12 RULE 10.1 VIOLATION:
       It is ensured by enum definition that the enum constants start with 0.
       Increment operation therefore starts with 0 in this for-loop context. */
    for (unitIndex_en = RBA_ADCDS_CFG_RBA_ADCDSHWUNIT_FIRST_UNIT; (uint8)unitIndex_en < configuration_pcst->numberOfUnits_u8; unitIndex_en++)
    {
        // Indicates use of linked DMA channel.
        boolean useLinkedDma_b = FALSE;

        // Number of bits which may change for DMA transfer.
        uint32 cbld_u32;

        Std_ReturnType tmpValue_uo;
        const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &configuration_pcst->unitConfig_pcst[unitIndex_en];
        rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;
        uint8 dmaUnit_u8 = 0;
        uint8 dmaChannel_u8 = 0;
        uint8 gtmDmaUnit_u8 = 0;        // initialization prevents MISRA warning which is not relevant in implementation
        uint8 gtmDmaChannel_u8 = 0;     // initialization prevents MISRA warning which is not relevant in implementation
        uint32 eventCount_u32 = unit_pcst->eventCount_u32;

        // Disable all direct interrupts which might be set from OS configuration.
        // Without any other settings a software interrupt may come after each measurement which may result
        // in system overload. This is avoided here.
        SRC.DSADCSRM[hwUnit_en].SRM &= ~RBA_REG_SRC_SRE_MSK;

        // Copy configuration to local data.
        /////////////////////////////////////
        rba_AdcDsIfx_infoTable_st[hwUnit_en].unit_u32 = (uint32)unitIndex_en;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferSize_u32 = configuration_pcst->bufferConfig_pcst[unitIndex_en].bufferSize_u32;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferPtr_st.adcValue_puo = configuration_pcst->bufferConfig_pcst[unitIndex_en].bufferPtr_st.adcValue_puo;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferPtr_st.gtmValue_puo = configuration_pcst->bufferConfig_pcst[unitIndex_en].bufferPtr_st.gtmValue_puo;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = rba_AdcDsIfx_Prv_GetNominalGainCorrectionValue(unit_pcst->filterParameters_pcst->decimationRate_uo);
        rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = rba_AdcDsIfx_Prv_GetImprovedNominalGainCorrectionValue(unit_pcst->filterParameters_pcst->decimationRate_uo);
        // Note that this correction will remain 0 always. Register OFFM is used to compensate offset.
        rba_AdcDsIfx_infoTable_st[hwUnit_en].offsetCorrection_s32 = 0;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_INITIALIZED;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en = RBA_ADCDS_CALIB_DEFAULT;

        // Set complete configuration.
        ///////////////////////////////
        tmpValue_uo = rba_AdcDsIfx_SetInputSignal(unitIndex_en, unit_pcst->inputSignal_en, unit_pcst->inputReference_en);
        tmpValue_uo |= rba_AdcDsIfx_SetModulatorClockDivider(unitIndex_en, unit_pcst->clkDivider_uo);
        tmpValue_uo |= rba_AdcDsIfx_SetGain(unitIndex_en, unit_pcst->gain_en);

        // Prevent the next call from TRAP if configuration is wrong.
        if (unit_pcst->filterParameters_pcst != NULL_PTR)
        {
            tmpValue_uo |= rba_AdcDsIfx_SetFilterParameters(unitIndex_en, unit_pcst->filterParameters_pcst);
        }
        else
        {
            tmpValue_uo = E_NOT_OK;
        }

        // Do not evaluate return value, function is called for every unit regardless of multiplexer capability.
        (void)rba_AdcDsIfx_SetMuxChannel(unitIndex_en, unit_pcst->muxChannel_en);

        if (tmpValue_uo != E_OK)
        {
            // Something went wrong.
            retValue_uo = E_NOT_OK;
            RBA_BSWSRV_DEBUG_HALT();
        }

        // Configure demodulator inputs TRSEL register.
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)
        // - direct clock, sample trigger on every falling edge (Early Problem Notification: DSADC_TC.H005)
        ADCDS.UNIT[hwUnit_en].DICFG = 0x80200000uL;
#else
        // - direct clock, sample trigger on every rising edge
        ADCDS.UNIT[hwUnit_en].DICFG = 0x80100000uL;
#endif
        // - the TRSEL of the register is used for gating the service requests
        switch (unit_pcst->gateLine_en)
        {
            case RBA_ADCDS_GATE_LINE_0:
                ADCDS.UNIT[hwUnit_en].DICFG |= RBA_ADCDSIFX_PRV_GATE_LINE0;
                break;

            case RBA_ADCDS_GATE_LINE_1:
                ADCDS.UNIT[hwUnit_en].DICFG |= RBA_ADCDSIFX_PRV_GATE_LINE1;
                break;

            case RBA_ADCDS_GATE_EXT_0:
                ADCDS.UNIT[hwUnit_en].DICFG |= RBA_ADCDSIFX_PRV_GATE_LINE2;
                break;

            case RBA_ADCDS_GATE_EXT_1:
                ADCDS.UNIT[hwUnit_en].DICFG |= RBA_ADCDSIFX_PRV_GATE_LINE3;
                break;

            case RBA_ADCDS_GATE_OFF:
            default:
                break;
        }

        // Eliminate systematic offset
        ADCDS.UNIT[hwUnit_en].OFFM = rba_AdcDsIfx_Prv_GetNominalOffset(unit_pcst->filterParameters_pcst->decimationRate_uo);

        // If there is no event count use buffer length as notification.
        if (eventCount_u32 == 0uL)
        {
            eventCount_u32 = rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferSize_u32;
        }

        // Set GTM connection for angle/timer capture.
        ///////////////////////////////////////////////
        if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
        {
            uint8 gtmModuleNum_u8;
            uint8 gtmChannelNum_u8;

            // Grab the TIM before DMA settings will be done.
            /* MR12 RULE 13.5 VIOLATION:
               Function free of side effects, returns internal information only. */
            if ((rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
                 && (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &gtmDmaUnit_u8, &gtmDmaChannel_u8) == E_OK))
            {
                // First activate the TIM for the configured purpose.
                //////////////////////////////////////////////////////
                // - TIM_MODE is input event mode (TIEM)
                // - GPR0_SEL is TBU_TS0 for time stamp
                // - GPR0_SEL is TBU_TS1 for angle detection
                // - GPR0_SEL is TBU_TS2 for time stamp 2
                switch (unit_pcst->outputMode_en)
                {
                    case RBA_ADCDS_OUTPUT_TRIGGER_TIMER:
                        GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL =   (2uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS)   // TIM mode is TIEM
                                                                             | (0uL << RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS);  // TBU_TS0 on GPR0_SEL
                        break;

                    case RBA_ADCDS_OUTPUT_TRIGGER_ANGLE:
                        GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL =   (2uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS)   // TIM mode is TIEM
                                                                             | (1uL << RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS);  // TBU_TS1 on GPR0_SEL
                        break;

                    case RBA_ADCDS_OUTPUT_TRIGGER_TIMER2:
                        GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL =   (2uL << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS)   // TIM mode is TIEM
                                                                             | (2uL << RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS);  // TBU_TS2 on GPR0_SEL
                        break;

                    default:
                        break;
                }

#ifndef RBA_ADCDS_TIM0_HIGHRES_ENABLED
                // Select higher 24 bits of timebase unit always. This only affetcs TIM0 but can be applied to all other
                // TIMs in general because bit 7 of CTRL register has no special function (is reserved) for all other
                // TIMs. This is confirmed by the GTM development department.
                GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL |= (1uL << RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_POS);
#endif

                // DMA unit not used for IFX B step and later -> get rid of compiler warning
                (void)gtmDmaUnit_u8;

                // Source address for DMA is the TIM GPR0 register (see upper initialization).
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Pointer assignment to a register requires cast. */
                DMA.CH[gtmDmaChannel_u8].SADR = (uint32)&GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].GPR0;

                // Set address write handling:
                // - interrupt trigger is generated for every move which is required for linked DMA channel
                // - source address fix, decrement destination only (see DADR setting)
                // - let all destination bits change within the 2**n buffer size
                // - shadow address n.u.
                cbld_u32 = rba_AdcDsIfx_Prv_GetNumberOfTogglingDmaAddressBits(rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferSize_u32, sizeof(rba_AdcDs_GtmValue_tuo));
                DMA.CH[gtmDmaChannel_u8].ADICR =   (2uL << RBA_REG_DMA_ADICRx_INTCT_POS)       // Interrupt trigger is generated for complete transfer.
                                                 | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)        // Enable destination circular buffer
                                                 | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)        // Enable source circular buffer
                                                 | (0uL << RBA_REG_DMA_ADICRx_SHCT_POS)        // Shadow address register n.u.
                                                 | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)        // Increment destination address
                                                 | (cbld_u32 << RBA_REG_DMA_ADICRx_CBLD_POS);

                // Destination is buffer.
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Pointer assignment to a register requires cast. */
                DMA.CH[gtmDmaChannel_u8].DADR = (uint32)rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferPtr_st.gtmValue_puo;

                // Set DMA transfer mode and transfer counter:
                // - transfer 1 block with 1 move, 32 bit (depends on rba_AdcDs_GtmValue_tuo)
                // - channel mode single or continuous
                // - Note: The transfer counter is used for cyclical SRN event generation!
                DMA.CH[gtmDmaChannel_u8].CHCFGR =   (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)   // 2u => 32 bit
                                                  | (eventCount_u32 << RBA_REG_DMA_CHCFGRx_TREL_POS);

                // Channel mode may be single or continuous.
                if (unit_pcst->bufferMode_en == RBA_ADCDS_BUFFER_MODE_CIRCULAR)
                {
                    // Continuous mode operation.
                    DMA.CH[gtmDmaChannel_u8].CHCFGR |= (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS);
                }

                // Enable HW trigger
                DMA.TSR[gtmDmaChannel_u8] = (1u << RBA_REG_DMA_TSRx_ECH_POS);

                // Enable interrupt if either notification or runtime calibration is required.
                if (   (unit_pcst->unitNotification_pfct != NULL_PTR)
                    || (((uint32)unit_pcst->calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_TRIGGERED) > 0uL))
                {
                    // Enable interrupts for CPU0, clear IOV, SWS and SRR.
                    SRC.DMACH[gtmDmaChannel_u8] |=   (1uL << RBA_REG_SRC_SWSCLR_POS)
                                                   | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                                   | (1uL << RBA_REG_SRC_CLRR_POS)
                                                   | (1uL << RBA_REG_SRC_SRE_POS);
                }
                else
                {
                    // No service request.
                    SRC.DMACH[gtmDmaChannel_u8] &= ~(1uL << RBA_REG_SRC_SRE_POS);
                }
            }

            // Mark for special handling of linked DMA channel.
            useLinkedDma_b = TRUE;
        }

        // Set DMA for buffer mode.
        ////////////////////////////
        /* MR12 RULE 13.5 VIOLATION:
           Function free of side effects, returns internal information only. */
        if ((unit_pcst->outputMode_en != RBA_ADCDS_OUTPUT_NONE)
            && (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK))
        {
            // DMA unit not used for IFX B step and later -> get rid of compiler warning
            (void)dmaUnit_u8;

            // Source address for DMA is the result register of the units main filter.
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               Pointer assignment to a register requires cast. */
            DMA.CH[dmaChannel_u8].SADR = (uint32)&ADCDS.UNIT[hwUnit_en].RESM;

            // Set address write handling:
            // - interrupt trigger is generated if TCOUNT equals IRDV (which is 0 always)
            // - source address fix, decrement destination only (see DADR setting)
            // - let all destination bits change within the 2**n buffer size
            // - shadow address n.u.
            cbld_u32 = rba_AdcDsIfx_Prv_GetNumberOfTogglingDmaAddressBits(rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferSize_u32, sizeof(rba_AdcDs_AdcValue_tuo));
            DMA.CH[dmaChannel_u8].ADICR =   (0x02uL << RBA_REG_DMA_ADICRx_INTCT_POS)     // Interrupt trigger is generated if TCOUNT equals IRDV (which is 0 always)
                                          | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)        // Enable destination circular buffer
                                          | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)        // Enable source circular buffer
                                          | (0uL << RBA_REG_DMA_ADICRx_SHCT_POS)        // Shadow address register n.u.
                                          | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)        // Increment destination address
                                          | (cbld_u32 << RBA_REG_DMA_ADICRx_CBLD_POS);

            // Destination is buffer.
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               Pointer assignment to a register requires cast. */
            DMA.CH[dmaChannel_u8].DADR = (uint32)rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferPtr_st.adcValue_puo;

            // Set DMA transfer mode and transfer counter:
            // - enable hardware triggered transfer
            // - transfer 1 block with 1 move, 16 bit (depends on rba_AdcDs_AdcValue_tuo)
            // - Note: The transfer counter is used for cyclical SRN event generation!
            DMA.CH[dmaChannel_u8].CHCFGR =   (1uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)   // 1u => 16 bit
                                           | (eventCount_u32 << RBA_REG_DMA_CHCFGRx_TREL_POS);

            if (useLinkedDma_b)
            {
                // Now it is requested to use link to secondary DMA via SRN. The use of PRSEL will not
                // work for linear mode because only end of transaction can trigger daisy chain. Therefore
                // the TREL should be 1 for daisy chain which will mismatch the needed function.

                // Interrupt trigger is generated each time the TCOUNT is decremented.
                DMA.CH[dmaChannel_u8].ADICR |= (3uL << RBA_REG_DMA_ADICRx_INTCT_POS);

                // The secondary DMA is linked to the primary DMA via SRN.
                SRC.DMACH[dmaChannel_u8] = RBA_ADCDSIFX_CREATE_DMA_SRC(gtmDmaChannel_u8, gtmDmaUnit_u8);
            }
            else
            {
                // Enable interrupt if either notification or runtime calibration is required.
                if (   (unit_pcst->unitNotification_pfct != NULL_PTR)
                    || (((uint32)unit_pcst->calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_TRIGGERED) > 0uL))
                {
                    // Enable interrupts for CPU0, clear IOV, SWS and SRR.
                    SRC.DMACH[dmaChannel_u8] |=   (1uL << RBA_REG_SRC_SWSCLR_POS)
                                                | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                                | (1uL << RBA_REG_SRC_CLRR_POS)
                                                | (1uL << RBA_REG_SRC_SRE_POS);
                }
                else
                {
                    // No service request.
                    SRC.DMACH[dmaChannel_u8] &= ~(1uL << RBA_REG_SRC_SRE_POS);
                }
            }

            // Channel mode may be single or continuous.
            if (unit_pcst->bufferMode_en == RBA_ADCDS_BUFFER_MODE_CIRCULAR)
            {
                // Continuous mode operation.
                DMA.CH[dmaChannel_u8].CHCFGR |= (1uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS);
            }

            // Enable HW trigger
            DMA.TSR[dmaChannel_u8] = (1u << RBA_REG_DMA_TSRx_ECH_POS);

            // Put DMA service handling to AdcDs interrupt request node.
            SRC.DSADCSRM[hwUnit_en].SRM = (uint32)RBA_ADCDSIFX_CREATE_DMA_SRC(dmaChannel_u8, dmaUnit_u8);
        }

#if (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)
        if (((uint32)unit_pcst->calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_INIT) > 0uL)
        {
            rba_AdcDsIfx_StartupCalibration(unitIndex_en);
        }
#endif

        // Handling required for automatic start of selected channels
        //////////////////////////////////////////////////////////////
        if (unit_pcst->autoStartFlag_u8 == 0x01u)
        {
            // Mark for final start.
            syncStartChannels_u32 |= (uint32)RBA_ADCDSIFX_PRV_GLOBRC(unit_pcst->hwUnit_en);
            rba_AdcDsIfx_infoTable_st[unit_pcst->hwUnit_en].state_en = RBA_ADCDS_STATE_RUNNING;

            // Handle TIM. Gtm initialization must run before this.
            if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
            {
                uint8 gtmModuleNum_u8;
                uint8 gtmChannelNum_u8;

                // Start & enable the TIM.
                if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
                {
                    // Start.
                    GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_NOTIFY |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
                    GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_EN |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS;
                    // Enable.
                    GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL |= RBA_ADCDSIFX_PRV_ENABLE_TIM;
                }
            }
        }
    }

    // Finally do a synchronous start of the collected channels.
    /////////////////////////////////////////////////////////////
    ADCDS.CMN.GLOBRC |= syncStartChannels_u32;

    return retValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Unitialize driver specific stuff.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param none
//!
//! \return E_OK: if driver is set to uninitialized state
//!         E_NOT_OK: if driver is in uninitialized state already
//!
//! \pre none
//!
//! \post AdcDs is ready for use.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_DeInit(void)
{
    Std_ReturnType retValue_uo = E_NOT_OK;

    return retValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Switch input to different signal line types. This will be used for
//! error detection (short circuit) of the input lines.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param inputSignalType_en: Select either single ended input or differential
//! line input.
//! \param inputReference_en: reference level for single ended inputs
//!
//! \return E_OK if the input has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post see note above
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_SetInputSignal(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_InputSignal_ten inputSignal_en, rba_AdcDs_InputReference_ten inputReference_en)
{
    Std_ReturnType returnValue_uo = E_OK;
    uint32 modcfgCopy;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Set all inputs to reference ground. Unused input remains there.
    modcfgCopy = ADCDS.UNIT[hwUnit_en].MODCFG | RBA_ADCDSIFX_PRV_MODCFG_INCWC | RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK;

    // Common mode voltage setting.
    // Note: Due to the pair-coupled structure of the on-chip twin-modulators, the common mode voltage and the
    //       configuration features are selected for each modulator pair. Therefore, bitfields CMVS and MCFG are active
    //       in registers MODCFG for even channels only. Each bitfield controls the modulator of its own channel and the
    //       modulator of the next higher channel.
    //       For example, MODCFG0.CMVS controls the modulators of channel 0 and channel 1, MODCFG1.CMVS has
    //       no function.
    if (((uint32)hwUnit_en & 0xFEuL) == (uint32)hwUnit_en)
    {
        modcfgCopy &= ~(RBA_ADCDSIFX_PRV_VMVS_MASK << RBA_REG_DSADC_MODCFGx_CMVS_POS);
        switch (inputReference_en)
        {
            case RBA_ADCDS_REFERENCE_VCM:
                modcfgCopy |= RBA_ADCDSIFX_PRV_MODCFG_MWC | (RBA_ADCDSIFX_PRV_VMVS_2V5 << RBA_REG_DSADC_MODCFGx_CMVS_POS);
                break;

            case RBA_ADCDS_REFERENCE_VCM_2V0:
            default:
                modcfgCopy |= RBA_ADCDSIFX_PRV_MODCFG_MWC | (RBA_ADCDSIFX_PRV_VMVS_2V0 << RBA_REG_DSADC_MODCFGx_CMVS_POS);
                break;
        }
    }
    else
    {
        // The reference of the even converter is set, too. So there is no further dummy configuration needed.
        // Note that the config build will check equal setting if both channels are used.
        ///////////////////////////////////////////////////////////////////////////////////////////////////////
        uint32 hwUnitEven_u32 = (uint32)hwUnit_en & 0xFEuL;
        uint32 modcfgCopyEven = ADCDS.UNIT[hwUnitEven_u32].MODCFG;
        modcfgCopyEven &= ~(RBA_ADCDSIFX_PRV_VMVS_MASK << RBA_REG_DSADC_MODCFGx_CMVS_POS);
        switch (inputReference_en)
        {
            case RBA_ADCDS_REFERENCE_VCM:
                modcfgCopyEven |= RBA_ADCDSIFX_PRV_MODCFG_MWC | (RBA_ADCDSIFX_PRV_VMVS_2V5 << RBA_REG_DSADC_MODCFGx_CMVS_POS);
                break;

            case RBA_ADCDS_REFERENCE_VCM_2V0:
            default:
                modcfgCopyEven |= RBA_ADCDSIFX_PRV_MODCFG_MWC | (RBA_ADCDSIFX_PRV_VMVS_2V0 << RBA_REG_DSADC_MODCFGx_CMVS_POS);
                break;
        }
        ADCDS.UNIT[hwUnitEven_u32].MODCFG |= modcfgCopyEven;
    }

    switch (inputSignal_en)
    {
        case RBA_ADCDS_SINGLE_ENDED_SIGNAL_POS:
            // Set P as input.
            modcfgCopy &= ~RBA_ADCDSIFX_PRV_MODCFGx_INCFGP_MASK;
            if (inputReference_en != RBA_ADCDS_REFERENCE_GND)
            {
                // Measure positive input against VCM
                modcfgCopy &= ~RBA_ADCDSIFX_PRV_MODCFGx_INCFGN_MASK;
                modcfgCopy |= RBA_REG_DSADC_MODCFGx_INCFG_VCM << RBA_REG_DSADC_MODCFGx_INCFGN_POS;
            }
            break;

        case RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG:
            // Set N as input.
            modcfgCopy &= ~RBA_ADCDSIFX_PRV_MODCFGx_INCFGN_MASK;
            if (inputReference_en != RBA_ADCDS_REFERENCE_GND)
            {
                // Measure inverted input against VCM
                modcfgCopy &= ~RBA_ADCDSIFX_PRV_MODCFGx_INCFGP_MASK;
                modcfgCopy |= RBA_REG_DSADC_MODCFGx_INCFG_VCM << RBA_REG_DSADC_MODCFGx_INCFGP_POS;
            }
            break;

        case RBA_ADCDS_DIFFERENTIAL_SIGNAL:
            // Set both P and N as inputs.
            modcfgCopy &= ~RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK;
            break;

        default:
            returnValue_uo = E_NOT_OK;
            break;
    }

    // Write all changes.
    ADCDS.UNIT[hwUnit_en].MODCFG = modcfgCopy | RBA_ADCDSIFX_PRV_MODCFG_INCWC;

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Set modulator clock divider for hardware unit.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param clkDivider_uo: Clock divider for the modulator.
//!
//! \return E_OK if the modulator clock has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Modulator clock is changed.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_SetModulatorClockDivider(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Divider_tuo clkDivider_uo)
{
    Std_ReturnType returnValue_uo = E_OK;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Valid divider values must ensure that modulator frequency is always between 10MHz and 20MHz.
    // Note: 20MHz works for PRE and Step-A (Infineon, although sheet says 12MHz), will be specified from Step-B on.
    //       4MHz (from old manual) is obsolete with new manual, 10MHz required.
    switch (rba_AdcDsIfx_Config_pcst->globalConfig_pcst->clock_uo)
    {

        // gum1lr 16.1.2014: IFX must use FLEXRAY clock always for accuracy.
        /////////////////////////////////////////////////////////////////////
#if 0   // start of unused code section
        case RBA_ADCDSIFX_CLOCK_SYSTEM:
            // System clock (valid scaler depends on RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ)
            if (   (clkDivider_uo < RBA_ADCDSIFX_CALC_DIVIDER(RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ, RBA_ADCDSIFX_FRQ_MOD_MAX))
                || (clkDivider_uo > RBA_ADCDSIFX_CALC_DIVIDER(RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ, RBA_ADCDSIFX_FRQ_MOD_MIN)))
            {
                returnValue_uo = E_NOT_OK;
            }
            break;

        case RBA_ADCDSIFX_CLOCK_OSC:
            // 20MHz osc. (valid scaler 20MHz/1...20MHz/2)
            if (clkDivider_uo > RBA_ADCDSIFX_CALC_DIVIDER(RBA_ADCDSIFX_FRQ_CRYSTAL, RBA_ADCDSIFX_FRQ_MOD_MIN))
            {
                // Frequency is below 4MHz
                returnValue_uo = E_NOT_OK;
            }
            break;
#endif  // end of unused code section

        case RBA_ADCDSIFX_CLOCK_FLEXRAY:
            // 80MHz FlexRay (valid scaler 80MHz/4...80MHz/8)
            if (   (clkDivider_uo < RBA_ADCDSIFX_CALC_DIVIDER(RBA_ADCDSIFX_FRQ_FLEXRAY, RBA_ADCDSIFX_FRQ_MOD_MAX))
                || (clkDivider_uo > RBA_ADCDSIFX_CALC_DIVIDER(RBA_ADCDSIFX_FRQ_FLEXRAY, RBA_ADCDSIFX_FRQ_MOD_MIN)))
            {
                returnValue_uo = E_NOT_OK;
            }
            break;

        default:
            returnValue_uo = E_NOT_OK;
            break;
    }

    if (returnValue_uo == E_OK)
    {
        ADCDS.UNIT[hwUnit_en].MODCFG = RBA_ADCDSIFX_PRV_MODCFG_DWC | ((((uint32)clkDivider_uo) << RBA_REG_DSADC_MODCFGx_DIVM_POS) & RBA_ADCDSIFX_PRV_MODCFGx_DIVM_MASK);
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Set gain for hardware unit.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param gain_en: Gain of the input.
//!
//! \return E_OK if the gain has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Gain is changed.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_SetGain(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Gain_ten gain_en)
{
    Std_ReturnType returnValue_uo = E_OK;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Check for valid values.
    if (gain_en <= RBA_ADCDS_GAIN_16)
    {
        ADCDS.UNIT[hwUnit_en].MODCFG = (RBA_ADCDSIFX_PRV_MODCFG_INCWC
                                        | (ADCDS.UNIT[hwUnit_en].MODCFG & ~RBA_ADCDSIFX_PRV_MODCFG_GAINSEL_MASK)
                                        | ((((uint32)gain_en) << RBA_REG_DSADC_MODCFGx_GAINSEL_POS) & RBA_ADCDSIFX_PRV_MODCFG_GAINSEL_MASK));
    }
    else
    {
        returnValue_uo = E_NOT_OK;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Switch input to one of the multiplexer lines.
//!
//! \note <b>Note this function may be used for special units only.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param muxChannel_en: Select the MUX input.
//!
//! \return E_OK if the MUX has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Input line switched.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_SetMuxChannel(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_MuxChannel_ten muxChannel_en)
{
    Std_ReturnType returnValue_uo = E_OK;
    uint32 muxChannel_u32;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // The number of MUX channels is as follows:
    // HW-Unit2: 2 Channels
    // HW-Unit3: 4 Channels
    // other Units: no MUX
    //////////////////////////////////////////////

    // Map mux channels 0...7 to pairwise switch 0...3.
    muxChannel_u32 = (uint32)muxChannel_en;
    muxChannel_u32 >>= 1uL;

    switch (hwUnit_en)
    {
#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV2_B)
        case RBA_ADCDS_HW_UNIT_0:
#else
        case RBA_ADCDS_HW_UNIT_2:
#endif
#if (RBA_ADCDSIFX_NUM_UNITS > 6)
        case RBA_ADCDS_HW_UNIT_6:
        case RBA_ADCDS_HW_UNIT_7:
        case RBA_ADCDS_HW_UNIT_8:
#endif
            if (muxChannel_u32 < 2uL)
            {
                ADCDS.UNIT[hwUnit_en].MODCFG = (RBA_ADCDSIFX_PRV_MODCFG_INCWC
                                                | (ADCDS.UNIT[hwUnit_en].MODCFG & ~RBA_ADCDSIFX_PRV_MODCFG_INSEL_MASK)
                                                | (((muxChannel_u32) << RBA_REG_DSADC_MODCFGx_INSEL_POS) & RBA_ADCDSIFX_PRV_MODCFG_INSEL_MASK));
            }
            else
            {
                returnValue_uo = E_NOT_OK;
            }
            break;

        case RBA_ADCDS_HW_UNIT_3:
            ADCDS.UNIT[hwUnit_en].MODCFG = (RBA_ADCDSIFX_PRV_MODCFG_INCWC
                                            | (ADCDS.UNIT[hwUnit_en].MODCFG & ~RBA_ADCDSIFX_PRV_MODCFG_INSEL_MASK)
                                            | (((muxChannel_u32) << RBA_REG_DSADC_MODCFGx_INSEL_POS) & RBA_ADCDSIFX_PRV_MODCFG_INSEL_MASK));
            break;

        default:
            returnValue_uo = E_NOT_OK;
            break;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Set filter parameters to HW unit. This is a requirement for testing
//! filter parameters without reconfiguration.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for all the next samples within the group delay of the FIR filter.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be modified.
//! \param filterParameters_st: The filter settings.
//!
//! \return E_OK if the MUX has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Different behaviour of the filters.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_SetFilterParameters(rba_AdcDs_Cfg_UnitNumber_ten unit_en, const rba_AdcDs_FilterParameters_tst* filterParameters_pcst)
{
    Std_ReturnType returnValue_uo = E_OK;
    rba_AdcDs_DecimationRate_tuo decimationRate_uo = filterParameters_pcst->decimationRate_uo;

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Filter configuration: Main filter chain
    ADCDS.UNIT[hwUnit_en].FCFGM = ((uint32)filterParameters_pcst->filterSettingsFir_uo)
                                  | (((uint32)filterParameters_pcst->shiftSettingsFir_u8) << RBA_REG_DSADC_FCFGMx_DSH_POS)
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)
                                  ;
#else
                                  | (1uL << RBA_REG_DSADC_FCFGMx_FSH_POS);
#endif

    // Adjust decimation rate to filter settings.
    switch (ADCDS.UNIT[hwUnit_en].FCFGM & RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK)
    {
        case RBA_ADCDSIFX_PRV_FCFGMx_FIR0EN:
        case RBA_ADCDSIFX_PRV_FCFGMx_FIR1EN:
            decimationRate_uo /= 2uL;                                         // one FIR selected
            break;

        case RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK:
            decimationRate_uo /= 4uL;                                         // both FIR selected
            break;

        default:                                                            // no FIR selected
            break;
    }

    // Modify for valid rates only.
    if ((decimationRate_uo >= 4uL) && (decimationRate_uo <= 256uL))
    {
        // Note: Not all parameters contained in filter settings.
        // Implement some fix settings for compatibility with JDP.

        // Service request generation depends on unit setting. Unfortunately the setting is in
        // filter configuration. So it is evaluated here.
        uint32 gateLevel_u32 = 0;
        switch (rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].gateLevel_en)
        {
            case RBA_ADCDS_GATE_LEVEL_OFF:           // no service is generated
                // Nothing to do, 0 is default.
                break;

            case RBA_ADCDS_GATE_LEVEL_LOW:           // service request generated on low gate level
                gateLevel_u32 = 0x02u << RBA_REG_DSADC_FCFGCx_SRGM_POS;
                break;

            case RBA_ADCDS_GATE_LEVEL_HIGH:          // service request generated on high gate level
                gateLevel_u32 = 0x01u << RBA_REG_DSADC_FCFGCx_SRGM_POS;
                break;

            case RBA_ADCDS_GATE_LEVEL_CONTINUOUS:    // service request generated permanently
            default:
                gateLevel_u32 = 0x03u << RBA_REG_DSADC_FCFGCx_SRGM_POS;
                break;
        }

        // Filter configuration: Main comb filter
        ADCDS.UNIT[hwUnit_en].FCFGC = (((uint32)filterParameters_pcst->filterSettingsComb_uo) << RBA_REG_DSADC_FCFGCx_CFMC_POS) // CombF filter enable.
                                      | (((uint32)filterParameters_pcst->shiftSettingsComb_u8) << RBA_REG_DSADC_FCFGCx_MFSC_POS)
                                      | gateLevel_u32                                                       // Service request according to configuration.
                                      | (((decimationRate_uo) - 1uL) << RBA_REG_DSADC_FCFGCx_CFMDF_POS)       // Adjust decimation for FIR0/1 enabled.
                                      | (((decimationRate_uo) - 1uL) << RBA_REG_DSADC_FCFGCx_CFMSV_POS);      // Decimation counter start value.

        // Filter configuration: Auxiliary filter - not used.
        ADCDS.UNIT[hwUnit_en].FCFGA = 0;
    }
    else
    {
        returnValue_uo = E_NOT_OK;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Enable DS unit - and TIM if neccessary.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be enabled.
//!
//! \return E_OK if the unit is enabled, E_NOT_OK if it has already been enabled before.
//!
//! \pre Interrupts must be allowed to get results.
//!
//! \post Data will be written to buffer.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_EnableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;
    boolean errorDetected_b = FALSE;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        uint8 gtmModuleNum_u8;
        uint8 gtmChannelNum_u8;

        // Start & enable the TIM.
        if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
        {
            // Start.
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_NOTIFY |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].IRQ_EN |= 1uL << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS;
            // Enable.
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL |= RBA_ADCDSIFX_PRV_ENABLE_TIM;
        }
        else
        {
            // Must not enable ADCDS.
            errorDetected_b = TRUE;
        }
    }

    if (!errorDetected_b)
    {
        // Enable ADCDS.
        uint32 tmpValue_u32 = RBA_ADCDSIFX_PRV_GLOBRC(unit_pcst->hwUnit_en);
        if ((ADCDS.CMN.GLOBRC & tmpValue_u32) != tmpValue_u32)
        {
            ADCDS.CMN.GLOBRC |= tmpValue_u32;
            rba_AdcDsIfx_infoTable_st[unit_pcst->hwUnit_en].state_en = RBA_ADCDS_STATE_RUNNING;
            returnValue_uo = E_OK;
        }
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Disable DS unit - and TIM if neccessary.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit which should be disabled.
//!
//! \return E_OK if the unit is enabled, E_NOT_OK if it has already been enabled before.
//!
//! \pre none
//!
//! \post Data conversion is stopped.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_DisableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];
    uint32 tmpValue_u32;

    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        uint8 gtmModuleNum_u8;
        uint8 gtmChannelNum_u8;

        // Disable the TIM.
        if (rba_Gtm_GetTimIdx(unit_pcst->gtmTimId_en, &gtmModuleNum_u8, &gtmChannelNum_u8) == E_OK)
        {
            GTM.TIM[gtmModuleNum_u8].CH[gtmChannelNum_u8].CTRL &= ~RBA_ADCDSIFX_PRV_ENABLE_TIM;
        }
    }

    // Stop ADCDS if started.
    tmpValue_u32 = RBA_ADCDSIFX_PRV_GLOBRC(unit_pcst->hwUnit_en);
    if ((ADCDS.CMN.GLOBRC & tmpValue_u32) == tmpValue_u32)
    {
        ADCDS.CMN.GLOBRC &= ~tmpValue_u32;
        rba_AdcDsIfx_infoTable_st[unit_pcst->hwUnit_en].state_en = RBA_ADCDS_STATE_STOPPED;
        returnValue_uo = E_OK;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Restart DS unit. The all DMAs will be reset and the error flags are
//! cleared. Call this function after any error has been detected. For start
//! of new measurement cycle call rba_AdcDsIfx_StartNewCycle.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Logical unit which should be restarted.
//!
//! \return E_OK always
//!
//! \pre none
//!
//! \post Data conversion is stopped.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_RestartUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_OK;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    // Reset all errors
    (void)rba_AdcDsIfx_GetAndResetLastError(unit_en);
    (void)rba_AdcDsIfx_ClearCycleCounterOverflow(unit_en);

    // Restart all DMA channels (parameter TRUE)
    rba_AdcDsIfx_Prv_StartNewCycle(unit_pcst, TRUE);

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get signal polarity for differential input mode.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param none
//!
//! \return 1 or -1 depending on signal polarity of differential input mode.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
sint32 rba_AdcDsIfx_GetDifferentialSignalPolarity(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Get related signal configuration.
    uint32 signalConf_u32 = ADCDS.UNIT[hwUnit_en].MODCFG & RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK;

    // Signal polarity is 1 for IFX if the positive value is the input pin.
    // If negative input line is input and there is no differential measurement return -1.
    return (((signalConf_u32 & RBA_ADCDSIFX_PRV_MODCFGx_INCFGN_MASK) == 0uL) && ((signalConf_u32 & RBA_ADCDSIFX_PRV_MODCFGx_INCFGP_MASK) != 0uL)) ? -1 : 1;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get output settling delay in nanoseconds. Use this value to get the
//! delay before the converter has stable conversion signal.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Output settling delay in nanoseconds.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsIfx_GetOutputSettlingDelay(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // Group Delay Summary
    // Filter Chain Element     Delay [tMOD]    Notes
    // ------------------------------------------------------------------------------------------------
    // On-chip modulator        7               Delay of analog frontend
    // CIC1                     1 x N / 2
    // CIC2                     2 x N / 2
    // CIC3                     3 x N / 2
    // CICF                     2 x (N+1) / 2
    // FIR0                     8 x N / 2       To be added to CIC delay
    // FIR1*                    28 x N          If FIR0 is active: To be added to CIC / FIR0 delay
    // FIR1*                    28 x N / 2      If FIR0 is NOT active: To be added to CIC / FIR0 delay
    // OC                       0
    // Integrator               X               Depending on the selected number of
    //                                          discarded and integrated values
    // Offset correction        0
    //
    // "N" indicates the selected oversampling rate (decimation
    // factor) of the CIC filter. Delays are listed in modulator clock cycles.
    ////////////////////////////////////////////////////////////////////////////////////////////////////

    uint32 clockDivider_u32;
    uint32 delay_u32 = 7;                                   // On-chip modulator value, see table
    uint32 frequency_u32 = 1;                               // no zero division!

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Get comb filter decimation factor "N".
    uint32 decimationFactor_u32 = (ADCDS.UNIT[hwUnit_en].FCFGC & RBA_ADCDSIFX_PRV_FGFGCx_CFMDF_MASK) + 1uL;

    // The comb filter has different delays, depends on setting.
    switch ((ADCDS.UNIT[hwUnit_en].FCFGC & RBA_ADCDSIFX_PRV_FGFGCx_CFMC_MASK) >> RBA_REG_DSADC_FCFGCx_CFMC_POS)
    {
        case RBA_ADCDSIFX_COMB_FILTER_COMB1:
            delay_u32 += decimationFactor_u32 / 2uL;          // 1 x N / 2
            break;

        case RBA_ADCDSIFX_COMB_FILTER_COMB2:
            delay_u32 += decimationFactor_u32;              // 2 x N / 2
            break;

        case RBA_ADCDSIFX_COMB_FILTER_COMB3:
            delay_u32 += (3uL * decimationFactor_u32) / 2uL;    // 3 x N / 2
            break;

        case RBA_ADCDSIFX_COMB_FILTER_COMBF:
            delay_u32 += decimationFactor_u32 + 1uL;          // 2 x (N+1) / 2
            break;

        default:
            break;
    }

    switch (ADCDS.UNIT[hwUnit_en].FCFGM & RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK)
    {
        case RBA_ADCDSIFX_PRV_FCFGMx_FIR0EN:
            delay_u32 += 4uL * decimationFactor_u32;          // 8 x N / 2 (FIR0 only)
            break;

        case RBA_ADCDSIFX_PRV_FCFGMx_FIR1EN:
            delay_u32 += 14uL * decimationFactor_u32;         // 28 x N / 2 (FIR1 only)
            break;

        case RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK:
            delay_u32 += (4uL + 28uL) * decimationFactor_u32;   // (8 x N / 2) + (28 x N) (FIR0 and FIR1)
            break;

        default:                                            // no FIR selected
            break;
    }

    // WORKAROUND: It is assumed that the clocks have the frequency said in the comments.
    switch (rba_AdcDsIfx_Config_pcst->globalConfig_pcst->clock_uo)
    {
        // gum1lr 16.1.2014: IFX must use FLEXRAY clock always for accuracy.
        /////////////////////////////////////////////////////////////////////
#if 0   // start of unused code section
        case RBA_ADCDSIFX_CLOCK_SYSTEM:
            frequency_u32 = RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ;
            break;

        case RBA_ADCDSIFX_CLOCK_OSC:        // 20MHz, ext. quartz frequency
            frequency_u32 = RBA_ADCDSIFX_FRQ_CRYSTAL;
            break;
#endif  // end of unused code section

        case RBA_ADCDSIFX_CLOCK_FLEXRAY:    // 80MHz, FlexRay clock with low jitter
            frequency_u32 = RBA_ADCDSIFX_FRQ_FLEXRAY;
            break;

        case RBA_ADCDSIFX_CLOCK_OFF:        // OFF (Should never happen under normal operation!)
        default:
            delay_u32 = 0;                  // invalidate result
            RBA_BSWSRV_DEBUG_HALT();
            break;
    }

    // Get clock divider ((DIVM + 1) * 2).
    clockDivider_u32 = (((ADCDS.UNIT[hwUnit_en].MODCFG & RBA_ADCDSIFX_PRV_MODCFGx_DIVM_MASK) >> RBA_REG_DSADC_MODCFGx_DIVM_POS) + 1uL) * 2uL;
    // Multiply delay value with clock divider, so the frequency can be used as divider.
    // The factor 1000 comes from conversion of microseconds in nanoseconds.
    return (delay_u32 * 1000uL * clockDivider_u32) / frequency_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get output sample time in nanoseconds.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Output sample time in nanoseconds.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsIfx_GetOutputSampleTime(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // The output sample time has to be calculated because it may be
    // different for each of the units.
    // The formula is:                                                              DIVM: Divider Factor for Modulator Clock
    //          (DIVM + 1) * 2 * (CFMDF + 1) * (FIR0 ? 2 : 1) * (FIR1 ? 2 : 1)      CFMDF: Comb filter decimation factor
    //     ts = --------------------------------------------------------------      FIRx: Setting of affected filter
    //                                    fclk                                      fclk: internal clock source frequency
    //                                                                              ts:  output sample time

    uint32 factor_u32;
    uint32 frequency_u32 = 1;              // no zero division!

    // Get the hardware unit from logical unit.
    rba_AdcDs_HwUnitType hwUnit_en = rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en;

    // Calculate over all divider.
    factor_u32 = (((ADCDS.UNIT[hwUnit_en].MODCFG & RBA_ADCDSIFX_PRV_MODCFGx_DIVM_MASK) >> RBA_REG_DSADC_MODCFGx_DIVM_POS) + 1uL) * 2uL;  // (DIVM + 1) * 2
    factor_u32 *= (ADCDS.UNIT[hwUnit_en].FCFGC & RBA_ADCDSIFX_PRV_FGFGCx_CFMDF_MASK) + 1uL;                                            // * (CFMDF + 1)
    switch (ADCDS.UNIT[hwUnit_en].FCFGM & RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK)
    {
        case RBA_ADCDSIFX_PRV_FCFGMx_FIR0EN:
        case RBA_ADCDSIFX_PRV_FCFGMx_FIR1EN:
            factor_u32 *= 2uL;                                                // one FIR selected
            break;

        case RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK:
            factor_u32 *= 4uL;                                                // both FIR selected
            break;

        default:                                                            // no FIR selected
            break;
    }

    // WORKAROUND: It is assumed that the clocks have the frequency said in the comments.
    switch (rba_AdcDsIfx_Config_pcst->globalConfig_pcst->clock_uo)
    {
        // gum1lr 16.1.2014: IFX must use FLEXRAY clock always for accuracy.
        /////////////////////////////////////////////////////////////////////
#if 0   // start of unused code section
        case RBA_ADCDSIFX_CLOCK_SYSTEM:
            frequency_u32 = RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ;
            break;

        case RBA_ADCDSIFX_CLOCK_OSC:        // 20MHz, ext. quartz frequency
            frequency_u32 = RBA_ADCDSIFX_FRQ_CRYSTAL;
            break;
#endif  // end of unused code section

        case RBA_ADCDSIFX_CLOCK_FLEXRAY:    // 80MHz, FlexRay clock with low jitter
            frequency_u32 = RBA_ADCDSIFX_FRQ_FLEXRAY;
            break;

        case RBA_ADCDSIFX_CLOCK_OFF:        // OFF (Should never happen under normal operation!)
        default:
            factor_u32 = 0;                 // invalidate result
            RBA_BSWSRV_DEBUG_HALT();
            break;
    }

    // The factor 1000 comes from conversion of microseconds in nanoseconds.
    return (factor_u32 * 1000uL) / frequency_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get the last detected error flags and clear all flags. This is
//! useful for the plausability test of the results.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Error flags as bitfield.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
rba_AdcDs_Error_ten rba_AdcDsIfx_GetAndResetLastError(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    rba_AdcDs_Error_ten rba_AdcDs_Error_en = RBA_ADCDS_ERROR_OK;
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Check if second DMA is used and evaluate overflow.
    //////////////////////////////////////////////////////
    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        uint8 gtmDmaUnit_u8;
        uint8 gtmDmaChannel_u8;

        // Check wheter OS is servicing the request of GTM TIM DMA or not.
        if (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &gtmDmaUnit_u8, &gtmDmaChannel_u8) == E_OK)
        {
            (void)gtmDmaUnit_u8;  // DMA unit not used
            if ((SRC.DMACH[gtmDmaChannel_u8] & RBA_REG_SRC_IOV_MSK) > 0uL)
            {
                /* MR12 RULE 10.1, 10.3 VIOLATION:
                   Enum variable rba_AdcDs_Error_en is used as bitfield with bit-coded information
                   about the error state of an unit. The absolute value of the variable is not
                   of interest. */
                rba_AdcDs_Error_en |= RBA_ADCDS_ERROR_RESULT_OVERFLOW;

                // Clear all interrupt indicating flags.
                SRC.DMACH[gtmDmaChannel_u8] |=   (1uL << RBA_REG_SRC_CLRR_POS)
                                               | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                               | (1uL << RBA_REG_SRC_SWSCLR_POS);
            }

            // Check TSR register of DMA for lost transfers.
            if ((DMA.TSR[gtmDmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_TRL_POS)) > 0uL)
            {
                /* MR12 RULE 10.1, 10.3 VIOLATION:
                   Enum variable rba_AdcDs_Error_en is used as bitfield with bit-coded information
                   about the error state of an unit. The absolute value of the variable is not
                   of interest. */
                // Lost DMA transfer detected.
                rba_AdcDs_Error_en |= RBA_ADCDS_ERROR_RESULT_OVERFLOW;

                // Clear lost transfer marker.
                DMA.TSR[gtmDmaChannel_u8] |= (1uL << RBA_REG_DMA_TSRx_CTL_POS);
            }
        }
    }

    // Check wheter GTM TIM DMA is servicing the request of conversion DMA or not.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        (void)dmaUnit_u8;  // DMA unit not used
        if ((SRC.DMACH[dmaChannel_u8] & RBA_REG_SRC_IOV_MSK) > 0uL)
        {
            /* MR12 RULE 10.1, 10.3 VIOLATION:
               Enum variable rba_AdcDs_Error_en is used as bitfield with bit-coded information
               about the error state of an unit. The absolute value of the variable is not
               of interest. */
            rba_AdcDs_Error_en |= RBA_ADCDS_ERROR_RESULT_OVERFLOW;

            // Clear all interrupt indicating flags.
            SRC.DMACH[dmaChannel_u8] |=   (1uL << RBA_REG_SRC_CLRR_POS)
                                        | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                        | (1uL << RBA_REG_SRC_SWSCLR_POS);
        }

        // Check TSR register of DMA for lost transfers.
        if ((DMA.TSR[dmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_TRL_POS)) > 0uL)
        {
            /* MR12 RULE 10.1, 10.3 VIOLATION:
               Enum variable rba_AdcDs_Error_en is used as bitfield with bit-coded information
               about the error state of an unit. The absolute value of the variable is not
               of interest. */
            // Lost DMA transfer detected.
            rba_AdcDs_Error_en |= RBA_ADCDS_ERROR_RESULT_OVERFLOW;

            // Clear lost transfer marker.
            DMA.TSR[dmaChannel_u8] |= (1uL << RBA_REG_DMA_TSRx_CTL_POS);
        }
    }

    // Check wheter conversion DMA is servicing the request of DSADC or not.
    if ((SRC.DSADCSRM[hwUnit_en].SRM & RBA_REG_SRC_IOV_MSK) > 0uL)
    {
        /* MR12 RULE 10.1, 10.3 VIOLATION:
           Enum variable rba_AdcDs_Error_en is used as bitfield with bit-coded information
           about the error state of an unit. The absolute value of the variable is not
           of interest. */
        rba_AdcDs_Error_en |= RBA_ADCDS_ERROR_RESULT_OVERFLOW;
        SRC.DSADCSRM[hwUnit_en].SRM |= RBA_REG_SRC_IOVCLR_MSK;          // reset error
    }

    return rba_AdcDs_Error_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get the write pointer offset (array index) in buffer.
//! The calculation uses the DMA offset of the normal value buffer.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return Write pointer offset to data buffer.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsIfx_GetWritePointerOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 pointerIndex_u32 = 0;

    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Get DMA configuration.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        // Get the hardware unit from logical unit.
        rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Pointer assignment to a register requires cast. */
        pointerIndex_u32 = (uint32)(((rba_AdcDs_AdcValue_tuo*)DMA.CH[dmaChannel_u8].DADR) - rba_AdcDsIfx_infoTable_st[hwUnit_en].bufferPtr_st.adcValue_puo);
        (void)dmaUnit_u8;  // DMA unit not used
    }

    return pointerIndex_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Start a new measurement cycle of AdcDs.
//! RBA_ADCDS_BUFFER_MODE_CIRCULAR: The DMA destination address(es) will remain
//!     unchanged while the counter value for the interrupt generating DMA
//!     channel will be reinitialized.
//! RBA_ADCDS_BUFFER_MODE_LINEAR: The DMA destination address(es) wil be set
//!     to the start of the buffer(s).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if the count is set to new value, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_StartNewCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType  returnValue_uo = E_NOT_OK;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    // Do for active units only.
    if ((ADCDS.CMN.GLOBRC & RBA_ADCDSIFX_PRV_GLOBRC(unit_pcst->hwUnit_en)) != 0uL)
    {
        // Cast to boolean required to prevent MISRA warning 1306.
        rba_AdcDsIfx_Prv_StartNewCycle(unit_pcst, (boolean)(unit_pcst->bufferMode_en == RBA_ADCDS_BUFFER_MODE_LINEAR));
        returnValue_uo = E_OK;
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Internal start of new measurement cycle.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//! \param restartDmaFromTop_b: Indicates that all DMAs must start from top.
//!
//! \return none
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
void rba_AdcDsIfx_Prv_StartNewCycle(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, boolean restartDmaFromTop_b)
{
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Get DMA configuration.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        (void)dmaUnit_u8;  // DMA unit not used

        // 1.) Disable DMA channel hardware requests.
        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);

        // 2.) Stop current transaction. The TCOUNT will not be update if it remains running.
        {
            uint32 loopCount_u32 = 0;

            // 2.a) Get current destination address.
            uint32 destAddr_u32 = DMA.CH[dmaChannel_u8].DADR;

            // 2.b) Reset DMA-Channel. The address will be set to start of buffer. Therefore the
            //      surrounding destination address restoring is required to continue writing.
            DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);

            while (((DMA.TSR[dmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) > 0uL) && (loopCount_u32 < 1000uL))
            {
                loopCount_u32++;
            }

            // 2.c) Restore current destination address.
            DMA.CH[dmaChannel_u8].DADR = destAddr_u32;
        }

        // 3.) If the buffer mode is linear the destination address(es) has to be set
        //     to the top of the buffer(s) also.
        if (restartDmaFromTop_b)
        {
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               Pointer assignment to a register requires cast. */
            DMA.CH[dmaChannel_u8].DADR = (uint32)rba_AdcDsIfx_infoTable_st[unit_pcst->hwUnit_en].bufferPtr_st.adcValue_puo;
        }

        // 4.) If this is a GTM channel the complete DMA stuff has to be reset also!
        /////////////////////////////////////////////////////////////////////////
        if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
        {
            uint32 loopCount_u32 = 0;
            uint8 gtmdmaUnit_u8;
            uint8 gtmdmaChannel_u8;

            if (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &gtmdmaUnit_u8, &gtmdmaChannel_u8) == E_OK)
            {
                (void)gtmdmaUnit_u8;   // DMA unit not used

                // See comments 1)...2b) above and 4) below, it's just the same.
                DMA.TSR[gtmdmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);
                DMA.TSR[gtmdmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);
                while (((DMA.TSR[gtmdmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) > 0uL) && (loopCount_u32 < 1000uL))
                {
                    loopCount_u32++;
                }

                if (restartDmaFromTop_b)
                {
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Pointer assignment to a register requires cast. */
                    DMA.CH[gtmdmaChannel_u8].DADR = (uint32)rba_AdcDsIfx_infoTable_st[unit_pcst->hwUnit_en].bufferPtr_st.gtmValue_puo;
                }

                DMA.TSR[gtmdmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
            }
        }

        // 5.) Enable DMA channel hardware requests. The TREL value is copied to TCOUNT value when a new DMA
        //     transaction is requested and shadow address register contents is not equal 0.
        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
    }
}

///////////////////////////////////////////////////////////////////////////////
//! \brief The last measurement cycle may be finalized. This may be required
//! for data which are inside memory if the gate signal is off and the DMA counter
//! has not reached 0. The dedicated interrupt will be forced.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if the interrupt has been forced, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_FinalizeLastCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    // Check if notification is required.
    if (unit_pcst->unitNotification_pfct != NULL_PTR)
    {
        // Get DMA configuration.
        uint8 dmaUnit_u8;
        uint8 dmaChannel_u8;

        rba_Dma_Id_ten dmaTrig_en;

        // Check if DMA is linked to GTM. Use TIM SRC then.
        ////////////////////////////////////////////////////
        if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
        {
            dmaTrig_en = unit_pcst->dmaGtmId_en;
        }
        else
        {
            dmaTrig_en = unit_pcst->dmaId_en;
        }

        if (rba_Dma_GetIdx(dmaTrig_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Force interrupt.
            SRC.DMACH[dmaChannel_u8] |= RBA_REG_SRC_SETR_MSK;
            (void)dmaUnit_u8;  // DMA unit not used

            // Done.
            returnValue_uo = E_OK;
        }
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check if there is a cycle counter overrun.
//! \note This function shall be executed before returning from ISR only. It
//! may be used to detect if there is a new event before ISR has been finished.
//! It may be used to detect if the configured eventCount_u32 is sufficient.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return TRUE if cycle counter interrupt has been detected, FALSE if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
boolean rba_AdcDsIfx_IsCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    boolean returnValue_b = FALSE;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Check if DMA is linked to GTM. Use TIM SRC then.
    ////////////////////////////////////////////////////
    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        if (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Check for new interrupt request while service is just running.
            returnValue_b = (boolean)((SRC.DMACH[dmaChannel_u8] & (1uL << RBA_REG_SRC_IOV_POS)) > 0uL);
            (void)dmaUnit_u8;  // DMA unit not used
        }
    }
    else
    {
        if (rba_Dma_GetIdx(rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Check for new interrupt request while service is just running.
            returnValue_b = (boolean)((SRC.DMACH[dmaChannel_u8] & (1uL << RBA_REG_SRC_IOV_POS)) > 0uL);
            (void)dmaUnit_u8;  // DMA unit not used
        }
    }

    return returnValue_b;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Clear cycle counter overrun interrupt.
//! \note This function shall be used carefully and only under well defined
//! circumstances. Otherwise interrupts may get lost.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return TRUE if cycle counter interrupt has been cleared, FALSE if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
boolean rba_AdcDsIfx_ClearCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    boolean returnValue_b = FALSE;
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // Check if DMA is linked to GTM. Use TIM SRC then.
    ////////////////////////////////////////////////////
    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        if (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            SRC.DMACH[dmaChannel_u8] |= RBA_ADCDSIFX_CLEAR_SRN_ERRORS;
            // Done?
            returnValue_b = (boolean)((SRC.DMACH[dmaChannel_u8] & RBA_ADCDSIFX_SRN_ERROR_MASK) == 0uL);
            (void)dmaUnit_u8;  // DMA unit not used
        }
    }

    else
    {
        if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Clear all interrupt indicating flags.
            SRC.DMACH[dmaChannel_u8] |= RBA_ADCDSIFX_CLEAR_SRN_ERRORS;

            // Done?
            returnValue_b = (boolean)((SRC.DMACH[dmaChannel_u8] & RBA_ADCDSIFX_SRN_ERROR_MASK) == 0uL);
            (void)dmaUnit_u8;  // DMA unit not used
        }
    }

    return returnValue_b;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Perform offset and gain calibration.
//!
//! <b>Sync/Async:</b> Asynchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if calibration has been executed successful, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
Std_ReturnType rba_AdcDsIfx_CalibrateGainAndOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    // Set DMA and calibration indicator. Uses ISR from here to call rba_AdcDsJdp_RuntimeCalibration() for
    // all required calibration steps.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    if (rba_AdcDsIfx_CalibStep_en == RBA_ADCDSIFX_STEP_IDLE)
    {
        if (rba_AdcDsIfx_PrepareAndStartCalibration(unit_pcst) == E_OK)
        {
            returnValue_uo = E_OK;
        }
        else
        {
            rba_AdcDsIfx_CalibStep_en = RBA_ADCDSIFX_STEP_IDLE;
        }
    }
    return returnValue_uo;
}
#endif

///////////////////////////////////////////////////////////////////////////////
//! \brief Perform startup offset and gain calibration.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return E_OK if calibration has been executed successful, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)
static void rba_AdcDsIfx_StartupCalibration(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    //Step1:
    if (rba_AdcDsIfx_PrepareAndStartCalibration(unit_pcst) == E_OK)
    {
        // Wait for measurement.
        rba_AdcDsIfx_Prv_WaitForMeasurement(hwUnit_en);

        // Step2: switch to next calibration measurement
        rba_AdcDsIfx_Prv_SwitchToNextCalibStep(unit_pcst);

        // Wait for measurement.
        rba_AdcDsIfx_Prv_WaitForMeasurement(hwUnit_en);

        // Step3: evaluate latest measurement and finalize calibration
        rba_AdcDsIfx_FinalizeCalibration(unit_pcst);
    }
    else
    {
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en = RBA_ADCDS_CALIB_ERROR;
    }
}
#endif // (RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON)

///////////////////////////////////////////////////////////////////////////////
//! \brief Perform offset and gain calibration during runtime.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration results will be written.
//!
///////////////////////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
void rba_AdcDsIfx_Prv_RuntimeCalibrationCallback(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    // Get the hardware unit from logical unit.
    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en];

    // The sequence of measurements for static calibration is different from the sequence for calibration with
    // square wave generator. Which calibration is used depends on uc-step.
    //
    // static calibration:      prepare calib -> OFFSET -> GAIN     -> finalize calib
    // square wave calibration: prepare calib -> GAIN   -> OFFSET   -> finalize calib
    switch (rba_AdcDsIfx_CalibStep_en)
    {
        case RBA_ADCDSIFX_STEP_GAIN:

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

            // uc-steps with static calibration: all measurements are done
            rba_AdcDsIfx_FinalizeCalibration(unit_pcst);
            rba_AdcDs_Prv_CalibrationIsRunning_b = FALSE;
#else
            // uc-steps with square wave calibration: switch to next measurement
            rba_AdcDsIfx_EvaluateGainMeasurement(unit_pcst);
            rba_AdcDsIfx_PrepareAndStartOffsetMeasurement(unit_pcst);
#endif

            break;

        case RBA_ADCDSIFX_STEP_OFFSET:

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

            // uc-steps with static calibration: switch to next measurement
            rba_AdcDsIfx_EvaluateOffsetMeasurement(unit_pcst);
            rba_AdcDsIfx_PrepareAndStartGainMeasurement(unit_pcst);
#else
            // uc-steps with square wave calibration: all measurements are done
            rba_AdcDsIfx_FinalizeCalibration(unit_pcst);
            // There is no lock required for reset, it is an atomic access.
            rba_AdcDs_Prv_CalibrationIsRunning_b = FALSE;
#endif

            break;

        case RBA_ADCDSIFX_STEP_IDLE:
        default:
            // Must never happen!
            RBA_BSWSRV_DEBUG_HALT();
            break;
    }
}
#endif // (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
///////////////////////////////////////////////////////////////////////////////
//! \brief Prepare and start calibration sequence.
//! First measurement depends on type of calibration. For Dev2B, Dev3D, Dev4B
//! and newer the static calibration is used. Therefore first measurement is
//! offset calibration. For other devices the current sequence is kept (start
//! with gain measuremnt).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Current settings are saved, get start time of calibration sequence.
//! Gain or offset measurement is started (depends on uc-step).
//!
///////////////////////////////////////////////////////////////////////////////
static Std_ReturnType rba_AdcDsIfx_PrepareAndStartCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;
    Std_ReturnType returnValue_uo = E_NOT_OK;
    rba_AdcDs_DecimationRate_tuo decimationRate_uo = RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE;

    ////////////////////////////
    // Prepare measurement
    ////////////////////////////

    // Safe all settings.
    if (rba_AdcDsIfx_Prv_SafeSettingsBeforeCalibration(unit_pcst) == E_OK)
    {
        // Time stamp for runtime measurement. The member of the structure currently holds the ticks of the internal timer.
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibTime_us_u32 = Mcu_Rb_GetSysTicks();

        // Prepare calibration, if the unit is currently running the unit will
        // be automatically restarted after end of calibration.
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        rba_AdcDsIfx_infoTable_st[hwUnit_en].restartUnit_b = (boolean)((rba_AdcDsIfx_DisableUnit(RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit_en)) == E_OK) ? TRUE : FALSE);

        rba_AdcDsIfx_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_CALIBRATION;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en = RBA_ADCDS_CALIB_RUN;

        // Adjust decimation rate to filter settings.
        switch (ADCDS.UNIT[hwUnit_en].FCFGM & RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK)
        {
            case RBA_ADCDSIFX_PRV_FCFGMx_FIR0EN:
            case RBA_ADCDSIFX_PRV_FCFGMx_FIR1EN:
                decimationRate_uo /= 2uL;                                         // one FIR selected
                break;

            case RBA_ADCDSIFX_PRV_FCFGMx_FIR_MASK:
                decimationRate_uo /= 4uL;                                         // both FIR selected
                break;

            default:                                                            // no FIR selected
                break;
        }

        // Set decimation rate to minimum
        ADCDS.UNIT[hwUnit_en].FCFGC &= ~(((((1uL << RBA_REG_DSADC_FCFGCx_CFMDF_LEN) - 1uL) << RBA_REG_DSADC_FCFGCx_CFMDF_POS)
                                        | (((1uL << RBA_REG_DSADC_FCFGCx_CFMSV_LEN) - 1uL) << RBA_REG_DSADC_FCFGCx_CFMSV_POS)));
        ADCDS.UNIT[hwUnit_en].FCFGC |=    ((decimationRate_uo - 1uL) << RBA_REG_DSADC_FCFGCx_CFMDF_POS)
                                        | ((decimationRate_uo - 1uL) << RBA_REG_DSADC_FCFGCx_CFMSV_POS);

        // Save current offset for later use
        rba_AdcDsIfx_infoTable_st[hwUnit_en].offsetCorrection_s32 = (sint32)ADCDS.UNIT[hwUnit_en].OFFM;

        // The sequence of measurements for static calibration is different from the sequence for calibration with
        // square wave generator. Which calibration is used depends on uc-step.
        //
        // static calibration:      prepare calib -> OFFSET -> GAIN     -> finalize calib
        // square wave calibration: prepare calib -> GAIN   -> OFFSET   -> finalize calib
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

        // uc-steps with static calibration start with offset measurement
        rba_AdcDsIfx_PrepareAndStartOffsetMeasurement(unit_pcst);
#else

        // uc-steps with square wave calibration start with gain measurement
        rba_AdcDsIfx_PrepareAndStartGainMeasurement(unit_pcst);
#endif

        returnValue_uo = E_OK;
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Prepare and start gain measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration state set to gain measuement.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsIfx_PrepareAndStartGainMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Set decimation rate to minimum
    rba_AdcDs_DecimationRate_tuo calibDeciRate_uo = RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE;

    // Set state to gain measurement
    rba_AdcDsIfx_CalibStep_en = RBA_ADCDSIFX_STEP_GAIN;

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)
    // Since Dev2B, Dev3D and Dev4B less samples are needed for calibration.
    // Due to group delay and pulse (caused by switching the input into calibration state) 32 invalid samples may occur.
    rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16 = (uint16)(RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS + rba_AdcDsIfx_Prv_GetNumberOfSamples(calibDeciRate_uo));
#else
    // Evaluate required measurements for gain calibration.
    // Due to group delay and pulse (caused by switching the input into calibration state) 32 invalid samples may occur.
    // Note1: Divide by 2 because calibration period has 2 transitions.
    // Note2: Add 1 because one transition may be thrown away after start of evaluation.
    rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16 = (uint16)(RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS
                             + (((RBA_ADCDSIFX_PRV_CALIB_FREQUENCY_DIVIDER / calibDeciRate_uo) / 2uL) * (rba_AdcDsIfx_Prv_GetNumberOfTransitions(calibDeciRate_uo) + 1uL)));

#endif

    if (rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16 > RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE)
    {
        RBA_BSWSRV_DEBUG_HALT();
    }
    rba_AdcDsIfx_Prv_PrepareCalibration(unit_pcst, rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16);

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

    // For these devices the static calibration with Vref connected to the analog paths is available.
    // Therefore it is important to set gain always to 1 to avoid overflow.
    /* MR12 RULE 10.5 VIOLATION:
       Info-table unit_u32 is filled with enumeration constants during startup.
       These constants start with 0 for the first entry.
       Therefore it is possible to cast them back to their original type. */
    (void)rba_AdcDsIfx_SetGain(RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit_en), RBA_ADCDS_GAIN_1);

    // Disconnect the pins
    ADCDS.UNIT[hwUnit_en].MODCFG = (ADCDS.UNIT[hwUnit_en].MODCFG & ~RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK)
                                   | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);

    // Connect to Vref and Vgnd for static gain measurement
    ADCDS.UNIT[hwUnit_en].MODCFG |= (RBA_REG_DSADC_MODCFGx_INCFG_RGND << RBA_REG_DSADC_MODCFGx_INCFGN_POS)
                                    | (RBA_REG_DSADC_MODCFGx_INCFG_OPEN << RBA_REG_DSADC_MODCFGx_INCFGP_POS)
                                    | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);

#else

    // Select factors 1...8 only (500 mV x factor 16 leads to overflow)
    if (((ADCDS.UNIT[hwUnit_en].MODCFG & RBA_ADCDSIFX_PRV_MODCFG_GAINSEL_MASK) >> RBA_REG_DSADC_MODCFGx_GAINSEL_POS) == (uint32)RBA_ADCDS_GAIN_16)
    {
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        (void)rba_AdcDsIfx_SetGain(RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit_en), RBA_ADCDS_GAIN_8);
    }

    // Disconnect the pins
    ADCDS.UNIT[hwUnit_en].MODCFG = (ADCDS.UNIT[hwUnit_en].MODCFG & ~RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK)
                                   | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);

    // Connect to square wave generator.
    ADCDS.UNIT[hwUnit_en].MODCFG |= (RBA_REG_DSADC_MODCFGx_INCFG_OPEN << RBA_REG_DSADC_MODCFGx_INCFGN_POS)
                                    | (RBA_REG_DSADC_MODCFGx_INCFG_OPEN << RBA_REG_DSADC_MODCFGx_INCFGP_POS)
                                    | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);

    // Enable gain calibration mode
    ADCDS.UNIT[hwUnit_en].MODCFG |= (1uL << RBA_REG_DSADC_MODCFGx_MWC_POS) | (1uL << RBA_REG_DSADC_MODCFGx_GCEN_POS);

    // Do not use internal offset compensation
    ADCDS.UNIT[hwUnit_en].OFFM = 0uL;

#endif

    // Disable gating (service request generation is always on)
    ADCDS.UNIT[hwUnit_en].FCFGC |= 0x03uL << RBA_REG_DSADC_FCFGCx_SRGM_POS;

    // Enable unit
    ADCDS.CMN.GLOBRC |= RBA_ADCDSIFX_PRV_GLOBRC(hwUnit_en);
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Prepare and start offset measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration state set to offset measuement.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsIfx_PrepareAndStartOffsetMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Set step to gain measurement
    rba_AdcDsIfx_CalibStep_en = RBA_ADCDSIFX_STEP_OFFSET;

    // Disable gain calibration mode
    ADCDS.UNIT[hwUnit_en].MODCFG = (1uL << RBA_REG_DSADC_MODCFGx_MWC_POS) | (ADCDS.UNIT[hwUnit_en].MODCFG & ~(1uL << RBA_REG_DSADC_MODCFGx_GCEN_POS));

    // Connect the pins to common mode voltage
    ADCDS.UNIT[hwUnit_en].MODCFG = (ADCDS.UNIT[hwUnit_en].MODCFG & ~RBA_ADCDSIFX_PRV_MODCFGx_INCFG_MASK)
                                   | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);
    ADCDS.UNIT[hwUnit_en].MODCFG |= (RBA_REG_DSADC_MODCFGx_INCFG_VCM << RBA_REG_DSADC_MODCFGx_INCFGN_POS)
                                    | (RBA_REG_DSADC_MODCFGx_INCFG_VCM << RBA_REG_DSADC_MODCFGx_INCFGP_POS)
                                    | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);

    // Evaluate required measurements for offset calibration.
    // Due to group delay and pulse (caused by switching the input into calibration state) 32 invalid samples may occur.
    rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16 = (uint16)(RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS + RBA_ADCDSIFX_PRV_OFFSET_VALUES + RBA_ADCDSIFX_PRV_OFFSET_ADDITIONAL_VALUES);
    if (rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16 > RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE)
    {
        RBA_BSWSRV_DEBUG_HALT();
    }
    rba_AdcDsIfx_Prv_PrepareCalibration(unit_pcst, rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16);

    // Do not use internal offset compensation
    ADCDS.UNIT[hwUnit_en].OFFM = 0;

    // Disable gating (service request generation is always on)
    ADCDS.UNIT[hwUnit_en].FCFGC |= 0x03uL << RBA_REG_DSADC_FCFGCx_SRGM_POS;

    // Enable unit for offset measurement
    ADCDS.CMN.GLOBRC |= RBA_ADCDSIFX_PRV_GLOBRC(hwUnit_en);
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate gain calibration..
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsIfx_EvaluateGainMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // Stop unit from gain measurement
    ADCDS.CMN.GLOBRC &= ~(RBA_ADCDSIFX_PRV_GLOBRC(hwUnit_en));

    // Calculate factor from evaluated values
    if ((rba_AdcDsIfx_Prv_EvaluateGainMeasurement(rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16)) == E_OK)
    {
        sint32 upper_s32, lower_s32;

        // Calculate amplitude measurement marker (average values for Vref).
        /* MR12 RULE 13.5 VIOLATION:
           Function free of side effects, returns calculation result only. */
        if ((rba_AdcDsIfx_Prv_GetLowerAverageValue(rba_AdcDsIfx_Prv_GetNumberOfSamples(RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE), &lower_s32) == E_OK)
            && (rba_AdcDsIfx_Prv_GetUpperAverageValue(rba_AdcDsIfx_Prv_GetNumberOfSamples(RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE), &upper_s32) == E_OK))
        {
            // Calculate AM value
            /* MR12 RULE 10.8 VIOLATION:
               Result is always positive. */
            uint32 factor_u32 = (uint32)(upper_s32 - lower_s32);

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)

            // Scale to maximum value, should be RBA_ADCDSIFX_VREF_VALUE without gain error.
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               Pointer assignment to a register requires cast. */
            switch ((ADCDS.UNIT[hwUnit_en].MODCFG & RBA_ADCDSIFX_PRV_MODCFG_GAINSEL_MASK) >> RBA_REG_DSADC_MODCFGx_GAINSEL_POS)
            {
                // Note: The RBA_ADCDSIFX_PRV_ASQ macro provides the device-specific amplitude (resulting factor
                //       is near 10 without gain) or 10000 if it is not implemented (resulting factor is 10).
                /////////////////////////////////////////////////////////////////////////////////////////////////

                case (uint32)RBA_ADCDS_GAIN_8:
                    // Calibrate from Vref * 8, add 4 for rounding purpose
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Pointer assignment to a register requires cast (inside macro). */
                    factor_u32 = (((factor_u32 * 10000UL) / RBA_ADCDSIFX_PRV_ASQ(hwUnit_en)) + 4uL) / 8uL;
                    break;

                case (uint32)RBA_ADCDS_GAIN_4:
                    // Calibrate from Vref * 4, add 2 for rounding purpose
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Pointer assignment to a register requires cast (inside macro). */
                    factor_u32 = (((factor_u32 * 10000UL) / RBA_ADCDSIFX_PRV_ASQ(hwUnit_en)) + 2uL) / 4uL;
                    break;

                case (uint32)RBA_ADCDS_GAIN_2:
                    // Calibrate from Vref * 2, add 1 for rounding purpose
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Pointer assignment to a register requires cast (inside macro). */
                    factor_u32 = (((factor_u32 * 10000UL) / RBA_ADCDSIFX_PRV_ASQ(hwUnit_en)) + 1uL) / 2uL;
                    break;

                case (uint32)RBA_ADCDS_GAIN_1:
                default:
                    // Calibrate from Vref
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Pointer assignment to a register requires cast (inside macro). */
                    factor_u32 = ((factor_u32 * 10000UL) / RBA_ADCDSIFX_PRV_ASQ(hwUnit_en));
                    break;
            }
#endif

            // Store gain factor (which is multiplied with RBA_ADCDS_GAIN_CALIBRATION_DIVIDER)
            rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = RBA_ADCDSIFX_GAIN_CALC_CORRECTION(factor_u32);
            rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = RBA_ADCDSIFX_IMPROVED_GAIN_CALC_CORR(factor_u32);

            // Do a recalculation to adapt calculated correction factors to configured decimation rate
            rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = (
                                                                               rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32
                                                                               * rba_AdcDsIfx_Prv_GetNominalResultRange(RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE)
                                                                             )
                                                                             / rba_AdcDsIfx_Prv_GetNominalResultRange(unit_pcst->filterParameters_pcst->decimationRate_uo);
            rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = (
                                                                                 rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32
                                                                                 * rba_AdcDsIfx_Prv_GetNominalResultRange(RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE)
                                                                               )
                                                                               / rba_AdcDsIfx_Prv_GetNominalResultRange(unit_pcst->filterParameters_pcst->decimationRate_uo);

            /* MR12 RULE 10.1, 10.3 VIOLATION:
               Enum variable calibState_en is used as bitfield with bit-coded information
               about the state of calibration. The absolute value of the variable is not
               of interest. */
            // Gain calibration was succesful.
            rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_DONE;
        }
        else
        {
            rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_ERROR;
        }
    }
    else
    {
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_ERROR;
    }
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate offset calibration.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsIfx_EvaluateOffsetMeasurement(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    if (rba_AdcDsIfx_Prv_EvaluateOffsetMeasurement(rba_AdcDsIfx_infoTable_st[hwUnit_en].calibMeasurements_u16) == E_OK)
    {
        sint32 offset_s32;
        if (rba_AdcDsIfx_Prv_GetOffsetAverageValue(&offset_s32) == E_OK)
        {
            // Recalculation of offset.
            offset_s32 = (offset_s32 * (sint32)rba_AdcDsIfx_Prv_GetNominalResultRange(unit_pcst->filterParameters_pcst->decimationRate_uo))
                         / (sint32)rba_AdcDsIfx_Prv_GetNominalResultRange(RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE);

            ADCDS.UNIT[hwUnit_en].OFFM = (uint32)offset_s32;

            /* MR12 RULE 10.1, 10.3 VIOLATION:
               Enum variable calibState_en is used as bitfield with bit-coded information
               about the state of calibration. The absolute value of the variable is not
               of interest. */
            // Offset calibration was succesful.
            rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_DONE;
        }
        else
        {
            // Restore last offset value.
            ADCDS.UNIT[hwUnit_en].OFFM = (uint16)rba_AdcDsIfx_infoTable_st[hwUnit_en].offsetCorrection_s32;
            rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_ERROR;
        }
    }
    else
    {
        // Restore last offset value.
        ADCDS.UNIT[hwUnit_en].OFFM = (uint16)rba_AdcDsIfx_infoTable_st[hwUnit_en].offsetCorrection_s32;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_ERROR;
    }
    // Must not use SW offset calculation for IFX.
    rba_AdcDsIfx_infoTable_st[hwUnit_en].offsetCorrection_s32 = 0;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Finalize calibration and return to normal measurement.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration step modified.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsIfx_FinalizeCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;

    // evaluate latest measurement
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

        rba_AdcDsIfx_EvaluateGainMeasurement(unit_pcst);
#else

        rba_AdcDsIfx_EvaluateOffsetMeasurement(unit_pcst);
#endif

    // disable Unit
    /* MR12 RULE 10.5 VIOLATION:
       Info-table unit_u32 is filled with enumeration constants during startup.
       These constants start with 0 for the first entry.
       Therefore it is possible to cast them back to their original type. */
    (void)rba_AdcDsIfx_DisableUnit(RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit_en));

    // Finalize.1 Restore all settings and set DMA(s) top of buffer(s)
    rba_AdcDsIfx_Prv_RestoreSettingsAfterCalibration(unit_pcst);
    rba_AdcDsIfx_infoTable_st[hwUnit_en].state_en = RBA_ADCDS_STATE_STOPPED;

    // Calibration is over.
    rba_AdcDsIfx_EvaluateCalibrationResults(unit_pcst);
    /* MR12 RULE 10.1, 10.3 VIOLATION:
       Enum variable calibState_en is used as bitfield with bit-coded information
       about the state of calibration. The absolute value of the variable is not
       of interest. */
    rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en &= ~RBA_ADCDS_CALIB_RUN;

    // Finalize.2 Restart if required
    if (rba_AdcDsIfx_infoTable_st[hwUnit_en].restartUnit_b)
    {
        // Keep running if unit was running before calibration.
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        (void)rba_AdcDsIfx_EnableUnit(RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit_en));
    }

    // Notice what time has been elapsed. The member of the structure currently holds the ticks of the internal timer.
    /* MR12 RULE 10.4 VIOLATION:
       ignore this for first time... must be changed outside this driver */
    rba_AdcDsIfx_infoTable_st[hwUnit_en].calibTime_us_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - rba_AdcDsIfx_infoTable_st[hwUnit_en].calibTime_us_u32);

    // Set state to IDLE.
    rba_AdcDsIfx_CalibStep_en = RBA_ADCDSIFX_STEP_IDLE;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check result of calibration. If deviation is greater then 10% the
//! calibration is marked with error flag and default value is used.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: Pointer to unit configuration.
//!
//! \return none
//!
//! \pre none
//!
//! \post Calibration may be set to default values if deviation is > 10%.
//!
///////////////////////////////////////////////////////////////////////////////
static void rba_AdcDsIfx_EvaluateCalibrationResults(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;
    rba_AdcDs_DecimationRate_tuo nominalDecRate_uo = unit_pcst->filterParameters_pcst->decimationRate_uo;

    // Use variables for faster macro evaluation.
    uint32 val1_u32 = rba_AdcDsIfx_Prv_GetNominalGainCorrectionValue(nominalDecRate_uo);
    uint32 val2_u32 = rba_AdcDsIfx_Prv_GetImprovedNominalGainCorrectionValue(nominalDecRate_uo);

    // Check normal gain correction factor
    if (   (((uint32)rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en & (uint32)RBA_ADCDS_CALIB_GAIN_ERROR) > 0uL)
        || (rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 > RBA_ADCDSIFX_GAIN_CALIBRATION_DIVIDER_MAX(val1_u32))
        || (rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 < RBA_ADCDSIFX_GAIN_CALIBRATION_DIVIDER_MIN(val1_u32))
        || (rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 > RBA_ADCDSIFX_GAIN_CALIBRATION_DIVIDER_MAX(val2_u32))
        || (rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 < RBA_ADCDSIFX_GAIN_CALIBRATION_DIVIDER_MIN(val2_u32)))
    {
        // Out of valid area, use default values and set error flag.
        rba_AdcDsIfx_infoTable_st[hwUnit_en].gainCorrectionFactor_u32 = val1_u32;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].improvedGainCorrFactor_u32 = val2_u32;
        /* MR12 RULE 10.1, 10.3 VIOLATION:
           Enum variable calibState_en is used as bitfield with bit-coded information
           about the state of calibration. The absolute value of the variable is not
           of interest. */
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en &= ~RBA_ADCDS_CALIB_GAIN_DONE;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_ERROR;
    }
    else
    {
        // Values ok.
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_GAIN_DONE;
    }

    val1_u32 = rba_AdcDsIfx_Prv_GetNominalOffset(nominalDecRate_uo);

    // Check offset within 1% area of nominal result range.
    if (   (((uint32)rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en & (uint32)RBA_ADCDS_CALIB_OFFSET_ERROR) > 0uL)
        || ((sint16)ADCDS.UNIT[hwUnit_en].OFFM > RBA_ADCDSIFX_OFFSET_CALIBRATION_MAX(val1_u32))
        || ((sint16)ADCDS.UNIT[hwUnit_en].OFFM < RBA_ADCDSIFX_OFFSET_CALIBRATION_MIN(val1_u32))
       )
    {
        // Out of valid area, use default values and set error flag.
        ADCDS.UNIT[hwUnit_en].OFFM = val1_u32;
        /* MR12 RULE 10.1, 10.3 VIOLATION:
           Enum variable calibState_en is used as bitfield with bit-coded information
           about the state of calibration. The absolute value of the variable is not
           of interest. */
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en &= ~RBA_ADCDS_CALIB_OFFSET_DONE;
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_ERROR;
    }
    else
    {
        // Values ok.
        rba_AdcDsIfx_infoTable_st[hwUnit_en].calibState_en |= RBA_ADCDS_CALIB_OFFSET_DONE;
    }
}
#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

///////////////////////////////////////////////////////////////////////////////
//! \brief Get correction factor which has to be multiplied with raw results.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return The correction factor for results.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
uint32 rba_AdcDsIfx_GetGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsIfx_infoTable_st[rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].gainCorrectionFactor_u32;
}
uint32 rba_AdcDsIfx_GetImprovedGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsIfx_infoTable_st[rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].improvedGainCorrFactor_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get offset correction which has to be added to raw results.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return The offset correction for results.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
sint32 rba_AdcDsIfx_GetOffsetCorrection(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsIfx_infoTable_st[rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].offsetCorrection_s32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get the current state of the selected unit.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return The state.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
rba_AdcDs_State_ten rba_AdcDsIfx_GetState(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsIfx_infoTable_st[rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].state_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get current state of calibration.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Concerned unit.
//!
//! \return rba_AdcDs_CalibState_ten - the calibration state.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
rba_AdcDs_CalibState_ten rba_AdcDsIfx_GetCalibrationState(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    return rba_AdcDsIfx_infoTable_st[rba_AdcDsIfx_Config_pcst->unitConfig_pcst[unit_en].hwUnit_en].calibState_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check the pointer given to the initialization of the module against
//!        the pointer given as parameter to this function.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param configuration_pcst - Pointer to AdcDs configuration set (variant post-build)
//!
//! \return E_OK if pointer matches used configuration, otherwise E_NOT_OK
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_InitCheck(const rba_AdcDs_ConfigType* configuration_pcst)
{
    return (Std_ReturnType)((configuration_pcst == rba_AdcDsIfx_Config_pcst) ? E_OK : E_NOT_OK);
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Calculate corrected result from DSADC result.
//! \note This function is required because the DSADC has no useable result
//! format. The sign bit is correct, other bits are shifted.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param rawResult_s16: DSADC raw result low 16-bit of RESULT register.
//! \param factor_s16: Factor for mapping rawResult_s16 to 1Q15 full range
//!      due to required factor range which is bigger than 1.0, factor_s16
//!      value is defined in 2Q14.
//!
//! \return Mapped DSADC RESULT to full 1Q15 range (max: 0x7FFF, Min 0x8000).
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
//sint16 rba_AdcDsIfx_CalculateCorrectedResult(sint16 rawResult_s16, sint16 factor_s16)
//{
//    sint16 result_s16;
//
//    __asm__ volatile(" mul.q %0, %1L, %2L,1\n sha %0, %0, -(16-1)\n sat.h %0\n": "=d" (result_s16) : "d" (rawResult_s16), "d" (factor_s16));
//
//    return result_s16;
//}

#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"


//- End of Code ---------------------------------------------------------------


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
