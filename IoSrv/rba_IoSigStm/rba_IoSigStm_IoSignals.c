/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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

#include "rba_IoSigStm_Prv.h"

#if (RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGSTM_START_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to get the latched status of start(T50) signal information.
 *
 * rba_IoSigStm_GetStartLatch API should get the latched start signal information from the configured device.
 * Latched start status (Active or Idle) information should be updated in the variable pointed by stStartLatch_cpu8
 * pointer.
 *
 * \param [in] stStartLatch_cpu8 Constant pointer to status of start latch.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2856
Std_ReturnType rba_IoSigStm_GetStartLatch(
                                    CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stStartLatch_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETSTARTLATCH,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
        retVal = E_NOT_OK;
#endif
    }
    // ARREF: IoSigStm_RBA_3040
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                  rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch] == \
                                                                                    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETSTARTLATCH,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2858
    else if (stStartLatch_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETSTARTLATCH,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2857
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch];
        retVal = rba_IoSigDio_Get(signalId_u16, stStartLatch_cpu8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to set the start latch signal value to Active or Idle based on the value passed.
 *
 * rba_IoSigStm_SetStartLatch API should set the latched start signal information in the configured device based on
 * information provided in the stStartLatch_u8 (ACTIVE or IDLE).
 *
 * \param [in] stStartLatch_u8 Status information to be set to start latch ( Active or Idle ).
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2870
Std_ReturnType rba_IoSigStm_SetStartLatch( rba_IoSigStm_tu8 stStartLatch_u8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SETSTARTLATCH,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2873
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                 rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch] == \
                                                                                    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SETSTARTLATCH,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2871
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch];
        retVal = rba_IoSigDio_Set(signalId_u16, stStartLatch_u8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to get the HTO signal information.
 *
 * rba_IoSigStm_GetHto API should get the HTO signal information from the configured device
 * by calling rba_IoSigDio_Get API.
 * HTO signal status (Active or Idle) information should be updated in the variable pointed by stHto_cpu8
 * pointer.
 *
 * \param [in] stHto_cpu8 Constant pointer to status of Hto signal.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_3053
Std_ReturnType rba_IoSigStm_GetHto( CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stHto_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETHTO,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
        retVal = E_NOT_OK;
#endif
    }
    // ARREF: IoSigStm_RBA_3057
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                  rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Hto] == \
                                                                                    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETHTO,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3056
    else if (stHto_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETHTO,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_3055
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Hto];
        retVal = rba_IoSigDio_Get(signalId_u16, stHto_cpu8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to set the Hto signal value to Active or Idle based on the value passed.
 *
 * rba_IoSigStm_SetHto API should set the HTO signal information in the configured device based on
 * information provided in the stHto_u8 (ACTIVE or IDLE).
 *
 * \param [in] stHto_u8 Status information to be set to HTO signal ( Active or Idle ).
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_3030
Std_ReturnType rba_IoSigStm_SetHto( rba_IoSigStm_tu8 stHto_u8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SETHTO,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3034
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                   rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Hto] == \
                                                                                     RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SETHTO,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_3032
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Hto];
        retVal = rba_IoSigDio_Set(signalId_u16, stHto_u8);
    }
    return retVal;
}

#define  RBA_IOSIGSTM_STOP_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
