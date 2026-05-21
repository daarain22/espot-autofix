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

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigDio.h"
#include "rba_IoSigDio_Prv.h"

#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

#include "Rte_rba_IoSigDio.h"

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

const rba_IoSigDio_PbConfig_tst *rba_IoSigDio_Prv_PbConfig_pcst;

#define  RBA_IOSIGDIO_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

/*!
 * \brief Returns the state of the specified digital input.
 *
 * This function synchronously reads the state of the specified digital input signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the signal is connected directly to a processor pin or is transported via
 * a port extender, ASIC, or even an "abused" ADC channel. If direct synchronous access to the HW device which
 * provides the input state is not possible, then the most recent state is reported.
 *
 * The state returned by this function indicates the logical state of the device connected to the corresponding
 * ECU pin. For example, if a switch is connected between the ECU input pin and ground (together with a pull-up
 * resistor), then an engaged switch reports "on" state, although the voltage at the ECU input pin is in "low"
 * state in this case.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose state shall be read
 * \param [out] stSignal_pu8 Pointer to the variable which receives the ECU pin's logical state
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
Std_ReturnType rba_IoSigDio_Get(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                rba_IoSigDio_stSignal_tu8 *stSignal_pu8)
{
    const rba_IoSigDio_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigDio_DeviceInterface_tst *DeviceInterface_pcst;
    rba_IoSigDio_stSignal_ten stSignal_en;
    Std_ReturnType retVal = E_OK;

#if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigDio_Cal(idSignal_u16);
#endif

    if (RBA_IOSIGDIO_SIG_ID_IS_OUT_OF_RANGE( idSignal_u16 ))
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_GET,
                               RBA_IOSIGDIO_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigDio_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_GET,
                               RBA_IOSIGDIO_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigDio_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retVal = (*DeviceInterface_pcst->Get_pfct)(SignalConfig_pcst->idSignal_u16, &stSignal_en);

        switch (stSignal_en)
        {
            case rba_IoSigDio_stIdle_e:
            {
                if (SignalConfig_pcst->isInverted_b != FALSE) // Signal state inversion?
                {
                    *stSignal_pu8 = RBA_IOSIGDIO_STACTIVE;
                }
                else
                {
                    *stSignal_pu8 = RBA_IOSIGDIO_STIDLE;
                }
            }
            break;

            case rba_IoSigDio_stActive_e:
            {
                if (SignalConfig_pcst->isInverted_b != FALSE) // Signal state inversion?
                {
                    *stSignal_pu8 = RBA_IOSIGDIO_STIDLE;
                }
                else
                {
                    *stSignal_pu8 = RBA_IOSIGDIO_STACTIVE;
                }
            }
            break;

            default:
            {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                                       RBA_IOSIGDIO_INSTANCE_ID,
                                       RBA_IOSIGDIO_SERVICE_ID_GET,
                                       RBA_IOSIGDIO_E_PARAM_STATE);
#endif
                retVal = E_NOT_OK;
            }
            break;
        }
    }

    return retVal;
}

/*!
 * \brief Sets the state of the specified digital output.
 *
 * This function synchronously sets the state of the specified digital output signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the output pin is connected directly to a processor pin or is transported via
 * a discrete or integrated power stage or an ASIC. If direct synchronous access to the HW device which controls
 * the output state is not possible, then the new state is queued for transfer to this device.
 *
 * The state provided to this function is interpreted as the logical state of the device connected to the
 * corresponding ECU pin. For example, if a lamp is connected between the ECU output pin and battery voltage,
 * then setting the state to "on" lights the lamp, although the voltage at the ECU output pin is in "low"
 * state in this case.
 *
 * \param [in] idSignal_u16 Identifies the ECU output pin whose state shall be set
 * \param [in] stSignal_u8  New desired logical state of the ECU pin
 *
 * \retval E_OK      Valid signal index provided
 * \retval E_NOT_OK  Signal index out of range or module not initialized yet
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
Std_ReturnType rba_IoSigDio_Set(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                rba_IoSigDio_stSignal_tu8 stSignal_u8)
{
    const rba_IoSigDio_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigDio_DeviceInterface_tst *DeviceInterface_pcst;
    rba_IoSigDio_stSignal_ten stSignal_en = rba_IoSigDio_stIdle_e;
    Std_ReturnType retVal = E_OK;

#if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigDio_Cal(idSignal_u16);
#endif

    if (RBA_IOSIGDIO_SIG_ID_IS_OUT_OF_RANGE( idSignal_u16 ))
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SET,
                               RBA_IOSIGDIO_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigDio_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SET,
                               RBA_IOSIGDIO_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigDio_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];

        switch (stSignal_u8)
        {
            case RBA_IOSIGDIO_STIDLE:
            {
                if (SignalConfig_pcst->isInverted_b != FALSE) // Signal state inversion?
                {
                    stSignal_en = rba_IoSigDio_stActive_e;
                }
                else
                {
                    stSignal_en = rba_IoSigDio_stIdle_e;
                }
            }
            break;

            case RBA_IOSIGDIO_STACTIVE:
            {
                if (SignalConfig_pcst->isInverted_b != FALSE) // Signal state inversion?
                {
                    stSignal_en = rba_IoSigDio_stIdle_e;
                }
                else
                {
                    stSignal_en = rba_IoSigDio_stActive_e;
                }
            }
            break;

            default:
            {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                                       RBA_IOSIGDIO_INSTANCE_ID,
                                       RBA_IOSIGDIO_SERVICE_ID_SET,
                                       RBA_IOSIGDIO_E_PARAM_STATE);
#endif
                retVal = E_NOT_OK;
            }
            break;
        }

        if (retVal == E_OK)
        {
            retVal = (*DeviceInterface_pcst->Set_pfct)(SignalConfig_pcst->idSignal_u16, stSignal_en);
        }
    }

    return retVal;
}

/*!
 * \brief Switches the specified digital output off.
 *
 * This function synchronously brings the specified digital output signal of the ECU into a safe off state.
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
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
Std_ReturnType rba_IoSigDio_SwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigDio_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigDio_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal = E_OK;

#if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigDio_Cal(idSignal_u16);
#endif

    if (RBA_IOSIGDIO_SIG_ID_IS_OUT_OF_RANGE( idSignal_u16 ))
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SWITCH_OFF,
                               RBA_IOSIGDIO_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigDio_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SWITCH_OFF,
                               RBA_IOSIGDIO_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigDio_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        retVal = (*DeviceInterface_pcst->SwitchOff_pfct)(SignalConfig_pcst->idSignal_u16);
    }
    return retVal;
}

/*!
 * \brief Sets the direction of the specified digital signal.
 *
 * This function synchronously sets the direction of the specified digital signal of the ECU. It encapsulates
 * all HW dependencies, i.e. whether the ECU pin is connected directly to a processor pin or is transported via
 * a discrete or integrated power stage or an ASIC. If direct synchronous access to the HW device which controls
 * the signal direction is not possible, then the new direction is queued for transfer to this device.
 *
 * This function is typically only used in (rather rare) cases where the direction of a digital signal has
 * to be changed during runtime. In typical scenarios, the direction of a digital signal is automatically set
 * by the driver which is responsible for this signal. This is carried out based on the configured signal
 * direction at initialization time. Changing the signal direction during runtime is only possible if
 * this signal has been configured to be a bidirectional signal and if all hardware parts involved in the
 * signal chain support a direction change.
 *
 * In addition to this function, also a rba_IoSigDio_GetDir function would make sense (at least for
 * completeness). This is not implemented, however, because the Port driver does not provide such an
 * API either, and implementing a rba_IoSigDio_GetDir API would require to extend all Port drivers
 * for all MCU types with this functionality. This would lengthen the time considerably which is required
 * to provide a Port MCAL for a new MCU.
 *
 * \param [in] idSignal_u16    Identifies the ECU pin whose direction shall be set
 * \param [in] stDirection_u8  New desired direction of the ECU pin
 *
 * \retval E_OK      Valid signal index and direction provided
 * \retval E_NOT_OK  Signal index or direction out of range or module not initialized yet
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
Std_ReturnType rba_IoSigDio_SetDir(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                   rba_IoSigDio_stDirection_tu8 stDirection_u8)
{
    const rba_IoSigDio_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigDio_DeviceInterface_tst *DeviceInterface_pcst;
    Std_ReturnType retVal = E_OK;

#if (RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigDio_Cal(idSignal_u16);
#endif

    if (RBA_IOSIGDIO_SIG_ID_IS_OUT_OF_RANGE( idSignal_u16 ))
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SET_DIR,
                               RBA_IOSIGDIO_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if ((stDirection_u8 != RBA_IOSIGDIO_STDIRECTIONIN) && (stDirection_u8 != RBA_IOSIGDIO_STDIRECTIONOUT))
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SET_DIR,
                               RBA_IOSIGDIO_E_PARAM_DIRECTION);
#endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigDio_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_SET_DIR,
                               RBA_IOSIGDIO_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigDio_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];

        if (RBA_IOSIGDIO_STDIRECTIONIN == stDirection_u8)
        {
            retVal=(*DeviceInterface_pcst->SetDir_pfct)(SignalConfig_pcst->idSignal_u16, rba_IoSigDio_stDirectionIn_e);
        }
        else
        {
            retVal=(*DeviceInterface_pcst->SetDir_pfct)(SignalConfig_pcst->idSignal_u16, rba_IoSigDio_stDirectionOut_e);
        }
    }
    return retVal;
}

#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#endif //(RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
