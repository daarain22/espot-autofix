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

#ifndef RBA_ADCDS_H
#define RBA_ADCDS_H

///////////////////////////////////////////////////////////////////////////////
// rba_AdcDs - Driver interface for Delta-Sigma ADC
///////////////////////////////////////////////////////////////////////////////

//- Includes ------------------------------------------------------------------

#include "Std_Types.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_AdcDsIfx.h"
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "rba_AdcDsJdp.h"
#endif
#include "rba_AdcDs_Cfg.h"

//- Macros --------------------------------------------------------------------

//! \brief Vendor ID
#define RBA_ADCDS_VENDOR_ID                     6u

//! \brief Module ID (use complex driver id)
#define RBA_ADCDS_MODULE_ID                     255u

//! \name AUTOSAR version 4.02
//! The version of this non-AUTOSAR component is equivalent to AUTOSAR 4.02.
//@{
#define RBA_ADCDS_AR_RELEASE_MAJOR_VERSION      4u           //!< Major version
#define RBA_ADCDS_AR_RELEASE_MINOR_VERSION      0u           //!< Minor version
#define RBA_ADCDS_AR_RELEASE_REVISION_VERSION   2u          //!< Revision version
//@}

//! \name Software version
//! Version of the vendor specific implementation of the module.
//@{
#define RBA_ADCDS_SW_MAJOR_VERSION              4u           //!< Software major version
#define RBA_ADCDS_SW_MINOR_VERSION             22u           //!< Software minor version
#define RBA_ADCDS_SW_PATCH_VERSION              0u           //!< Software patch version
//@}

//! \name DET error Id's for development errors that the RBA_ADCDS module can raise
//! @{
#define RBA_ADCDS_E_UNINIT                      0x10u        //!< Function called prior to initialization.
#define RBA_ADCDS_E_ALREADY_INITIALIZED         0x11u        //!< AdcDs driver and hardware already initialized.
#define RBA_ADCDS_E_PARAM                       0x12u        //!< API service is called with incorrect parameter.
#define RBA_ADCDS_E_PARAM_POINTER               0x13u        //!< API service is called with incorrect parameter pointer.
#define RBA_ADCDS_E_BUFFER_UNINIT               0x14u        //!< API service is called without result buffer initialization.
//! @}

//! \name rba_AdcDs module API service ID's for DET
//! @{
#define RBA_ADCDS_APIID_INIT                        0x00u    //!< Id - rba_AdcDs_Init
#define RBA_ADCDS_APIID_GETVERSIONINFO              0x01u    //!< Id - rba_AdcDs_GetVersionInfo
#define RBA_ADCDS_APIID_SETUPRESULTBUFFER           0x02u    //!< Id - rba_AdcDs_SetResultBuffer
#define RBA_ADCDS_APIID_SETINPUTSIGNAL              0x03u    //!< Id - rba_AdcDs_SetInputSignal
#define RBA_ADCDS_APIID_SETMODULATORCLOCKDIVIDER    0x04u    //!< Id - rba_AdcDs_SetModulatorClockDivider
#define RBA_ADCDS_APIID_SETGAIN                     0x05u 	//!< Id - rba_AdcDs_SetGain
#define RBA_ADCDS_APIID_SETMUXCHANNEL               0x06u    //!< Id - rba_AdcDs_SetMuxChannel
#define RBA_ADCDS_APIID_SETFILTERPARAMETERS         0x07u    //!< Id - rba_AdcDs_SetFilterParameters
#define RBA_ADCDS_APIID_ENABLEUNIT                  0x08u    //!< Id - rba_AdcDs_EnableUnit
#define RBA_ADCDS_APIID_DISABLEUNIT                 0x09u    //!< Id - rba_AdcDs_DisableUnit
#define RBA_ADCDS_APIID_GETDIFFERENTIALSIGNALPOLARITY 0x0Au  //!< Id - rba_AdcDs_GetDifferentialSignalPolarity
#define RBA_ADCDS_APIID_GETOUTPUTSETTLINGDELAY      0x0Bu    //!< Id - rba_AdcDs_GetOutputSettlingDelay
#define RBA_ADCDS_APIID_GETANDRESETLASTERROR        0x0Cu    //!< Id - rba_AdcDs_GetAndResetLastError
#define RBA_ADCDS_APIID_GETWRITEPOINTEROFFSET       0x0Du    //!< Id - rba_AdcDs_GetWritePointerOffset
#define RBA_ADCDS_APIID_STARTNEWCYCLE               0x0Eu    //!< Id - rba_AdcDs_StartNewCycle
#define RBA_ADCDS_APIID_FINALIZELASTCYCLE           0x0Fu    //!< Id - rba_AdcDs_FinalizeLastCycle
#define RBA_ADCDS_APIID_ISCYCLECOUNTEROVERFLOW      0x10u    //!< Id - rba_AdcDs_IsCycleCounterOverflow
#define RBA_ADCDS_APIID_CLEARCYCLECOUNTEROVERFLOW   0x11u    //!< Id - rba_AdcDs_ClearCycleCounterOverflow
#define RBA_ADCDS_APIID_GETUNIT                     0x12u    //!< Id - rba_AdcDs_GetUnit
#define RBA_ADCDS_APIID_GETOUTPUTSAMPLETIME         0x13u    //!< Id - rba_AdcDs_GetOutputSampleTime
#define RBA_ADCDS_APIID_CALIBRATEGAINANDOFFSET      0x14u    //!< Id - rba_AdcDs_CalibrateGainAndOffset
#define RBA_ADCDS_APIID_GETGAINCORRECTIONFACTOR     0x15u    //!< Id - rba_AdcDs_GetGainCorrectionFactor
#define RBA_ADCDS_APIID_GETOFFSETCORRECTION         0x16u    //!< Id - rba_AdcDs_GetOffsetCorrection
#define RBA_ADCDS_APIID_RESTARTUNIT                 0x17u    //!< Id - rba_AdcDs_RestartUnit
#define RBA_ADCDS_APIID_DEINIT                      0x18u    //!< Id - rba_AdcDs_DeInit
#define RBA_ADCDS_APIID_GETIMPROVEDGAINCORRFACTOR   0x19u    //!< Id - rba_AdcDs_GetImprovedGainCorrectionFactor
#define RBA_ADCDS_APIID_GETSTATE                    0x1Au    //!< Id - rba_AdcDs_GetState
#define RBA_ADCDS_APIID_GETCALIBRATIONSTATE         0x1Bu    //!< Id - rba_AdcDs_GetCalibrationState
//! @}

