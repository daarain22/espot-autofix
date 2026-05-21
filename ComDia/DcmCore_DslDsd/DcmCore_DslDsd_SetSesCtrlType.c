/* BASDKey_start */
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Dcm$
 * $Class_____:C$
 * $Name______:DcmCore_DslDsd_SetSesCtrlType$
 * $Variant___:AR40.10.0.0$
 * $Revision__:5$
 **********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/*
 ***********************************************************************************************************
 *  Dcm_SetSesCtrlType :To set the new session control type value in DCM
 *  \param   dataSesCtrlType_u8  New session control type value, Content is according to diagnosticSessionType
 *                         parameter of DiagnosticSessionControl request
 *  \retval        None
 *  \seealso
 *
 ***********************************************************************************************************/

FUNC(void,DCM_CODE) Dcm_SetSesCtrlType (VAR(Dcm_SesCtrlType, AUTOMATIC) dataSesCtrlType_u8)
{
#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF))
    VAR(uint32,AUTOMATIC) dataSessionMask_u32;							/*Active session Mask*/
#endif
#if  ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF )&& ( DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF ))
    VAR(uint32,AUTOMATIC) dataSessionsAllowed_u32;
    VAR(uint8,AUTOMATIC) nrService_u8;
#endif
    VAR(uint8_least,AUTOMATIC) idxIndex_qu8;
    VAR(Dcm_SesCtrlType,AUTOMATIC) dataCurrentSession_u8;
    VAR(uint8,AUTOMATIC) nrSessions_u8;
#if(DCM_CFG_KWP_ENABLED != DCM_CFG_OFF)
    VAR(uint8,AUTOMATIC) idxKwpTiming_u8;
#endif
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_DsldSessionflag_b == TRUE)
    {

        dataCurrentSession_u8 = Dcm_DsldSessionTable_pcu8[Dcm_DsldGlobal_st.PreviousSessionIndex];
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_DsldSessionflag_b   = FALSE;
    }
    else
    {
        /* get current session */
        dataCurrentSession_u8 = Dcm_DsldSessionTable_pcu8[Dcm_DsldGlobal_st.idxActiveSession_u8];
    }
    /* session going to set is default session do the following actions (this action is not required if running */
    /* session is default session)                                                                                 */
    if(dataSesCtrlType_u8 == Dcm_DsldSessionTable_pcu8[DCM_DEFAULT_SESSION_IDX])
    {
        /* To maintain consistency between P2Max, P2StarMax, P3Max */
        SchM_Enter_Dcm_DsldTimer_NoNest();
#if(DCM_CFG_KWP_ENABLED != DCM_CFG_OFF)
        /*MR12 RULE VIOLATION: The is required for implementation*/
        if(DCM_IS_KWPPROT_ACTIVE() == FALSE)
        {
            /* set the default session time for UDS session change */
            Dcm_DsldTimer_st.dataTimeoutP2max_u32    =  DCM_CFG_DEFAULT_P2MAX_TIME;
            Dcm_DsldTimer_st.dataTimeoutP2StrMax_u32 =  DCM_CFG_DEFAULT_P2STARMAX_TIME;
        }
        else
        {
            /* Set the default timings after default session transition */
            idxKwpTiming_u8 = Dcm_DsldProtocol_pcst[Dcm_DsldGlobal_st.idxCurrentProtocol_u8].timings_idx_u8;
            Dcm_DsldTimer_st.dataTimeoutP2max_u32 = Dcm_Dsld_default_timings_acs[idxKwpTiming_u8].P2_max_u32;
            Dcm_DsldTimer_st.dataTimeoutP3max_u32 = Dcm_Dsld_default_timings_acs[idxKwpTiming_u8].P3_max_u32;
            Dcm_DsldTimer_st.dataTimeoutP2StrMax_u32 = Dcm_DsldTimer_st.dataTimeoutP3max_u32;
        }
#else
        /* set the default session time for UDS session change */
        Dcm_DsldTimer_st.dataTimeoutP2max_u32    =  DCM_CFG_DEFAULT_P2MAX_TIME;
        Dcm_DsldTimer_st.dataTimeoutP2StrMax_u32 =  DCM_CFG_DEFAULT_P2STARMAX_TIME;
#endif
        SchM_Exit_Dcm_DsldTimer_NoNest();

        /* lock the ECU */
        Dcm_DsldGlobal_st.idxActiveSecurity_u8 = 0x00u;
        /* set the session index */
        Dcm_DsldGlobal_st.idxActiveSession_u8 = 0x00u;

#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF))
        /**The code which would loop through all the IOCBI DIDs and call all the returncontrol to ECU functions to reset all the  active IOctrls
           supported in the current session level*/
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_ResetActiveIoCtrl(0x1,0x1,TRUE);
#endif


#if  ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF ) && ( DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF ))
        Dcm_ResetCommunicationMode();
#endif
        /*Stopping of all the strted routines on transition to default session*/
#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF))
        Dcm_RoutineSetSesCtrlType(dataSesCtrlType_u8);
#endif

            /*Check if transition is from NON-Default to Default session*/
        if(dataCurrentSession_u8 != Dcm_DsldSessionTable_pcu8[DCM_DEFAULT_SESSION_IDX])
        {

#if (DCM_CFG_RDPI_ENABLED != DCM_CFG_OFF)
            /* Reset the RDPI state machine */
        	Dcm_DsldResetRDPI();
#endif

#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)
#if((DCM_CFG_DSP_ROE_INIT_ONSESSCHG_ENABLED!=DCM_CFG_OFF)&& (DCM_CFG_DSP_ROEDID_ENABLED != DCM_CFG_OFF))
            /* Reset the RoeEvents which where started before session transition */
            Dcm_ResetRoeDidevents();
#endif
            Dcm_ResetRoeOnDtcevents();
#endif
        }

    }
    else
    {
        /* Calculate the number  of sessions configured in ECU for particular protocol*/
#if(DCM_CFG_KWP_ENABLED != DCM_CFG_OFF)
        /*MR12 RULE VIOLATION: The is required for implementation*/
        if(DCM_IS_KWPPROT_ACTIVE() != FALSE)
        {
            nrSessions_u8 = DCM_CFG_NUM_KWP_SESSIONS;
        }
        else
        {
            nrSessions_u8 = DCM_CFG_NUM_UDS_SESSIONS;
        }
#else
        nrSessions_u8 = DCM_CFG_NUM_UDS_SESSIONS;
#endif
        /* get the index of requested session id in session look up table */
        for(idxIndex_qu8 = 0x1; idxIndex_qu8 < nrSessions_u8 ; idxIndex_qu8++)
        {
            if(Dcm_DsldSessionTable_pcu8[idxIndex_qu8]== dataSesCtrlType_u8)
            {
                /* session found */
                break;
            }
        }

        if(idxIndex_qu8 != nrSessions_u8)
        {
            /* set the session index */
            Dcm_DsldGlobal_st.idxActiveSession_u8 = (uint8)idxIndex_qu8;
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(DCM_IS_KWPPROT_ACTIVE() == FALSE)
            {
                /* lock the ECU in any UDS session transition*/
                Dcm_DsldGlobal_st.idxActiveSecurity_u8 = 0x00u;
            }
#if  ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF )&& ( DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF ))
            nrService_u8 = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].num_services_u8;
            /*check whether the service is supported in the current protocol*/
            for(idxIndex_qu8 = 0x0; idxIndex_qu8 < nrService_u8 ; idxIndex_qu8++)
            {
                /*MR12 RULE VIOLATION: The is required for implementation*/
                if(( Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].ptr_service_table_pcs[idxIndex_qu8].sid_u8 == DCM_DSP_SID_COMMUNICATIONCONTROL)&&(Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].ptr_service_table_pcs[idxIndex_qu8].servicelocator_b !=FALSE ) )
                {
                    /* service found */
                    break;
                }
            }
            if(idxIndex_qu8 >= nrService_u8)
            {

                /*Service not found,Now reset the communication mode to the default mode */
                Dcm_ResetCommunicationMode();

            }
            else
            {

                dataSessionsAllowed_u32 = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].ptr_service_table_pcs[idxIndex_qu8].allowed_session_b32;

                if((Dcm_DsldGetActiveSessionMask_u32() &  dataSessionsAllowed_u32) == 0u)
                {
                    /*Session is not supported for the service,Now reset the communication mode to the default mode */

                    Dcm_ResetCommunicationMode();

                }
            }
