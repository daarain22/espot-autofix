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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPwr_Prv.h"
#include "rba_IoDiagPwr_Cfg_SchM.h"

/*
 **********************************************************************************************************************
 * Function prototyes
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
static FUNC(rba_IoDiagPwr_stSigState_ten, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_Prv_EvlnNxtSigState(
    P2CONST( rba_IoDiagPwr_SigCfgMrly_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) pConfigData_pcst,
    uint32 xNewGetErrorInfo_u32,
    rba_IoDiagPwr_stSigState_ten xCurrentSignalState_u8 );

static FUNC(void, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_Prv_EvlnTstPls(
    P2VAR( rba_IoDiagPwr_SigValMrly_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) pSignalValues_pst,
    uint32 xNewGetErrorInfo_u32 );
#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
/**
 * @brief Diagnosis execution
 * @param idSignal_u16 number of signal
 * @param pLstPwrInfo_u32 pointer to user defiend buffer to store read diagnosis info from output signal of chip.
 * @return E_OK if diagnosis could be performed; E_NOT_OK otherwise
 *
 * This is the function which performs the diagnosis for Mrly signals. It checks for SCG, SCB and OL errors.
 * Furthermore it is cabable of reporting those errors to the DEM (diagnostic event manager).
 */
FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_Prv_ExeElecDiagMrly(
    uint16 idSignal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) pLstPwrInfo_cpu32
    )
{
    const rba_IoDiagPwr_SigCfgMrly_tst * pConfigData_cpst;
    rba_IoDiagPwr_SigValMrly_tst * pSignalValues_pst;
    rba_IoDiagPwr_SigValMrly_tst localSignalValues_st = {
        0, 0, 0, 0, 0, 0, 0, 0, RBA_IODIAGPWR_SIGSTATE_NOTEST_E, RBA_IODIAGPWR_TSTPLS_NO_E };
    uint32 localGetErrorInfo_u32 = 0;
    Std_ReturnType xRetVal_u8 = E_OK;

    /* Init local vars */
    pConfigData_cpst = &( rba_IoDiagPwr_DiagSignalConfigMrly_cast[
                              rba_IoDiagPwr_Prv_PbConfig_pcst->mrlySignalConfig_cpcau16[ idSignal_u16 ]]);
    pSignalValues_pst = &(rba_IoDiagPwr_MrlyDiagSignal_ast[
                              rba_IoDiagPwr_Prv_PbConfig_pcst->mrlySignalConfig_cpcau16[ idSignal_u16 ]]);

    /*
     * Get error info from device and check for COM errors
     * Only when device driver returns E_OK and there is no COM error commence with diagnosis
     */
    if (( E_OK == pConfigData_cpst->adrDevIf_cpcst->GetDiagInfo_cpfct( pConfigData_cpst->idIoExtSig_cu16,
                                       &localSignalValues_st.cstLstPwrInfo_u32 ))
        && ( 0u == ( localSignalValues_st.cstLstPwrInfo_u32 & RBA_IODIAGPWR_RB_COM_MSK )))
    {
        /**********************************************************************************************************
         * Set lock
         *********************************************************************************************************/
        SchM_Enter_rba_IoDiagPwr_GlobalVariables();

        /* Copy actual values to local variables */
        localSignalValues_st.cstSumPwrInfo_u32 = pSignalValues_pst->cstSumPwrInfo_u32;
        localSignalValues_st.stMainState_u8 = pSignalValues_pst->stMainState_u8;
        localSignalValues_st.stTstPlsState_u8 = pSignalValues_pst->stTstPlsState_u8;
        localSignalValues_st.cntrTstPlsNotFinished_u8 = pSignalValues_pst->cntrTstPlsNotFinished_u8;

        /**********************************************************************************************************
         * Release lock
         *********************************************************************************************************/
        SchM_Exit_rba_IoDiagPwr_GlobalVariables();

        /* store new diagnosis info into local get error info which will be returned to the caller later */
        localGetErrorInfo_u32 = localSignalValues_st.cstLstPwrInfo_u32;

        /* Check for received test pulse finished flag */
        if ( 0u != ( localGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TST_FIN_MSK ))
        {
            /*
             * test pulse finished flag is set
             * - increment counter for executed test pulses
             * - set test pulse engine into FINISHED state
             */
            localSignalValues_st.cntrTstPlsExed_u16++;
            localSignalValues_st.stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_FNSHD_E;
        }

        /* Maintain signal state machine */
        switch ( localSignalValues_st.stMainState_u8 )
        {
            case RBA_IODIAGPWR_SIGSTATE_NOTEST_E:
            {
                /* The first error information from HWE will not be used, as it stores
                 * error information from the time diagnosis was disabled. From this time
                 * no information has to be used. The maximum time is two raster wherein
                 * invalid diagnosis information may exist.
                 */
                localSignalValues_st.stMainState_u8 = RBA_IODIAGPWR_SIGSTATE_WAITSTATE_E;
            }
            break;

            case RBA_IODIAGPWR_SIGSTATE_WAITSTATE_E:
            {
                localSignalValues_st.stMainState_u8
                    = rba_IoDiagPwr_Prv_EvlnNxtSigState( pConfigData_cpst,
                                                         localGetErrorInfo_u32,
                                                         localSignalValues_st.stMainState_u8 );
            }
            break;

            case RBA_IODIAGPWR_SIGSTATE_PREFAULT_E:
            case RBA_IODIAGPWR_SIGSTATE_FAULT_E:
            case RBA_IODIAGPWR_SIGSTATE_HEALFAULT_E:
            case RBA_IODIAGPWR_SIGSTATE_NOFAULT_E:
            {
                /* It is only possible to send report to DEM if no testpulse is running/requested */
                if (( RBA_IODIAGPWR_TSTPLS_FNSHD_E == localSignalValues_st.stTstPlsState_u8 )
                    || ( RBA_IODIAGPWR_TSTPLS_NO_E == localSignalValues_st.stTstPlsState_u8 ))
                {
                    /* store the sent diag info in the return value to the caller */
                    localGetErrorInfo_u32 |= localSignalValues_st.cstSumPwrInfo_u32;

                    /* no test pulse is running/requested - reset stored value */
                    localSignalValues_st.cstSumPwrInfo_u32 = 0;

                    /* report SCG error bit status */
                    (void)rba_IoDiagPwr_Prv_DemReport( localGetErrorInfo_u32,
                                                       RBA_IODIAGPWR_RB_TF_SCG_MSK,
                                                       RBA_IODIAGPWR_RB_ERR_SCG_MSK,
                                                       pConfigData_cpst->idxDemEventIdSCG_cu16,
                                                       &localSignalValues_st.cntrRprtScg_u8 );

                    /* report SCB error bit status */
                    (void)rba_IoDiagPwr_Prv_DemReport( localGetErrorInfo_u32,
                                                       RBA_IODIAGPWR_RB_TF_SCB_MSK,
                                                       RBA_IODIAGPWR_RB_ERR_SCB_MSK,
                                                       pConfigData_cpst->idxDemEventIdSCB_cu16,
                                                       &localSignalValues_st.cntrRprtScb_u8 );

                    /* report OL error bit status */
                    (void)rba_IoDiagPwr_Prv_DemReport( localGetErrorInfo_u32,
                                                       RBA_IODIAGPWR_RB_TF_OL_MSK,
                                                       RBA_IODIAGPWR_RB_ERR_OL_MSK,
                                                       pConfigData_cpst->idxDemEventIdOL_cu16,
                                                       &localSignalValues_st.cntrRprtOl_u8 );
                }
                else
                {
                    /*
                     * test pulse is requested or still running
                     * - OR this diag error info (only errors and tested flags) to previous one
                     */
                    localSignalValues_st.cstSumPwrInfo_u32
                        |= ( RBA_IODIAGPWR_ERRINF_MRLY & localGetErrorInfo_u32 );

                    /* store the summarized diag info in the return value to the caller */
                    localGetErrorInfo_u32 |= localSignalValues_st.cstSumPwrInfo_u32;
                }

                /* Calculate next signal state */
                localSignalValues_st.stMainState_u8
                    = rba_IoDiagPwr_Prv_EvlnNxtSigState( pConfigData_cpst,
                                                         localGetErrorInfo_u32,
                                                         localSignalValues_st.stMainState_u8 );

                /* Testpulse evaluation and request */
                rba_IoDiagPwr_Prv_EvlnTstPls( &localSignalValues_st,
                                              localGetErrorInfo_u32 );
            }
            break;

            default:
            {
                /* fallback; should never be reached */
                localSignalValues_st.stMainState_u8 =  RBA_IODIAGPWR_SIGSTATE_NOTEST_E;
            }
            break;
        }

        /**********************************************************************************************************
         * Set lock
         *********************************************************************************************************/
        SchM_Enter_rba_IoDiagPwr_GlobalVariables();

        /* Copy actual values to global ram variable */
        pSignalValues_pst->cstSumPwrInfo_u32 = localSignalValues_st.cstSumPwrInfo_u32;
        pSignalValues_pst->cstLstPwrInfo_u32 = localSignalValues_st.cstLstPwrInfo_u32;
        pSignalValues_pst->stMainState_u8 = localSignalValues_st.stMainState_u8;
        pSignalValues_pst->stTstPlsState_u8 = localSignalValues_st.stTstPlsState_u8;
        pSignalValues_pst->cntrTstPlsNotFinished_u8 = localSignalValues_st.cntrTstPlsNotFinished_u8;
        pSignalValues_pst->cntrTstPlsExed_u16
            = (uint16)( pSignalValues_pst->cntrTstPlsExed_u16 + localSignalValues_st.cntrTstPlsExed_u16 );
        pSignalValues_pst->cntrRprtScg_u8
            = (uint8)( pSignalValues_pst->cntrRprtScg_u8 + localSignalValues_st.cntrRprtScg_u8 );
        pSignalValues_pst->cntrRprtScb_u8
            = (uint8)( pSignalValues_pst->cntrRprtScb_u8 + localSignalValues_st.cntrRprtScb_u8 );
        pSignalValues_pst->cntrRprtOl_u8
            = (uint8)( pSignalValues_pst->cntrRprtOl_u8 + localSignalValues_st.cntrRprtOl_u8 );

        /**********************************************************************************************************
         * Release lock
         *********************************************************************************************************/
        SchM_Exit_rba_IoDiagPwr_GlobalVariables();
    }
    else
    {
        /* diagnosis could not be performed */
        xRetVal_u8 = E_NOT_OK;
    }

    /* store error info in return value to the caller */
    *pLstPwrInfo_cpu32 = localGetErrorInfo_u32;

    return xRetVal_u8;
}