// The gain calibration factor. Divide the return value of the GetGainCorrectionFactor
// function with this value to normalize the result to 1.000
#define RBA_ADCDS_GAIN_CALIBRATION_DIVIDER          1000uL

// The gain calibration factor for improved accuracy. Divide the return value of the GetGainCorrectionFactor
// function with this value to normalize the result to 1.0000
#define RBA_ADCDS_IMPROVED_GAINCALIB_DIVIDER        16384uL

// This macro can be used by application to detect the version of the implemented
// correction of the output settling delay.
#define RBA_ADCDS_OSD_CORRECTION_VERSION            2u

// This macro can be used by application to detect the version of the implemented
// correction of the nominal gain correction factor.
#define RBA_ADCDS_GAIN_CORRECTION_VERSION           1u
#define RBA_ADCDS_IMPROVED_GAIN_CORRECTION_VERSION  1u

//- File checks ---------------------------------------------------------------

// Module checks to avoid integration of incompatible files
////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    #if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || !defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR version numbers of Std_Types.h undefined."
    #endif
    #if ((RBA_ADCDS_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) \
        || (RBA_ADCDS_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR version numbers of this header and Std_Types.h are different."
    #endif
#endif

//- Typedefs ------------------------------------------------------------------

//- Variables -----------------------------------------------------------------

//! \brief Indicates that one calibration is running. The references will not allow
//! to run multiple calibrations at the same time.
#define RBA_ADCDS_START_SECTION_VAR_INIT_8
#include "rba_AdcDs_MemMap.h"
extern boolean rba_AdcDs_Prv_CalibrationIsRunning_b;
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_8
#include "rba_AdcDs_MemMap.h"

//- Functions -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

extern Std_ReturnType rba_AdcDs_GetUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en, uint8* const hwUnitNumber_cpu8);
extern Std_ReturnType rba_AdcDs_Init(const rba_AdcDs_ConfigType* configuration_pcst);
extern Std_ReturnType rba_AdcDs_DeInit(void);
extern Std_ReturnType rba_AdcDs_SetInputSignal(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_InputSignal_ten inputSignal_en, rba_AdcDs_InputReference_ten inputReference_en);
extern Std_ReturnType rba_AdcDs_SetModulatorClockDivider(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Divider_tuo clkDivider_uo);
extern Std_ReturnType rba_AdcDs_SetGain(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Gain_ten gain_en);
extern Std_ReturnType rba_AdcDs_SetMuxChannel(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_MuxChannel_ten muxChannel_en);
extern Std_ReturnType rba_AdcDs_SetFilterParameters(rba_AdcDs_Cfg_UnitNumber_ten unit_en, const rba_AdcDs_FilterParameters_tst* filterParameters_pcst);
extern Std_ReturnType rba_AdcDs_EnableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDs_DisableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDs_RestartUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern sint32 rba_AdcDs_GetDifferentialSignalPolarity(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDs_GetOutputSettlingDelay(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDs_GetOutputSampleTime(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_Error_ten rba_AdcDs_GetAndResetLastError(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDs_GetWritePointerOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDs_StartNewCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDs_FinalizeLastCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern boolean rba_AdcDs_IsCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern boolean rba_AdcDs_ClearCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDs_CalibrateGainAndOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDs_GetGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern uint32 rba_AdcDs_GetImprovedGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern sint32 rba_AdcDs_GetOffsetCorrection(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_State_ten rba_AdcDs_GetState(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern rba_AdcDs_CalibState_ten rba_AdcDs_GetCalibrationState(rba_AdcDs_Cfg_UnitNumber_ten unit_en);
extern Std_ReturnType rba_AdcDs_MoInitCheck(const rba_AdcDs_ConfigType* configuration_pcst);

// Readout version info.
#if (RBA_ADCDS_CFG_VERSION_INFO_API == STD_ON)
    extern void rba_AdcDs_GetVersionInfo(Std_VersionInfoType* versioninfo);
#endif

#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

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
