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

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagPs.h"
#include "rba_IoDiagPs_Cfg_SchM.h"
#include "rba_IoDiagPs_Prv.h"


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
static const rba_IoDiagPs_Prv_xSignalServiceUsage_tst rba_IoDiagPs_xSigSrvUseExeElecDiag_st = {
    RBA_IODIAGPS_SERVICE_ID_EXEELECDIAG,
    RBA_IODIAGPS_USE_ALL
};
#define  RBA_IODIAGPS_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

/*
 **********************************************************************************************************************
 * Function prototyes
 **********************************************************************************************************************
*/
LOCAL_INLINE rba_IoDiagPs_stSigState_ten rba_IoDiagPs_GetDebounceState( boolean xEventFailed_b, boolean xNewError_b );

LOCAL_INLINE void rba_IoDiagPs_CheckRequestTestpulse( const rba_IoDiagPs_Prv_dataSrv_tst * dataSrv_pst,
                                                      rba_IoDiagPs_SigVal_tst * dataLocal_pst );

LOCAL_INLINE void rba_IoDiagPs_RstDemEventDebounceStatus( Dem_EventIdType demEventId_u16 );

#define  RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
static FUNC(rba_IoDiagPs_stSigState_ten, RBA_IODIAGPS_CODE) rba_IoDiagPs_EvlnNxtSigState(
    const rba_IoDiagPs_Prv_dataSrv_tst * dataSrv_pst,
    uint32 xNewGetErrorInfo_u32,
    rba_IoDiagPs_stSigState_ten xCurrentSignalState_en  );

static FUNC(void, RBA_IODIAGPS_CODE) rba_IoDiagPs_EvlnTstPls(
    const rba_IoDiagPs_Prv_dataSrv_tst * dataSrv_pst,
    rba_IoDiagPs_SigVal_tst * dataLocal_pst,
    uint32 xNewGetErrorInfo_u32  );

#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
/**
 * @brief Diagnosis execution
 * @param idxSignal_u16 signal identifier
 * @param xSigType_u8 type of signal
 * @param pLstPsInfo_u32 pointer to an user defiend buffer to store read power stage diagnosis from chip output signal.
 * @return E_OK if diagnosis could be performed; E_NOT_OK when fault
 *
 * This is the function which performs the diagnosis for the signal idxSignal. It checks for SCG, SCB, OL and OT
 * errors. Furthermore it is cabable of reporting those errors to the DEM (diagnostic event manager). For verification
 * of errors testpulses are initiated.
 */
/* MR12 RULE 8.3 VIOLATION: names for parameters signal id and signal type differ from RTE generated names
 * because they are defined as port-defined argument values */
FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_ExeElecDiag (
    const uint16 idSignal_cu16,
    const uint8 xSigType_cu8,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) pLstPsInfo_cpu32
    )
{
    rba_IoDiagPs_Prv_dataSrv_tst dataSrv_st;
    rba_IoDiagPs_SigVal_tst localSignalValues_st;
    Std_ReturnType xRetVal_u8 = E_NOT_OK;
    uint32 xNewGetErrorInfo_u32;
    Dem_EventStatusType xDemEvent;

    if ( NULL_PTR == pLstPsInfo_cpu32 )
    {
        RBA_IODIAGPS_DET_REPORTERROR( rba_IoDiagPs_xSigSrvUseExeElecDiag_st.xServiceId_u8,
                                      RBA_IODIAGPS_E_PARAM_INVLD_PARAM )
    }
    else
    {
        if ( E_OK == rba_IoDiagPs_Prv_CpyRlvSrvData( idSignal_cu16,
                                                     xSigType_cu8,
                                                     &rba_IoDiagPs_xSigSrvUseExeElecDiag_st,
                                                     &dataSrv_st ))
        {
            *pLstPsInfo_cpu32 = 0;

            /* Get error info from device */
            if ( E_OK == dataSrv_st.xGetDiagInfo_pfct( dataSrv_st.idIoExtSig_u16, &xNewGetErrorInfo_u32 ))
            {
                /******************************************************************************************************
                 * Set lock
                 *****************************************************************************************************/
                SchM_Enter_rba_IoDiagPs_GlobalVariables();

                /* Copy actual values to local variable */
                localSignalValues_st.cstLstPsInfo_u32 = dataSrv_st.xSigVal_pst->cstLstPsInfo_u32;
                localSignalValues_st.stMainState_en = dataSrv_st.xSigVal_pst->stMainState_en;
                localSignalValues_st.stTestPulseState_en = dataSrv_st.xSigVal_pst->stTestPulseState_en;
                localSignalValues_st.stRtSigFctChg_u8 = dataSrv_st.xSigVal_pst->stRtSigFctChg_u8;
                localSignalValues_st.stRtErrDemRprtDeactvn_u8 = dataSrv_st.xSigVal_pst->stRtErrDemRprtDeactvn_u8;
                localSignalValues_st.stRtErrTestImpDeactvn_u8 = dataSrv_st.xSigVal_pst->stRtErrTestImpDeactvn_u8;
                localSignalValues_st.stTimeBtwTstPls_u8 = dataSrv_st.xSigVal_pst->stTimeBtwTstPls_u8;
                localSignalValues_st.cntrTstPlsNotFinished_u8 = dataSrv_st.xSigVal_pst->cntrTstPlsNotFinished_u8;

                /******************************************************************************************************
                 * Release lock
                 *****************************************************************************************************/
                SchM_Exit_rba_IoDiagPs_GlobalVariables();

                /* init local counter values */
                localSignalValues_st.cntrTestImpExed_u16 = 0;
                localSignalValues_st.cntrTestImpRqsted_u16 = 0;
                localSignalValues_st.cntrRprtScg_u8 = 0;
                localSignalValues_st.cntrRprtScb_u8 = 0;
                localSignalValues_st.cntrRprtOl_u8 = 0;
                localSignalValues_st.cntrRprtOt_u8 = 0;

                /* store new diagnosis info in output parameter */
                *pLstPsInfo_cpu32 = xNewGetErrorInfo_u32;

                /*
                 * Increment counter of received finished flags
                 * Do it here because otherwise adapter calls are not traced.
                 * For adapter calls the diagnosis is disabled.
                 */
                if (( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_NEW_MSK ))
                    && ( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TST_FIN_MSK )))
                {
                    localSignalValues_st.cntrTestImpExed_u16++;
                    localSignalValues_st.stTestPulseState_en = RBA_IODIAGPS_TSTPLS_FNSHD_E;
                }

                /* Check if diagnosis is enabled for this signal */
                if ( 0u == ( localSignalValues_st.stRtSigFctChg_u8 & RBA_IODIAGPS_SIG_NO_DIAG ))
                {
                    /* Maintain state machine */
                    switch ( localSignalValues_st.stMainState_en )
                    {
                    case RBA_IODIAGPS_SIGSTATE_NOTEST_E:
                    {
                        /* The first error information from HWE will not be used, as it stores
                         * error information from the time diagnosis was disabled. From this time
                         * no information has to be used. The maximum time is two raster wherein
                         * invalid diagnosis information may exist.
                         */
                        localSignalValues_st.stMainState_en = RBA_IODIAGPS_SIGSTATE_WAITSTATE_E;
                    }
                    break;

                    case RBA_IODIAGPS_SIGSTATE_WAITSTATE_E:
                    {
                        localSignalValues_st.stMainState_en
                            = rba_IoDiagPs_EvlnNxtSigState( &dataSrv_st,
                                                            xNewGetErrorInfo_u32,
                                                            localSignalValues_st.stMainState_en );
                    }
                    break;

                    case RBA_IODIAGPS_SIGSTATE_PREFAULT_E:
                    case RBA_IODIAGPS_SIGSTATE_FAULT_E:
                    case RBA_IODIAGPS_SIGSTATE_HEALFAULT_E:
                    case RBA_IODIAGPS_SIGSTATE_NOFAULT_E:
                    {
                        /*
                         * Diagnosis only makes sense in case:
                         *     New bit is set
                         * AND there has been no COM or SPI error reported from driver SW in last raster
                         * ADN DEM reports for the signal are activated
                         */
                        if (( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_NEW_MSK ))
                            && ( 0u == ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_COM_ERR_MSK ))
                            && ( 0u == ( localSignalValues_st.stRtSigFctChg_u8 & RBA_IODIAGPS_SIG_NO_DEMRPRT )))
                        {
                            /*
                             * It is only possible to send report to DEM if:
                             *     no testpulse is running/requested
                             * AND testpulse is finished OR was not requested
                             */
                            if (( 0u == ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TST_TRQ_MSK ))
                                && ( 0u == ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TST_TRU_MSK ))
                                && (( RBA_IODIAGPS_TSTPLS_FNSHD_E == localSignalValues_st.stTestPulseState_en )
                                    || ( RBA_IODIAGPS_TSTPLS_NO_E == localSignalValues_st.stTestPulseState_en )))
                            {
                                /*
                                 * Report SCG error result if:
                                 *     DEM event is configured for this error
                                 * AND DEM report is activated for this error
                                 * AND tested-flag for this error is set
                                 */
                                if (( RBA_IODIAGPS_CONF_NO_DEM_EVENT != dataSrv_st.idxDemEventIdSCG_u16 )
                                    && ( 0u == ( localSignalValues_st.stRtErrDemRprtDeactvn_u8
                                        & RBA_IODIAGPS_ERR_SCG_NO_DEMRPRT ))
                                    && ( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_SCG_MSK )))
                                {
                                    if (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_SCG_MSK ) != 0u )
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREFAILED;
                                    }
                                    else
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREPASSED;
                                    }

                                    Dem_ReportErrorStatus( dataSrv_st.idxDemEventIdSCG_u16, xDemEvent );
                                    localSignalValues_st.cntrRprtScg_u8++;
                                }

                                /*
                                 * Report SCB error result if:
                                 *     DEM event is configured for this error
                                 * AND DEM report is activated for this error
                                 * AND tested-flag for this error is set
                                 */
                                if (( RBA_IODIAGPS_CONF_NO_DEM_EVENT != dataSrv_st.idxDemEventIdSCB_u16 )
                                    && ( 0u == (localSignalValues_st.stRtErrDemRprtDeactvn_u8
                                        & RBA_IODIAGPS_ERR_SCB_NO_DEMRPRT ))
                                    && ( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_SCB_MSK )))
                                {
                                    if (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_SCB_MSK ) != 0u )
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREFAILED;
                                    }
                                    else
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREPASSED;
                                    }

                                    Dem_ReportErrorStatus( dataSrv_st.idxDemEventIdSCB_u16, xDemEvent );
                                    localSignalValues_st.cntrRprtScb_u8++;
                                }

                                /*
                                 * Report OL error result if:
                                 *     DEM event is configured for this error
                                 * AND DEM report is activated for this error
                                 * AND tested-flag for this error is set
                                 */
                                if (( RBA_IODIAGPS_CONF_NO_DEM_EVENT != dataSrv_st.idxDemEventIdOL_u16 )
                                    && ( 0u == (localSignalValues_st.stRtErrDemRprtDeactvn_u8
                                        & RBA_IODIAGPS_ERR_OL_NO_DEMRPRT ))
                                    && ( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_OL_MSK )))
                                {
                                    if (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_OL_MSK ) != 0u )
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREFAILED;
                                    }
                                    else
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREPASSED;
                                    }

                                    Dem_ReportErrorStatus( dataSrv_st.idxDemEventIdOL_u16, xDemEvent );
                                    localSignalValues_st.cntrRprtOl_u8++;
                                }

                                /*
                                 * Report OT error result if:
                                 *     DEM event is configured for this error
                                 * AND DEM report is activated for this error
                                 * AND tested-flag for this error is set
                                 */
                                if (( RBA_IODIAGPS_CONF_NO_DEM_EVENT != dataSrv_st.idxDemEventIdOT_u16 )
                                    && ( 0u == (localSignalValues_st.stRtErrDemRprtDeactvn_u8
                                        & RBA_IODIAGPS_ERR_OT_NO_DEMRPRT ))
                                    && ( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_OT_MSK )))
                                {
                                    if (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_OT_MSK ) != 0u )
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREFAILED;
                                    }
                                    else
                                    {
                                        xDemEvent = DEM_EVENT_STATUS_PREPASSED;
                                    }

                                    Dem_ReportErrorStatus( dataSrv_st.idxDemEventIdOT_u16, xDemEvent );
                                    localSignalValues_st.cntrRprtOt_u8++;
                                }
                            }
                        }

                        /* Calculate next signal state */
                        localSignalValues_st.stMainState_en
                            = rba_IoDiagPs_EvlnNxtSigState( &dataSrv_st,
                                                            xNewGetErrorInfo_u32,
                                                            localSignalValues_st.stMainState_en );

                        /* Testpulse evaluation and request */
                        rba_IoDiagPs_EvlnTstPls( &dataSrv_st,
                                                 &localSignalValues_st,
                                                 xNewGetErrorInfo_u32 );
                    }
                    break;

                    default:
                    {
                        /* fallback; should never be reached */
                        localSignalValues_st.stMainState_en =  RBA_IODIAGPS_SIGSTATE_NOTEST_E;
                    }
                    break;
                    }
                }
                else
                {
                    /* Diagnosis is disabled for this signal - reset signal values */
                    localSignalValues_st.stMainState_en = RBA_IODIAGPS_SIGSTATE_NOTEST_E;
                    localSignalValues_st.stTestPulseState_en = RBA_IODIAGPS_TSTPLS_NO_E;
                    localSignalValues_st.stTimeBtwTstPls_u8 = RBA_IODIAGPS_TSTPLSTMR_NO;
                    localSignalValues_st.cntrTstPlsNotFinished_u8 = 0;

                    /* Reset all Dem event debounce counters */
                    rba_IoDiagPs_RstDemEventDebounceStatus( dataSrv_st.idxDemEventIdSCB_u16 );
                    rba_IoDiagPs_RstDemEventDebounceStatus( dataSrv_st.idxDemEventIdSCG_u16 );
                    rba_IoDiagPs_RstDemEventDebounceStatus( dataSrv_st.idxDemEventIdOL_u16 );
                    rba_IoDiagPs_RstDemEventDebounceStatus( dataSrv_st.idxDemEventIdOT_u16 );
                }

                /******************************************************************************************************
                 * Set lock
                 *****************************************************************************************************/
                SchM_Enter_rba_IoDiagPs_GlobalVariables();

                /* Copy actual values to global ram variable */
                dataSrv_st.xSigVal_pst->cstLstPsInfo_u32 = xNewGetErrorInfo_u32;
                dataSrv_st.xSigVal_pst->stMainState_en = localSignalValues_st.stMainState_en;
                dataSrv_st.xSigVal_pst->stTestPulseState_en = localSignalValues_st.stTestPulseState_en;
                dataSrv_st.xSigVal_pst->stTimeBtwTstPls_u8 = localSignalValues_st.stTimeBtwTstPls_u8;
                dataSrv_st.xSigVal_pst->cntrTstPlsNotFinished_u8 = localSignalValues_st.cntrTstPlsNotFinished_u8;

                /* add local counters to ram variables */
                dataSrv_st.xSigVal_pst->cntrTestImpExed_u16
                    = (uint16)( dataSrv_st.xSigVal_pst->cntrTestImpExed_u16
                               + localSignalValues_st.cntrTestImpExed_u16 );
                dataSrv_st.xSigVal_pst->cntrTestImpRqsted_u16
                    = (uint16)( dataSrv_st.xSigVal_pst->cntrTestImpRqsted_u16
                                + localSignalValues_st.cntrTestImpRqsted_u16 );
                dataSrv_st.xSigVal_pst->cntrRprtScg_u8
                    = (uint8)( dataSrv_st.xSigVal_pst->cntrRprtScg_u8 + localSignalValues_st.cntrRprtScg_u8 );
                dataSrv_st.xSigVal_pst->cntrRprtScb_u8
                    = (uint8)( dataSrv_st.xSigVal_pst->cntrRprtScb_u8 + localSignalValues_st.cntrRprtScb_u8 );
                dataSrv_st.xSigVal_pst->cntrRprtOl_u8
                    = (uint8)( dataSrv_st.xSigVal_pst->cntrRprtOl_u8 + localSignalValues_st.cntrRprtOl_u8 );
                dataSrv_st.xSigVal_pst->cntrRprtOt_u8
                    = (uint8)( dataSrv_st.xSigVal_pst->cntrRprtOt_u8 + localSignalValues_st.cntrRprtOt_u8 );

                /******************************************************************************************************
                 * Release lock
                 *****************************************************************************************************/
                SchM_Exit_rba_IoDiagPs_GlobalVariables();

                xRetVal_u8 = E_OK;
            }
            else
            {
                /*
                 * The driver SW GetErrorInfo function has returned E_NOT_OK - reset the internal buffer to '0'. So
                 * a subsequent call of rba_IoDiagPs_GetErrorInfo will not return any value from a raster where the
                 * driver SW was instable.
                 */

                /******************************************************************************************************
                 * Set lock
                 *****************************************************************************************************/
                SchM_Enter_rba_IoDiagPs_GlobalVariables();

                dataSrv_st.xSigVal_pst->cstLstPsInfo_u32 = 0;

                /******************************************************************************************************
                 * Release lock
                 *****************************************************************************************************/
                SchM_Exit_rba_IoDiagPs_GlobalVariables();
            }
        }
    }

    return xRetVal_u8;
}


