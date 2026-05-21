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

#ifndef RBA_ADCDSJDP_H
#define RBA_ADCDSJDP_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_AdcDs_Types.h"
#include "rba_AdcDs_Cfg.h"

//- Macros --------------------------------------------------------------------

#define RBA_ADCDSJDP_DMA_TCD_TSIZE_8        0uL      // Transfer size: 8-bit
#define RBA_ADCDSJDP_DMA_TCD_TSIZE_16       1uL      // Transfer size: 16-bit
#define RBA_ADCDSJDP_DMA_TCD_TSIZE_32       2uL      // Transfer size: 32-bit

// The type for the configured logical hardware units (deprecated).
// Note: This is for compatibility with previous released APIs only. Must not be used in the future.
typedef rba_AdcDs_Cfg_UnitNumber_ten rba_AdcDs_Unit_tuo;

///////////////////////////////////////////////////////////////
// Some function like macros for currently not used functions.
///////////////////////////////////////////////////////////////

// Signal polarity is always 1 for JDP because negative input line is not available.
LOCAL_INLINE sint32 rba_AdcDsJdp_GetDifferentialSignalPolarity(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    (void)unit_en;
    return 1;
}

// There is only one clock divider for all units.
LOCAL_INLINE Std_ReturnType rba_AdcDsJdp_SetModulatorClockDivider(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Divider_tuo clkDivider_uo)
{
    (void)unit_en;
    (void)clkDivider_uo;
    return (Std_ReturnType)E_NOT_OK;
}

// Access to logical unit with correct type.
// The rba_AdcDs_InfoEntry_tst does not contain correct type to prevent circular include problem.
#define RBA_ADCDSJDP_GET_LOGICAL_UNIT(hwUnit)   ((rba_AdcDs_Cfg_UnitNumber_ten)rba_AdcDsJdp_infoTable_st[hwUnit].unit_u32)

//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

// NOTE:
// This naming is not CodingGuideline conform and is used to get access to the HW unit registers like
// implemented in IFX. This is good to produce human readable code.
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
typedef struct
{
    rba_Reg_SDADC_tst* UNIT[RBA_REG_SDADC_NUM_UNIT+1];
} rba_AdcDsJdp_SDADC_Dev2_Unit_tst;
#endif

//- Variables -----------------------------------------------------------------

// The info table where values should be written to.
// This will be created and it's length must match all available hardware units.
#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
extern rba_AdcDs_InfoEntry_tst rba_AdcDsJdp_infoTable_st[RBA_ADCDSJDP_NUM_UNITS+1];
#else
extern rba_AdcDs_InfoEntry_tst rba_AdcDsJdp_infoTable_st[RBA_ADCDSJDP_NUM_UNITS];
#endif
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"

// Pointer to configuration.
#define RBA_ADCDS_START_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"
extern const rba_AdcDs_ConfigType* rba_AdcDsJdp_Config_pcst;
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#include "rba_AdcDs_MemMap.h"


// Table ensures index access to HW units. The reason for this is the fact that
// JDP ADC units are scattered over internal memory.
#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
extern const rba_AdcDsJdp_SDADC_Dev2_Unit_tst rba_AdcDsJdp_Units_cst;
#else
extern const rba_Reg_SDADC_Unit_tst rba_AdcDsJdp_Units_cst;
#endif
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"

// Use IFX-like access.
#define SDADC rba_AdcDsJdp_Units_cst


//- Functions -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

extern Std_ReturnType rba_AdcDsJdp_Init(const rba_AdcDs_ConfigType* configuration_pcst);
extern Std_ReturnType rba_AdcDsJdp_DeInit(void);
extern Std_ReturnType rba_AdcDsJdp_SetInputSignal(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_InputSignal_ten inputSignal_en, rba_AdcDs_InputReference_ten inputReference_en);
// Currently implemented as function like macro:
//extern Std_ReturnType rba_AdcDsJdp_SetModulatorClockDivider(rba_AdcDs_Divider_tuo clkDivider_uo);
extern Std_ReturnType rba_AdcDsJdp_SetGain(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Gain_ten gain_en);
extern Std_ReturnType rba_AdcDsJdp_SetMuxChannel(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_MuxChannel_ten muxChannel_en);
extern Std_ReturnType rba_AdcDsJdp_SetFilterParameters(rba_AdcDs_Cfg_UnitNumber_ten unit_en, const rba_AdcDs_FilterParameters_tst* filterParameters_pcst);
extern Std_ReturnType rba_AdcDsJdp_EnableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsJdp_DisableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsJdp_RestartUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
// Currently implemented as function like macro:
//extern sint32 rba_AdcDsJdp_GetDifferentialSignalPolarity(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsJdp_GetOutputSettlingDelay(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsJdp_GetOutputSampleTime(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_Error_ten rba_AdcDsJdp_GetAndResetLastError(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsJdp_GetWritePointerOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsJdp_StartNewCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDsJdp_FinalizeLastCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern boolean rba_AdcDsJdp_IsCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern boolean rba_AdcDsJdp_ClearCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsJdp_GetGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDsJdp_GetImprovedGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern sint32 rba_AdcDsJdp_GetOffsetCorrection(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_State_ten rba_AdcDsJdp_GetState(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_CalibState_ten rba_AdcDsJdp_GetCalibrationState(rba_AdcDs_Cfg_UnitNumber_ten unit_en);

#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
extern Std_ReturnType rba_AdcDsJdp_CalibrateGainAndOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern void rba_AdcDsJdp_Prv_RuntimeCalibrationCallback(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
#endif

extern Std_ReturnType rba_AdcDsJdp_InitCheck(const rba_AdcDs_ConfigType* configuration_pcst);

#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#endif // RBA_ADCDSJDP_H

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
