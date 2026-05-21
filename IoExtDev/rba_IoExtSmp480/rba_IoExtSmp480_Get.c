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
 *************************************************************************
 </RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtSmp480
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480_Prv.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtSmp480_Cfg_SchM.h"

#include "Bfx.h"
#if ((!defined(BFX_AR_RELEASE_MAJOR_VERSION)) ||                                                                      \
              (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(BFX_AR_RELEASE_MINOR_VERSION)) ||                                                                      \
              (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

LOCAL_INLINE Std_ReturnType rba_IoExtSmp480_GetRawHandler (const uint16                 *dataRaw_pu16,
                                                           const boolean                *isSensValOk_pb,
                                                           rba_IoSigObs_xRawResult_tu32 *result_pu32);

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the physical value of the specified on-board sensor signal.
//
//! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_GET
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//! \param [out] result_ps32 Pointer to the variable which receives the on-board sensor signal's physical value
//
//! \retval E_OK      Querying the physical value finished successful
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoExtSmp480_Get(rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                   rba_IoSigObs_xPhysResult_ts32 *result_ps32)
{
    const rba_IoExtSmp480_SignalConfig_tst *SignalConfig_pcst;

    rba_IoSigObs_xRawResult_tu32  dataRaw_u32 = 0;
    rba_IoSigObs_xPhysResult_ts32 pVal_s32 = 0;
    rba_IoSigObs_idxSigType_ten   idxSigType_en;
    rba_IoExtSmp480_idxDevice_tu8 idxDevPb_u8;
    Std_ReturnType                retVal = E_OK;

    if (NULL_PTR == rba_IoExtSmp480_Prv_PbConfig_pcst)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET,
                               RBA_IOEXTSMP480_E_SEQ_NO_INIT);
# endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == result_ps32)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET,
                               RBA_IOEXTSMP480_E_PARAM_NULL);
# endif
        retVal = E_NOT_OK;
    }

#if (RBA_IOEXTSMP480_CFG_NUM_SIGNALS == 0)
    // rba_IoExtSmp480 has been configured to have no signals. It's API exists but cannot do anything for the caller.
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET,
                               RBA_IOEXTSMP480_E_CONFIG_SIGNAL);
# endif
    retVal = E_NOT_OK;
    // Suppress compiler warnings for unused variables
    (void) idSignal_u8;
    (void) SignalConfig_pcst;
    (void) dataRaw_u32;
    (void) pVal_s32;
    (void) idxSigType_en;
    (void) idxDevPb_u8;
#else
    // At least one signal has been configured. Check the given signal ID.
    if (RBA_IOEXTSMP480_CFG_NUM_SIGNALS <= idSignal_u8)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET,
                               RBA_IOEXTSMP480_E_PARAM_SIGNAL);