/**
 * @brief Evaluate the next state of the signal state machine
 * @param dataSrv_pst pointer to service specific configuration data
 * @param xNewGetErrorInfo_u32 32-bit content of the last read diagnosis register of the chip output
 * @param xCurrentSignalState_en the current state of the signal state machine
 * @return The next state of the signal state machine
 *
 * Evaluate the next state of the signal state machine taking into account the new diagnosis information and the
 * current state. The signal states are collected inside an enum. The value of the state corresponds to the
 * priority listed here: the higher the value the higher the priority.
 *
 * Priority high
 * |
 * |        Permanent fault
 * |        Healing fault
 * |        Preliminary fault
 * |        No Fault
 * +-----------------------
 * Priority low
 *
 */
static FUNC(rba_IoDiagPs_stSigState_ten, RBA_IODIAGPS_CODE) rba_IoDiagPs_EvlnNxtSigState(
    const rba_IoDiagPs_Prv_dataSrv_tst * dataSrv_pst,
    uint32 xNewGetErrorInfo_u32,
    rba_IoDiagPs_stSigState_ten xCurrentSignalState_en )
{
    rba_IoDiagPs_stSigState_ten rsltState_u8 = RBA_IODIAGPS_SIGSTATE_NOTEST_E;
    rba_IoDiagPs_stSigState_ten tmpRslt_u8;
    boolean xEventFailed_b;

    /*
     * In the following code the status of each of the four faults of a signal is checked. Based on the state
     * with the highest priority (see function comment block for list) the respective actions (test pulse request, ...)
     * will be taken for this signal.
     * In case:
     * - New flag not set OR
     * - COM or SPI error OR
     * - Dem report for the signal is deactivated
     * the old state is retained.
     */
    if (( 0u != ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_NEW_MSK ))
        && ( 0u == ( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_COM_ERR_MSK ))
        && ( 0u == ( dataSrv_pst->xSigVal_pst->stRtSigFctChg_u8 & RBA_IODIAGPS_SIG_NO_DEMRPRT )))
    {
        /*
         * Get DemEvent debounce state for SCG error and calculate priority
         * Do this only if:
         * - Dem event is configured AND
         * - Dem report is enabled for SCG fault AND
         * - SCG error is testable
         */
        /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
        if (( dataSrv_pst->idxDemEventIdSCG_u16 != RBA_IODIAGPS_CONF_NO_DEM_EVENT )
            && ( 0u == ( dataSrv_pst->xSigVal_pst->stRtErrDemRprtDeactvn_u8 & RBA_IODIAGPS_ERR_SCG_NO_DEMRPRT ))
            && ( E_OK == Dem_GetEventFailed( dataSrv_pst->idxDemEventIdSCG_u16, &xEventFailed_b ))
            && (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_SCG_MSK ) != 0u ))
        {
            tmpRslt_u8 = rba_IoDiagPs_GetDebounceState(
                xEventFailed_b,
                (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_SCG_MSK ) != 0u ) ? TRUE : FALSE );
            /* is priority of SCG fault higher as actual priority? */
            if ( tmpRslt_u8 > rsltState_u8 )
            {
                /* yes, priority is higher => save it */
                rsltState_u8 = tmpRslt_u8;
            }
        }

        /*
         * Get DemEvent debounce state for SCB error and calculate priority
         * Do this only if:
         * - Dem event is configured AND
         * - Dem report is enabled for SCB fault AND
         * - SCB error is testable
         */
        /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
        if (( dataSrv_pst->idxDemEventIdSCB_u16 != RBA_IODIAGPS_CONF_NO_DEM_EVENT )
            && ( 0u == ( dataSrv_pst->xSigVal_pst->stRtErrDemRprtDeactvn_u8 & RBA_IODIAGPS_ERR_SCB_NO_DEMRPRT ))
            && ( E_OK == Dem_GetEventFailed( dataSrv_pst->idxDemEventIdSCB_u16, &xEventFailed_b ))
            && (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_SCB_MSK ) != 0u ))
        {
            tmpRslt_u8 = rba_IoDiagPs_GetDebounceState(
                xEventFailed_b,
                (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_SCB_MSK ) != 0u ) ? TRUE : FALSE );
            /* is priority of SCB fault higher as actual priority? */
            if ( tmpRslt_u8 > rsltState_u8 )
            {
                /* yes, priority is higher => save it */
                rsltState_u8 = tmpRslt_u8;
            }
        }

        /*
         * Get DemEvent debounce state for OL error and calculate priority
         * Do this only if:
         * - Dem event is configured AND
         * - Dem report is enabled for OL fault AND
         * - OL error is testable
         */
        /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
        if (( dataSrv_pst->idxDemEventIdOL_u16 != RBA_IODIAGPS_CONF_NO_DEM_EVENT )
            && ( 0u == ( dataSrv_pst->xSigVal_pst->stRtErrDemRprtDeactvn_u8 & RBA_IODIAGPS_ERR_OL_NO_DEMRPRT ))
            && ( E_OK == Dem_GetEventFailed( dataSrv_pst->idxDemEventIdOL_u16, &xEventFailed_b ))
            && (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_OL_MSK ) != 0u ))
        {
            tmpRslt_u8 = rba_IoDiagPs_GetDebounceState(
                xEventFailed_b,
                (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_OL_MSK ) != 0u ) ? TRUE : FALSE );
            /* is priority of OL fault higher as actual priority? */
            if ( tmpRslt_u8 > rsltState_u8 )
            {
                /* yes, priority is higher => save it */
                rsltState_u8 = tmpRslt_u8;
            }
        }

        /*
         * Get DemEvent debounce state for OT error and calculate priority
         * Do this only if:
         * - Dem event is configured AND
         * - Dem report is enabled for OT fault AND
         * - OT error is testable
         */
        /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
        if (( dataSrv_pst->idxDemEventIdOT_u16 != RBA_IODIAGPS_CONF_NO_DEM_EVENT )
            && ( 0u == ( dataSrv_pst->xSigVal_pst->stRtErrDemRprtDeactvn_u8 & RBA_IODIAGPS_ERR_OT_NO_DEMRPRT ))
            && ( E_OK == Dem_GetEventFailed( dataSrv_pst->idxDemEventIdOT_u16, &xEventFailed_b ))
            && (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TF_OT_MSK ) != 0u ))
        {
            tmpRslt_u8 = rba_IoDiagPs_GetDebounceState(
                xEventFailed_b,
                (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_ERR_OT_MSK ) != 0u ) ? TRUE : FALSE );
            /* is priority of OT fault higher as actual priority? */
            if ( tmpRslt_u8 > rsltState_u8 )
            {
                /* yes, priority is higher => save it */
                rsltState_u8 = tmpRslt_u8;
            }
        }
    }

    /* check if state is valid - if not return original state */
    if ( RBA_IODIAGPS_SIGSTATE_NOTEST_E == rsltState_u8 )
    {
        rsltState_u8 = xCurrentSignalState_en;
    }

    return rsltState_u8;
}


