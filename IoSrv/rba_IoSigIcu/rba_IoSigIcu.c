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

#include "rba_IoSigIcu.h"

#if (RBA_IOSIGICU_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigIcu_Prv.h"
#include "Rte_rba_IoSigIcu.h"

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

const rba_IoSigIcu_PbConfig_tst *rba_IoSigIcu_Prv_PbConfig_pcst;

#define  RBA_IOSIGICU_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

/*!
 * \brief Returns the input state of the specified Icu input.
 *
 * This function synchronously reads the state of the specified Icu input signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the signal is connected directly to a processor pin or is transported via
 * a port extender, ASIC. If direct synchronous access to the HW device which
 * provides the input state is not possible, then the most recent state is reported.
 *
 * The state returned by this function indicates the logical state of the device connected to the corresponding
 * ECU pin. For example, if a switch is connected between the ECU input pin and ground (together with a pull-up
 * resistor), then an engaged switch reports on state, although the voltage at the ECU input pin is in low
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
Std_ReturnType rba_IoSigIcu_GetInPutState(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigIcu_stSignal_tu8 *stSignal_pu8)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETINPUTSTATE,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(stSignal_pu8 == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GETINPUTSTATE,
                                                RBA_IOSIGICU_E_STATUS_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETINPUTSTATE,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetInPutState_pfct)(SignalConfig_pcst->idSignal_u16, stSignal_pu8);
    }
    return retVal_uo;
}

/*!
 * \brief Icu elapsed signal time reading.
 *
 * The function rba_IoSigIcu_GetTimeElapsed shall read the elapsed Signal Low Time for the given channel that
 * is configured in Measurement Mode Signal Measurement, Signal Low Time. The elapsed time is measured
 * between a falling edge and the consecutive rising edge of the channel.
 *
 * The function rba_IoSigIcu_GetTimeElapsed shall read the elapsed Signal High Time for the given channel that is
 * configured in Measurement Mode Signal Measurement, Signal High Time. The elapsed time is measured
 * between a rising edge and the consecutive falling edge of the channel.
 *
 * \param [in] idSignal_u16  Identifies the ECU input pin whose Time Elapsed shall be read
 * \param [out] tiElapsed_pu32 returns state of Time Elapsed
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_GetTimeElapsed(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigIcu_tiValue_tu32 *tiElapsed_pu32)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETTIMEELAPSED,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
                retVal_uo = E_NOT_OK;
    }
    if(tiElapsed_pu32 == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GETTIMEELAPSED,
                                                RBA_IOSIGICU_E_TIMER_ELAPSED);
#endif
        retVal_uo = E_NOT_OK;
    }
    if ( NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETTIMEELAPSED,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetTimeElapsed_pfct)(SignalConfig_pcst->idSignal_u16,tiElapsed_pu32);
    }
    return retVal_uo;
}


/*!
 *  \brief Returns coherent active time and period time
 *
 * The function Icu_GetDutyCycleValue shall read the coherent active time and period time for the
 * given Icu Channel,if it is configured in Measurement Mode Signal Measurement.Duty Cycle Values.
 *
 * \param [in] idSignal_u16   Identifies the ECU input pin whose Duty Cycle shall be read
 * \param [out] DutyCycle_pst  desired duty cycle of the Input signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_GetDutyCycleValues(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigIcu_DutyCycleType_tst *DutyCycle_pst)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

    Icu_DutyCycleType DutyCycle_uo;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETDUTYCYCLE,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(DutyCycle_pst == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GETDUTYCYCLE,
                                                RBA_IOSIGICU_E_DUTY_CYCLE);
#endif
        retVal_uo = E_NOT_OK;
    }
    if( NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETDUTYCYCLE,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetDutyCycleValues_pfct)(SignalConfig_pcst->idSignal_u16, &DutyCycle_uo);
        DutyCycle_pst->ActiveTime_u32 = DutyCycle_uo.ActiveTime;
        DutyCycle_pst->PeriodTime_u32 = DutyCycle_uo.PeriodTime;
    }
    return retVal_uo;
}


/*!
 * \brief Sets the activation-edge for the given channel.
 *
 * The function rba_IoSigIcu_SetActivationCondition shall set the activation-edge according to Activation
 * parameter for the given channel.
 *
 *
 * \param [in] idSignal_u16  Identifies the ECU input pin whose state shall be set
 * \param [in] stActivationType_u8 desired Activation Condition of the signal
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_SetActivationCondition(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                rba_IoSigIcu_ActivationType_tu8 stActivationType_u8)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;
    Icu_ActivationType stActivationType_en;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_SETACTIVATION,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_SETACTIVATION,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if ( (stActivationType_u8 != RBA_IOSIGICU_INVALID_EDGE) && (stActivationType_u8 != RBA_IOSIGICU_RISING_EDGE) &&
            (stActivationType_u8 != RBA_IOSIGICU_FALLING_EDGE) && (stActivationType_u8 != RBA_IOSIGICU_BOTH_EDGES) )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_SETACTIVATION,
                                                RBA_IOSIGICU_E_PARAM_ACTIVATION);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];

        if (RBA_IOSIGICU_RISING_EDGE == stActivationType_u8)
        {
            stActivationType_en = ICU_RISING_EDGE;
        }

        else if (RBA_IOSIGICU_FALLING_EDGE == stActivationType_u8)
        {
            stActivationType_en = ICU_FALLING_EDGE;
        }

        else if(RBA_IOSIGICU_BOTH_EDGES == stActivationType_u8)
        {
            stActivationType_en =  ICU_BOTH_EDGES;
        }

        else
        {
            stActivationType_en = ICU_RB_INVALID_EDGE;
        }
        retVal_uo = (*DeviceInterface_pcst->SetActivationCondition_pfct)(SignalConfig_pcst->idSignal_u16,
                                                                         stActivationType_en);
    }
    return retVal_uo;
}

/* ---------------------------------------
 * \brief Enables notification on Icu channel
 *
 * This function enables the notification on the given channel.
 *
 *  \param [in] idSignal_u16 : Identifies the ECU input pin whose notification to be enabled
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */

