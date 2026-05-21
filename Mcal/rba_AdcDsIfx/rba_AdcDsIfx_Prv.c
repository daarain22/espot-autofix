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
#include "rba_AdcDsIfx_Prv.h"
#include "rba_Reg.h"
#include RBA_REG_SRC_H

//- Macros --------------------------------------------------------------------

// Two different types of calibration are supported by IFX devices: static calibration and square wave calibration.
// Which type is used depends on the used uc-step.
// static calibration:      used for projects with Dev2B, Dev3D, Dev4B and newer
// square wave calibration: used for projects wit all other uc-steps
//
// Square wave calibration:
// The number of transitions which have to be used for measuring.
// (see example below for 4 used transitions)
//
//         --xxxxxx--             --xxxxxx--             ---------
//        /          \           /          \           /
// -------            --xxxxxxx--            --xxxxxxx--
//
// Legend: -  unused measured value
//         /\ transitions
//         x  measured values used for calibration
//
//
// Static calibration:
// No transitions
// (first 16 values unused because DS-ADC has to settle first)
//
//    -
//   - - --xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
//  -   -
// -
//
// Legend: -  unused measured value
//         x  measured values used for calibration

// The compare difference for transition detection. The complete difference is >2000
// and the transition will take place within 2 sample periods.
#define RBA_ADCDSIFX_PRV_TRANSITION_DETECTION_DIFF  750

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

typedef struct
{
    rba_AdcDs_DecimationRate_tuo    decRate_uo;         // The decimation rate which the gain correction belongs to.
    uint32                          value_u32;          // The correction value itself.
    uint32                          improvedValue_u32;  // The improved correction value itself.
    uint32                          resultRange_u32;    // The result range for the decimation rate.
    sint32                          offset_s32;         // The nominal offset.
    uint32                          transitions_u32;    // The required number of transitions to measure 10/20/40 samples.
    uint32                          samples_u32;        // The number of samples which are used for calibration.
} rba_AdcDsIfx_Prv_GainCorrection_tst;

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

// The compressed register area for saving content before calibration.
typedef struct
{
    uint32 MODCFG;                 //[0xF0024100] : Modulator Configuration Register
    uint32 DICFG;                  //[0xF0024108] : Demodulator Input Configuration Register
    uint32 FCFGM;                  //[0xF0024110] : Filter Configuration Register , Main Filter Chain
    uint32 FCFGC;                  //[0xF0024114] : Filter Configuration Register , Main Comb Filter
    uint32 FCFGA;                  //[0xF0024118] : Filter Configuration Register , Auxiliary Filter
    uint32 IWCTR;                  //[0xF0024120] : Integration Window Control Register
    uint32 BOUNDSEL;               //[0xF0024128] : Boundary Select Register
    uint32 RESM;                   //[0xF0024130] : Result Register  Main Filter
    uint32 RESA;                   //[0xF0024140] : Result Register  Auxiliary Filter
    uint32 TSTMP;                  //[0xF0024150] : Time-Stamp Register
    uint32 CGSYNC;                 //[0xF00241A0] : Carrier Generator Synchronization Register
    uint32 RECTCFG;                //[0xF00241A8] : Rectification Configuration Register

    uint32 SRM;                    // The related service request node.

    uint32 DMA_ADICR;              // DMA: address channel configuration
    uint32 DMA_CHCFGR;             // DMA: channel configuration (no wrap around used for calibration), means CHCR for Dev3 StepA
    uint32 DMA_SRC;                // DMA: to unlink possible TIM

    uint32 TIM_DMA_ADICR;          // TIM DMA: address channel configuration
    uint32 TIM_DMA_CHCFGR;         // TIM DMA: channel configuration (no wrap around used for calibration), means CHCR for Dev3 StepA
    uint32 TIM_DMA_SRC;            // TIM DMA: to unlink possible TIM
}
rba_AdcDsIfx_Safe_tst;

// The internal filter value used for value processing
typedef enum
{
    RBA_ADCDSIFX_PRV_VF_INVALID,
    RBA_ADCDSIFX_PRV_VF_NEW,
    RBA_ADCDSIFX_PRV_VF_TRANSITION,     // transition value is discarded
    RBA_ADCDSIFX_PRV_VF_DISCARD1,       // first discarted value
    RBA_ADCDSIFX_PRV_VF_DISCARD2,       // second discarted value
    RBA_ADCDSIFX_PRV_VF_UPPER,
    RBA_ADCDSIFX_PRV_VF_LOWER,
    RBA_ADCDSIFX_PRV_VF_IGNORED         // valid, but not yet used (sufficient samples available)
}
rba_AdcDsIfx_ValueFilter_ten;

// The transition types.
typedef enum
{
    RBA_ADCDSIFX_PRV_TRANSITION_NONE,
    RBA_ADCDSIFX_PRV_TRANSITION_RISING_EDGE,
    RBA_ADCDSIFX_PRV_TRANSITION_FALLING_EDGE
}
rba_AdcDsIfx_Transition_ten;

//// The struct for measurement entries.
//typedef struct
//{
//    sint16                          resultValue_s16;
//    rba_AdcDsIfx_ValueFilter_ten    valueFilter_en;
//}
//rba_AdcDsIfx_ValueEntry_tst;

#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

//- Variables -----------------------------------------------------------------

// Table for gain correction depending on decimation rate. This will be
// used if settings during calibration differs from measurement settings.
#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