/**
 * @brief Maintain the next state of the testpulse state machine and determine the time between testpulses
 * @param dataSrv_pst pointer to service specific configuration data
 * @param dataLocal_pst pointer to working data of this signal
 * @param xNewGetErrorInfo_u32 32-bit content of the last read diagnosis register of the chip output
 *
 * Determine the new time between testpulses and set a new state for the testpulse state machine.
 */
static FUNC(void, RBA_IODIAGPS_CODE) rba_IoDiagPs_EvlnTstPls(
    const rba_IoDiagPs_Prv_dataSrv_tst * dataSrv_pst,
    rba_IoDiagPs_SigVal_tst * dataLocal_pst,
    uint32 xNewGetErrorInfo_u32 )
{
    /* check test pulse configuration */
    if (( dataSrv_pst->stCfgStFlgs_u8 & RBA_IODIAGPS_CONF_SIG_NO_TSTPLS ) == 0u )
    {
        /* test pulses are enabled via configuration */
        /* First check if testpulses are enabled for the signal */
        if (( dataLocal_pst->stRtSigFctChg_u8 & RBA_IODIAGPS_SIG_NO_TSTPLS ) != 0u )
        {
            /* Testpulses for this signal are disabled */
            /* Reset time between testpulses */
            dataLocal_pst->stTimeBtwTstPls_u8 = RBA_IODIAGPS_TSTPLSTMR_NO;
        }
        else
        {
            /* determine time btw testpulses */
            if ( dataLocal_pst->stMainState_en > RBA_IODIAGPS_SIGSTATE_NOFAULT_E )
            {
                /* we have a fault - request testpulses */
                dataLocal_pst->stTimeBtwTstPls_u8 = RBA_IODIAGPS_TSTPLSTMR_EVRYRSTER;
            }
            else
            {
                /* no fault - no testpulses */
                dataLocal_pst->stTimeBtwTstPls_u8 = RBA_IODIAGPS_TSTPLSTMR_NO;
            }
        }

        /* maintain testpulse state machine */
        switch ( dataLocal_pst->stTestPulseState_en )
        {
        case RBA_IODIAGPS_TSTPLS_NO_E:
            /* Reset variable to count raster a test pulse was not finished */
            dataLocal_pst->cntrTstPlsNotFinished_u8 = 0;

            /* check if it is time to request a testpulse */
            rba_IoDiagPs_CheckRequestTestpulse( dataSrv_pst, dataLocal_pst );
            break;
        case RBA_IODIAGPS_TSTPLS_RQSTD_E:
            if (( xNewGetErrorInfo_u32 & RBA_IODIAGPS_RB_TST_TRU_MSK ) != 0u )
            {
                /* Testpulse running flag set - change into running state */
                dataLocal_pst->cntrTstPlsNotFinished_u8++;
                dataLocal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_RUN_E;
            }
            else if ( dataLocal_pst->cntrTstPlsNotFinished_u8 >= RBA_IODIAGPS_TSTPLS_RETRGRED_MAX )
            {
                /*
                 * request testpulse again because:
                 *    last testpulse was not finished after RBA_IODIAGPS_TSTPLS_RETRGRED_MAX of rasters
                 */
                dataLocal_pst->cntrTstPlsNotFinished_u8 = 0;

                /* request test pulse */
                (void)dataSrv_pst->xTstImp_pfct( dataSrv_pst->idIoExtSig_u16 );
                dataLocal_pst->cntrTestImpRqsted_u16++;

                /* set state to retriggered */
                dataLocal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_RETRGRD_E;
            }
            else
            {
                /* stay in this state and increment raster counter testpulse not finished */
                dataLocal_pst->cntrTstPlsNotFinished_u8++;
            }
            break;
        case RBA_IODIAGPS_TSTPLS_RUN_E:
            if ( dataLocal_pst->cntrTstPlsNotFinished_u8 >= RBA_IODIAGPS_TSTPLS_RETRGRED_MAX )
            {
                /*
                 * request testpulse again because:
                 *    last testpulse was not finished after RBA_IODIAGPS_TSTPLS_RETRGRED_MAX of rasters
                 */
                dataLocal_pst->cntrTstPlsNotFinished_u8 = 0;

                /* request test pulse */
                (void)dataSrv_pst->xTstImp_pfct( dataSrv_pst->idIoExtSig_u16 );
                dataLocal_pst->cntrTestImpRqsted_u16++;

                /* set state to retriggered */
                dataLocal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_RETRGRD_E;
            }
            else
            {
                /* stay in this state and increment raster counter testpulse not finished */
                dataLocal_pst->cntrTstPlsNotFinished_u8++;
            }
            break;
        case RBA_IODIAGPS_TSTPLS_FNSHD_E:
            dataLocal_pst->cntrTstPlsNotFinished_u8 = 0;

            /* check if it is time to request a testpulse */
            rba_IoDiagPs_CheckRequestTestpulse( dataSrv_pst, dataLocal_pst );
            break;
        case RBA_IODIAGPS_TSTPLS_RETRGRD_E:
            if ( dataLocal_pst->cntrTstPlsNotFinished_u8 >= RBA_IODIAGPS_TSTPLS_RETRGRED_MAX )
            {
                /*
                 * request testpulse again because:
                 *    last testpulse was not finished after RBA_IODIAGPS_TSTPLS_RETRGRED_MAX of rasters
                 */
                dataLocal_pst->cntrTstPlsNotFinished_u8 = 0;

                /* request test pulse */
                (void)dataSrv_pst->xTstImp_pfct( dataSrv_pst->idIoExtSig_u16 );
                dataLocal_pst->cntrTestImpRqsted_u16++;
            }
            else
            {
                /* stay in this state and increment raster counter testpulse not finished */
                dataLocal_pst->cntrTstPlsNotFinished_u8++;
            }
            break;
        default:
            /* fallback; should never be reached */
            break;
        }
    }
    else
    {
        /* test pulses are disabled via configuration - reset test pulse timer and state machine */
        dataLocal_pst->stTimeBtwTstPls_u8 = RBA_IODIAGPS_TSTPLSTMR_NO;
        dataLocal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_NO_E;
    }
}
#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H