/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_EnableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_ENABLENOTIFICATION,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_ENABLENOTIFICATION,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->EnableNotification_pfct)(SignalConfig_pcst->idSignal_u16);
    }
    return retVal_uo;
}

/* ---------------------------------------
 * \brief Disables notification on Icu channel
 *
 * This function disables the notification on the given channel.
 *
 *  \param [in] idSignal_u16 : Identifies the ECU input pin whose notification to be disabled
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_DisableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_DISABLENOTIFICATION,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_DISABLENOTIFICATION,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->DisableNotification_pfct)(SignalConfig_pcst->idSignal_u16);
    }
    return retVal_uo;
}

/* ---------------------------------------
 *
 *\brief Starts timer value capture
 *
 * This function starts the capturing of timer values on the edges.
 *
 *  \param [in] idSignal_u16  : Identifies the ECU input pin whose timer value to be captured
 *  \param [in] Buffer_pu32   : Pointer to the buffer-array where the timestamp values shall be placed.
 *  \param [in] BufferSize_u16: Size of the external buffer (number of entries)
 *  \param [in] NotifyInterval_u16 : Notification interval (number of events)
 *
 *  \retval E_OK      Valid signal index provided
 *  \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_StartTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32* Buffer_pu32,
                                                                    uint16 BufferSize_u16, uint16 NotifyInterval_u16)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_STARTTIMESTAMP,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_STARTTIMESTAMP,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->StartTimestamp_pfct)(SignalConfig_pcst->idSignal_u16, Buffer_pu32,
                                                                            BufferSize_u16, NotifyInterval_u16);
    }
    return retVal_uo;
}

/* ---------------------------------------
 *
 *\brief Stops timer value capture
 *
 * This function stops the capturing of timer values on the edges.
 *
 *  \param [in] idSignal_u16  : Identifies the ECU input pin whose timer value capture to be stopped
 *
 *  \retval E_OK      Valid signal index provided
 *  \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_StopTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_STOPTIMESTAMP,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_STOPTIMESTAMP,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->StopTimestamp_pfct)(SignalConfig_pcst->idSignal_u16);
    }
    return retVal_uo;
}

 /* ---------------------------------------
 * \brief Reads timestamp index
 * This function reads the timestamp index of the given signal.
 *
 * \param [in] idSignal_u16  : Identifies the ECU input pin whose timestamp index to be read
 * \param [in] *idTimestamp_pu16: Pointer to which the time stamp index value is copied
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_GetTimestampIndex(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                            uint16* idTimestamp_pu16)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETTIMESTAMP,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(idTimestamp_pu16 == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GETTIMESTAMP,
                                                RBA_IOSIGICU_E_TIMER_STAMP);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETTIMESTAMP,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetTimestampIndex_pfct)(SignalConfig_pcst->idSignal_u16, idTimestamp_pu16);
    }
    return retVal_uo;
}

/* ---------------------------------------
 * \brief Reads the channel level
 *
 * This function reads the current input level of the given Icu signal.
 *
 * \param [in] idSignal_u16  : Identifies the ECU input pin whose level to be read
 * \param [in] stLevel_pu8   : Pointer to which the input level is copied
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigIcu_GetChannelLevel(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint8* stLevel_pu8)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETCHANNELLEVEL,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(stLevel_pu8 == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GETCHANNELLEVEL,
                                                RBA_IOSIGICU_E_STATUS_LEVEL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETCHANNELLEVEL,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetChannelLevel_pfct)(SignalConfig_pcst->idSignal_u16, stLevel_pu8);
    }
    return retVal_uo;
}


Std_ReturnType rba_IoSigIcu_TicksToUs(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32 tiTicks_u32,
                                                                                    uint32* tiMicroseconds_pu32)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_TICKSTOUS,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(tiMicroseconds_pu32 == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_TICKSTOUS,
                                                RBA_IOSIGICU_E_MICRO_SECONDS);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_TICKSTOUS,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->TicksToUs_pfct)(SignalConfig_pcst->idSignal_u16, tiTicks_u32,
                                                                                    tiMicroseconds_pu32);
    }
    return retVal_uo;
}


Std_ReturnType rba_IoSigIcu_UsToTicks(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32 tiMicroseconds_u32,
                                                                                                uint32* tiTicks_pu32)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_USTOTICKS,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(tiTicks_pu32 == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_USTOTICKS,
                                                RBA_IOSIGICU_E_TICKS);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_USTOTICKS,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->UsToTicks_pfct)(SignalConfig_pcst->idSignal_u16, tiMicroseconds_u32,
                                                                                                    tiTicks_pu32);
    }
    return retVal_uo;
}

/*!
 * \brief Returns the input state of the specified Icu input.
 *
 * This function synchronously reads the state of the specified Icu input signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the signal is connected directly to a processor pin or is transported via
 * a port extender, ASIC. If direct synchronous access to the HW device which
 * provides the input state is not possible, then the most recent state is reported.
 *
 * The state returned by this function indicates the logical state of the device connected to the corresponding
 * ECU pin. For example, if a switch is connected between the ECU input pin and ground (together with a pull-up
 * resistor), then an engaged switch reports on state, although the voltage at the ECU input pin is in low
 * state in this case.
 *
 * \param [in]  idSignal_u16  Identifies the ECU input pin whose state shall be read
 * \param [out] *stSignal_pu8 Pointer to the variable which receives the ECU pin's logical state
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 */

