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

#ifndef RBA_ADCDSIFX_PRV_H
#define RBA_ADCDSIFX_PRV_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_AdcDs_Types.h"
#include "rba_AdcDs_Cfg.h"

//- Macros --------------------------------------------------------------------

// Memory location for device specific calibration data
#define RBA_ADCDSIFX_PRV_FLASH_DF_UCB               0xAF100000UL    // Flash 16 KByte DF0 (DF_UCB)
#define RBA_ADCDSIFX_PRV_FLASH_DF_UCB4              (RBA_ADCDSIFX_PRV_FLASH_DF_UCB + 0x1000UL)

// Read calibration data from special FLASH area.
// Note: First delivered examples of Dev3_C and Dev4 were still unprogrammed and contains 0 or FFFF which is not valid.
//       Therefore the signed compare is done in this macro to substitute the invalid values.
#define RBA_ADCDSIFX_PRV_ASQ(unit)                  (((        (*(sint16*)(RBA_ADCDSIFX_PRV_FLASH_DF_UCB4 + 0x80UL + (8UL * (uint32)(unit))))) > 0) ? \
                                                      ((uint32)(*(uint16*)(RBA_ADCDSIFX_PRV_FLASH_DF_UCB4 + 0x80UL + (8UL * (uint32)(unit))))) : 10000UL)

// Total number of measurements for calibration purpose.
#define RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE           256u
#define RBA_ADCDSIFX_PRV_CALIBBUFFER_ADRBITS        9uL          // 2**RBA_ADCDSIFX_PRV_CALIBBUFFER_ADRBITS == RBA_ADCDSIFX_PRV_CALIBBUFFER_SIZE in bytes

// Number of offset measurements additional values which can be used if one measured value is out of range
#define RBA_ADCDSIFX_PRV_OFFSET_VALUES              20uL
#define RBA_ADCDSIFX_PRV_OFFSET_ADDITIONAL_VALUES   1uL

// Throw away these number of measurements before evaluation.
// Due to group delay and pulse (caused by switching the input into calibration state) 32 invalid samples may occur.
#define RBA_ADCDSIFX_PRV_INVALID_MEASUREMENTS       32uL

// The frequency divider value for calibration
#define RBA_ADCDSIFX_PRV_CALIB_FREQUENCY_DIVIDER    8192uL

// The minimum decimation rate
#define RBA_ADCDSIFX_PRV_MIN_DECIMATION_RATE        60uL


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Declarations --------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

extern uint32 rba_AdcDsIfx_Prv_GetNominalOffset(rba_AdcDs_DecimationRate_tuo decimationRate_uo);
extern uint32 rba_AdcDsIfx_Prv_GetNominalResultRange(rba_AdcDs_DecimationRate_tuo decimationRate_uo);
extern uint32 rba_AdcDsIfx_Prv_GetNominalGainCorrectionValue(rba_AdcDs_DecimationRate_tuo decimationRate_uo);
extern uint32 rba_AdcDsIfx_Prv_GetImprovedNominalGainCorrectionValue(rba_AdcDs_DecimationRate_tuo decimationRate_uo);
extern uint32 rba_AdcDsIfx_Prv_GetNumberOfTransitions(rba_AdcDs_DecimationRate_tuo decimationRate_uo);
extern uint32 rba_AdcDsIfx_Prv_GetNumberOfSamples(rba_AdcDs_DecimationRate_tuo decimationRate_uo);

extern void rba_AdcDsIfx_Prv_StartNewCycle(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, boolean restartDmaFromTop_b);

#if ((RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT == STD_ON) || (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON))
extern Std_ReturnType rba_AdcDsIfx_Prv_SafeSettingsBeforeCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
extern void rba_AdcDsIfx_Prv_RestoreSettingsAfterCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst);
extern void rba_AdcDsIfx_Prv_PrepareCalibration(const rba_AdcDs_Cfg_Unit_tst* unit_pcst, uint32 requiredBufferSize_u32);
extern Std_ReturnType rba_AdcDsIfx_Prv_GetLowerAverageValue(uint32 numberOfSamples_u32, sint32* const resultValue_ps32);
extern Std_ReturnType rba_AdcDsIfx_Prv_GetUpperAverageValue(uint32 numberOfSamples_u32, sint32* const resultValue_ps32);
extern Std_ReturnType rba_AdcDsIfx_Prv_GetOffsetAverageValue(sint32* const resultValue_ps32);
extern Std_ReturnType rba_AdcDsIfx_Prv_EvaluateGainMeasurement(const uint32 maxBufferIndex_u32);
extern Std_ReturnType rba_AdcDsIfx_Prv_IsMeasurementFinished(void);
extern Std_ReturnType rba_AdcDsIfx_Prv_EvaluateOffsetMeasurement(const uint32 maxBufferIndex_u32);
#endif

#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"


#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)


#endif // RBA_ADCDSIFX_PRV_H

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
