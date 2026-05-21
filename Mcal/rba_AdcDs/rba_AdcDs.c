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

#include "rba_AdcDs.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_AdcDsIfx.h"
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "rba_AdcDsJdp.h"
#endif
#include "SchM_rba_AdcDs.h"

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"                                        // error notification functions
#endif


//- Macros --------------------------------------------------------------------

//! \name AUTOSAR version 4.02
//! The version of this non-AUTOSAR component is equivalent to AUTOSAR 4.02.
//@{
#define RBA_ADCDS_AR_RELEASE_MAJOR_VERSION_C    4u       //!< Major version
#define RBA_ADCDS_AR_RELEASE_MINOR_VERSION_C    0u       //!< Minor version
#define RBA_ADCDS_AR_RELEASE_REVISION_VERSION_C 2u       //!< Revision version
//@}

//! \name Software version
//! Version of the vendor specific implementation of the module.
//@{
#define RBA_ADCDS_SW_MAJOR_VERSION_C            4u       //!< Software major version
#define RBA_ADCDS_SW_MINOR_VERSION_C           22u       //!< Software minor version
#define RBA_ADCDS_SW_PATCH_VERSION_C            0u       //!< Software patch version
//@}

#define RBA_ADCDS_INVALID_UNIT_INDEX            0xFFu

//- File checks ---------------------------------------------------------------

#ifndef RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION
#error "RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION not defined."
#endif

#ifndef RBA_ADCDS_CFG_DEV_ERROR_DETECT
#error "RBA_ADCDS_CFG_DEV_ERROR_DETECT not defined."
#endif

#ifndef RBA_ADCDS_CFG_VERSION_INFO_API
#error "RBA_ADCDS_CFG_VERSION_INFO_API not defined."
#endif

// Module checks to avoid integration of incompatible files
////////////////////////////////////////////////////////////
#if (RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION == STD_ON)

    // Check against own header.
    #if (!defined(RBA_ADCDS_AR_RELEASE_MAJOR_VERSION) || !defined(RBA_ADCDS_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR version numbers in module header undefined."
    #endif
    #if ((RBA_ADCDS_AR_RELEASE_MAJOR_VERSION != RBA_ADCDS_AR_RELEASE_MAJOR_VERSION_C) \
        || (RBA_ADCDS_AR_RELEASE_MINOR_VERSION != RBA_ADCDS_AR_RELEASE_MINOR_VERSION_C))
        #error "AUTOSAR version numbers of this module header are different."
    #endif

    // Check against DET version.
    #if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
        #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || !defined(DET_AR_RELEASE_MINOR_VERSION))
            #error "AUTOSAR version numbers in Det.h undefined."
        #endif
        #if ((DET_AR_RELEASE_MAJOR_VERSION != RBA_ADCDS_AR_RELEASE_MAJOR_VERSION_C) \
            || (DET_AR_RELEASE_MINOR_VERSION != RBA_ADCDS_AR_RELEASE_MINOR_VERSION_C))
            #error "AUTOSAR version numbers in this file are different to Det.h."
        #endif
    #endif

    // Module checks to avoid integration of incompatible files
    ////////////////////////////////////////////////////////////
    #if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || !defined(STD_TYPES_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR version numbers of Std_Types.h undefined."
    #endif
    #if ((RBA_ADCDS_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) \
        || (RBA_ADCDS_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR version numbers of this header and Std_Types.h are different."
    #endif

#endif

//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------

//! \brief Hold pointer to current configuration here.
#define RBA_ADCDS_START_SEC_DEFAULT_PBS_CLEARED_32
#include "rba_AdcDs_MemMap.h"
static const rba_AdcDs_ConfigType* rba_AdcDs_configType_pcst;
#define RBA_ADCDS_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include "rba_AdcDs_MemMap.h"

//! \brief Indicates that one calibration is running. The references will not allow
//! to run multiple calibrations at the same time.
#define RBA_ADCDS_START_SECTION_VAR_INIT_8
#include "rba_AdcDs_MemMap.h"
boolean rba_AdcDs_Prv_CalibrationIsRunning_b = FALSE;
#define RBA_ADCDS_STOP_SECTION_VAR_INIT_8
#include "rba_AdcDs_MemMap.h"

//- Functions -----------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

///////////////////////////////////////////////////////////////////////////////
//! \brief Readout the HW Id of the unit which belongs to the configured name.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Unit enumeration name.
//! \param hwUnitNumber_cpqu8: The reference to the data destination.
//!
//! \return E_OK if unit is available, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_GetUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en, uint8* const hwUnitNumber_cpu8)
{
    Std_ReturnType retValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (hwUnitNumber_cpu8 == NULL_PTR)
    {
        // Invalid pointer to configuration.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETUNIT, RBA_ADCDS_E_PARAM_POINTER);
    }
    else if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has already been initialized.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETUNIT, RBA_ADCDS_E_UNINIT);
    }
    else