/**
 * @brief Calculate the debouncing state of an error
 * @param xEventFailed_b last DEM event status TRUE=>PASSED, FALSE=>FAILED of a fault
 * @param xNewError_b actual error status TRUE=>error persists, FALSE=>no error
 * @return new debounce state
 *
 * Determine the debouncing state: no error, debouncing, healing, permanent
 *
 * ============     ==============    ================
 * Event Status     New Error Info    Debouncing State
 * ============     ==============    ================
 * Passed (0)       0                 no fault
 * Passed (0)       1                 debouncing
 * Failed (1)       0                 healing
 * Failed (1)       1                 permanent fault
 * ============     ==============    ================
 */
LOCAL_INLINE rba_IoDiagPs_stSigState_ten rba_IoDiagPs_GetDebounceState( boolean xEventFailed_b,
                                                                        boolean xNewError_b )
{
    rba_IoDiagPs_stSigState_ten rsltState_u8;

    /* check for permanent fault */
    if ( FALSE == xEventFailed_b )
    {
        /* event status is PASSED - check error */
        if ( xNewError_b )
        {
            /* last report was error => preliminary fault */
            rsltState_u8 = RBA_IODIAGPS_SIGSTATE_PREFAULT_E;
        }
        else
        {
            /* last report was NO error => no fault */
            rsltState_u8 = RBA_IODIAGPS_SIGSTATE_NOFAULT_E;
        }
    }
    else
    {
        /* event status is FAILED - check error */
        if ( xNewError_b )
        {
            /* last report was error => permanent fault */
            rsltState_u8 = RBA_IODIAGPS_SIGSTATE_FAULT_E;
        }
        else
        {
            /* last report was NO error => healing fault */
            rsltState_u8 = RBA_IODIAGPS_SIGSTATE_HEALFAULT_E;
        }
    }

    return rsltState_u8;
}

