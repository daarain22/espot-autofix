/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwm.h"
#include "rba_IoSigPwm_Prv.h"

#if (RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)

#include "Rte_rba_IoSigPwm.h"

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

const rba_IoSigPwm_PbConfig_tst *rba_IoSigPwm_Prv_PbConfig_pcst;

#define  RBA_IOSIGPWM_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H


//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H

/*!
 * \brief Returns the output state of the specified pwm output.
 *
 * This function synchronously reads the state of the specified pwm output signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the signal is connected directly to a processor pin or is transported via
 * a port extender, ASIC. If direct synchronous access to the HW device which
 * provides the input state is not possible, then the most recent state is reported.
 *
 * The state returned by this function indicates the logical state of the device connected to the corresponding
 * ECU pin. For example, if a switch is connected between the ECU input pin and ground (together with a pull-up
 * resistor), then an engaged switch reports "on" state, although the voltage at the ECU input pin is in "low"
 * state in this case.
 *
 * \param [in]  idSignal_u16  Identifies the ECU input pin whose state shall be read
 * \param [out] *stSignal_pu8 Pointer to the variable which receives the ECU pin's logical state
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigPwm_GetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_stSignal_tu8 *stSignal_pu8)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigPwm_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_GETOUTPUTSTATE,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(stSignal_pu8 == NULL_PTR)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_GETOUTPUTSTATE,
                                                RBA_IOSIGPWM_E_STATUS_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_GETOUTPUTSTATE,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetOutputState_pfct)(SignalConfig_pcst->idSignal_u16, stSignal_pu8);
    }
    return retVal_uo;
}

/*!
 * \brief Sets the period and duty cycle of the specified pwm output.
 *
 * This function synchronously sets the period and duty cycle of the specified pwm output signal of the ECU. It
 * encapsulates all HW dependencies, i.e. whether the output pin is connected directly to a processor pin or is
 * transported via a discrete or integrated power stage or an ASIC. If direct synchronous access to the HW device which
 * controls the output state is not possible, then the new state is queued for transfer to this device.
 *
 *
 * \param [in] idSignal_u16  Identifies the ECU output pin whose state shall be set
 * \param [in] tiPeriod_u32  desired period of the signal
 * \param [in] ratDuty_u16 desired duty cycle of the signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigPwm_SetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                          rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                          rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigPwm_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTY,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTY,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(ratDuty_u16 > 0x8000U)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTY,
                                                RBA_IOSIGPWM_E_PARAM_DUTY);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->SetPeriodAndDuty_pfct)(SignalConfig_pcst->idSignal_u16,
                                                                        tiPeriod_u32, ratDuty_u16);
    }
    return retVal_uo;
}

/*!
 * \brief Sets the period and duty cycle of the specified pwm output immediately.
 *
 * This function synchronously sets the period and duty cycle of the specified pwm output signal immediately with
 * the new duty cycle and period. It encapsulates all HW dependencies, i.e. whether the output pin is connected
 * directly to a processor pin or is transported via a discrete or integrated power stage or an ASIC. If direct
 * synchronous access to the HW device which controls the output state is not possible, then the new state is queued
 * for transfer to this device.
 *
 *
 * \param [in] idSignal_u16  Identifies the ECU output pin whose state shall be set
 * \param [in] tiPeriod_u32  desired period of the signal
 * \param [in] ratDuty_u16 desired duty cycle of the signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigPwm_SetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                   rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                   rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigPwm_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTYIMMEDIATE,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTYIMMEDIATE,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(ratDuty_u16 > 0x8000U)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTYIMMEDIATE,
                                                RBA_IOSIGPWM_E_PARAM_DUTY);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->SetPeriodAndDutyImmediate_pfct)(SignalConfig_pcst->idSignal_u16,
                                                                                tiPeriod_u32, ratDuty_u16);
    }
    return retVal_uo;
}


/* \brief Sets the duty cycle of specified pwm output
 *
 * This function synchronously sets the duty cycle of the specified pwm output signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the output pin is connected directly to a processor pin or is transported via
 * a discrete or integrated power stage or an ASIC. If direct synchronous access to the HW device which controls
 * the output state is not possible, then the new state is queued for transfer to this device.
 *
 *
 * \param [in] idSignal_u16   Identifies the ECU output pin whose state shall be set
 * \param [in] ratDuty_u16  desired duty cycle of the signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigPwm_SetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigPwm_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETDUTY,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETDUTY,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(ratDuty_u16 > 0x8000U)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETDUTY,
                                                RBA_IOSIGPWM_E_PARAM_DUTY);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->SetDutyCycle_pfct)(SignalConfig_pcst->idSignal_u16, ratDuty_u16);
    }
    return retVal_uo;
}

/* \brief Sets the duty cycle of specified pwm output immediately
 *
 * This function synchronously sets the duty cycle of the specified pwm output signal immediately new duty cycle. It
 * encapsulates all HW dependencies, i.e. whether the output pin is connected directly to a processor pin or is
 * transported via a discrete or integrated power stage or an ASIC. If direct synchronous access to the HW device which
 * controls the output state is not possible, then the new state is queued for transfer to this device.
 *
 *
 * \param [in] idSignal_u16   Identifies the ECU output pin whose state shall be set
 * \param [in] ratDuty_u16  desired duty cycle of the signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigPwm_SetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                               rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo=E_OK;

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigPwm_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETDUTYCYCLEIMMEDIATE,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETDUTYCYCLEIMMEDIATE,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(ratDuty_u16 > 0x8000U)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SETDUTYCYCLEIMMEDIATE,
                                                RBA_IOSIGPWM_E_PARAM_DUTY);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->SetDutyCycleImmediate_pfct)(SignalConfig_pcst->idSignal_u16, ratDuty_u16);
    }
    return retVal_uo;
}

/*!
 * \brief Switches the specified pwm output to it's idle state.
 *
 * This function synchronously brings the specified pwm output signal of the ECU into a safe off state.
 * It encapsulates all HW dependencies, i.e. whether the output pin is connected directly to a processor pin or
 * is transported via a discrete or integrated power stage or an ASIC. If direct synchronous access to the HW
 * device which controls the output state is not possible, then the new state is queued for transfer to this
 * device.
 *
 * A typical use case for this function is to protect a power stage from damage in case of overload.
 *
 * \param [in] idSignal_u16 Identifies the ECU output pin which shall be switched off
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigPwm_SwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigPwm_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SWITCHOFF,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_SWITCHOFF,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->SwitchOff_pfct)(SignalConfig_pcst->idSignal_u16);
    }
    return retVal_uo;
}

/*!
 * \brief Enables the Edge notification of the specified pwm output.
 *
 * This function synchronously enables the edge notification of the specified pwm output signal according to the
 * provided notification parameter.
 * It encapsulates all HW dependencies, i.e. whether the signal is connected directly to a processor pin or
 * is transported via a port extender, ASIC. If direct synchronous access to the HW
 * device which controls the output state is not possible, then the new state is queued for transfer to this
 * device.
 *
 * \param [in] idSignal_u16 Identifies the ECU output pin whose Edge notification needs to be enabled
 * \param [in] notificationType_u8 Desired Edge Notification of the signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
Std_ReturnType rba_IoSigPwm_EnableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                              rba_IoSigPwm_NotificationType_tu8 notificationType_u8)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;
    Pwm_EdgeNotificationType Notification_en;

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_ENABLENOTIFICATION,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_ENABLENOTIFICATION,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if ( (notificationType_u8 != RBA_IOSIGPWM_RB_INVALID_EDGE) && (notificationType_u8 != RBA_IOSIGPWM_RISING_EDGE) &&
            (notificationType_u8 != RBA_IOSIGPWM_FALLING_EDGE) && (notificationType_u8 != RBA_IOSIGPWM_BOTH_EDGES) )
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_ENABLENOTIFICATION,
                                                RBA_IOSIGPWM_E_PARAM_NOTIFICATION);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];

        if (RBA_IOSIGPWM_RISING_EDGE == notificationType_u8)
        {
            Notification_en = PWM_RISING_EDGE;
        }

        else if (RBA_IOSIGPWM_FALLING_EDGE == notificationType_u8)
        {
            Notification_en = PWM_FALLING_EDGE;
        }

        else if(RBA_IOSIGPWM_BOTH_EDGES == notificationType_u8)
        {
            Notification_en =  PWM_BOTH_EDGES;
        }

        else
        {
            Notification_en = PWM_RB_INVALID_EDGE;
        }
        retVal_uo = (*DeviceInterface_pcst->EnableNotification_pfct)(SignalConfig_pcst->idSignal_u16,Notification_en);
    }
    return retVal_uo;
}

/*!
 * \brief Disables the Edge notification of the specified pwm output.
 *
 * This function synchronously disables the edge notification of the specified pwm output signal according to the
 * provided notification parameter.
 * It encapsulates all HW dependencies, i.e. whether the signal is connected directly to a processor pin or
 * is transported via a  port extender, ASIC. If direct synchronous access to the HW
 * device which controls the output state is not possible, then the new state is queued for transfer to this
 * device.
 *
 * \param [in] idSignal_u16 Identifies the ECU output pin whose Edge notification needs to be disabled
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
Std_ReturnType rba_IoSigPwm_DisableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigPwm_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

    if (idSignal_u16 >= RBA_IOSIGPWM_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_DISABLENOTIFICATION,
                                                RBA_IOSIGPWM_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigPwm_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_DISABLENOTIFICATION,
                                                RBA_IOSIGPWM_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigPwm_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->DisableNotification_pfct)(SignalConfig_pcst->idSignal_u16);
    }
    return retVal_uo;
}

#define  RBA_IOSIGPWM_STOP_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H


#endif

