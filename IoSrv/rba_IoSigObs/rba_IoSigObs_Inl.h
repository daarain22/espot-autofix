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
//! \rba_comp rba_IoSigObs
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGOBS_INL_H
#define RBA_IOSIGOBS_INL_H

#if (RBA_IOSIGOBS_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------
// The following macro was created to get rid of annoying compiler warnings.
// In case no signal is configured the signal id will not be checked as it is always out of range
#if ( RBA_IOSIGOBS_NUM_SIGNALS == 0 )
# define RBA_IOSIGOBS_SIG_ID_OUT_OF_RANGE ( TRUE )
#else
# define RBA_IOSIGOBS_SIG_ID_OUT_OF_RANGE ( RBA_IOSIGOBS_NUM_SIGNALS <= idSignal_u8 )
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the physical value of the specified on-board sensor signal.
//
//! This function synchronously reads the value of the specified on-board sensor signal of the ECU. It encapsulates
//! all HW dependencies. If direct synchronous access to the HW device which provides the value is not possible,
//! then the most recent value is reported.
//
//! \rba_service_id RBA_IOSIGOBS_SERVICE_ID_GET
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//! \param [out] result_ps32 Pointer to the variable which receives the on-board sensor signal's physical value
//
//! \retval E_OK      Querying the physical value finished successful
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigObs_Get (rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                              rba_IoSigObs_xPhysResult_ts32 *result_ps32)
{
    const rba_IoSigObs_SignalConfig_tst    *SignalConfig_pcst;
    const rba_IoSigObs_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType              retVal = E_OK;

    if (rba_IoSigObs_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET,
                               RBA_IOSIGOBS_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (RBA_IOSIGOBS_SIG_ID_OUT_OF_RANGE)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET,
                               RBA_IOSIGOBS_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (result_ps32 == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET,
                               RBA_IOSIGOBS_E_PARAM_NULL);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        // Get the pointer to the configuration for this signal
        SignalConfig_pcst = &(rba_IoSigObs_Prv_PbConfig_pcst->Signals_acst[idSignal_u8]);
        // Get the pointer to the device interface for this signal
        DeviceInterface_pcst = SignalConfig_pcst->DeviceInterface_pcst;
        // Call the value retrieval function of the device driver
        retVal = (*DeviceInterface_pcst->Get_pfct)(SignalConfig_pcst->idSignal_u8, result_ps32);
    }
    return (retVal);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the raw value of the specified on-board sensor signal.
//
//! This function synchronously reads the raw value of the specified on-board sensor signal of the ECU. It encapsulates
//! all HW dependencies. If direct synchronous access to the HW device which provides the value is not possible,
//! then the most recent value is reported.
//
//! \note Using the raw value of the on-board sensor signal introduces hardware dependencies to the caller.
//! Therefore it is recommended to use the physical value.
//
//! \rba_service_id RBA_IOSIGOBS_SERVICE_ID_GET_RAW
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//! \param [out] result_pu32 Pointer to the variable which receives the on-board sensor signal's raw value
//
//! \retval E_OK      Querying the raw value finished successful
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigObs_GetRaw (rba_IoSigObs_idSignal_tu8     idSignal_u8,
                                                 rba_IoSigObs_xRawResult_tu32 *result_pu32)
{
    const rba_IoSigObs_SignalConfig_tst    *SignalConfig_pcst;
    const rba_IoSigObs_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType              retVal = E_OK;

    if (rba_IoSigObs_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_RAW,
                               RBA_IOSIGOBS_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (RBA_IOSIGOBS_SIG_ID_OUT_OF_RANGE)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_RAW,
                               RBA_IOSIGOBS_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (result_pu32 == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_RAW,
                               RBA_IOSIGOBS_E_PARAM_NULL);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        // Get the pointer to the configuration for this signal
        SignalConfig_pcst = &(rba_IoSigObs_Prv_PbConfig_pcst->Signals_acst[idSignal_u8]);
        // Get the pointer to the device interface for this signal
        DeviceInterface_pcst = SignalConfig_pcst->DeviceInterface_pcst;
        // Call the raw value retrieval function of the device driver
        retVal = (*DeviceInterface_pcst->GetRaw_pfct)(SignalConfig_pcst->idSignal_u8, result_pu32);
    }
    return (retVal);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the error information of the specified on-board sensor signal.
//
//! This function synchronously reads the error information of the specified on-board sensor signal of the ECU.
//! It encapsulates all HW dependencies. If direct synchronous access to the HW device which provides the error
//! information is not possible, then the most recent value is reported.
//
//! \rba_service_id RBA_IOSIGOBS_SERVICE_ID_GET_ERROR_INFO
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//! \param [out] result_pu32 Pointer to the variable which receives the on-board sensor signal's error information
//
//! \retval E_OK      Querying the error information finished successful
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigObs_GetErrorInfo (rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                                       rba_IoSigObs_stErrResult_tu32 *result_pu32)
{
    const rba_IoSigObs_SignalConfig_tst    *SignalConfig_pcst;
    const rba_IoSigObs_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType              retVal = E_OK;

    if (rba_IoSigObs_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_ERROR_INFO,
                               RBA_IOSIGOBS_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (RBA_IOSIGOBS_SIG_ID_OUT_OF_RANGE)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_ERROR_INFO,
                               RBA_IOSIGOBS_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (result_pu32 == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_ERROR_INFO,
                               RBA_IOSIGOBS_E_PARAM_NULL);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        // Get the pointer to the configuration for this signal
        SignalConfig_pcst = &(rba_IoSigObs_Prv_PbConfig_pcst->Signals_acst[idSignal_u8]);
        // Get the pointer to the device interface for this signal
        DeviceInterface_pcst = SignalConfig_pcst->DeviceInterface_pcst;
        // Call the raw value retrieval function of the device driver
        retVal = (*DeviceInterface_pcst->GetErrorInfo_pfct)(SignalConfig_pcst->idSignal_u8, result_pu32);
    }
    return (retVal);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Sends a reset command to the device that provides the specified on-board sensor signal.
//
//! This function sends a reset command to the device that provides the specified on-board sensor signal.
//! It encapsulates all HW dependencies.
//
//! \rba_service_id RBA_IOSIGOBS_SERVICE_ID_RESET
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//
//! \retval E_OK      Triggering the reset command finished successful
//! \retval E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoSigObs_Reset (rba_IoSigObs_idSignal_tu8 idSignal_u8)
{
    const rba_IoSigObs_SignalConfig_tst    *SignalConfig_pcst;
    const rba_IoSigObs_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType              retVal = E_OK;

    if (rba_IoSigObs_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_RESET,
                               RBA_IOSIGOBS_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (RBA_IOSIGOBS_SIG_ID_OUT_OF_RANGE)
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_RESET,
                               RBA_IOSIGOBS_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        // Get the pointer to the configuration for this signal
        SignalConfig_pcst = &(rba_IoSigObs_Prv_PbConfig_pcst->Signals_acst[idSignal_u8]);
        // Get the pointer to the device interface for this signal
        DeviceInterface_pcst = SignalConfig_pcst->DeviceInterface_pcst;
        // Call the reset function of the device driver
        retVal = (*DeviceInterface_pcst->Reset_pfct)(SignalConfig_pcst->idSignal_u8);
    }
    return (retVal);
}

#endif

#endif

//! @}
