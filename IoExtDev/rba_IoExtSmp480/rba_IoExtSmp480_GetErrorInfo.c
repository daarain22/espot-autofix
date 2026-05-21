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
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the error information of the specified on-board sensor signal.
//
//! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the on-board sensor signal
//! \param [out] result_pu32 Pointer to the variable which receives the on-board sensor signal's error information
//
//! \retval E_OK      Querying the error information finished successful
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoExtSmp480_GetErrorInfo(rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                            rba_IoSigObs_stErrResult_tu32 *result_pu32)
{
    const rba_IoExtSmp480_SignalConfig_tst *SignalConfig_pcst;

    rba_IoSigObs_idxSigType_ten   idxSigType_en;
    rba_IoExtSmp480_idxDevice_tu8 idxDevPb_u8;
    Std_ReturnType                retVal = E_OK;

    if (NULL_PTR == rba_IoExtSmp480_Prv_PbConfig_pcst)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO,
                               RBA_IOEXTSMP480_E_SEQ_NO_INIT);
# endif
        retVal = E_NOT_OK;
    }

    if (NULL_PTR == result_pu32)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO,
                               RBA_IOEXTSMP480_E_PARAM_NULL);
# endif
        retVal = E_NOT_OK;
    }

#if (RBA_IOEXTSMP480_CFG_NUM_SIGNALS == 0)
    // rba_IoExtSmp480 has been configured to have no signals. It's API exists but cannot do anything for the caller.
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO,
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
                               RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO,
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
                                   RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO,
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
                    // Now it is time to read from the internal error information buffer.
                    // Note: This buffer is also accessed by rba_IoExtSmp480's cyclic process.
                    //       Therefore we need to set a global lock. Otherwise data coherence could not be guaranteed!
                    SchM_Enter_rba_IoExtSmp480_GlobalVariables();

                    *result_pu32 = rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrTemp_u32;
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrTemp_u32 = 0; // Clear the error information

                    SchM_Exit_rba_IoExtSmp480_GlobalVariables();
                }
                break;

                case rba_IoSigObs_Pres_e:
                {
                    // Now it is time to read from the internal error information buffer.
                    // Note: This buffer is also accessed by rba_IoExtSmp480's cyclic process.
                    //       Therefore we need to set a global lock. Otherwise data coherence could not be guaranteed!
                    SchM_Enter_rba_IoExtSmp480_GlobalVariables();

                    *result_pu32 = rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrPres_u32;
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrPres_u32 = 0; // Clear the error information

                    SchM_Exit_rba_IoExtSmp480_GlobalVariables();
                }
                break;

                default:
                {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                           RBA_IOEXTSMP480_INSTANCE_ID,
                                           RBA_IOEXTSMP480_SERVICE_ID_GET_ERROR_INFO,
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

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

//! @}