# endif
        retVal = E_NOT_OK;
    }

    if (E_OK == retVal)
    {
        // Get the pointer to the configuration for this signal
        SignalConfig_pcst = &(rba_IoExtSmp480_Prv_PbConfig_pcst->Signals_acst[idSignal_u8]);
        // Get the post-build individual index for the device that provides this signal
        idxDevPb_u8 = SignalConfig_pcst->idxDevicePb_u8;
        // Get the configured signal type for this signal
        idxSigType_en = SignalConfig_pcst->idxSigType_en;

        // Check if this is just a dummy signal. If so then someone used a valid signal ID in a post-build dataset
        // where this signal is not configured... Complicated, isn't it?
        if (RBA_IOEXTSMP480_CFG_DUMMY_DEV == idxDevPb_u8)
        {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                   RBA_IOEXTSMP480_INSTANCE_ID,
                                   RBA_IOEXTSMP480_SERVICE_ID_GET,
                                   RBA_IOEXTSMP480_E_PARAM_SIGNAL_PB);
# endif
            retVal = E_NOT_OK;
        }
        else
        {
            switch (idxSigType_en)
            {
                case rba_IoSigObs_Temp_e:
                {
                    // Get the raw sensor value
                    retVal = rba_IoExtSmp480_GetRawHandler(&rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawTemp_u16,
                                                           &rba_IoExtSmp480_Device_ast[idxDevPb_u8].isTempValOk_b,
                                                           &dataRaw_u32);
                    // Conversion formula for internal sensor value to physical value
                    // Tout = c1T * T + c0T
                    // T    = (Tout - c0T) / c1T
                    // Tout : output temperature of the sensor
                    // T    : temperature value [degree Celsius]
                    // c1T  : slope value of the sensor transfer curve  =  21.55 [bit/degree Celsius]
                    // c0T  : offset value of the sensor transfer curve = 862.11 [bit]
                    /* MR12 RULE 10.8 VIOLATION: Cast okay here, no loss of information as information returned by sensor is smaller than 16 bit */
                    pVal_s32 = (sint32)(dataRaw_u32 * 100u); // x 100 because the conversion parameters have
                                                            // a resolution of two digits after the decimal separator

                    pVal_s32 = ((pVal_s32 * 1000) - (86211 * 1000)) / 2155;
                    //                    x 1000 for higher precision
                    //                               86211 --> 862.11 x 100
                    //                                     x 1000 for higher precision
                    //                                                2155 --> 21.55 x 100

                    // Do symmetric rounding (and undo precision enhancing x 1000)
                    if (0 < pVal_s32)
                    {
                        *result_ps32 = (pVal_s32 + 500) / 1000;
                    }
                    else
                    {
                        *result_ps32 = (pVal_s32 - 500) / 1000;
                    }
                }
                break;

                case rba_IoSigObs_Pres_e:
                {
                    // Get the raw sensor value
                    retVal = rba_IoExtSmp480_GetRawHandler(&rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawPres_u16,
                                                           &rba_IoExtSmp480_Device_ast[idxDevPb_u8].isPresValOk_b,
                                                           &dataRaw_u32);
                    // Conversion formula for internal sensor value to physical value
                    // Pout = c1g * Pabs + c0g
                    // Pabs = (Pout - c0g) / c1g
                    // Pout : output pressure value of the sensor
                    // Pabs : absolute pressure value [kPa]
                    // c1g  : slope value of the sensor transfer curve  =    51.48 [bit/kPa]
                    // c0g  : offset value of the sensor transfer curve = -1942.20 [bit]
                    dataRaw_u32 *= 100u; // x 100 because the conversion parameters have a resolution of two digits
                                        // after the decimal separator

                    /* MR12 RULE 10.8 VIOLATION: Cast okay here, no loss of information as information returned by sensor is smaller than 16 bit */
                    *result_ps32 = (sint32)(( (dataRaw_u32 + 194220u) * 1000u ) / 5148u);
                    //                                       194220 --> 1942.20 x 100
                    //                                                 1000 --> conversion from kPa to Pa
                    //                                                          5148 --> 51.48 x 100
                }
                break;

                default:
                {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                           RBA_IOEXTSMP480_INSTANCE_ID,
                                           RBA_IOEXTSMP480_SERVICE_ID_GET,
                                           RBA_IOEXTSMP480_E_PARAM_RANGE);
# endif
                    retVal = E_NOT_OK;
                }
                break;
            }
        }
    }
#endif

    return (retVal);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the raw value of the specified on-board sensor signal.
//
//! \note Using the raw value of the on-board sensor signal introduces hardware dependencies to the caller.
//! Therefore it is recommended to use the physical value.
//
//! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_GET_RAW
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//! \param [out] result_pu32 Pointer to the variable which receives the on-board sensor signal's raw value
//
//! \retval E_OK      Querying the raw value finished successful
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoExtSmp480_GetRaw(rba_IoSigObs_idSignal_tu8     idSignal_u8,
                                      rba_IoSigObs_xRawResult_tu32 *result_pu32)
{
    const rba_IoExtSmp480_SignalConfig_tst *SignalConfig_pcst;

    rba_IoSigObs_idxSigType_ten   idxSigType_en;
    rba_IoExtSmp480_idxDevice_tu8 idxDevPb_u8;
    Std_ReturnType                retVal = E_OK;

    if (NULL_PTR == rba_IoExtSmp480_Prv_PbConfig_pcst)
    {
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_RAW,
                               RBA_IOEXTSMP480_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == result_pu32)
    {
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_RAW,
                               RBA_IOEXTSMP480_E_PARAM_NULL);
#endif
        retVal = E_NOT_OK;
    }