// Table for finally(?) fixed DSADC (changes for D4-B, D2-B, D3-D and following steps).
////////////////////////////////////////////////////////////////////////////////////////
static const rba_AdcDsIfx_Prv_GainCorrection_tst rba_AdcDsIfx_Prv_GainCorrection_st[] =
{
    //###################################################################################
    // Note: Changes to the content of this table shall increment the value of the macro
    // RBA_ADCDS_GAIN_CORRECTION_VERSION!
    // Note2: IMPROVED_CORR = unrounded CORR * RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER
    //###################################################################################

    //   DEC    CORR    IMPROVED_CORR   +-RANGE   OFFSET    TRANSITONS  SAMPLES            Output Sample Rate @ 20MHz
    //-----------------------------------------------------------------------------------
    {     60,   1740,   28513,          17887,         0,       2,          40, },        // OSR_333_33kHz
    {     80,   1468,   24058,          21200,         0,       2,          40, },        // OSR_250_00kHz
    {    100,   1504,   24635,          20703,         0,       2,          20, },        // OSR_200_00kHz
    {    120,   1740,   28513,          17887,         0,       2,          20, },        // OSR_166_67kHz
    {    140,   2192,   35911,          14202,         0,       2,          20, },        // OSR_142_86kHz
    {    160,   1468,   24058,          21200,         0,       4,          20, },        // OSR_125_00kHz
    {    180,   2063,   33793,          15093,         0,       4,          20, },        // OSR_111_11kHz
    {    200,   1504,   24635,          20703,         0,       4,          20, },        // OSR_100_00kHz
    {    220,   2259,   37017,          13778,         0,       4,          20, },        // OSR_90_91kHz
    {    240,   1740,   28513,          17887,         0,       4,          20, },        // OSR_83_33kHz
    {    280,   2192,   35911,          14202,         0,       8,          20, },        // OSR_71_43kHz (OSR_35_71kHz@10MHz)
    {    320,   1468,   24058,          21200,         0,       8,          20, },        // OSR_62_50kHz (OSR_31_25kHz@10MHz)
    {    360,   2063,   33793,          15093,         0,       8,          20, },        // OSR_55_56kHz
    {    400,   1504,   24635,          20703,         0,      16,          20, },        // OSR_50_00kHz
    {    440,   2259,   37017,          13778,         0,      16,          20, },        // OSR_45_45kHz
    {    480,   1740,   28513,          17887,         0,      16,          20, },        // OSR_41_67kHz

    // Not required, already in table!
    //{    280,   2192,   35911,          14202,         0,       8,          20, },        // OSR_35_71kHz (Module Clock: 10MHz !!!)
    //{    320,   1468,   24058,          21200,         0,       8,          20, },        // OSR_31_25kHz (Module Clock: 10MHz !!!)

    { 0xFFFF,   1504,   24635,          20703,         0,       4,          20, },        // Terminator (default is OSR_100_00kHz)
};
#else
static const rba_AdcDsIfx_Prv_GainCorrection_tst rba_AdcDsIfx_Prv_GainCorrection_st[] =
{
    //###################################################################################
    // Note: Changes to the content of this table shall increment the value of the macro
    // RBA_ADCDS_GAIN_CORRECTION_VERSION!
    // Note2: IMPROVED_CORR = unrounded CORR * RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER
    //###################################################################################

    //   DEC    CORR    IMPROVED_CORR   +-RANGE   OFFSET    TRANSITONS  SAMPLES            Output Sample Rate @ 20MHz
    //-----------------------------------------------------------------------------------
    {     60,   1667,   27312,          18674,      -560,       2,          40, },        // OSR_333_33kHz
    {     80,   1407,   23045,          22132,      -664,       2,          40, },        // OSR_250_00kHz
    {    100,   1440,   23598,          21613,      -648,       2,          20, },        // OSR_200_00kHz
    {    120,   1667,   27312,          18674,      -560,       2,          20, },        // OSR_166_67kHz
    {    140,   2100,   34399,          14827,      -445,       2,          20, },        // OSR_142_86kHz
    {    160,   1407,   23045,          22132,      -664,       4,          20, },        // OSR_125_00kHz
    {    180,   1976,   32370,          15756,      -473,       4,          20, },        // OSR_111_11kHz
    {    200,   1440,   23598,          21613,      -648,       4,          20, },        // OSR_100_00kHz
    {    220,   2164,   35459,          14383,      -432,       4,          20, },        // OSR_90_91kHz
    {    240,   1667,   27312,          18674,      -560,       4,          20, },        // OSR_83_33kHz
    {    280,   2100,   34399,          14827,      -445,       8,          20, },        // OSR_71_43kHz (OSR_35_71kHz@10MHz)
    {    320,   1407,   23045,          22132,      -664,       8,          20, },        // OSR_62_50kHz (OSR_31_25kHz@10MHz)
    {    360,   1976,   32370,          15756,      -473,       8,          20, },        // OSR_55_56kHz
    {    400,   1440,   23598,          21613,      -648,      16,          20, },        // OSR_50_00kHz
    {    440,   2164,   35459,          14383,      -432,      16,          20, },        // OSR_45_45kHz
    {    480,   1667,   27312,          18674,      -560,      16,          20, },        // OSR_41_67kHz

    // Not required, already in table!
    //{    280,   2100,   34399,          14827,      -445,       8,          20, },        // OSR_35_71kHz (Module Clock: 10MHz !!!)
    //{    320,   1407,   23045,          22132,      -664,       8,          20, },        // OSR_31_25kHz (Module Clock: 10MHz !!!)

    { 0xFFFF,   1440,   23598,          21613,      -648,       4,          20, },        // Terminator (default is OSR_100_00kHz)
};
#endif
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

// Hold the copy of settings for the unit under calibration here
static rba_AdcDsIfx_Safe_tst rba_AdcDsIfx_Safe_st;

// Hold the lover/upper values and the number of counts here.
static sint32 rba_AdcDsIfx_Prv_LowerValueSum_s32;
static uint32 rba_AdcDsIfx_Prv_LowerValueCount_u32;
static sint32 rba_AdcDsIfx_Prv_UpperValueSum_s32;
static uint32 rba_AdcDsIfx_Prv_UpperValueCount_u32;
static uint32 rba_AdcDsIfx_Prv_numberOfSamples_u32 = 0;

// Calibration result filter array
static rba_AdcDsIfx_ValueFilter_ten rba_AdcDsIfx_Prv_calibFilter_auo[RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE];

// DMA which is used for current calibration cycle (used in rba_AdcDsIfx_Prv_IsMeasurementFinished).
static uint8 rba_AdcDsIfx_Prv_dmaUnit_u8;
static uint8 rba_AdcDsIfx_Prv_dmaChannel_u8;

#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

// Note: Following section cannot be used, MemLay macro includes own section.
//#define RBA_ADCDS_START_SECTION_DMA_DESTINATION_BUFFER
//#include "rba_AdcDs_MemMap.h"
// Calibration results will be stored here (SYSRAM is reserved for AMU):
RBA_MEMLAY_USE_RAM0_A512(static sint16, rba_AdcDsIfx_Prv_calibBuffer_as16[RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE]);
//#define RBA_ADCDS_STOP_SECTION_DMA_DESTINATION_BUFFER
//#include "rba_AdcDs_MemMap.h"

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)