Std_ReturnType rba_IoSigIcu_Rb_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                 rba_IoSigIcu_FullResult_tst* xResult_pst)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

    Icu_FullResult_t xResult_ps;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGS,
                                                        RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(xResult_pst == NULL_PTR)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGS,
                                                RBA_IOSIGICU_E_STATUS_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                        RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGS,
                                                        RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetFullSignalTimings_pfct)(SignalConfig_pcst->idSignal_u16, &xResult_ps);
        xResult_pst->rba_IoSigIcu_ctPeriod_u32     = xResult_ps.Icu_ctPeriod;
        xResult_pst->rba_IoSigIcu_rDutycycle_u32   = xResult_ps.Icu_rDutycycle;
        xResult_pst->rba_IoSigIcu_stSignal_u8      = xResult_ps.Icu_stSignal;
        xResult_pst->rba_IoSigIcu_tiPeriod_u32     = xResult_ps.Icu_tiPeriod;
        xResult_pst->rba_IoSigIcu_tiPulse_u32      = xResult_ps.Icu_tiPulse;
        xResult_pst->rba_IoSigIcu_tiTrandur_u32    = xResult_ps.Icu_tiTrandur;
    }
    return retVal_uo;
}

/*!
 * \brief Reads the full signal timings of the specified Icu input.
 *
 * The function rba_IoSigIcu_GetFullSignalTimings synchronously reads the full signal timings of the specified Icu
 * signal of the ECU. This is a RB enhancement interface to combine all signal information of different measurement
 * modes into one interface.
 *
 *
 * \param [in]  idSignal_u16               Identifies the ECU input pin whose full signal timings shall be read
 * \param [out] rba_IoSigIcu_xResult_pst   Pointer to a buffer where the result information shall be placed.
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 *                   (only checked if development error detection is enabled)
 * For the given signal return values are provided
 *     uint32       rba_IoSigIcu_rDutycycle_u32  current dutycycle      [100%=0x8000]
 *     uint32       rba_IoSigIcu_tiPulse_u32     last active_time duration    [ns]
 *     uint32       rba_IoSigIcu_tiPeriod_u32    period duration              [ns]
 *     uint32       rba_IoSigIcu_tiTrandur_u32   always 0xFFFFFFFF
 *     uint32       rba_IoSigIcu_ctPeriod_u32    signal period counter
 *     uint8        rba_IoSigIcu_stSignal_u8     current state of the signal
 */

