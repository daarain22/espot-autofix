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

#ifndef RBA_ADCDSIFX_H
#define RBA_ADCDSIFX_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_AdcDs_Types.h"
#include "rba_AdcDs_Cfg.h"

//- Macros --------------------------------------------------------------------

// The type for the configured logical hardware units (deprecated).
// Note: This is for compatibility with previous released APIs only. Must not be used in the future.
typedef rba_AdcDs_Cfg_UnitNumber_ten rba_AdcDs_Unit_tuo;

//! \brief The modulator clock divider value.
//! Valid divider values must ensure that modulator frequency does not exceed 20MHz.
//! Note: Works for PRE and Step-A (Infineon), will be specified from Step-B on.
#define RBA_ADCDSIFX_MCLK_DIV_2                 0uL               // not allowed for RBA_ADCDS_CLOCK_SYSTEM, RBA_ADCDS_CLOCK_FLEXRAY
#define RBA_ADCDSIFX_MCLK_DIV_4                 1uL               // not allowed for RBA_ADCDS_CLOCK_SYSTEM
#define RBA_ADCDSIFX_MCLK_DIV_6                 2uL
#define RBA_ADCDSIFX_MCLK_DIV_8                 3uL
#define RBA_ADCDSIFX_MCLK_DIV_10                4uL               // 8MHz @ RBA_ADCDS_CLOCK_FLEXRAY (common to JDP)
#define RBA_ADCDSIFX_MCLK_DIV_12                5uL
#define RBA_ADCDSIFX_MCLK_DIV_14                6uL
#define RBA_ADCDSIFX_MCLK_DIV_16                7uL
#define RBA_ADCDSIFX_MCLK_DIV_18                8uL
#define RBA_ADCDSIFX_MCLK_DIV_20                9uL
#define RBA_ADCDSIFX_MCLK_DIV_22                10uL
#define RBA_ADCDSIFX_MCLK_DIV_24                11uL
#define RBA_ADCDSIFX_MCLK_DIV_26                12uL
#define RBA_ADCDSIFX_MCLK_DIV_28                13uL
#define RBA_ADCDSIFX_MCLK_DIV_30                14uL
#define RBA_ADCDSIFX_MCLK_DIV_32                15uL

//! \brief The input frequency of the modulator.
#define RBA_ADCDSIFX_CLOCK_OFF                  0x00u           //!< OFF
#define RBA_ADCDSIFX_CLOCK_SYSTEM               0x01u           //!< 100MHz
#define RBA_ADCDSIFX_CLOCK_FLEXRAY              0x02u           //!< 80MHz, FlexRay clock with low jitter
#define RBA_ADCDSIFX_CLOCK_OSC                  0x04u           //!< 20MHz, ext. quartz frequency

//! \brief The FIR filter chain settings.
//! \note Not used for JDP which allows general setting of decimation rate only.
#define RBA_ADCDSIFX_FIR_FILTER_OFF             0x00uL            //!< No filtering.
#define RBA_ADCDSIFX_FIR_FILTER_FIR1            0x01uL            //!< FIR1 filter active.
#define RBA_ADCDSIFX_FIR_FILTER_FIR2            0x02uL            //!< FIR2 filter active.
#define RBA_ADCDSIFX_FIR_FILTER_FIR12           (RBA_ADCDSIFX_FIR_FILTER_FIR1 | RBA_ADCDSIFX_FIR_FILTER_FIR2)

//! \brief The COMB filter chain settings.
//! \note Not used for JDP which allows general setting of decimation rate only.
#define RBA_ADCDSIFX_COMB_FILTER_OFF            0x00uL            //!< CFEN == 0
#define RBA_ADCDSIFX_COMB_FILTER_COMB1          0x04uL            //!< Comb1 filter active, CFEN == 1.
#define RBA_ADCDSIFX_COMB_FILTER_COMB2          0x05uL            //!< Comb2 filter active, CFEN == 1.
#define RBA_ADCDSIFX_COMB_FILTER_COMB3          0x06uL            //!< Comb3 filter active, CFEN == 1.
#define RBA_ADCDSIFX_COMB_FILTER_COMBF          0x07uL            //!< CombF filter active, CFEN == 1.

// Access to logical unit with correct type.
// The rba_AdcDs_InfoEntry_tst does not contain correct type to prevent circular include problem.
#define RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit)   ((rba_AdcDs_Cfg_UnitNumber_ten)rba_AdcDsIfx_infoTable_st[hwUnit].unit_u32)

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

// The info table where values should be written to.
// This will be created and it's length must match all available hardware units.
extern rba_AdcDs_InfoEntry_tst rba_AdcDsIfx_infoTable_st[RBA_ADCDSIFX_NUM_UNITS];

// Pointer to IFX configuration.
extern const rba_AdcDs_ConfigType* rba_AdcDsIfx_Config_pcst;

#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"


//- Functions -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

extern Std_ReturnType rba_AdcDsIfx_Init(const rba_AdcDs_ConfigType* configuration_pcst);
extern Std_ReturnType rba_AdcDsIfx_DeInit(void);
extern Std_ReturnType rba_AdcDsIfx_SetInputSignal(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_InputSignal_ten inputSignal_en, rba_AdcDs_InputReference_ten inputReference_en);
extern Std_ReturnType rba_AdcDsIfx_SetModulatorClockDivider(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Divider_tuo clkDivider_uo);
extern Std_ReturnType rba_AdcDsIfx_SetGain(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Gain_ten gain_en);
extern Std_ReturnType rba_AdcDsIfx_SetMuxChannel(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_MuxChannel_ten muxChannel_en);
extern Std_ReturnType rba_AdcDsIfx_SetFilterParameters(rba_AdcDs_Cfg_UnitNumber_ten unit_en, const rba_AdcDs_FilterParameters_tst* filterParameters_pcst);
extern Std_ReturnType rba_AdcDsIfx_EnableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsIfx_DisableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsIfx_RestartUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern sint32 rba_AdcDsIfx_GetDifferentialSignalPolarity(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsIfx_GetOutputSettlingDelay(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsIfx_GetOutputSampleTime(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_Error_ten rba_AdcDsIfx_GetAndResetLastError(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsIfx_GetWritePointerOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsIfx_StartNewCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsIfx_FinalizeLastCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern boolean rba_AdcDsIfx_IsCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern boolean rba_AdcDsIfx_ClearCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsIfx_GetGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsIfx_GetImprovedGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern sint32 rba_AdcDsIfx_GetOffsetCorrection(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_State_ten rba_AdcDsIfx_GetState(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_CalibState_ten rba_AdcDsIfx_GetCalibrationState(rba_AdcDs_Cfg_UnitNumber_ten unit_en);

#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
extern Std_ReturnType rba_AdcDsIfx_CalibrateGainAndOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern void rba_AdcDsIfx_Prv_RuntimeCalibrationCallback(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
#endif

extern Std_ReturnType rba_AdcDsIfx_InitCheck(const rba_AdcDs_ConfigType* configuration_pcst);

#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#endif // RBA_ADCDS_H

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