// Variables required for transition detection only.
static uint32 rba_AdcDsIfx_Prv_TransitionCount_u32;
static sint32 rba_AdcDsIfx_Prv_transitionDetection_s32 = RBA_ADCDSIFX_PRV_TRANSITION_DETECTION_DIFF;

// Every transition gives the place of the next values.
// Maybe NEW (unknown location), UPPER or LOWER.
#define RBA_ADCDS_START_SECTION_VAR_INIT_UNSPECIFIED
#include "rba_AdcDs_MemMap.h"
static rba_AdcDsIfx_ValueFilter_ten rba_AdcDsIfx_ValueLocationAfterTransition;
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include "rba_AdcDs_MemMap.h"

#endif

#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

//- Local functions ------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)

static rba_AdcDsIfx_Transition_ten rba_AdcDsIfx_Prv_GetTransition(sint16 newValue_s16, sint16 previousValue_s16);

#endif

// Clear calibration buffer content.
static void rba_AdcDsIfx_Prv_Debug_ClearBuffers(void)
{
    uint32 index_u32;
    for (index_u32 = 0; index_u32 < RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE; index_u32++)
    {
        rba_AdcDsIfx_Prv_calibBuffer_as16[index_u32] = 0;
        rba_AdcDsIfx_Prv_calibFilter_auo[index_u32] = RBA_ADCDSIFX_PRV_VF_INVALID;
    }
}

#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

//- Functions -----------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//! \brief Get several values from table.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param decimationRate_uo: Current decimation rate.
//!
//! \return several values
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
static uint32 rba_AdcDsIfx_Prv_GetTableOffset(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    uint32 index_u32;

    for (index_u32 = 0; index_u32 < (sizeof(rba_AdcDsIfx_Prv_GainCorrection_st)/sizeof(rba_AdcDsIfx_Prv_GainCorrection_tst)); index_u32++)
    {
        if (decimationRate_uo == rba_AdcDsIfx_Prv_GainCorrection_st[index_u32].decRate_uo)
        {
            // OSR found!
            break;
        }
    }

    // The table index for the current decimation rate.
    return index_u32;
}

uint32 rba_AdcDsIfx_Prv_GetNominalOffset(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    // Use found value or terminator.
    return (uint32)rba_AdcDsIfx_Prv_GainCorrection_st[rba_AdcDsIfx_Prv_GetTableOffset(decimationRate_uo)].offset_s32;
}

uint32 rba_AdcDsIfx_Prv_GetNominalResultRange(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    // Use found value or terminator.
    return rba_AdcDsIfx_Prv_GainCorrection_st[rba_AdcDsIfx_Prv_GetTableOffset(decimationRate_uo)].resultRange_u32;
}

uint32 rba_AdcDsIfx_Prv_GetNominalGainCorrectionValue(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    // Use found value or terminator.
    return rba_AdcDsIfx_Prv_GainCorrection_st[rba_AdcDsIfx_Prv_GetTableOffset(decimationRate_uo)].value_u32;
}

uint32 rba_AdcDsIfx_Prv_GetImprovedNominalGainCorrectionValue(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    // Use found value or terminator.
    return rba_AdcDsIfx_Prv_GainCorrection_st[rba_AdcDsIfx_Prv_GetTableOffset(decimationRate_uo)].improvedValue_u32;
}

uint32 rba_AdcDsIfx_Prv_GetNumberOfTransitions(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    // Use found value or terminator.
    return rba_AdcDsIfx_Prv_GainCorrection_st[rba_AdcDsIfx_Prv_GetTableOffset(decimationRate_uo)].transitions_u32;
}

uint32 rba_AdcDsIfx_Prv_GetNumberOfSamples(rba_AdcDs_DecimationRate_tuo decimationRate_uo)
{
    // Use found value or terminator.
    return rba_AdcDsIfx_Prv_GainCorrection_st[rba_AdcDsIfx_Prv_GetTableOffset(decimationRate_uo)].samples_u32;
}

// Calibration functions only if necessary:
#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