Std_ReturnType rba_IoSigIcu_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                 rba_IoSigIcu_FullResult_tst* rba_IoSigIcu_xResult_pst)
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigIcu_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal_uo = E_OK;

    Icu_FullResult_t xResult_pst;

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigIcu_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGICU_CFG_NUM_SIGNALS)
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                       RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGSNEW,
                                                       RBA_IOSIGICU_E_PARAM_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if(NULL_PTR == rba_IoSigIcu_xResult_pst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                       RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGSNEW,
                                                       RBA_IOSIGICU_E_STATUS_SIGNAL);
#endif
        retVal_uo = E_NOT_OK;
    }
    if (NULL_PTR == rba_IoSigIcu_Prv_PbConfig_pcst )
    {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                       RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGSNEW,
                                                       RBA_IOSIGICU_E_SEQ_NO_INIT);
#endif
        retVal_uo = E_NOT_OK;
    }

    if(retVal_uo == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigIcu_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[SignalConfig_pcst->idxDeviceType_u8];
        retVal_uo = (*DeviceInterface_pcst->GetFullSignalTimingsNew_pfct)(SignalConfig_pcst->idSignal_u16,
                                                                                             &xResult_pst);
        rba_IoSigIcu_xResult_pst->rba_IoSigIcu_ctPeriod_u32     = xResult_pst.Icu_ctPeriod;
        // For 100% DC the return value = 0x8000
        rba_IoSigIcu_xResult_pst->rba_IoSigIcu_rDutycycle_u32   = xResult_pst.Icu_rDutycycle;
        rba_IoSigIcu_xResult_pst->rba_IoSigIcu_stSignal_u8      = xResult_pst.Icu_stSignal;
        // return period should be [25ns per bit]
        rba_IoSigIcu_xResult_pst->rba_IoSigIcu_tiPeriod_u32     = xResult_pst.Icu_tiPeriod;
        // return pulse should be [25ns per bit]
        rba_IoSigIcu_xResult_pst->rba_IoSigIcu_tiPulse_u32      = xResult_pst.Icu_tiPulse;
        // This feature is not supported by Mcal. Always returns 0xFFFFFFFF
        rba_IoSigIcu_xResult_pst->rba_IoSigIcu_tiTrandur_u32    = xResult_pst.Icu_tiTrandur;
    }
    return retVal_uo;
}

#define  RBA_IOSIGICU_STOP_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H


#endif