#endif
    {
        if ((unit_en < RBA_ADCDS_CFG_LAST_UNIT_NUMBER) && (rba_AdcDs_configType_pcst != NULL_PTR))
        {
            uint8 index_u8 = rba_AdcDs_configType_pcst->indexOfUnits_pcu8[unit_en];
            if (index_u8 != RBA_ADCDS_INVALID_UNIT_INDEX)
            {
                *hwUnitNumber_cpu8 = (uint8)rba_AdcDs_configType_pcst->unitConfig_pcst[index_u8].hwUnit_en;
                retValue_uo = E_OK;
            }
        }
    }
    return retValue_uo;
}


///////////////////////////////////////////////////////////////////////////////
//! \brief Initialize driver specific stuff.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param configuration_pcst: Pointer to post-build configuration.
//!
//! \return E_OK: Function execution successful finished.
//!         E_NOT_OK: Function execution failed due to configura-tion errors or unexpected call.
//!
//! \pre none
//!
//! \post AdcDs is ready for use.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_Init(const rba_AdcDs_ConfigType* configuration_pcst)
{
    Std_ReturnType retValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (configuration_pcst == NULL_PTR)
    {
        // Invalid pointer to configuration.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_INIT, RBA_ADCDS_E_PARAM_POINTER);
    }
    else if (rba_AdcDs_configType_pcst != NULL_PTR)
    {
        // Driver has already been initialized.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_INIT, RBA_ADCDS_E_ALREADY_INITIALIZED);
    }
    else
#endif
    {
        // A valid configuration pointer marks the driver as initialized, too.
        rba_AdcDs_configType_pcst = configuration_pcst;

        retValue_uo = rba_AdcDs_InitImpl(rba_AdcDs_configType_pcst);
    }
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
Std_ReturnType rba_AdcDs_DeInit(void)
{
    Std_ReturnType retValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has already been initialized.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_DEINIT, RBA_ADCDS_E_UNINIT);
    }
    else
#endif
    {
        retValue_uo = rba_AdcDs_DeInitImpl();
        rba_AdcDs_configType_pcst = NULL_PTR;
    }
    return retValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Switch input to different signal line types. This may be used for