///////////////////////////////////////////////////////////////////////////////
//! \brief Safe all unit settings before calibration starts.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param hwUnit_en: Concerned HW unit.
//!
//! \return none
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_SafeSettingsBeforeCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;
    Std_ReturnType returnValue_uo = E_NOT_OK;
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // The configuration has gaps, safe existing registers only.
    rba_AdcDsIfx_Safe_st.MODCFG = ADCDS.UNIT[hwUnit_en].MODCFG;
    rba_AdcDsIfx_Safe_st.DICFG = ADCDS.UNIT[hwUnit_en].DICFG;
    rba_AdcDsIfx_Safe_st.FCFGM = ADCDS.UNIT[hwUnit_en].FCFGM;
    rba_AdcDsIfx_Safe_st.FCFGC = ADCDS.UNIT[hwUnit_en].FCFGC;
    rba_AdcDsIfx_Safe_st.FCFGA = ADCDS.UNIT[hwUnit_en].FCFGA;
    rba_AdcDsIfx_Safe_st.IWCTR = ADCDS.UNIT[hwUnit_en].IWCTR;
    rba_AdcDsIfx_Safe_st.BOUNDSEL = ADCDS.UNIT[hwUnit_en].BOUNDSEL;
    rba_AdcDsIfx_Safe_st.RESM = ADCDS.UNIT[hwUnit_en].RESM;
    rba_AdcDsIfx_Safe_st.RESA = ADCDS.UNIT[hwUnit_en].RESA;
    rba_AdcDsIfx_Safe_st.TSTMP = ADCDS.UNIT[hwUnit_en].TSTMP;
    rba_AdcDsIfx_Safe_st.CGSYNC = ADCDS.UNIT[hwUnit_en].CGSYNC;
    rba_AdcDsIfx_Safe_st.RECTCFG = ADCDS.UNIT[hwUnit_en].RECTCFG;

    // DMA is used for calibration purpose, safe modified registers.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        uint8 dmaGtmUnit_u8;
        uint8 dmaGtmChannel_u8;

        (void)dmaUnit_u8;
        rba_AdcDsIfx_Safe_st.DMA_ADICR = DMA.CH[dmaChannel_u8].ADICR;
        rba_AdcDsIfx_Safe_st.DMA_CHCFGR = DMA.CH[dmaChannel_u8].CHCFGR;
        rba_AdcDsIfx_Safe_st.DMA_SRC = SRC.DMACH[dmaChannel_u8];

        // If additional TIM is used there must be saved one more DMA.
        /* MR12 RULE 13.5 VIOLATION:
           Function free of side effects, returns internal information only. */
        if (    (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
             && (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaGtmUnit_u8, &dmaGtmChannel_u8) == E_OK))
        {
            (void)dmaGtmUnit_u8;
            rba_AdcDsIfx_Safe_st.TIM_DMA_ADICR = DMA.CH[dmaGtmChannel_u8].ADICR;
            rba_AdcDsIfx_Safe_st.TIM_DMA_CHCFGR = DMA.CH[dmaGtmChannel_u8].CHCFGR;
            rba_AdcDsIfx_Safe_st.TIM_DMA_SRC = SRC.DMACH[dmaGtmChannel_u8];
        }

        returnValue_uo = E_OK;
    }

    // The service request node will be modified, too.
    rba_AdcDsIfx_Safe_st.SRM = SRC.DSADCSRM[hwUnit_en].SRM;

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Restore all unit settings after calibration ends.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst: pointer to HW unit configuration.
//!
//! \return none
//!
//! \pre rba_AdcDsIfx_SafeSettingsBeforeCalibration must be used before.
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
void rba_AdcDsIfx_Prv_RestoreSettingsAfterCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst)
{
    rba_AdcDs_HwUnitType hwUnit_en = unit_pcst->hwUnit_en;
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    // DMA is used for calibration purpose, restore modified registers.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        uint8 dmaGtmUnit_u8;
        uint8 dmaGtmChannel_u8;

        (void)dmaUnit_u8;
        // 1.) Disable DMA channel hardware requests.
        DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);
        // 2.) Stop current transaction. The TCOUNT will not be update if it remains running.
        {
            uint32 loopCount_u32 = 0;
            // Reset DMA-Channel.
            DMA.TSR[dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);
            while (((DMA.TSR[dmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) > 0uL) && (loopCount_u32 < 1000uL))
            {
                loopCount_u32++;
            }
        }
        // 3.) Do modifications:
        DMA.CH[dmaChannel_u8].ADICR = rba_AdcDsIfx_Safe_st.DMA_ADICR;
        DMA.CH[dmaChannel_u8].CHCFGR = rba_AdcDsIfx_Safe_st.DMA_CHCFGR;
        SRC.DMACH[dmaChannel_u8] =   (1uL << RBA_REG_SRC_CLRR_POS)               // clear pending request from last conversion first
                                   | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                   | (1uL << RBA_REG_SRC_SWSCLR_POS)
                                   | rba_AdcDsIfx_Safe_st.DMA_SRC;

        // 4.) Start of channel not needed here. Channels are started in StartNewCycle.

        // If additional TIM is used there must be restored one more DMA.
        /* MR12 RULE 13.5 VIOLATION:
           Function free of side effects, returns internal information only. */
        if (    (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
             && (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaGtmUnit_u8, &dmaGtmChannel_u8) == E_OK))
        {
            (void)dmaGtmUnit_u8;
            // 1.) Disable DMA channel hardware requests.
            DMA.TSR[dmaGtmChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);
            // 2.) Stop current transaction. The TCOUNT will not be update if it remains running.
            {
                uint32 loopCount_u32 = 0;
                // Reset DMA-Channel.
                DMA.TSR[dmaGtmChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);
                while (((DMA.TSR[dmaGtmChannel_u8] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) > 0uL) && (loopCount_u32 < 1000uL))
                {
                    loopCount_u32++;
                }
            }
            // 3.) Do modifications:
            DMA.CH[dmaGtmChannel_u8].ADICR = rba_AdcDsIfx_Safe_st.TIM_DMA_ADICR;
            DMA.CH[dmaGtmChannel_u8].CHCFGR = rba_AdcDsIfx_Safe_st.TIM_DMA_CHCFGR;
            SRC.DMACH[dmaGtmChannel_u8] =   (1uL << RBA_REG_SRC_CLRR_POS)               // clear pending request from last conversion first
                                          | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                          | (1uL << RBA_REG_SRC_SWSCLR_POS)
                                          | rba_AdcDsIfx_Safe_st.TIM_DMA_SRC;

            // 5.) Start of channel not needed here. Channels are started in StartNewCycle.
        }

        // Start next measurement from top. Restore original buffer addresses.
        rba_AdcDsIfx_Prv_StartNewCycle(unit_pcst, TRUE);
    }

    // The configuration has gaps, restore existing registers only...
    // The write additional control flags if required, too.
    ADCDS.UNIT[hwUnit_en].MODCFG = rba_AdcDsIfx_Safe_st.MODCFG
                                   | (1uL << RBA_REG_DSADC_MODCFGx_MWC_POS)
                                   | (1uL << RBA_REG_DSADC_MODCFGx_DWC_POS)
                                   | (1uL << RBA_REG_DSADC_MODCFGx_INCWC_POS);
    ADCDS.UNIT[hwUnit_en].DICFG = rba_AdcDsIfx_Safe_st.DICFG
                                   | (1uL << RBA_REG_DSADC_DICFGx_SCWC_POS)
                                   | (1uL << RBA_REG_DSADC_DICFGx_TRWC_POS)
                                   | (1uL << RBA_REG_DSADC_DICFGx_DSWC_POS);
    ADCDS.UNIT[hwUnit_en].FCFGM = rba_AdcDsIfx_Safe_st.FCFGM;
    ADCDS.UNIT[hwUnit_en].FCFGC = rba_AdcDsIfx_Safe_st.FCFGC;
    ADCDS.UNIT[hwUnit_en].FCFGA = rba_AdcDsIfx_Safe_st.FCFGA;
    ADCDS.UNIT[hwUnit_en].IWCTR = rba_AdcDsIfx_Safe_st.IWCTR;
    ADCDS.UNIT[hwUnit_en].BOUNDSEL = rba_AdcDsIfx_Safe_st.BOUNDSEL;
    ADCDS.UNIT[hwUnit_en].RESM = rba_AdcDsIfx_Safe_st.RESM;
    ADCDS.UNIT[hwUnit_en].RESA = rba_AdcDsIfx_Safe_st.RESA;
    ADCDS.UNIT[hwUnit_en].TSTMP = rba_AdcDsIfx_Safe_st.TSTMP;
    ADCDS.UNIT[hwUnit_en].CGSYNC = rba_AdcDsIfx_Safe_st.CGSYNC;
    ADCDS.UNIT[hwUnit_en].RECTCFG = rba_AdcDsIfx_Safe_st.RECTCFG;

    // ...and don't forget the service request node
    SRC.DSADCSRM[hwUnit_en].SRM =   (1uL << RBA_REG_SRC_CLRR_POS)           // clear pending request from last conversion first
                                  | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                  | (1uL << RBA_REG_SRC_SWSCLR_POS);
    SRC.DSADCSRM[hwUnit_en].SRM = rba_AdcDsIfx_Safe_st.SRM;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Prepare internal variables for calibration.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param unit_pcst