/**
 * @brief Evaluate the next state of the signal state machine
 * @param pConfigData_pcst pointer to postbuild data
 * @param xNewGetErrorInfo_u32 32-bit content of the last read diagnosis register of the chip output
 * @param xCurrentSignalState_u8 the current state of the signal state machine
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
 */
static FUNC(rba_IoDiagPwr_stSigState_ten, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_Prv_EvlnNxtSigState(
    P2CONST( rba_IoDiagPwr_SigCfgMrly_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) pConfigData_pcst,
    uint32 xNewGetErrorInfo_u32,
    rba_IoDiagPwr_stSigState_ten xCurrentSignalState_u8
    )
{
    rba_IoDiagPwr_stSigState_ten rsltState_qu8 = RBA_IODIAGPWR_SIGSTATE_NOTEST_E;
    rba_IoDiagPwr_stSigState_ten tmpRslt_qu8;
    boolean xEventFailed_b;

    /*
     * In the following code the status of each signal is checked. Based on the state with the highest
     * priority (see function comment block for list) the respective actions (test pulse request, ...)
     * will be taken for this signal.
     */

    /* Get DemEvent SCG */
    /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
    if (( pConfigData_pcst->idxDemEventIdSCG_cu16 != RBA_IODIAGPWR_CONF_NO_DEM_EVENT )
        && ( E_OK == Dem_GetEventFailed( pConfigData_pcst->idxDemEventIdSCG_cu16, &xEventFailed_b ))
        && (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TF_SCG_MSK ) != 0u ))
    {
        tmpRslt_qu8 = rba_IoDiagPwr_GetDebounceState(
            xEventFailed_b,
            ((boolean)(( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_ERR_SCG_MSK ) != 0u ) ? TRUE : FALSE ));
        /* is priority of SCG fault higher as actual priority? */
        if ( tmpRslt_qu8 > rsltState_qu8 )
        {
            /* yes, priority is higher => save it */
            rsltState_qu8 = tmpRslt_qu8;
        }
    }

    /* Get DemEvent SCB */
    /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
    if (( pConfigData_pcst->idxDemEventIdSCB_cu16 != RBA_IODIAGPWR_CONF_NO_DEM_EVENT )
        && ( E_OK == Dem_GetEventFailed( pConfigData_pcst->idxDemEventIdSCB_cu16, &xEventFailed_b ))
        && (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TF_SCB_MSK ) != 0u ))
    {
        tmpRslt_qu8 = rba_IoDiagPwr_GetDebounceState(
            xEventFailed_b,
            ((boolean)(( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_ERR_SCB_MSK ) != 0u ) ? TRUE : FALSE ));
        /* is priority of SCB fault higher as actual priority? */
        if ( tmpRslt_qu8 > rsltState_qu8 )
        {
            /* yes, priority is higher => save it */
            rsltState_qu8 = tmpRslt_qu8;
        }
    }

    /* Get DemEvent OL */
    /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
    if (( pConfigData_pcst->idxDemEventIdOL_cu16 != RBA_IODIAGPWR_CONF_NO_DEM_EVENT )
        && ( E_OK == Dem_GetEventFailed( pConfigData_pcst->idxDemEventIdOL_cu16, &xEventFailed_b ))
        && (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TF_OL_MSK ) != 0u ))
    {
        tmpRslt_qu8 = rba_IoDiagPwr_GetDebounceState(
            xEventFailed_b,
            ((boolean)(( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_ERR_OL_MSK ) != 0u ) ? TRUE : FALSE ));
        /* is priority of OL fault higher as actual priority? */
        if ( tmpRslt_qu8 > rsltState_qu8 )
        {
            /* yes, priority is higher => save it */
            rsltState_qu8 = tmpRslt_qu8;
        }
    }

    /* check if state is valid - if not return original state */
    if ( RBA_IODIAGPWR_SIGSTATE_NOTEST_E == rsltState_qu8 )
    {
        rsltState_qu8 = xCurrentSignalState_u8;
    }

    return rsltState_qu8;
}