//! error detection (short circuit) of the input lines.
//!
//! \note <b>Note that the call of this function produces invalid output values
//! for the next samples, depends on the group delay of the filter chain.</b>
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Logical unit which should be modified.
//! \param inputSignal_en: Select either single ended input or differential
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
Std_ReturnType rba_AdcDs_SetInputSignal(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_InputSignal_ten inputSignal_en, rba_AdcDs_InputReference_ten inputReference_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETINPUTSIGNAL, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETINPUTSIGNAL, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_SetInputSignalImpl(unit_en, inputSignal_en, inputReference_en);
        }
    }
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
//! \param unit_en: Logical unit which should be modified.
//! \param clkDivider_uo: Clock divider for the modulator.
//!
//! \return E_OK if the modulator clock has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Modulator clock is changed.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_SetModulatorClockDivider(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Divider_tuo clkDivider_uo)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETMODULATORCLOCKDIVIDER, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETMODULATORCLOCKDIVIDER, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_SetModulatorClockDividerImpl(unit_en, clkDivider_uo);
        }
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
//! \param unit_en: Logical unit which should be modified.
//! \param gain_en: Gain of the input.
//!
//! \return E_OK if the gain has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Gain is changed.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_SetGain(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_Gain_ten gain_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETGAIN, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETGAIN, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_SetGainImpl(unit_en, gain_en);
        }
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
//! \param unit_en: Logical unit which should be modified.
//! \param muxChannel_en: Select the MUX input.
//!
//! \return E_OK if the MUX has been switched, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Input line switched.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_SetMuxChannel(rba_AdcDs_Cfg_UnitNumber_ten unit_en, rba_AdcDs_MuxChannel_ten muxChannel_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETMUXCHANNEL, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETMUXCHANNEL, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_SetMuxChannelImpl(unit_en, muxChannel_en);
        }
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
//! \param unit_en: Logical unit which should be modified.
//! \param filterParameters_pcst: Pointer to the filter settings.
//!
//! \return E_OK if the filter parametern has been set, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Different behaviour of the filters.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_SetFilterParameters(rba_AdcDs_Cfg_UnitNumber_ten unit_en, const rba_AdcDs_FilterParameters_tst* filterParameters_pcst)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETFILTERPARAMETERS, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETFILTERPARAMETERS, RBA_ADCDS_E_PARAM);
    }
    else if (filterParameters_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_SETFILTERPARAMETERS, RBA_ADCDS_E_PARAM_POINTER);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_SetFilterParametersImpl(unit_en, filterParameters_pcst);
        }
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Enable DS unit.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Logical unit which should be enabled.
//!
//! \return E_OK if the unit starts conversions, E_NOT_OK if not.
//!
//! \pre Interrupts must be allowed to get results.
//!
//! \post Data will be written to buffer. All filter blocks are cleared.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_EnableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_ENABLEUNIT, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_ENABLEUNIT, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_EnableUnitImpl(unit_en);
        }
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Disable DS unit.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Logical unit which should be disabled.
//!
//! \return E_OK if the unit stops conversions, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Data conversion is stopped.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_DisableUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_DISABLEUNIT, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_DISABLEUNIT, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_DisableUnitImpl(unit_en);
        }
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Restart DS unit. The all DMAs will be reset and the error flags are
//! cleared. Call this function after any error has been detected. For start
//! of new measurement cycle call rba_AdcDs_StartNewCycle.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param unit_en: Logical unit which should be restarted.
//!
//! \return E_OK if the unit has been restarted, E_NOT_OK if not.
//!
//! \pre none
//!
//! \post Data conversion is stopped.
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_RestartUnit(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_RESTARTUNIT, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_RESTARTUNIT, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_RestartUnitImpl(unit_en);
        }
    }
    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get signal polarity for differential input mode.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param unit_en: Logical unit which should be evaluated.
//!
//! \return 1 or -1 depending on signal polarity of differential input mode.
//!         0 in case of any error.
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
sint32 rba_AdcDs_GetDifferentialSignalPolarity(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    sint32 polarity_s32 = 0;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETDIFFERENTIALSIGNALPOLARITY, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETDIFFERENTIALSIGNALPOLARITY, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            polarity_s32 = rba_AdcDs_GetDifferentialSignalPolarityImpl(unit_en);
        }
    }
    return polarity_s32;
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
uint32 rba_AdcDs_GetOutputSettlingDelay(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 delay_u32 = 0;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETOUTPUTSETTLINGDELAY, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETOUTPUTSETTLINGDELAY, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            delay_u32 = rba_AdcDs_GetOutputSettlingDelayImpl(unit_en);
        }
    }
    return delay_u32;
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
uint32 rba_AdcDs_GetOutputSampleTime(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 delay_u32 = 0;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETOUTPUTSAMPLETIME, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETOUTPUTSAMPLETIME, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            delay_u32 = rba_AdcDs_GetOutputSampleTimeImpl(unit_en);
        }
    }
    return delay_u32;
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
rba_AdcDs_Error_ten rba_AdcDs_GetAndResetLastError(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    rba_AdcDs_Error_ten rba_AdcDs_Error_en = RBA_ADCDS_ERROR_INVALID_UNIT;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETANDRESETLASTERROR, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETANDRESETLASTERROR, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            rba_AdcDs_Error_en = rba_AdcDs_GetAndResetLastErrorImpl(unit_en);
        }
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
uint32 rba_AdcDs_GetWritePointerOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 offset_u32 = 0;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETWRITEPOINTEROFFSET, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETWRITEPOINTEROFFSET, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            offset_u32 = rba_AdcDs_GetWritePointerOffsetImpl(unit_en);
        }
    }
    return offset_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Start a new measurement cycle of AdcDs. The DMA destination address