//! \param requiredBufferSize_u32
//!
//! \return none
//!
//! \pre none
//!
//! \post Values can be added for calibration purpose.
//!
///////////////////////////////////////////////////////////////////////////////
void rba_AdcDsIfx_Prv_PrepareCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, uint32 requiredBufferSize_u32)
{
    // Set decimation rate to minimum
    rba_AdcDs_DecimationRate_tuo decimationRate_uo = RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE;

    // Clear values and counters.
    rba_AdcDsIfx_Prv_LowerValueSum_s32 = 0;
    rba_AdcDsIfx_Prv_LowerValueCount_u32 = 0;
    rba_AdcDsIfx_Prv_UpperValueSum_s32 = 0;
    rba_AdcDsIfx_Prv_UpperValueCount_u32 = 0;

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)

    rba_AdcDsIfx_Prv_TransitionCount_u32 = 0;

    // Unknown value location without transition.
    rba_AdcDsIfx_ValueLocationAfterTransition = RBA_ADCDSIFX_PRV_VF_NEW;

#endif

    // Startup with defined buffer content.
    rba_AdcDsIfx_Prv_Debug_ClearBuffers();

    // DMA is used for calibration purpose, restore modified registers.
    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &rba_AdcDsIfx_Prv_dmaUnit_u8, &rba_AdcDsIfx_Prv_dmaChannel_u8) == E_OK)
    {
        uint8 dmaGtmUnit_u8;
        uint8 dmaGtmChannel_u8;

        // 1.) Disable DMA channel hardware requests.
        DMA.TSR[rba_AdcDsIfx_Prv_dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);
        // 2.) Stop current transaction. The TCOUNT will not be update if it remains running.
        {
            uint32 loopCount_u32 = 0;
            // Reset DMA-Channel.
            DMA.TSR[rba_AdcDsIfx_Prv_dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);
            while (((DMA.TSR[rba_AdcDsIfx_Prv_dmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) > 0uL) && (loopCount_u32 < 1000uL))
            {
                loopCount_u32++;
            }
        }
        // 3.) Do modifications:
        // Set DMA transfer mode and transfer counter:
        // - enable hardware triggered transfer
        // - single mode operation.
        // - transfer 1 block with 1 move, 16 bit (depends on rba_AdcDs_AdcValue_tuo)
        DMA.CH[rba_AdcDsIfx_Prv_dmaChannel_u8].CHCFGR =   (1uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)   // 1u => 16 bit
                                                        | (requiredBufferSize_u32 << RBA_REG_DMA_CHCFGRx_TREL_POS);
        // Transfer values to buffer with sufficient size.
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Pointer assignment to a register requires cast. */
        DMA.CH[rba_AdcDsIfx_Prv_dmaChannel_u8].DADR = (uint32)rba_AdcDsIfx_Prv_calibBuffer_as16;
        // Set buffer length.
        DMA.CH[rba_AdcDsIfx_Prv_dmaChannel_u8].ADICR &= ~(((1uL << RBA_REG_DMA_ADICRx_CBLD_LEN) - 1uL) << RBA_REG_DMA_ADICRx_CBLD_POS);
        DMA.CH[rba_AdcDsIfx_Prv_dmaChannel_u8].ADICR |= (RBA_ADCDSIFX_PRV_CALIBBUFFER_ADRBITS << RBA_REG_DMA_ADICRx_CBLD_POS);

        // Clear pending request from last conversion.
        SRC.DMACH[rba_AdcDsIfx_Prv_dmaChannel_u8] |=   (1uL << RBA_REG_SRC_CLRR_POS)
                                                     | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                                     | (1uL << RBA_REG_SRC_SWSCLR_POS);

        // 4.) If additional TIM is used this is saved as well.
        //     The TIMs DMA must be used for calibration purpose because the ISR is driven by this DMA.
        /* MR12 RULE 13.5 VIOLATION:
           Function free of side effects, returns internal information only. */
        if (    (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
             && (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaGtmUnit_u8, &dmaGtmChannel_u8) == E_OK))
        {
            // 4.a) Disable DMA channel hardware requests.
            DMA.TSR[dmaGtmChannel_u8] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);
            // 4.b) Stop current transaction. The TCOUNT will not be update if it remains running.
            {
                uint32 loopCount_u32 = 0;
                // Reset DMA-Channel.
                DMA.TSR[dmaGtmChannel_u8] = (1uL << RBA_REG_DMA_TSRx_RST_POS);
                while (((DMA.TSR[dmaGtmChannel_u8] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) > 0uL) && (loopCount_u32 < 1000uL))
                {
                    loopCount_u32++;
                }
            }
            // 4.c) Do modifications:
            //      Set DMA transfer mode and transfer counter:
            //      - enable hardware triggered transfer
            //      - single mode operation
            //      - transfer 1 block with 1 move, 32 bit
            DMA.CH[dmaGtmChannel_u8].CHCFGR =   (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)   // 2u => 32 bit
                                              | (requiredBufferSize_u32 << RBA_REG_DMA_CHCFGRx_TREL_POS);
            // Do not increment TIM destination address to avoid buffer overflow.
            DMA.CH[dmaGtmChannel_u8].ADICR &= ~(1uL << RBA_REG_DMA_ADICRx_INCD_POS);

            // Clear pending request from last conversion.
            SRC.DMACH[dmaGtmChannel_u8] |=   (1uL << RBA_REG_SRC_CLRR_POS)
                                           | (1uL << RBA_REG_SRC_IOVCLR_POS)
                                           | (1uL << RBA_REG_SRC_SWSCLR_POS);

            // 4.d) Enable DMA channel hardware requests. The TREL value is copied to TCOUNT value when a new DMA
            //      transaction is requested and shadow address register contents is not equal 0.
            DMA.TSR[dmaGtmChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
        }

        // 5.) Enable DMA channel hardware requests. The TREL value is copied to TCOUNT value when a new DMA
        //     transaction is requested and shadow address register contents is not equal 0.
        DMA.TSR[rba_AdcDsIfx_Prv_dmaChannel_u8] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
    }

    // The number of samples for evaluation.
    rba_AdcDsIfx_Prv_numberOfSamples_u32 = rba_AdcDsIfx_Prv_GetNumberOfSamples(decimationRate_uo);

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)

    // Use different transition detection values depending on gain level.
    switch ((ADCDS.UNIT[unit_pcst->hwUnit_en].MODCFG >> RBA_REG_DSADC_MODCFGx_GAINSEL_POS) & (((1uL << RBA_REG_DSADC_MODCFGx_GAINSEL_LEN) - 1uL)))
    {
        case (uint32)RBA_ADCDS_GAIN_2:
            rba_AdcDsIfx_Prv_transitionDetection_s32 = 2 * RBA_ADCDSIFX_PRV_TRANSITION_DETECTION_DIFF;
            break;

        case (uint32)RBA_ADCDS_GAIN_4:
            rba_AdcDsIfx_Prv_transitionDetection_s32 = 4 * RBA_ADCDSIFX_PRV_TRANSITION_DETECTION_DIFF;
            break;

        case (uint32)RBA_ADCDS_GAIN_8:
        case (uint32)RBA_ADCDS_GAIN_16:
            // Note: Gain 16 is invalid and must not be calibrated! Use gain 8 instead.
            rba_AdcDsIfx_Prv_transitionDetection_s32 = 8 * RBA_ADCDSIFX_PRV_TRANSITION_DETECTION_DIFF;
            break;

        case (uint32)RBA_ADCDS_GAIN_1:
        default:
            rba_AdcDsIfx_Prv_transitionDetection_s32 = RBA_ADCDSIFX_PRV_TRANSITION_DETECTION_DIFF;
            break;
    }

