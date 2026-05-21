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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"

#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagHbr.h"
#include "rba_IoDiagHbr_Cfg_SchM.h"
#include "rba_IoDiagHbr_Prv.h"

/*
 **********************************************************************************************************************
 * Function prototype
 **********************************************************************************************************************
*/

#define  RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

static FUNC(void, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_Prv_EvlDiagInfo (
        const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst,
        uint32 stDiagInfo_u32
);

static FUNC(void, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_Prv_EvlTestPls (
        const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst,
        rba_IoDiagHbr_SigDiagData_tst * pSigData_pst,
        uint32 stDiagInfo_u32
);

static FUNC(void, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_Prv_EvlSwtOffDiag (
        const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst,
        rba_IoDiagHbr_SigDiagData_tst * pSigData_pst,
        uint32 stDiagInfo_u32
);

#define  RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

/*!
 ***************************************************************************************************
 * \rba_IoDiagHbr_ExeElecDiag
 * \brief This function is used for integrated diagnosis.
 *
 * Inegrated diagnosis provides a complete solution to get the diagnosis information from H-Bridge device
 * driver, confirm errors by test pulse, and report them through Dem event
 *
 * \param[in]       idSignal_cu16       Identifier of the Hbr signal for which diag info is needed.
 * \param[out]      pHbrDiagInfo_cpu32  Diagnosis information directly from H-Bridge device driver.
 * \param[out]      stSwtOffDiag_cpu8   Switch-off diagnosis satus
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 *
 ***************************************************************************************************
 */
/* MISRA RULE 16.4 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ExeElecDiag(
        const uint16 idSignal_cu16,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) pHbrDiagInfo_cpu32,
        CONSTP2VAR( rba_IoDiagHbr_SwtOffDiagSts_tu8, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stSwtOffDiag_cpu8
    )
{
    /* Define local variables */
    Std_ReturnType stRetVal_u8;   /* returned value of this function*/
    uint32 stErrorInfo_u32; /* Local variable for diagnostic info */
    uint16 cfgSigId_u16; /* pre-build config signal Id */
    const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst; /* Configured info of signal*/
    rba_IoDiagHbr_SigDiagData_tst sigData_st; /* diagnosis data */
    rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en; /* type the diagnostic information */

    /* Initialise local variables */
    stRetVal_u8 = E_OK;
    cfgSigId_u16 = 0xFFFF;
    stDiagMode_en = rba_IoDiagHbr_stNormDiag_e;
    stErrorInfo_u32 = RBA_IODIAGHBR_RB_NODIAGINFO;

    /* Check signal Id */
    if( E_NOT_OK != (rba_IoDiagHbr_Prv_GetCfgSigId (idSignal_cu16, &cfgSigId_u16,
            RBA_IODIAGHBR_SERVICE_ID_EXEELECDIAG)))
    {
        if( (NULL_PTR != stSwtOffDiag_cpu8) && (NULL_PTR != pHbrDiagInfo_cpu32) )
        {
            /* Get configured info of signal */
            pConfigData_cpst = &rba_IoDiagHbr_DiagSignalConfig_cast[cfgSigId_u16];

            /**********************************************************************************************************
             * Set lock
             *********************************************************************************************************/
            SchM_Enter_rba_IoDiagHbr_GlobalVariables();

            /* Get diag data of signal */
            sigData_st = rba_IoDiagHbr_SigDiagData_ast[cfgSigId_u16];

            /**********************************************************************************************************
             * Release lock
             *********************************************************************************************************/
            SchM_Exit_rba_IoDiagHbr_GlobalVariables();

            /* Diagnosis is enabled */
            if( TRUE != sigData_st.stDiagDisbl_b )
            {
                /* Get the result of test pulse only if the test pulse is finished */
                if( (rba_IoDiagHbr_TestPls_Reqd_e == sigData_st.stTestPls_en)
                        || (rba_IoDiagHbr_TestPls_Runng_e == sigData_st.stTestPls_en) )
                {
                    /* Set diagnosis mode to test pulse*/
                    stDiagMode_en = rba_IoDiagHbr_stTestPulseDiag_e;
                }
                else
                {
                    /* keep the diagnosis mode as cyclic diagnosis information */
                }

                /* Get diag info */
                if (E_OK == pConfigData_cpst->adrDevIf_cpcst->GetDiagInfo_pfct(
                            pConfigData_cpst->idxIoExtSig_cu16, stDiagMode_en,
                            &stErrorInfo_u32))
                {
                    /* Diagnosis info from device driver is new */
                    if ( 0x0u != (stErrorInfo_u32 & RBA_IODIAGHBR_RB_NEW_MSK) )
                    {
                        /* Switch-off diagnosis is not requested, running, aborted, or finished */
                        if( (RBA_IODIAGHBR_SWTOFFDIAG_REQD != sigData_st.stSwtOffDiag_u8) &&
                                (RBA_IODIAGHBR_SWTOFFDIAG_RUNNG != sigData_st.stSwtOffDiag_u8) )
                        {
                            /* Set test pulse state to finished if test pulse finished flag is set */
                            if( 0x0u != (stErrorInfo_u32 & RBA_IODIAGHBR_RB_TST_FI_MSK) )
                            {
                                sigData_st.stTestPls_en = rba_IoDiagHbr_TestPls_Finshd_e;
                            }

                            /* Check diagnosis info when test pulse state is not-requested or finished
                             * and communication error is not present */
                            if( (0x0u == (stErrorInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK)) &&
                                    ( (rba_IoDiagHbr_TestPls_NotReq_e == sigData_st.stTestPls_en)
                                    || (rba_IoDiagHbr_TestPls_Finshd_e == sigData_st.stTestPls_en) ) )
                            {
                                /* Check diag info and Dem report */
                                rba_IoDiagHbr_Prv_EvlDiagInfo( pConfigData_cpst, stErrorInfo_u32 );
                            }
                            else
                            {
                                /* Not report Dem event because test pulse is requested, running or aborted
                                 * or communication error is present */
                            }

                            /* Evaluate test pulse */
                            rba_IoDiagHbr_Prv_EvlTestPls( pConfigData_cpst, &sigData_st, stErrorInfo_u32 );

                        }
                        /* Switch-off diagnosis is running, or requested */
                        else
                        {
                            /* Handle switch-off diagnosis */
                            rba_IoDiagHbr_Prv_EvlSwtOffDiag( pConfigData_cpst, &sigData_st, stErrorInfo_u32 );
                        }
                    }
                    else
                    {
                        /* Discard diagnosis info because it is not fresh since the last read */
                    }
                }
                else
                {
                    /* Exit with error */
                    stRetVal_u8 = E_NOT_OK;

                    /* Error from device driver */
                    RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_EXEELECDIAG,
                            RBA_IODIAGHBR_E_ERR_DEVICEDRIVER)
                }
            }
            /* Diagnosis is disabled */
            else
            {
                /* Set switch-off mode diagnosis aborted if requested or running */
                if( (RBA_IODIAGHBR_SWTOFFDIAG_REQD == sigData_st.stSwtOffDiag_u8) ||
                        (RBA_IODIAGHBR_SWTOFFDIAG_RUNNG == sigData_st.stSwtOffDiag_u8) )
                {
                    sigData_st.stSwtOffDiag_u8 = RBA_IODIAGHBR_SWTOFFDIAG_ABORTED;
                }

                /* Reset test pulse state as not requested */
                sigData_st.stTestPls_en = rba_IoDiagHbr_TestPls_NotReq_e;

                /* Get diagnosis information from device driver to make sure to be always fresh.
                 * Diagnosis information or errors in device driver is ignored */
                (void) pConfigData_cpst->adrDevIf_cpcst->GetDiagInfo_pfct(
                                           pConfigData_cpst->idxIoExtSig_cu16, stDiagMode_en,
                                           &stErrorInfo_u32);

                /* Diagnosis information is not provided */
                stErrorInfo_u32 = RBA_IODIAGHBR_RB_NODIAGINFO;


                /* Note: It is expected to reset debounce counter or timer for Dem event
                 * for all other errors, but Dem module does not support it for base software */
            }

           /* Provide the diag info got from device driver directly */
           *pHbrDiagInfo_cpu32 = stErrorInfo_u32;

           /* Provide the switch-off diagnosis state */
           *stSwtOffDiag_cpu8 = sigData_st.stSwtOffDiag_u8;

            /**********************************************************************************************************
             * Set lock
             *********************************************************************************************************/
            SchM_Enter_rba_IoDiagHbr_GlobalVariables();

            /* Update diag data of signal */
            rba_IoDiagHbr_SigDiagData_ast[cfgSigId_u16] = sigData_st;

            /**********************************************************************************************************
             * Release lock
             *********************************************************************************************************/
            SchM_Exit_rba_IoDiagHbr_GlobalVariables();
        }
        else
        {
            /* Exit with error */
            stRetVal_u8 = E_NOT_OK;

            /* Output pointer is NULL */
            RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_EXEELECDIAG, RBA_IODIAGHBR_E_PARAM_NULLPOINTER)
        }
    }
    else
    {
        /* Exit with error */
        stRetVal_u8 = E_NOT_OK;
    }

    return (stRetVal_u8);
}

