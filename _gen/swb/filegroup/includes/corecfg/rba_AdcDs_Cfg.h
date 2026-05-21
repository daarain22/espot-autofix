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

#ifndef RBA_ADCDS_CFG_H
#define RBA_ADCDS_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

//***************************************************************************************************
//! \brief rba_AdcDsGeneral
//***************************************************************************************************


#define RBA_ADCDS_CFG_MODULE_ACTIVE                        (STD_ON)

#define RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION                (STD_OFF)
#define RBA_ADCDS_CFG_DEV_ERROR_DETECT                     (STD_OFF)
#define RBA_ADCDS_CFG_VERSION_INFO_API                     (STD_OFF)
#define RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT               (STD_OFF)
#define RBA_ADCDS_CFG_CALIBRATION_RUNTIME                  (STD_OFF)

// Internal system clock
#define RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ                     (100000000uL / 1000000uL)

// The buffer sizes for all result buffers.
#define RBA_ADCDS_CFG_KNDET_ADCDS_CHN1_SIZE                (256)

// The number of samples before callback activation.
#define RBA_ADCDS_CFG_KNDET_ADCDS_CHN1_SAMPLES             (85)



// The enumerated name list of all signals.
typedef enum
{
    rba_AdcDs_KnDet_AdcDsSignal_1N,
    rba_AdcDs_KnDet_AdcDsSignal_1P,
    RBA_ADCDS_CFG_LAST_SIGNAL_NUMBER
} AdcDs_Cfg_SignalNumber_ten;


// The enumerated name list of all units.
typedef enum
{
    rba_AdcDs_KnDet_AdcDs_Chn1 = 0,
    RBA_ADCDS_CFG_LAST_UNIT_NUMBER
} rba_AdcDs_Cfg_UnitNumber_ten;
#define RBA_ADCDS_CFG_RBA_ADCDSHWUNIT_FIRST_UNIT           (rba_AdcDs_KnDet_AdcDs_Chn1)




//***************************************************************************************************
//! \brief Controller specific function mapping.
//***************************************************************************************************


/* MR12 RULE 19.7 VIOLATION: Function like macros used for function mapping between different processor types. */
#define rba_AdcDs_InitImpl(ConfigPtr)                      (rba_AdcDsIfx_Init(ConfigPtr))
#define rba_AdcDs_DeInitImpl()                             (rba_AdcDsIfx_DeInit())
#define rba_AdcDs_SetInputSignalImpl(Unit, Signal, Ref)    (rba_AdcDsIfx_SetInputSignal(Unit, Signal, Ref))
#define rba_AdcDs_SetModulatorClockDividerImpl(Unit, Divider) (rba_AdcDsIfx_SetModulatorClockDivider(Unit, Divider))
#define rba_AdcDs_SetGainImpl(Unit, Gain)                  (rba_AdcDsIfx_SetGain(Unit, Gain))
#define rba_AdcDs_SetMuxChannelImpl(Unit, Channel)         (rba_AdcDsIfx_SetMuxChannel(Unit, Channel))
#define rba_AdcDs_SetFilterParametersImpl(Unit, FilterPtr) (rba_AdcDsIfx_SetFilterParameters(Unit, FilterPtr))
#define rba_AdcDs_EnableUnitImpl(Unit)                     (rba_AdcDsIfx_EnableUnit(Unit))
#define rba_AdcDs_DisableUnitImpl(Unit)                    (rba_AdcDsIfx_DisableUnit(Unit))
#define rba_AdcDs_RestartUnitImpl(Unit)                    (rba_AdcDsIfx_RestartUnit(Unit))
#define rba_AdcDs_GetDifferentialSignalPolarityImpl(Unit)  (rba_AdcDsIfx_GetDifferentialSignalPolarity(Unit))
#define rba_AdcDs_GetOutputSettlingDelayImpl(Unit)         (rba_AdcDsIfx_GetOutputSettlingDelay(Unit))
#define rba_AdcDs_GetOutputSampleTimeImpl(Unit)            (rba_AdcDsIfx_GetOutputSampleTime(Unit))
#define rba_AdcDs_GetAndResetLastErrorImpl(Unit)           (rba_AdcDsIfx_GetAndResetLastError(Unit))
#define rba_AdcDs_GetWritePointerOffsetImpl(Unit)          (rba_AdcDsIfx_GetWritePointerOffset(Unit))
#define rba_AdcDs_StartNewCycleImpl(Unit)                  (rba_AdcDsIfx_StartNewCycle(Unit))
#define rba_AdcDs_FinalizeLastCycleImpl(Unit)              (rba_AdcDsIfx_FinalizeLastCycle(Unit))
#define rba_AdcDs_IsCycleCounterOverflowImpl(Unit)         (rba_AdcDsIfx_IsCycleCounterOverflow(Unit))
#define rba_AdcDs_ClearCycleCounterOverflowImpl(Unit)      (rba_AdcDsIfx_ClearCycleCounterOverflow(Unit))
#define rba_AdcDs_CalibrateGainAndOffsetImpl(Unit)         (rba_AdcDsIfx_CalibrateGainAndOffset(Unit))
#define rba_AdcDs_GetGainCorrectionFactorImpl(Unit)        (rba_AdcDsIfx_GetGainCorrectionFactor(Unit))
#define rba_AdcDs_GetImprovedGainCorrectionFactorImpl(Unit) (rba_AdcDsIfx_GetImprovedGainCorrectionFactor(Unit))
#define rba_AdcDs_GetOffsetCorrectionImpl(Unit)            (rba_AdcDsIfx_GetOffsetCorrection(Unit))
#define rba_AdcDs_GetStateImpl(Unit)                       (rba_AdcDsIfx_GetState(Unit))
#define rba_AdcDs_GetCalibrationStateImpl(Unit)            (rba_AdcDsIfx_GetCalibrationState(Unit))
#define rba_AdcDs_InitCheckImpl(ConfigPtr)                 (rba_AdcDsIfx_InitCheck(ConfigPtr))


//***************************************************************************************************
//! \brief Declarations of rba_AdcDs_ConfigType for each post build variant
//***************************************************************************************************

#define rba_AdcDs_Config                                   (rba_AdcDsConfigSet_4Cyl)

#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"

extern const rba_AdcDs_ConfigType rba_AdcDsConfigSet_4Cyl;

// Filter settings
extern const rba_AdcDs_FilterParameters_tst rba_AdcDs_Filter_KnDet_AdcDs_FilterSet_cst;

#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"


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