#endif

    // Set modulator clock divider to 20MHz always. There is no difference in OSR for the lowest two output
    // sample rates (31.25kHz and 35.71kHz) but the calibration will run much faster.
    {
        uint32 modcfg_u32 = ADCDS.UNIT[unit_pcst->hwUnit_en].MODCFG & ~(((1uL << RBA_REG_DSADC_MODCFGx_DIVM_LEN) - 1uL) << RBA_REG_DSADC_MODCFGx_DIVM_POS);
        modcfg_u32 |= 1uL << RBA_REG_DSADC_MODCFGx_DIVM_POS;   // 1 ==> RBA_ADCDSIFX_MCLK_DIV_4
        ADCDS.UNIT[unit_pcst->hwUnit_en].MODCFG = modcfg_u32 | (1uL << RBA_REG_DSADC_MODCFGx_DWC_POS);
    }
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check measurement state for measurements without interrupt use.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param none
//!
//! \return E_OK if measurement has been finished.
//!
//! \pre none
//!
//! \post none.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_IsMeasurementFinished(void)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    if ((DMA.TSR[rba_AdcDsIfx_Prv_dmaChannel_u8] & (1uL << RBA_REG_DMA_TSRx_HTRE_POS)) == 0uL)
    {
        returnValue_uo = E_OK;
    }
    else
    {
        // Reduce bus/crossbar load for other CPUs.
        Mcu_Rb_WaitNop(8);
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get lower average value for the 5V reference ( => 10 * 0.5V).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param Pointer to result value.
//!
//! \return E_OK if result value has been written.
//!
//! \pre none
//!
//! \post none.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_GetLowerAverageValue(uint32 numberOfSamples_u32, sint32* const resultValue_ps32)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // Note: Use 10, 20 or 40 values of the 0.5V calibration signal and return the
    // value as 5.0V calibration signal to increase accuracy.

    switch (numberOfSamples_u32)
    {
        case 40uL:
            rba_AdcDsIfx_Prv_LowerValueSum_s32 /= 4;
            returnValue_uo = E_OK;
            break;

        case 20uL:
            rba_AdcDsIfx_Prv_LowerValueSum_s32 /= 2;
            returnValue_uo = E_OK;
            break;

        case 10uL:
            returnValue_uo = E_OK;
            break;

        default:
            break;
    }
    *resultValue_ps32 = rba_AdcDsIfx_Prv_LowerValueSum_s32;

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get upper average value for the 5V reference ( => 10 * 0.5V).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param Pointer to result value.
//!
//! \return E_OK if result value has been written.
//!
//! \pre none
//!
//! \post none.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_GetUpperAverageValue(uint32 numberOfSamples_u32, sint32* const resultValue_ps32)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // Calculation of average value depends on number of samples.
    // The amplitude of the square wave generator is 0.5V.
    // Static calibration is done with a signal of 5.0V.
    // For further use the calculation of the average upper value returns a result independent of the
    // used calibration signal.
    switch (numberOfSamples_u32)
    {
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

        // Static calibration with calibration signal amplitude of 5.0V
        case 40uL:
            rba_AdcDsIfx_Prv_UpperValueSum_s32 /= (4 * 10);
            returnValue_uo = E_OK;
            break;

        case 20uL:
            rba_AdcDsIfx_Prv_UpperValueSum_s32 /= (2 * 10);
            returnValue_uo = E_OK;
            break;

        case 10uL:
            rba_AdcDsIfx_Prv_UpperValueSum_s32 /= 10;
            returnValue_uo = E_OK;
            break;
#else

        // Square wave calibration with calibration signal amplitude of 0.5V.
        // Compared to static calibration the calculation factor is set from 10 to 1.
        // This leads to calculation results in a value range which is equal to results of static calibration.
        case 40uL:
            rba_AdcDsIfx_Prv_UpperValueSum_s32 /= (4 * 1);
            returnValue_uo = E_OK;
            break;

        case 20uL:
            rba_AdcDsIfx_Prv_UpperValueSum_s32 /= (2 * 1);
            returnValue_uo = E_OK;
            break;

        case 10uL:
            rba_AdcDsIfx_Prv_UpperValueSum_s32 /= 1;
            returnValue_uo = E_OK;
            break;
#endif

        default:
            break;
    }
    *resultValue_ps32 = rba_AdcDsIfx_Prv_UpperValueSum_s32;

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get offset average value.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param Pointer to result value.
//!
//! \return E_OK if result value has been written.
//!
//! \pre none
//!
//! \post none.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_GetOffsetAverageValue(sint32* const resultValue_ps32)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

    if (rba_AdcDsIfx_Prv_UpperValueCount_u32 > 0uL)
    {
        uint32 tempUpValCnt_u32 = (rba_AdcDsIfx_Prv_UpperValueCount_u32 / 2uL);

        // Improve accuracy for coming division.
        if (rba_AdcDsIfx_Prv_UpperValueSum_s32 > 0)
        {
            rba_AdcDsIfx_Prv_UpperValueSum_s32 += (sint32)tempUpValCnt_u32;
        }
        else
        {
            rba_AdcDsIfx_Prv_UpperValueSum_s32 -= (sint32)tempUpValCnt_u32;
        }

        // Note: Must cast divisor for signed division.
        *resultValue_ps32 = rba_AdcDsIfx_Prv_UpperValueSum_s32 / (sint32)rba_AdcDsIfx_Prv_UpperValueCount_u32;
        returnValue_uo = E_OK;
    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate gain measurement data. In the first step the values will be
//! evaluated by a filter, the second step cumulates the required values.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param maxBufferIndex_u32: The index of the last conversion result.
//!
//! \return none
//!
//! \pre rba_AdcDsIfx_Prv_calibBuffer_as16 must contain sufficient values
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_EvaluateGainMeasurement(const uint32 maxBufferIndex_u32)
{
    uint32 calibBufferIndex_u32;
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)
    sint16 temp_s16;
    uint32 index1_u32;
    uint32 index2_u32;

    // Swap buffer content.
    // Loop through half of the array of calibration conversion results.
    for (calibBufferIndex_u32 = 0uL; calibBufferIndex_u32 < ((maxBufferIndex_u32 - RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS)/2uL); calibBufferIndex_u32++)
    {
        // Index which starts from beginning of the array and moves forward.
        index1_u32 = calibBufferIndex_u32 + RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS;
        // Index which starts from the end of the array and moves backward.
        index2_u32 = maxBufferIndex_u32 - 1uL - calibBufferIndex_u32;
        // Store a value from "start-of-array"-side temporarily.
        temp_s16 = rba_AdcDsIfx_Prv_calibBuffer_as16[index1_u32];
        // Overwrite this value with the respective value from "end-of-array"-side.
        rba_AdcDsIfx_Prv_calibBuffer_as16[index1_u32] = rba_AdcDsIfx_Prv_calibBuffer_as16[index2_u32];
        // Overwrite value at "end-of-array"-side with temporarily saved value of "start-of-array"-side.
        rba_AdcDsIfx_Prv_calibBuffer_as16[index2_u32] = temp_s16;
    }
    // Equalize the first two values to avoid unintended "transition edge".
    rba_AdcDsIfx_Prv_calibBuffer_as16[RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS - 1uL] =
            rba_AdcDsIfx_Prv_calibBuffer_as16[RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS];
#endif

    // First values in calib buffer are invalid after converter start, buffer must contain >2 values for backward modification.
    for (calibBufferIndex_u32 = RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS; calibBufferIndex_u32 < maxBufferIndex_u32; calibBufferIndex_u32++)
    {
        // Preparation of measurement buffer depends on type of used calibration.
        // Which type is used depends on the used uc-step.

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)

        // Static calibration is used
        //
        // Refill calibFilter and calibBuffer in a way that further calculation is independent of the used
        // calibration signal. Therefore mark all measured values as UPPER values and fill all other values with 0.
        // Mark those filled with 0 as LOWER values. Transitions are not needed.
        //
        // xxxxxxxxxxxxxxxxxxxxxxxxxx
        //
        //                           xxxxxxxxxxxxxxxxxxxxxxxxxx
        //
        // Legend: x  measured values used for calibration
        //
        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_UPPER;

        if (calibBufferIndex_u32 >= (rba_AdcDsIfx_Prv_numberOfSamples_u32 + RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS))
        {
            rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_LOWER;
            rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32] = 0;
        }
#else
        // Square wave calibration is used

        // The value filter content depends on its predecessor.
        switch (rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32 - 1uL])
        {
            // Wait for first edge in calibration signal.
            case RBA_ADCDSIFX_PRV_VF_INVALID:
            case RBA_ADCDSIFX_PRV_VF_NEW:
                switch (rba_AdcDsIfx_Prv_GetTransition(rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32], rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32 - 1uL]))
                {
                    case RBA_ADCDSIFX_PRV_TRANSITION_RISING_EDGE:
                        rba_AdcDsIfx_ValueLocationAfterTransition = RBA_ADCDSIFX_PRV_VF_UPPER;
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_TRANSITION;
                        rba_AdcDsIfx_Prv_TransitionCount_u32++;
                        break;

                    case RBA_ADCDSIFX_PRV_TRANSITION_FALLING_EDGE:
                        rba_AdcDsIfx_ValueLocationAfterTransition = RBA_ADCDSIFX_PRV_VF_LOWER;
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_TRANSITION;
                        rba_AdcDsIfx_Prv_TransitionCount_u32++;
                        break;

                    case RBA_ADCDSIFX_PRV_TRANSITION_NONE:
                    default:
                        // NEW is unspecified, will not be used for further processing.
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_NEW;
                        break;
                }
                break;

            // Last value is transition. Do not use this value.
            case RBA_ADCDSIFX_PRV_VF_TRANSITION:
                rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_DISCARD1;
                break;

            // Last value is first discarted value. Do not use this value.
            case RBA_ADCDSIFX_PRV_VF_DISCARD1:
                rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_DISCARD2;
                break;

            // Last value is second discarted value. Use next value for evaluation.
            case RBA_ADCDSIFX_PRV_VF_DISCARD2:
                rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = rba_AdcDsIfx_ValueLocationAfterTransition;
                break;

            // Last value is normal upper/lower value.
            case RBA_ADCDSIFX_PRV_VF_UPPER:
            case RBA_ADCDSIFX_PRV_VF_LOWER:
                switch (rba_AdcDsIfx_Prv_GetTransition(rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32], rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32 - 1uL]))
                {
                    case RBA_ADCDSIFX_PRV_TRANSITION_RISING_EDGE:
                        rba_AdcDsIfx_ValueLocationAfterTransition = RBA_ADCDSIFX_PRV_VF_UPPER;
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_TRANSITION;
                        // Previous values must not be used for evaluation.
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32-1uL] = RBA_ADCDSIFX_PRV_VF_DISCARD1;
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32-2uL] = RBA_ADCDSIFX_PRV_VF_DISCARD2;
                        rba_AdcDsIfx_Prv_TransitionCount_u32++;
                        break;

                    case RBA_ADCDSIFX_PRV_TRANSITION_FALLING_EDGE:
                        rba_AdcDsIfx_ValueLocationAfterTransition = RBA_ADCDSIFX_PRV_VF_LOWER;
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_TRANSITION;
                        // Previous values must not be used for evaluation.
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32-1uL] = RBA_ADCDSIFX_PRV_VF_DISCARD1;
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32-2uL] = RBA_ADCDSIFX_PRV_VF_DISCARD2;
                        rba_AdcDsIfx_Prv_TransitionCount_u32++;
                        break;

                    case RBA_ADCDSIFX_PRV_TRANSITION_NONE:
                    default:
                        // NEW is unspecified, will not be used for further processing.
                        rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = rba_AdcDsIfx_ValueLocationAfterTransition;
                        break;
                }
                break;

            default:
                break;
        }