#endif
#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF))
            Dcm_RoutineSetSesCtrlType(dataSesCtrlType_u8);
#endif


#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)
#if((DCM_CFG_DSP_ROE_INIT_ONSESSCHG_ENABLED!=DCM_CFG_OFF)&& (DCM_CFG_DSP_ROEDID_ENABLED != DCM_CFG_OFF))
            /* Reset the RoeEvents which where started before session transition */
            Dcm_ResetRoeDidevents();
#endif
            Dcm_ResetRoeOnDtcevents();
#endif

#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF))
        dataSessionMask_u32 = Dcm_DsldGetActiveSessionMask_u32();
        /**The below function code will loop through all the IOCBI DIDs and call all the returncontrol to ECU functions to reset all the  active IOctrls
           supported in the current session level*/
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_ResetActiveIoCtrl(dataSessionMask_u32,0x1u,TRUE);
#endif
		}
        else
        {
            /* Report development error "DCM_E_SESSION_NOT_CONFIGURED " to DET module if the DET module is enabled */
            DCM_DET_ERROR(DCM_SETSESSIONLEVEL , DCM_E_SESSION_NOT_CONFIGURED )
            /* requested session is not configured in DSC service give indication to Application */
            /* without changing the session.                                              */
            dataSesCtrlType_u8 = dataCurrentSession_u8;

        }

        /**The below function code will loop through all the IOCBI DIDs and call all the returncontrol to ECU functions to reset all the  active IOctrls
           supported in the current session level*/

    }