//! will remain unchanged while the counter value will be reinitialized.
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
Std_ReturnType rba_AdcDs_StartNewCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_STARTNEWCYCLE, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_STARTNEWCYCLE, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_StartNewCycleImpl(unit_en);
        }
    }
    return returnValue_uo;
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
Std_ReturnType rba_AdcDs_FinalizeLastCycle(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_FINALIZELASTCYCLE, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_FINALIZELASTCYCLE, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_uo = rba_AdcDs_FinalizeLastCycleImpl(unit_en);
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
boolean rba_AdcDs_IsCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    boolean returnValue_b = FALSE;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_ISCYCLECOUNTEROVERFLOW, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_ISCYCLECOUNTEROVERFLOW, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_b = rba_AdcDs_IsCycleCounterOverflowImpl(unit_en);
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
boolean rba_AdcDs_ClearCycleCounterOverflow(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    boolean returnValue_b = FALSE;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_CLEARCYCLECOUNTEROVERFLOW, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_CLEARCYCLECOUNTEROVERFLOW, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            returnValue_b = rba_AdcDs_ClearCycleCounterOverflowImpl(unit_en);
        }
    }

    return returnValue_b;
}

#if (RBA_ADCDS_CFG_VERSION_INFO_API == STD_ON)
///////////////////////////////////////////////////////////////////////////////
//! \brief Functions returns the version information of this module.
//! The version information includes:
//! - Module Id.
//! - Vendor Id.
//! - Vendor specific version numbers.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param versioninfo [out]: Pointer to where to store the version information
//! of this module.
//!
//! \pre None
//!
//! \post versioninfo contains requested data.
//!
//! \return None
///////////////////////////////////////////////////////////////////////////////
void rba_AdcDs_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (versioninfo == NULL_PTR)
    {
        // Invalid pointer to result structure.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETVERSIONINFO, RBA_ADCDS_E_PARAM_POINTER);
    }
    else
#endif
    {
        // For parameter error during runtime: fall through without any action.
        if (versioninfo != NULL_PTR)
        {
            versioninfo->vendorID = RBA_ADCDS_VENDOR_ID;
            versioninfo->moduleID = RBA_ADCDS_MODULE_ID;
            versioninfo->sw_major_version = RBA_ADCDS_SW_MAJOR_VERSION;
            versioninfo->sw_minor_version = RBA_ADCDS_SW_MINOR_VERSION;
            versioninfo->sw_patch_version = RBA_ADCDS_SW_PATCH_VERSION;
        }
    }
}
#endif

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
Std_ReturnType rba_AdcDs_CalibrateGainAndOffset(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    Std_ReturnType returnValue_uo = E_NOT_OK;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_CALIBRATEGAINANDOFFSET, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_CALIBRATEGAINANDOFFSET, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {

#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
        // Must prevent calibration if not allowed in configuration.
        if (    ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
             && (((uint32)rba_AdcDs_configType_pcst->unitConfig_pcst[unit_en].calibrationMode_en & (uint32)RBA_ADCDS_CALIBRATION_TRIGGERED) > 0uL))
        {
            // Applications must not start multiple calibrations in parallel.
            // This is prevented by a locked evaluation of rba_AdcDs_CalibrationIsRunning_b which ist set
            // to FALSE again after completed calibration cycle.

            //#####################################################################
            // Start locked section.
            SchM_Enter_rba_AdcDs_Driver();

            if (rba_AdcDs_Prv_CalibrationIsRunning_b == FALSE)
            {
                // Block consecutive calls to this API.
                rba_AdcDs_Prv_CalibrationIsRunning_b = TRUE;

                SchM_Exit_rba_AdcDs_Driver();
                // Locked section ends.
                //#################################################################

                // Start calibration and reset rba_AdcDs_Prv_CalibrationIsRunning_b if finished.
                returnValue_uo = rba_AdcDs_CalibrateGainAndOffsetImpl(unit_en);

            }
            else
            {
                SchM_Exit_rba_AdcDs_Driver();
                // Locked section ends.
                //#################################################################
            }
        }
#else
        // Compiler must not complain.
        (void)unit_en;
#endif

    }

    return returnValue_uo;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get gain correction factor which has to be multiplied with raw results.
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
uint32 rba_AdcDs_GetGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 factor_u32 = 1;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETGAINCORRECTIONFACTOR, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETGAINCORRECTIONFACTOR, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            factor_u32 = rba_AdcDs_GetGainCorrectionFactorImpl(unit_en);
        }
    }

    return factor_u32;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Get improved gain correction factor which has to be multiplied with