/*!
 ***************************************************************************************************
 * \Internal function rba_IoDiagHbr_Prv_EvlDiagInfo
 * \brief This function is to evaluate the diag info from h-bridge device driver and Dem report
 *
 *
 * \param[in] pConfigData_cpst  Pointer to the configuration data
 * \param[in] stDiagInfo_u32    Diagnosis info from h-bridge device driver
 *
 * \retval    void              No return value
 *
 ***************************************************************************************************
 */
static FUNC(void, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_Prv_EvlDiagInfo (
        const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst,
        uint32 stDiagInfo_u32
)
{
    /* Dem event state */
    Dem_EventStatusType stDemEvent_u8;

    /* Initialize local variable */
    stDemEvent_u8 = DEM_EVENT_STATUS_PASSED;
    /* Report Dem event for SCB1 */
    /* Dem event for SCB1 is configured and SCB1 tested flag is set */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCB1_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCB1_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCB1_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdSCB1_cu16, stDemEvent_u8);
    }

    /* Report Dem event for SCB2 */
    /* Dem event for SCB2 is configured and SCB2 tested flag is set */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCB2_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCB2_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCB2_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdSCB2_cu16, stDemEvent_u8);
    }

    /* Report Dem event for SCG1 */
    /* Dem event for SCG1 is configured and SCG1 tested flag is set */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCG1_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCG1_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCG1_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdSCG1_cu16, stDemEvent_u8);
    }

    /* Report Dem event for SCG2 */
    /* Dem event for SCG2 is configured and SCG2 tested flag is set */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCG2_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCG2_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCG2_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdSCG2_cu16, stDemEvent_u8);
    }

    /* Report Dem event for SCOL */
    /* Dem event for SCOL is configured and SCOL tested flag is set */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCOL_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCOL_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCOL_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdSCOL_cu16, stDemEvent_u8);
    }

    /* Report Dem event for OT */
    /* Dem event for OT is configured and OT tested flag is set */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdOT_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_OT_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_OT_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdOT_cu16, stDemEvent_u8);
    }

    /* Report Dem event for OL */
    /* Dem event for OL is configured and OL tested flag is set
     * If switch-off diagnosis is required for OL detection, tested flag shall not be set
     * when h-bridge is active */
    if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdOL_cu16)
      && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_OL_MSK)) )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_OL_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdOL_cu16, stDemEvent_u8);
    }

    /* Report Dem event for UV */
    /* Dem event for UV is configured
     * There is no tested flag for UV */
    if( RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdUV_cu16 )
    {
        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_UV_MSK) )
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
        }
        else
        {
            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
        }

        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdUV_cu16, stDemEvent_u8);
    }
}

