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
 * Interface to get the start(T50) signal information.
 *
 * rba_IoSigStm_GetStartSig API should get the start signal information from the configured device. Start
 * signal status (Active or Idle) information should be updated  in the variable pointed by stStarttSig_cpu8
 * pointer.
 *
 * \param [in] stStartSig_cpu8 Constant pointer to status of start signal.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2795
Std_ReturnType rba_IoSigStm_GetStartSig(
                                    CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stStartSig_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETSTARTSIG,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3039
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                   rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Start] == \
                                                                                  RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETSTARTSIG,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2798
    else if (stStartSig_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETSTARTSIG,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2796
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                    rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Start];
        retVal = rba_IoSigDio_Get(signalId_u16, stStartSig_cpu8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to get the KL15 signal information (Active or Idle).
 *
 * rba_IoSigStm_GetKl15 API should get the KL15 signal information from the configured device. KL15 status (Active
 * or Idle) information should be updated in the variable pointed by stKl15_cpu8  pointer.
 *
 * \param [in] stK15_cpu8 Get the KL15 signal information.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2818
Std_ReturnType rba_IoSigStm_GetKl15( CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stK15_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETKL15,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3051
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                       rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Kl15] == \
                                                                                   RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETKL15,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2820
    else if (stK15_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETKL15,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2819
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                    rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Kl15];
        retVal = rba_IoSigDio_Get(signalId_u16, stK15_cpu8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to get the lock signal information (Active or Idle).
 *
 * rba_IoSigStm_GetLock API should get the LOCK signal information from the configured device. Lock status (Active
 * or Idle) information should be updated  in the variable pointed by stLock_cpu8  pointer.
 *
 * \param [in] stLock_cpu8 Constant pointer to status of lock signal.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2825
Std_ReturnType rba_IoSigStm_GetLock( CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stLock_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETLOCK,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3042
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                    rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Lock] == \
                                                                                  RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETLOCK,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
   // ARREF: IoSigStm_RBA_2827
    else if (stLock_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETLOCK,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2826
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                    rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Lock];
        retVal = rba_IoSigDio_Get(signalId_u16, stLock_cpu8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to get the WDA signal information (Active or Idle).
 *
 * rba_IoSigStm_GetWda API should get the WDA signal information from the configured device. WDA status (Active or
 * Idle) information should be updated  in the variable pointed by stWda_cpu8  pointer.

 * \param [in] stWda_cpu8 Constant pointer to status of WDA signal.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2841
Std_ReturnType rba_IoSigStm_GetWda( CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stWda_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETWDA,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3043
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                     rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Wda] == \
                                                                                   RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETWDA,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2834
    else if (stWda_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETWDA,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2833
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                        rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_Wda];
        retVal = rba_IoSigDio_Get(signalId_u16, stWda_cpu8);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to get the tHold signal information (Active or Idle).
 *
 * rba_IoSigStm_GetTholdStat API should get the tHold signal information from the configured device. tHold status
 * (Active orIdle) information should be updated  in the variable pointed by stTholdStat_cpu8  pointer.

 * \param [in] stTholdStat_cpu8 Constant pointer to status of tHold signal.
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure operation.
 */
// ARREF: IoSigStm_RBA_2969
Std_ReturnType rba_IoSigStm_GetTholdStat(
                                    CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stTholdStat_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETTHOLDSTAT,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3044
    else if (rba_IoSigStm_Prv_PbConfig_pcst-> \
                     rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_tHold] == \
                                                                                    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETTHOLDSTAT,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2971
    else if (stTholdStat_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETTHOLDSTAT,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2970
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst-> \
                      rba_IoSigStm_ConfigSet_SignalNames_au16[rba_IoSigStmConf_rba_IoSigStm_Signal_tHold];
        retVal = rba_IoSigDio_Get(signalId_u16, stTholdStat_cpu8);
    }
    return retVal;
}

#define  RBA_IOSIGSTM_STOP_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