//! raw results.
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
uint32 rba_AdcDs_GetImprovedGainCorrectionFactor(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    uint32 factor_u32 = 1;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETIMPROVEDGAINCORRFACTOR, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETIMPROVEDGAINCORRFACTOR, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            factor_u32 = rba_AdcDs_GetImprovedGainCorrectionFactorImpl(unit_en);
        }
    }

    return factor_u32;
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
sint32 rba_AdcDs_GetOffsetCorrection(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    sint32 offset_s32 = 0;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if (rba_AdcDs_configType_pcst == NULL_PTR)
    {
        // Driver has no initializtion.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETOFFSETCORRECTION, RBA_ADCDS_E_UNINIT);
    }
    else if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETOFFSETCORRECTION, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            offset_s32 = rba_AdcDs_GetOffsetCorrectionImpl(unit_en);
        }
    }

    return offset_s32;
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
rba_AdcDs_State_ten rba_AdcDs_GetState(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    rba_AdcDs_State_ten state_en = RBA_ADCDS_STATE_INVALID;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETSTATE, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            state_en = rba_AdcDs_GetStateImpl(unit_en);
        }
    }
    return state_en;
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
rba_AdcDs_CalibState_ten rba_AdcDs_GetCalibrationState(rba_AdcDs_Cfg_UnitNumber_ten unit_en)
{
    rba_AdcDs_CalibState_ten calibState_en = RBA_ADCDS_CALIB_DEFAULT;

#if (RBA_ADCDS_CFG_DEV_ERROR_DETECT == STD_ON)
    if ((uint32)unit_en >= (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
    {
        // Invalid unit.
        (void)Det_ReportError(RBA_ADCDS_MODULE_ID, 0, RBA_ADCDS_APIID_GETCALIBRATIONSTATE, RBA_ADCDS_E_PARAM);
    }
    else
#endif
    {
        if ((uint32)unit_en < (uint32)rba_AdcDs_configType_pcst->numberOfUnits_u8)
        {
            calibState_en = rba_AdcDs_GetCalibrationStateImpl(unit_en);
        }
    }
    return calibState_en;
}

///////////////////////////////////////////////////////////////////////////////
//! \brief Check the pointer given to the initialization of the module against
//!        the pointer given as parameter to this function.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param ConfigPtr - Pointer to Adc configuration set (variant post-build)
//!
//! \return E_OK if pointer matches used configuration, otherwise E_NOT_OK
//!
//! \pre none
//!
//! \post none
//!
///////////////////////////////////////////////////////////////////////////////
Std_ReturnType rba_AdcDs_MoInitCheck(const rba_AdcDs_ConfigType* configuration_pcst)
{
    /* MR12 RULE 13.5 VIOLATION:
       Function free of side effects, returns internal information only. */
    return (Std_ReturnType)((   (configuration_pcst == rba_AdcDs_configType_pcst)
                             && (rba_AdcDs_InitCheckImpl(configuration_pcst) == E_OK)) ? E_OK : E_NOT_OK);
}

#define RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#include "rba_AdcDs_MemMap.h"

//- End of Code ---------------------------------------------------------------


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