/*!
 ***************************************************************************************************
 * \Internal function rba_IoDiagHbr_Prv_EvlTestPls
 * \brief This function is to evaluate test pulse state
 *
 *
 * \param[in]     pConfigData_cpst       Pointer to the configuration data
 * \param[in,out] pSigData_pst           Pointer to the data for integrated diagnosis
 * \param[in]     stDiagInfo_u32         Diagnosis info from h-bridge device driver
 *
 * \retval    void              No return value
 *
 ***************************************************************************************************
 */
static FUNC(void, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_Prv_EvlTestPls (
        const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst,
        rba_IoDiagHbr_SigDiagData_tst * pSigData_pst,
        uint32 stDiagInfo_u32
)
{
    rba_IoDiagHbr_TestPlsSts_ten localTestPlsSts_en; /* local test pulse state */
    boolean stEventFailed_b; /* local Dem event status failed or not */
    boolean stDemSts_b; /* local accumulated Dem event status failed or not */
    boolean stErrInfo_b; /* local error info */

    /* Intialise local variables */
    localTestPlsSts_en = pSigData_pst->stTestPls_en;
    stEventFailed_b = FALSE;
    stDemSts_b = FALSE;
    stErrInfo_b = FALSE;

    switch ( localTestPlsSts_en )
    {
        case rba_IoDiagHbr_TestPls_NotReq_e:
        case rba_IoDiagHbr_TestPls_Finshd_e:
        {
            /* Check Dem status of SCB1 failed or not */
            /* MISRA RULE 12.4 VIOLATION: It is intended to not execute the function if the first condition is FALSE */
            if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCB1_cu16)
                    && (E_NOT_OK != Dem_GetEventFailed(
                    pConfigData_cpst->idxDemEventIdSCB1_cu16, &stEventFailed_b)) )
            {
                if(FALSE != stEventFailed_b)
                {
                    stDemSts_b = TRUE;
                }

                /* Check SCB1 tested flag and error bit only if no COM error*/
                if( (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCB1_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCB1_MSK)) )
                {
                    stErrInfo_b = TRUE;
                }
            }

            /* Check Dem status of SCB2 failed or not */
            /* MISRA RULE 12.4 VIOLATION: It is intended to not execute the function if the first condition is FALSE */
            if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCB2_cu16)
                    && (E_NOT_OK != Dem_GetEventFailed(
                    pConfigData_cpst->idxDemEventIdSCB2_cu16, &stEventFailed_b)) )
            {
                if(FALSE != stEventFailed_b)
                {
                    stDemSts_b = TRUE;
                }

                /* Check SCB2 tested flag and error bit only if no COM error*/
                if( (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCB2_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCB2_MSK)) )
                {
                    stErrInfo_b = TRUE;

                }
            }

            /* Check Dem status of SCG1 failed or not */
            /* MISRA RULE 12.4 VIOLATION: It is intended to not execute the function if the first condition is FALSE */
            if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCG1_cu16)
                    && (E_NOT_OK != Dem_GetEventFailed(
                    pConfigData_cpst->idxDemEventIdSCG1_cu16, &stEventFailed_b)) )
            {
                if(FALSE != stEventFailed_b)
                {
                    stDemSts_b = TRUE;
                }

                /* Check SCG1 tested flag and error bit only if no COM error*/
                if( (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCG1_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCG1_MSK)) )
                {
                    stErrInfo_b = TRUE;

                }
            }

            /* Check Dem status of SCG2 failed or not */
            /* MISRA RULE 12.4 VIOLATION: It is intended to not execute the function if the first condition is FALSE */
            if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCG2_cu16)
                    && (E_NOT_OK != Dem_GetEventFailed(
                    pConfigData_cpst->idxDemEventIdSCG2_cu16, &stEventFailed_b)) )
            {
                if(FALSE != stEventFailed_b)
                {
                    stDemSts_b = TRUE;
                }

                /* Check SCG2 tested flag and error bit only if no COM error*/
                if( (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCG2_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCG2_MSK)) )
                {
                    stErrInfo_b = TRUE;

                }
            }

            /* Check Dem status of SCOL failed or not */
            /* MISRA RULE 12.4 VIOLATION: It is intended to not execute the function if the first condition is FALSE */
            if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdSCOL_cu16)
                    && (E_NOT_OK != Dem_GetEventFailed(
                    pConfigData_cpst->idxDemEventIdSCOL_cu16, &stEventFailed_b)) )
            {
                if(FALSE != stEventFailed_b)
                {
                    stDemSts_b = TRUE;
                }

                /* Check SCOL tested flag and error bit only if no COM error*/
                if( (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_SCOL_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_SCOL_MSK)) )
                {
                    stErrInfo_b = TRUE;

                }
            }

            /* Check Dem status of OT failed or not */
            /* MISRA RULE 12.4 VIOLATION: It is intended to not execute the function if the first condition is FALSE */
            if( (RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdOT_cu16)
                    && (E_NOT_OK != Dem_GetEventFailed(
                    pConfigData_cpst->idxDemEventIdOT_cu16, &stEventFailed_b)) )
            {
                if(FALSE != stEventFailed_b)
                {
                    stDemSts_b = TRUE;
                }

                /* Check OT tested flag and error bit only if no COM error*/
                if( (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_COM_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_OT_MSK))
                        && (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_OT_MSK)) )
                {
                    stErrInfo_b = TRUE;

                }
            }

            /* Not send test pulse in case of open load error and under voltage error */

            /* Request test pulse if at least one Dem event of SC/OT is in prefailed, prepassed, failed
             * Or, at the test flag and error bit of at least SC or OT are set
             * Note: currently, there is no way to check prefailed or prepassed status */
            if ( (FALSE != stDemSts_b) || (FALSE != stErrInfo_b) )
            {
                /* Request test pulse */
                if (E_OK == pConfigData_cpst->adrDevIf_cpcst->ReqTstPls_pfct(
                        pConfigData_cpst->idxIoExtSig_cu16))
                {
                    /* Request test pulse successful, change state to Reqd */
                    localTestPlsSts_en = rba_IoDiagHbr_TestPls_Reqd_e;
                }
                else
                {
                    /* Request test pulse failed, change state to Aborted */
                    localTestPlsSts_en = rba_IoDiagHbr_TestPls_Aborted_e;
                }
            }
        }
        break;

        case rba_IoDiagHbr_TestPls_Reqd_e:
        case rba_IoDiagHbr_TestPls_Runng_e:
        {
            if( (0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TST_ABORT_MSK))
                    || (0x0u == (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TST_MSK)) )
            {
                /* test pulse is aborted by device driver
                 * or there is a certain problem in device driver */
                localTestPlsSts_en = rba_IoDiagHbr_TestPls_Aborted_e;
            }
            else
            {
                if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TST_RUN_MSK) )
                {
                    /* test pulse is running */
                    localTestPlsSts_en = rba_IoDiagHbr_TestPls_Runng_e;
                }
                else
                {
                    if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TST_FI_MSK) )
                    {
                        /* test pulse is running */
                        localTestPlsSts_en = rba_IoDiagHbr_TestPls_Finshd_e;
                    }
                }
            }
        }
        break;

        case rba_IoDiagHbr_TestPls_Aborted_e:
        {
            /* Re-request test pulse */
            if (E_OK == pConfigData_cpst->adrDevIf_cpcst->ReqTstPls_pfct(
                    pConfigData_cpst->idxIoExtSig_cu16))
            {
                /* Request test pulse successful, change state to Reqd */
                localTestPlsSts_en = rba_IoDiagHbr_TestPls_Reqd_e;
            }
            else
            {
                /* Request test pulse failed, change state to Aborted */
                localTestPlsSts_en = rba_IoDiagHbr_TestPls_Aborted_e;
            }
        }
        break;

        default:
            break;

    }

    /* Store the result to the diag data */
    pSigData_pst->stTestPls_en = localTestPlsSts_en;
}