/**
 * @brief Request a testpulse
 * @param dataSrv_pst pointer to service specific configuration data
 * @param dataLocal_pst pointer to working data of this signal
 *
 * Request a testpulse depending on time between testpulses; then call the HWE testpulse request function
 * of the driver.
 */
LOCAL_INLINE void rba_IoDiagPs_CheckRequestTestpulse(
    const rba_IoDiagPs_Prv_dataSrv_tst * dataSrv_pst,
    rba_IoDiagPs_SigVal_tst * dataLocal_pst )
{
    /* check if it is time to request a testpulse */
    if ( dataLocal_pst->stTimeBtwTstPls_u8 != RBA_IODIAGPS_TSTPLSTMR_NO )
    {
        /* request testpulse */
        (void)dataSrv_pst->xTstImp_pfct( dataSrv_pst->idIoExtSig_u16 );

        /* set state to requested */
        dataLocal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_RQSTD_E;
        dataLocal_pst->cntrTestImpRqsted_u16++;
    }
    else
    {
        /* no testpulse required - reset state */
        dataLocal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_NO_E;
    }
}

/**
 * @brief Reset Dem event debounce status
 * @param demEventId_u16 Id of the Dem event
 *
 * Reset the debounce status of the Dem event. Since there is no BSW DEM API to reset the debounce status
 * of a Dem event the following procedure is performed for all configured Dem events:
 * - get Dem event failed status
 * - if status is TRUE (=failed) make a Dem report FAILED
 * - if status is FALSE (=passed) make a Dem report PASSED
 */
LOCAL_INLINE void rba_IoDiagPs_RstDemEventDebounceStatus( Dem_EventIdType demEventId_u16 )
{
    boolean xEventFailed_b;
    Std_ReturnType xRet_u8 = Dem_GetEventFailed( demEventId_u16, &xEventFailed_b );

    if (( demEventId_u16 != RBA_IODIAGPS_CONF_NO_DEM_EVENT )
        && ( E_OK == xRet_u8 ))
    {
        if ( xEventFailed_b )
        {
            /* Dem event is failed - report failed */
            Dem_ReportErrorStatus( demEventId_u16, DEM_EVENT_STATUS_FAILED );
        }
        else
        {
            /* Dem event is passed - report passed */
            Dem_ReportErrorStatus( demEventId_u16, DEM_EVENT_STATUS_PASSED );
        }
    }
}

#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