#if (RBA_IOEXTSMP480_CFG_NUM_SIGNALS == 0)
    // rba_IoExtSmp480 has been configured to have no signals. It's API exists but cannot do anything for the caller.
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_RAW,
                               RBA_IOEXTSMP480_E_CONFIG_SIGNAL);
# endif
    retVal = E_NOT_OK;
    // Suppress compiler warnings for unused variables
    (void) idSignal_u8;
    (void) SignalConfig_pcst;
    (void) idxSigType_en;
    (void) idxDevPb_u8;
#else
    // At least one signal has been configured. Check the given signal ID.
    if (RBA_IOEXTSMP480_CFG_NUM_SIGNALS <= idSignal_u8)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_RAW,
                               RBA_IOEXTSMP480_E_PARAM_SIGNAL);
# endif
        retVal = E_NOT_OK;
    }

    if (E_OK == retVal)
    {
        // Get the pointer to the configuration for this signal
        SignalConfig_pcst = &(rba_IoExtSmp480_Prv_PbConfig_pcst->Signals_acst[idSignal_u8]);
        // Get the post-build individual index for the device that provides this signal
        idxDevPb_u8 = SignalConfig_pcst->idxDevicePb_u8;
        // Get the configured signal type for this signal
        idxSigType_en = SignalConfig_pcst->idxSigType_en;

        // Check if this is just a dummy signal. If so then someone used a valid signal ID in a post-build dataset
        // where this signal is not configured... Complicated, isn't it?
        if (RBA_IOEXTSMP480_CFG_DUMMY_DEV == idxDevPb_u8)
        {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                   RBA_IOEXTSMP480_INSTANCE_ID,
                                   RBA_IOEXTSMP480_SERVICE_ID_GET_RAW,
                                   RBA_IOEXTSMP480_E_PARAM_SIGNAL_PB);
# endif
            retVal = E_NOT_OK;
        }
        else
        {
            switch (idxSigType_en)
            {
                case rba_IoSigObs_Temp_e:
                {
                    // Get the raw sensor value
                    retVal = rba_IoExtSmp480_GetRawHandler(&rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawTemp_u16,
                                                           &rba_IoExtSmp480_Device_ast[idxDevPb_u8].isTempValOk_b,
                                                           result_pu32);
                }
                break;

                case rba_IoSigObs_Pres_e:
                {
                    // Get the raw sensor value
                    retVal = rba_IoExtSmp480_GetRawHandler(&rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawPres_u16,
                                                           &rba_IoExtSmp480_Device_ast[idxDevPb_u8].isPresValOk_b,
                                                           result_pu32);
                }
                break;

                default:
                {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                           RBA_IOEXTSMP480_INSTANCE_ID,
                                           RBA_IOEXTSMP480_SERVICE_ID_GET_RAW,
                                           RBA_IOEXTSMP480_E_PARAM_RANGE);
# endif
                    retVal = E_NOT_OK;
                }
                break;
            } // End of switch-case for signal type
        } // End of signal ID check
    }
#endif

    return (retVal);
}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

LOCAL_INLINE Std_ReturnType rba_IoExtSmp480_GetRawHandler (const uint16                 *dataRaw_pu16,
                                                           const boolean                *isSensValOk_pb,
                                                           rba_IoSigObs_xRawResult_tu32 *result_pu32)
{
    Std_ReturnType retVal = E_OK;

    // Now it is time to read from the internal buffers for the raw pressure or temperature value.
    // Note: These buffers are also accessed by rba_IoExtSmp480's cyclic process.
    //       Therefore we need to set a global lock. Otherwise data coherence could not be guaranteed!
    SchM_Enter_rba_IoExtSmp480_GlobalVariables();

    // Check if the current sensor value is OK
    if ( FALSE == *isSensValOk_pb )
    {
        retVal = E_NOT_OK;
    }
    // Copy the sensor raw value from the internal buffer into the referenced result variable
    *result_pu32 = (uint32)*dataRaw_pu16;

    SchM_Exit_rba_IoExtSmp480_GlobalVariables();

    return retVal;
}

#endif

//! @}