/*!
 ***************************************************************************************************
 * \Internal function rba_IoDiagHbr_Prv_EvlSwtOffDiag
 * \brief This function is to evaluate switch-off diagnosis state
 *
 *
 * \param[in]     pConfigData_cpst       Pointer to the configuration data
 * \param[in,out] pSigData_pst           Pointer to the data for integrated diagnosis
 * \param[in]     stDiagInfo_u32         Diagnosis info from h-bridge device driver
 *
 * \retval        void                  No return value
 *
 ***************************************************************************************************
 */
static FUNC(void, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_Prv_EvlSwtOffDiag (
        const rba_IoDiagHbr_SigCfg_tst * pConfigData_cpst,
        rba_IoDiagHbr_SigDiagData_tst * pSigData_pst,
        uint32 stDiagInfo_u32
)
{
    uint8 localSwtOffDiagSts_u8; /* local test pulse state */
    Dem_EventStatusType stDemEvent_u8; /* Dem event state */

    /* Intialise local variables */
    localSwtOffDiagSts_u8 = pSigData_pst->stSwtOffDiag_u8;
    stDemEvent_u8 = DEM_EVENT_STATUS_PASSED;

    switch( localSwtOffDiagSts_u8 )
    {
        case RBA_IODIAGHBR_SWTOFFDIAG_REQD:
        {
            /* Request switch-off diagnosis to device driver */
            if (E_OK == pConfigData_cpst->adrDevIf_cpcst->ReqSwtOffModeDiag_pfct (
                    pConfigData_cpst->idxIoExtSig_cu16))
            {
                localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_RUNNG;
            }
            else
            {
                localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_ABORTED;
            }
        }
        break;

        case RBA_IODIAGHBR_SWTOFFDIAG_RUNNG:
        {
            if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_SWOFF_ABORT_MSK) )
            {
                localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_ABORTED;
            }
            else
            {
                /* Check tested flag of open load is set */
                if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_TF_OL_MSK) )
                {
                    /* Dem event for OL is configured */
                    if( RBA_IODIAGHBR_CONF_NO_DEM_EVENT != pConfigData_cpst->idxDemEventIdOL_cu16 )
                    {
                        /* Report Dem event for OL */
                        if( 0x0u != (stDiagInfo_u32 & RBA_IODIAGHBR_RB_ERR_OL_MSK) )
                        {
                            stDemEvent_u8 = DEM_EVENT_STATUS_PREFAILED;
                        }
                        else
                        {
                            stDemEvent_u8 = DEM_EVENT_STATUS_PREPASSED;
                        }

                        Dem_ReportErrorStatus(pConfigData_cpst->idxDemEventIdOL_cu16, stDemEvent_u8);
                    }
                    else
                    {
                        /* do nothing because Dem event is not configured for OL */
                    }

                    /* Change to finish state */
                    localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_FINSHD;
                }
            }
        }
        break;

        case RBA_IODIAGHBR_SWTOFFDIAG_FINSHD:
        case RBA_IODIAGHBR_SWTOFFDIAG_ABORTED:
        case RBA_IODIAGHBR_SWTOFFDIAG_NOTREQ:
        default:
            break;
    }

    /* Store switch-off diagnosis state */
    pSigData_pst->stSwtOffDiag_u8 = localSwtOffDiagSts_u8;
}
#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