#endif
    }

    // Collect correct values.
    for (calibBufferIndex_u32 = RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS; calibBufferIndex_u32 < maxBufferIndex_u32; calibBufferIndex_u32++)
    {
        switch (rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32])
        {
            case RBA_ADCDSIFX_PRV_VF_UPPER:
                if (rba_AdcDsIfx_Prv_UpperValueCount_u32 < rba_AdcDsIfx_Prv_numberOfSamples_u32)
                {
                    rba_AdcDsIfx_Prv_UpperValueSum_s32 += rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32];
                    rba_AdcDsIfx_Prv_UpperValueCount_u32++;
                }
                else
                {
                    rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_IGNORED;
                }
                break;

            case RBA_ADCDSIFX_PRV_VF_LOWER:
                if (rba_AdcDsIfx_Prv_LowerValueCount_u32 < rba_AdcDsIfx_Prv_numberOfSamples_u32)
                {
                    rba_AdcDsIfx_Prv_LowerValueSum_s32 += rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32];
                    rba_AdcDsIfx_Prv_LowerValueCount_u32++;
                }
                else
                {
                    rba_AdcDsIfx_Prv_calibFilter_auo[calibBufferIndex_u32] = RBA_ADCDSIFX_PRV_VF_IGNORED;
                }
                break;

            default:
                break;
        }
    }

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3_C)
    // Adapt results to Device 3C in order to evaluate calibration results of all IFX devices in a same way.
    rba_AdcDsIfx_Prv_LowerValueCount_u32 = rba_AdcDsIfx_Prv_UpperValueCount_u32;
    rba_AdcDsIfx_Prv_LowerValueSum_s32 = 0;
