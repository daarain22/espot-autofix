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

#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
/*
 **********************************************************************************************************************
 * Function prototyes
 **********************************************************************************************************************
*/
static FUNC(rba_IoDiagPwr_stSigState_ten, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_Prv_EvlnNxtSigState(
    P2CONST( rba_IoDiagPwr_SigCfgVltSply_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) pConfigData_pcst,
    uint32 xNewGetErrorInfo_u32,
    rba_IoDiagPwr_stSigState_ten xCurrentSignalState_u8 );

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
 * @param idSignal_u16 number of VltSply signal
 * @param pLstPwrInfo_cpu32 pointer to user defiend buffer to store read diagnosis info from chip output signal
 * @return E_OK if diagnosis could be performed; E_NOT_OK otherwise
 *
 * This is the function which performs the diagnosis for VltSply signals. It checks for SCG, OV, UV and OT errors.
 * Furthermore it is cabable of reporting those errors to the DEM (diagnostic event manager).
 */
FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_Prv_ExeElecDiagVltSply(
    uint16 idSignal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) pLstPwrInfo_cpu32
    )
{
    uint32 xNewGetErrorInfo_u32;
    Dem_EventStatusType xDemEventSCG_st;
    Dem_EventStatusType xDemEventOV_st;
    Dem_EventStatusType xDemEventUV_st;
    const rba_IoDiagPwr_SigCfgVltSply_tst * pConfigData_cpst;
    rba_IoDiagPwr_SigValVltSply_tst * pSignalValues_pst;
    rba_IoDiagPwr_SigValVltSply_tst localSignalValues_st = { 0, 0, 0, 0, 0, 0, RBA_IODIAGPWR_SIGSTATE_NOTEST_E };
    Std_ReturnType xRetVal_u8 = E_OK;

    /* Init local vars */
    pConfigData_cpst = &( rba_IoDiagPwr_DiagSignalConfigVltSply_cast[
                              rba_IoDiagPwr_Prv_PbConfig_pcst->vltSplySignalConfig_cpcau16[ idSignal_u16 ]]);
    pSignalValues_pst = &(rba_IoDiagPwr_VltSplyDiagSignal_ast[
                              rba_IoDiagPwr_Prv_PbConfig_pcst->vltSplySignalConfig_cpcau16[ idSignal_u16 ]]);

    /*
     * Get error info from device and check for COM errors
     * Only when device driver returns E_OK and there is no COM error commence with diagnosis
     */
    if (( E_OK == pConfigData_cpst->adrDevIf_cpcst->GetDiagInfo_cpfct( pConfigData_cpst->idIoExtSig_cu16,
                                       &xNewGetErrorInfo_u32 ))
        && ( 0u == ( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_COM_MSK )))
    {
        /* Copy actual values to local variable */
        localSignalValues_st.stMainState_u8 = pSignalValues_pst->stMainState_u8;

        /* store new diagnosis info into local get error info which will be returned to the caller later */
        localSignalValues_st.cstLstPwrInfo_u32 = xNewGetErrorInfo_u32;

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
                                                         localSignalValues_st.cstLstPwrInfo_u32,
                                                         localSignalValues_st.stMainState_u8 );
            }
            break;

            case RBA_IODIAGPWR_SIGSTATE_PREFAULT_E:
            case RBA_IODIAGPWR_SIGSTATE_FAULT_E:
            case RBA_IODIAGPWR_SIGSTATE_HEALFAULT_E:
            case RBA_IODIAGPWR_SIGSTATE_NOFAULT_E:
            {
                /* report SCG error bit status */
                xDemEventSCG_st = rba_IoDiagPwr_Prv_DemReport( localSignalValues_st.cstLstPwrInfo_u32,
                                                               RBA_IODIAGPWR_RB_TF_SCG_MSK,
                                                               RBA_IODIAGPWR_RB_ERR_SCG_MSK,
                                                               pConfigData_cpst->idxDemEventIdSCG_cu16,
                                                               &localSignalValues_st.cntrRprtScg_u8 );

                /* report UV error bit status */
                xDemEventUV_st = rba_IoDiagPwr_Prv_DemReport( localSignalValues_st.cstLstPwrInfo_u32,
                                                              RBA_IODIAGPWR_RB_TF_UV_MSK,
                                                              RBA_IODIAGPWR_RB_ERR_UV_MSK,
                                                              pConfigData_cpst->idxDemEventIdUV_cu16,
                                                              &localSignalValues_st.cntrRprtUv_u8 );

                /* report OV error bit status */
                xDemEventOV_st = rba_IoDiagPwr_Prv_DemReport( localSignalValues_st.cstLstPwrInfo_u32,
                                                              RBA_IODIAGPWR_RB_TF_OV_MSK,
                                                              RBA_IODIAGPWR_RB_ERR_OV_MSK,
                                                              pConfigData_cpst->idxDemEventIdOV_cu16,
                                                              &localSignalValues_st.cntrRprtOv_u8 );

                /* report OT error bit status - not relevant for CollErr => discard return value */
                ( void )rba_IoDiagPwr_Prv_DemReport( localSignalValues_st.cstLstPwrInfo_u32,
                                                     RBA_IODIAGPWR_RB_TF_OT_MSK,
                                                     RBA_IODIAGPWR_RB_ERR_OT_MSK,
                                                     pConfigData_cpst->idxDemEventIdOT_cu16,
                                                     &localSignalValues_st.cntrRprtOt_u8 );

                /* report summary alarm */
                if (( xDemEventOV_st == DEM_EVENT_STATUS_PREFAILED )
                    || ( xDemEventSCG_st == DEM_EVENT_STATUS_PREFAILED )
                    || ( xDemEventUV_st == DEM_EVENT_STATUS_PREFAILED ))
                {
                    /* either SCG, UV, OV has been reported as PREFAILED */
                    if ( RBA_IODIAGPWR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdCollErr_cu16 )
                    {
                        Dem_ReportErrorStatus( pConfigData_cpst->idxDemEventIdCollErr_cu16,
                                               DEM_EVENT_STATUS_PREFAILED );
                        localSignalValues_st.cntrRprtCollErr_u8++;
                    }
                }
                else if (( xDemEventOV_st == DEM_EVENT_STATUS_PREPASSED )
                    || ( xDemEventSCG_st == DEM_EVENT_STATUS_PREPASSED )
                    || ( xDemEventUV_st == DEM_EVENT_STATUS_PREPASSED ))
                {
                    /* no PREFAILED but either of SCG, UV, OV has been reported as PREPASSED */
                    if ( RBA_IODIAGPWR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdCollErr_cu16 )
                    {
                        Dem_ReportErrorStatus( pConfigData_cpst->idxDemEventIdCollErr_cu16,
                                               DEM_EVENT_STATUS_PREPASSED );
                        localSignalValues_st.cntrRprtCollErr_u8++;
                    }
                }
                else
                {
                    /* avoid MISRA warning */
                    /* neiter of SCG, UV, OV has been reported => skip report summary alarm */
                }

                /* Calculate next signal state */
                localSignalValues_st.stMainState_u8
                    = rba_IoDiagPwr_Prv_EvlnNxtSigState( pConfigData_cpst,
                                                         localSignalValues_st.cstLstPwrInfo_u32,
                                                         localSignalValues_st.stMainState_u8 );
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
        pSignalValues_pst->cstLstPwrInfo_u32 = localSignalValues_st.cstLstPwrInfo_u32;
        pSignalValues_pst->stMainState_u8 = localSignalValues_st.stMainState_u8;
        pSignalValues_pst->cntrRprtScg_u8
            = (uint8)( pSignalValues_pst->cntrRprtScg_u8 + localSignalValues_st.cntrRprtScg_u8 );
        pSignalValues_pst->cntrRprtOv_u8
            = (uint8)( pSignalValues_pst->cntrRprtOv_u8 + localSignalValues_st.cntrRprtOv_u8 );
        pSignalValues_pst->cntrRprtOt_u8
            = (uint8)( pSignalValues_pst->cntrRprtOt_u8 + localSignalValues_st.cntrRprtOt_u8 );
        pSignalValues_pst->cntrRprtUv_u8
            = (uint8)( pSignalValues_pst->cntrRprtUv_u8 + localSignalValues_st.cntrRprtUv_u8 );
        pSignalValues_pst->cntrRprtCollErr_u8
            = (uint8)( pSignalValues_pst->cntrRprtCollErr_u8 + localSignalValues_st.cntrRprtCollErr_u8 );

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
    *pLstPwrInfo_cpu32 = localSignalValues_st.cstLstPwrInfo_u32;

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
 * Priority low
 * |
 * |        No Fault
 * |        Preliminary fault
 * |        Healing fault
 * |        Permanent fault
 * V
 * Priority high
 */
static FUNC(rba_IoDiagPwr_stSigState_ten, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_Prv_EvlnNxtSigState(
    P2CONST( rba_IoDiagPwr_SigCfgVltSply_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) pConfigData_pcst,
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

    /* Get DemEvent OV */
    /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
    if (( pConfigData_pcst->idxDemEventIdOV_cu16 != RBA_IODIAGPWR_CONF_NO_DEM_EVENT )
        && ( E_OK == Dem_GetEventFailed( pConfigData_pcst->idxDemEventIdOV_cu16, &xEventFailed_b ))
        && (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TF_OV_MSK ) != 0u ))
    {
        tmpRslt_qu8 = rba_IoDiagPwr_GetDebounceState(
            xEventFailed_b,
            ((boolean)(( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_ERR_OV_MSK ) != 0u ) ? TRUE : FALSE ));
        /* is priority of OV fault higher as actual priority? */
        if ( tmpRslt_qu8 > rsltState_qu8 )
        {
            /* yes, priority is higher => save it */
            rsltState_qu8 = tmpRslt_qu8;
        }
    }

    /* Get DemEvent OT */
    /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
    if (( pConfigData_pcst->idxDemEventIdOT_cu16 != RBA_IODIAGPWR_CONF_NO_DEM_EVENT )
        && ( E_OK == Dem_GetEventFailed( pConfigData_pcst->idxDemEventIdOT_cu16, &xEventFailed_b ))
        && (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TF_OT_MSK ) != 0u ))
    {
        tmpRslt_qu8 = rba_IoDiagPwr_GetDebounceState(
            xEventFailed_b,
            ((boolean)(( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_ERR_OT_MSK ) != 0u ) ? TRUE : FALSE ));
        /* is priority of OT fault higher as actual priority? */
        if ( tmpRslt_qu8 > rsltState_qu8 )
        {
            /* yes, priority is higher => save it */
            rsltState_qu8 = tmpRslt_qu8;
        }
    }

    /* Get DemEvent UV */
    /* MR12 RULE 13.5 VIOLATION: no side effects; parameter is checked before function call */
    if (( pConfigData_pcst->idxDemEventIdUV_cu16 != RBA_IODIAGPWR_CONF_NO_DEM_EVENT )
        && ( E_OK == Dem_GetEventFailed( pConfigData_pcst->idxDemEventIdUV_cu16, &xEventFailed_b ))
        && (( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_TF_UV_MSK ) != 0u ))
    {
        tmpRslt_qu8 = rba_IoDiagPwr_GetDebounceState(
            xEventFailed_b,
            ((boolean)(( xNewGetErrorInfo_u32 & RBA_IODIAGPWR_RB_ERR_UV_MSK ) != 0u ) ? TRUE : FALSE ));
        /* is priority of UV fault higher as actual priority? */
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

#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */

/*
*! @}
*/