#if (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if(DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)
    /* SECA state moved to INIT after session change */
    Dcm_Dsp_SecaSessIni();
#endif
#endif

    /* Call the function to enable the control Dtc setting*/
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_CONTROLDTCSETTING_ENABLED != DCM_CFG_OFF) )
    Dcm_ControlDtcSettingExit();
#endif
#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF) )
    Dcm_DspDeactivateRequestUploadPermission();
#endif
    /* indicate to application regarding the session change */
    (void)Dcm_SesCtrlChangeIndication(dataCurrentSession_u8, dataSesCtrlType_u8);

}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 5     14.07.2015 WUG3ABT
 *   Checkout by wug3abt
 * 
 * AR40.10.0.0; 4     07.07.2015 PJR4KOR
 *   CSCRM00952156
 * 
 * AR40.10.0.0; 3     06.07.2015 PJR4KOR
 *   CSCRM00836801
 * 
 * AR40.10.0.0; 2     14.05.2015 CRA4KOR
 *   CSCRM00775361
 * 
 * AR40.10.0.0; 1     24.04.2015 PJR4KOR
 *   CSCRM00364395
 * 
 * AR40.10.0.0; 0     17.04.2015 YPR5KOR
 *   CSCRM00764132
 * 
 * AR40.9.0.0; 0     20.11.2014 PJR4KOR
 *   CSCRM00725114
 * 
 * AR40.8.0.0; 7     25.07.2014 GET1COB
 *   CSCRM00697150
 * 
 * AR40.8.0.0; 6     17.05.2014 CRA4KOR
 *   CSCRM00653003
 * 
 * AR40.8.0.0; 5     29.04.2014 GIN9COB
 *   CSCRM00647184
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