#endif

    // Finally set result
    if (    (rba_AdcDsIfx_Prv_LowerValueCount_u32 >= rba_AdcDsIfx_Prv_numberOfSamples_u32)
         && (rba_AdcDsIfx_Prv_UpperValueCount_u32 >= rba_AdcDsIfx_Prv_numberOfSamples_u32))
    {
        returnValue_uo = E_OK;
    }
    return returnValue_uo;
}

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)

///////////////////////////////////////////////////////////////////////////////
//! \brief Get transition type for 2 neighboured values.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param newValue_u16: The value which should be checked.
//! \param previousValue_u16: The previous measuerd value.
//!
//! \return rba_AdcDsIfx_Transition_ten.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
static rba_AdcDsIfx_Transition_ten rba_AdcDsIfx_Prv_GetTransition(sint16 newValue_s16, sint16 previousValue_s16)
{
    rba_AdcDsIfx_Transition_ten transition_en = RBA_ADCDSIFX_PRV_TRANSITION_NONE;

    if (newValue_s16 > previousValue_s16)
    {
        // Check for rising edge transition.
        if ((newValue_s16 - previousValue_s16) > rba_AdcDsIfx_Prv_transitionDetection_s32)
        {
            transition_en = RBA_ADCDSIFX_PRV_TRANSITION_RISING_EDGE;
        }
    }
    else
    {
        // Check for falling edge transition.
        if ((previousValue_s16 - newValue_s16) > rba_AdcDsIfx_Prv_transitionDetection_s32)
        {
            transition_en = RBA_ADCDSIFX_PRV_TRANSITION_FALLING_EDGE;
        }
    }

    return transition_en;
}

#endif

///////////////////////////////////////////////////////////////////////////////
//! \brief Evaluate offset measurement data. Values will be cumulated.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-Reentrant
//!
//! \param maxBufferIndex_u32: The index of the last conversion result.
//!
//! \return none
//!
//! \pre rba_AdcDsIfx_Prv_calibBuffer_as16 must contain sufficient values
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDsIfx_Prv_EvaluateOffsetMeasurement(const uint32 maxBufferIndex_u32)
{
    uint32 calibBufferIndex_u32;
    Std_ReturnType returnValue_uo = E_NOT_OK;

    // First values in calib buffer are invalid after converter start, buffer must contain >2 values for backward modification.
    for (calibBufferIndex_u32 = RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS; calibBufferIndex_u32 < maxBufferIndex_u32; calibBufferIndex_u32++)
    {
        if (rba_AdcDsIfx_Prv_UpperValueCount_u32 < RBA_ADCDSIFX_PRV_OFFSET_VALUES)
        {
            rba_AdcDsIfx_Prv_UpperValueSum_s32 += rba_AdcDsIfx_Prv_calibBuffer_as16[calibBufferIndex_u32];
            rba_AdcDsIfx_Prv_UpperValueCount_u32++;
        }
        else
        {
            break;
        }
    }

    // Finally set result
    if (rba_AdcDsIfx_Prv_UpperValueCount_u32 >= RBA_ADCDSIFX_PRV_OFFSET_VALUES)
    {
        returnValue_uo = E_OK;
    }
    return returnValue_uo;
}


#endif // ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))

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
//- End of File ---------------------------------------------------------------