/**
 * @brief Maintain the next state of the testpulse state machine and determine the time between testpulses
 * @param pSignalValues_pst pointer to working data of this signal
 * @param xNewGetErrorInfo_u32 32-bit content of the last read diagnosis register of the chip output
 *
 * Determine the new time between testpulses and set a new state for the testpulse state machine.
 */
static FUNC(void, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_Prv_EvlnTstPls(
    P2VAR( rba_IoDiagPwr_SigValMrly_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) pSignalValues_pst,
    uint32 xNewGetErrorInfo_u32
    )
{
    /* maintain testpulse state machine */
    switch ( pSignalValues_pst->stTstPlsState_u8 )
    {
        case RBA_IODIAGPWR_TSTPLS_NO_E:
            /* Reset variable to count raster a test pulse was not finished */
            pSignalValues_pst->cntrTstPlsNotFinished_u8 = 0;
            break;

        case RBA_IODIAGPWR_TSTPLS_RQSTD_E:
            if (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TST_TRU_MSK ) != 0u )
            {
                /* Testpulse running flag set - change into running state */
                pSignalValues_pst->cntrTstPlsNotFinished_u8++;
                pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_RUN_E;
            }
            else if ( pSignalValues_pst->cntrTstPlsNotFinished_u8 >= RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX )
            {
                /*
                 * Last testpulse was not finished after RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX of rasters
                 * Go into TIMEOUT state to indicate a possible error
                 */
                pSignalValues_pst->cntrTstPlsNotFinished_u8 = 0;

                /* Do a DET message and set state to TIMEOUT */
                RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS, RBA_IODIAGPWR_E_TSTPLS_TIMEOUT )
                pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_TIMEOUT_E;
            }
            else
            {
                /* stay in this state and increment raster counter testpulse not finished */
                pSignalValues_pst->cntrTstPlsNotFinished_u8++;
            }
            break;

        case RBA_IODIAGPWR_TSTPLS_RUN_E:
            if ( pSignalValues_pst->cntrTstPlsNotFinished_u8 >= RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX )
            {
                /*
                 * Last testpulse was not finished after RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX of rasters
                 * Go into TIMEOUT state to indicate a possible error
                 */
                pSignalValues_pst->cntrTstPlsNotFinished_u8 = 0;

                /* Do a DET message and set state to TIMEOUT */
                RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS, RBA_IODIAGPWR_E_TSTPLS_TIMEOUT )
                pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_TIMEOUT_E;
            }
            else
            {
                /* stay in this state and increment raster counter testpulse not finished */
                pSignalValues_pst->cntrTstPlsNotFinished_u8++;
            }
            break;

        case RBA_IODIAGPWR_TSTPLS_TIMEOUT_E:
            if ( pSignalValues_pst->cntrTstPlsNotFinished_u8 >= RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX )
            {
                /*
                 * Last testpulse was not finished after RBA_IODIAGPWR_TSTPLS_TIMEOUT_MAX of rasters
                 * Stay in TIMEOUT state to indicate a possible error
                 */
                pSignalValues_pst->cntrTstPlsNotFinished_u8 = 0;

                /* Do a DET message and stay in this state */
                RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS, RBA_IODIAGPWR_E_TSTPLS_TIMEOUT )
            }
            else
            {
                /* stay in this state and increment raster counter testpulse not finished */
                pSignalValues_pst->cntrTstPlsNotFinished_u8++;
            }
            break;

        case RBA_IODIAGPWR_TSTPLS_FNSHD_E:
            /* old test pulse is finished */
            pSignalValues_pst->cntrTstPlsNotFinished_u8 = 0;
            if (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TST_TRQ_MSK ) != 0u )
            {
                /* new test pulse has been requested - change into requested state */
                pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_RQSTD_E;
            }
            else if (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TST_TRU_MSK ) != 0u )
            {
                /* new Testpulse is running - change into running state */
                pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_RUN_E;
            }
           else
            {
                /* no new test pulse requested nor running - go into idle state */
                pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_NO_E;
            }
            break;

        default:
            /* fallback; should never be reached */
            break;
    }
}
#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */


/*
*! @}
*/
