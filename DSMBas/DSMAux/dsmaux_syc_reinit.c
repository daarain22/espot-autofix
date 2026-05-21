/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 *************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "dsmaux_inf.h"

#ifndef DSM_INIT_MONITORS_FUNCTION_NR
  #error >>>> 'DSM_INIT_MONITORS_FUNCTION_NR' undefined!
#endif
#ifndef DSMBAS_REINIMETHSELN_SC
  #error >>>> 'DSMBAS_REINIMETHSELN_SC' undefined!!
#endif

#if (DSMBAS_REINIMETHSELN_SC > 1)
  #error >>>> 'DSMBAS_REINIMETHSELN_SC > 1' is not supported!!
#endif /* DSMBAS_REINIMETHSELN_SC > 1 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Process prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
extern void DSMAUX_ReInit_Proc(void);
extern void DSMAux_Proc_IniDrv(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DSM_stReInit;      /* state variable for DSM Reinit (set to 0 by ramtest!)     */
#if (DSMBAS_REINIMETHSELN_SC == 1)
bool  DSMAux_stIniDrv;   /* Marker indicating whether reinit handling(in IniDrv) is in progress   */
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 * This function is called if the ECU switches from postdrive handling back to normal drive mode
 * without a complete SW-Reset
 * This function calls the necessary init functions of the DSM sub modules.
 * Some init functions like DFES_InitOutState() must not run in parallel to cyclic DFES processes
 * (e.g. DFES_InitOutState() calls DFES_ScanOutState() which is a cooperative process).
 * Thus DSM_ReInit() must run in an cooperative process respectively inside the successor concept of
 * central dsm actor.
 *
 * \param      void (maybe in future the calling phase if necessary)
 * \return     0 if not finished, 1 if finished
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_ReInit(void)
{
    uint         stReturn;            /* buffer for return value                                  */


    switch (DSM_stReInit)
    {
        case DSM_REINIT_IDLE :
        {
            /* set state to != DSM_REINIT_IDLE to show that ReInit is active */
            DSM_stReInit = DSM_REINIT_DINH_PART1;

            /* Start:  Miscellaneous (re)settings at begin of ReInit */

            /* release error memory through internal disable,
               locked in last state of postdrive handling*/
            DFES_stCtlSetting = 0u;

            /* End: Miscellaneous (re)settings at begin of ReInit */

            /* no break; continue with next state immediately */
        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this task on purpose */
        case DSM_REINIT_DINH_PART1 :
        {
            if(DINH_TranFct(DINH_ST_TRAN_PART1) != FALSE)
            {
                DSM_stReInit = DSM_REINIT_DFC_PART1;
            }
            break;
        }

        case DSM_REINIT_DFC_PART1 :
        {
            DSMAUX_StartTranRun(DSM_TRAN_REINI);
            DSM_stReInit = DSM_REINIT_DFC_PART2;
            break;
        }

        case DSM_REINIT_DFC_PART2 :
        {
            /* busy waiting until DFC transitions have finished */
            if (!(DSMAUX_IsTranRunFinished(DSM_TRAN_REINI)))
            {
                #if(DSMBAS_REINIMETHSELN_SC == 1)
                /* called from the context of IniDrv */
                if(DSMAux_stIniDrv != FALSE)
                {
                    /* since the cooperative DSM processes are suspended during IniDrv, we must
                     * "schedule" necessary function manually to avoid deadlocks */
                    do
                    {
                        DSMAUX_TranFct();

                    } while(!DSMAUX_IsTranRunFinished(DSM_TRAN_REINI));
                }
                #endif /* DSMBAS_REINIMETHSELN_SC == 1 */

                break;
            }
            else
            {
                #ifdef DSM_CONF_SUP_DFC_STCLCT
                  #if (DSM_CONF_SUP_DFC_STCLCT == 1)
                    #if (DSM_CONF_SUP_DFC_CTTSTD == 1)
                /* Reset the number of tested DFC
                   DFC_ctTstd will remain 0 until current measurement point loop (n) in background is finished.
                   During next measurement point loop (n+1) DFC_ctTstd will be displayed potentially way too small
                   because DFC_ctTstdTmp is also reset asynchronously.
                   Only from following measurement point loop (n+2) on DFC_ctTstd calculation is resynchronized */

                DFC_ctTstdTmp = 0;
                DFC_ctTstd = 0;
                    #endif
                  #endif
                #endif

                DFES_SetScanAllEntriesReq();

                /* select next state */
                DSM_stReInit = DSM_REINIT_DIUMPR;
            }
            break;
        }

        case DSM_REINIT_DIUMPR :
        {
            /* reinit of DIUMPR in-use monitor performace ratio */
            DIUMPR_Init();
            
            /* select next state */
            DSM_stReInit = DSM_REINIT_CLR_ORDERS;
            break;
        }

        case DSM_REINIT_CLR_ORDERS :
        {
            /* Wait until all transition orders are evaluated. */
            /* Important: cyclic calls of DFES_ScanOrder() function is necessary.
             * Normally this happens via DFES_Proc_Orders.
             * But e.g. in case of DSM ReInit handling at IniDrv task,
             * the cyclic call of DFES_ScanOrder() must be managed differently. */
            if(DFES_IsScanAllEntriesReqFinshd())
            {
                /* select next state */
                DSM_stReInit = DSM_REINIT_DFES_PART1;

                /* DSM_REINIT_DSMAUX resets the triggers later */

                /* no break; continue with next state immediately */
            }
            else
            {
                #if(DSMBAS_REINIMETHSELN_SC == 1)
                /* called from the context of IniDrv */
                if(DSMAux_stIniDrv != FALSE)
                {
                    /* since the cooperative DSM processes are suspended during IniDrv, we must
                     * "schedule" necessary process manually to avoid deadlocks */
                    do
                    {
                        DFES_Proc_Orders();

                    } while(!DFES_IsScanAllEntriesReqFinshd());
                }
                #endif /* DSMBAS_REINIMETHSELN_SC == 1 */

                break;
            }
        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this stage */
        case DSM_REINIT_DFES_PART1 :
        {
            /* resets global DFES states */
            DFES_ReInit();

            /* select next state */
            DSM_stReInit = DSM_REINIT_DSCHED;

            /* no break; continue with next state immediately */
        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this stage */
        case DSM_REINIT_DSCHED :
        {
            /* reinit of Scheduler */
            DSCHED_Init();
            /* select next state */
            DSM_stReInit = DSM_REINIT_DSMAUX;

            /* no break; continue with next state immediately */
        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this stage */
        case DSM_REINIT_DSMAUX :
        {
            /* reinit of DTRG Triggers */
            /* DCy complete? */
            if (DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
            {
               /* Driving Cycle complete */
               DSMAUX_Init(DSMAUX_INITDC);
            }
            else
            {
               /* Driving Cycle not complete */
               DSMAUX_Init(DSMAUX_INIT);
            };

            /* select next state */
            DSM_stReInit = DSM_REINIT_DSMDUR;

            /* no break; continue with next state immediately */
        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this stage */
        case DSM_REINIT_DSMDUR :
        {
            /* reinit of DSM duration counter */
            DSMDur_ReInit();

            /* select next state */
            DSM_stReInit = DSM_REINIT_DSMRDY;

            /* no break; continue with next state immediately */
        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this stage */
        case DSM_REINIT_DSMRDY :
        {
            /* reinit of DSM ready scan */
            DSMRdy_ReInit();

            /* select next state */
            DSM_stReInit = DSM_REINIT_DINH_PART2;
            break;

        }

        /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this stage */
        case DSM_REINIT_DINH_PART2 :
        {
            /* Transition function of inhibit handler:
               Copying of next trip bits to actual trip bits */
            if (DINH_TranFct(DINH_ST_TRAN_PART2) != FALSE)
            {
                /* select next state */
                DSM_stReInit = DSM_REINIT_DFES_PART2;
            }

            break;

        }

        case DSM_REINIT_DFES_PART2 :
        {
            /* recompute all DFES OutStates
               OutState  computation in background is blocked during DSM ReInit */
            DFES_IniOutState();

            /* select next state */
            DSM_stReInit = DSM_REINIT_DSM2AR;
            break;
        }

        case DSM_REINIT_DSM2AR :
        {
            /* reinit of Enable Condition status */
            DSM2AUTOSAR_ReInit();

            /* select next state */
            DSM_stReInit = DSM_REINIT_FINISHED;
            break;
        }

        default :
        {
            /* select next state */
            DSM_stReInit = DSM_REINIT_IDLE;
            break;
        }
    }

    stReturn = ((DSM_stReInit >= DSM_REINIT_FINISHED) ? 1u : 0u);
    /* if finished, reset state machine for next cycle */
    if(stReturn > 0u)
    {
        DSM_stReInit = DSM_REINIT_IDLE;
        /* Clear "DfcInNewTrip" for all dfcs.
         * The information is only required by DINH
         * so no locking is required here.
         *  */
        DFC_ClrAllDfcInNewTrip();
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Support restart without reset
 * this process scans for cancelled postdrives (decentral detection) and processes DSM reInit. This
 * must run in the context of the DSM central actor (Co-operative) for data consistency reasons.
 *
 *
 * This process is available only when the project is configured to have the DSM reinit performed in
 * several small steps within a cyclic task by setting DSMBAS_REINIMETHSELN_SC = 0. This is similar
 * to the reinit method used in the diesel projects in the previous generation (MEDC17).
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSMBAS_REINIMETHSELN_SC == 0)  /* DSM Reinit in small steps in cyclic task */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_ReInit_Proc(void)
{
    uint8 stSyc;

    /* local copy of 10ms calculated SyC_stSub, just to feel safe */
    stSyc = SyC_stSub;

    /* check if REINIT is the active transition job */
    if (DSMAUX_stTranGlbJob == DSM_TRAN_REINI)
    {
        /* process DSM reInit state machine
         * DSMAUX_StartTranRun(DSM_TRAN_REINI) must be within
         */
        if (DSM_ReInit() > 0u)
        {
            /* if finished, reset post drive state for this new cycle */
            DSM_stPostDrive = DSM_PSTDRV_IDLE;
            /* reset SyC request coordination */
            DSMAUX_stSycPostDrvReq    = DSM_SYC_NO_REQ;
            DSMAUX_stPostDrvProc      = DSM_SYC_NO_REQ;


            DSMAUX_TeminateTranJob(DSM_TRAN_REINI);

            /* Signalize ASW that initialization is finished and DSM is ready: */
            DSM_TripChgFinshd = TRUE;
        }
    }
    /* check if REINIT request must be set */
    else if (
               ((DSM_stPostDrive != DSM_PSTDRV_IDLE) && (DSM_stPostDrive != DSM_PSTDRV_BLOCKED)
                 && (stSyc == (uint8)SYC_DRIVE))
            )
    {
        DSMAUX_AddTranReq(DSM_TRAN_REINI);

        /* block further post drive handling as long as reinit is not finished */
        DSM_stPostDrive = DSM_PSTDRV_BLOCKED;
    }

    else
    {
        ; /* misra */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif /* DSMBAS_REINIMETHSELN_SC == 0 */



/**
 ****************************************************************************************************
 * This process handles the reinitialisation of DSM in a single step within the IniDrv task, if
 * configured so in the project by setting DSMBAS_REINIMETH_SC == 1. This must be scheduled in the
 * OS_IniDrv_Task which is executed by the OS during transition from Post- or Pre-Drive to Drive
 * mode without a reset.
 *
 * All reinitialization is done at once, so this would need some CPU time.
 *
 * This process must not intersect with cooperative DSM central actor (incl. FCM clear task).
 * The central transition concept must ensure that all cooperative DSM processes + FCM clear task
 * are suspended(/completed) if they are currently active and only then this process is called. It
 * must also be ensured that none of the DSM processes (cyclic or otherwise) are executed when the
 * below process is running in IniDrv.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if(DSMBAS_REINIMETHSELN_SC == 1) /* DSM reinit in a single step within IniDrv task */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAux_Proc_IniDrv(void)
{

#if (DSMAUX_NUM_TRAN_REQ != 3)
    #error >>>> DSMAux_Proc_IniDrv supports only the satellite requests Idle, ReInit and Clear!!
#endif


    uint8 stTranGlbJob;     /* Local variable to buffer the current transition job */
    uint8 stPostDrv;        /* Local variable to buffer the current postdrive status */

    /* If entering IniDrv from PostDrive or if "change-of-mind" detected during PreDrive (It is not
    interesting to DSM when IniDrv is entered from state PreDrive during PowerOn/Reset ) */
    if(    (SyC_stSub == (uint8)SYC_POSTDRIVE)
        || ((SyC_stSub == (uint8)SYC_PREDRIVE) && (DSM_stPostDrive != (uint8)DSM_PSTDRV_IDLE)))
    {
        /* Initialisation */
        stTranGlbJob = DSM_TRAN_IDLE;
        stPostDrv = DSM_PSTDRV_IDLE;

        DSMAux_stIniDrv = TRUE;         /* Indicate that DSM-IniDrv phase entered */

        /*******************************************************************************************
         * STEP 1: Finish any already started clear process                                        *
         ******************************************************************************************/

        /* If Clear transition was in progress, handle it appropriatelyt before starting
         * with ReInit transition. */
        if (DSMAUX_stTranGlbJob == DSM_TRAN_CLEAR)
        {
            /* The below condition checks if the clear task has already been activated */
            if(DSMAUX_stClrProc != DSM_CLEAR_IDLE)
            {
                /*  If the task was executed in its completeness, without skipping the ASW part */
                if(DSMAUX_stClrTaskFin == 1u) /* atomic access, no lock required */
                {
                    do
                    {
                        /* since the cooperative DSM processes are suspended during IniDrv, we
                         * "schedule" the clear request handler manually to complete the already
                         * started clear process before starting with the reinit */
                        DSMAUX_Clear_Proc();

                    } while (DSMAUX_stClrProc != DSM_CLEAR_IDLE);
                }
                else
                {
                    /* DSM_Clear_Task is already activated. However, it may or may not have been
                     * actually scheduled by the OS. Even if it has already been scheduled, it
                     * would have run by skipping the DSM and ASW processes, so no irreversible
                     * changes are done yet. Thus, we don't do anything here and just handle the
                     * clear request in the new cycle after IniDrv is finished and the ASW starts
                     * again. The output DSMAUX_stDsmClrActv will remain set until the clear
                     * request is actually completed, in the next cycle after IniDrv. */
                }
            }
            else
            {
                /* Clear task was dispatched from the central transition coordinator, but it is
                 * not yet taken up by the clear process. Since the clear process is not executed
                 * during IniDrv, it will continue normally only after the IniDrv handling is
                 * complete. So, we have nothing special to do here. */
            }

            /* Remember the current status if the clear tranistion was still in progress so that it
             * can be restored again after completing the ReInit transition */
            stTranGlbJob = DSMAUX_stTranGlbJob;
            stPostDrv = DSM_stPostDrive;

            /* over-write any existing clear transition job to enable starting Reinit transition
             * in the next step */
            DSMAUX_stTranGlbJob = DSM_TRAN_IDLE;
        }


        /*******************************************************************************************
         * STEP 2: Perform the Reinit transition handling                                          *
         ******************************************************************************************/

        /* If already a ReInit transition is in progress */
        if (DSMAUX_stTranGlbJob == DSM_TRAN_REINI)
        {
         
            /* Should NEVER be reached. Not worth even creating a monitoring entry, so we just
             * continue with completing the reinit transition that is already in progress */
        }
        else if (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)    /* expected use case */
        {

            /***************************************************************************************
             * STEP 2 Part A: If Postdrive was not reached, then do some necessary Postdrive       *
             * actions before starting with Reinit transition                                      *
             * 1. Evaluating DSMAux triggers (within DSMAUX_PostDrv_Proc)                          *
             * 2. Update of driving cycle status (within DSMAUX_PostDrv_Proc                       *
             * 3. Update of 40WUC counter for exernal ECUs (within DSMAUX_PostDrv_Proc)            *
             * 4. Copying DDRC counters from RAM to ENVRAM (within DSMAUX_PostDrv_Proc)            *
             * 5. Update of PDTCs to EEP (within DSMAUX_PostDrv_Proc and DFES_PdtcWrite)           *
             **************************************************************************************/

            /* If the IniDrv was started even before DSM had started "postdrive handling" :-
             * a. DSM_PSTDRV_IDLE possible if a clear request had blocked the postdrive handling and
             *    the clear task executed before IniDrv was reached. In this case, the clear
             *    operation is run to completeness in the above section (Step 1) which ends up in
             *    DSM_PSTDRV_IDLE.
             * b. DSM_PSTDRV_BLOCKED possible if a clear request had blocked the postdrive handling
             *    but the clear task was not executed before IniDrv was reached. In this case, the
             *    clear operation is run to completeness only after the IniDrv is finished (Step 1
             *    above does no action) which leads to state DSM_PSTDRV_BLOCKED here. */
            if((DSM_stPostDrive == DSM_PSTDRV_IDLE) || (DSM_stPostDrive == DSM_PSTDRV_BLOCKED))
            {
                /* release postdrive handling so that the following call to DSMAUX_PostDrv_Proc()
                 * works */
                DSM_stPostDrive = DSM_PSTDRV_IDLE;

                /* Since DSM cyclic tasks are no longer running in IniDrv, we need to simulate
                 * at least some steps which are performed during the postdrive in order to ensure
                 * correctness when doing the reinit transition next */
                DSMAUX_stSycPostDrvReq = DSM_SYC_PSTDRV_BGN;
                DSMAUX_PostDrv_Proc();

                /* Since cyclic DSM processes are no longer running during IniDrv, we must
                 * manually trigger DFES to update EEP. The request for EEP update is set
                 * within DSMAUX_PostDrv_Proc() which is called above */
                DFES_PdtcWrite();
            }

            DSM_stPostDrive = DSM_PSTDRV_BLOCKED; /* Prevent further postdrive handling */

            /* Request a new reinit transition job: */
            DSMAUX_AddTranReq(DSM_TRAN_REINI);

            /* Since the central coordinator is not running during IniDrv, we dispatch the ReInit
             * transition request manually here after ensuring above that no other central
             * transition action is currently in progress (DSMAUX_stSatGlbJob == DSM_SAT_IDLE). */
            DSMAUX_SetTranJob(DSM_TRAN_REINI);
        }
        else
        {
            /* MISRA is a crybaby */
        }

        /*******************************************************************************************
         * STEP 2 Part B: Perform the actual Reinit tranistion                                     *
         ******************************************************************************************/

        /* proceed through all DSM ReInit states via DSM_ReInit() calls */
        while (DSM_ReInit() == 0u)
        {
            ; /* nothing to do here */
        }


        /* reset SyC request coordination */
        DSMAUX_stSycPostDrvReq    = DSM_SYC_NO_REQ;
        DSMAUX_stPostDrvProc      = DSM_SYC_NO_REQ;
        /* transition is finished, restore the status to the previous value  */
        DSM_stPostDrive = stPostDrv;

        DSMAUX_TeminateTranJob(DSM_TRAN_REINI);

        /* Signalize ASW that reinitialization is finished and DSM is ready: */
        DSM_TripChgFinshd = TRUE;

        /* If clear transition was in progress when this process was entered, then it might be
         * necessary to restore the transition job to original value so that the clear handling
         * can proceed as usual next. The initialisation value of DSM_TRAN_IDLE for stTranGlbJob
         * ensures that no unintended harm is done */
        DSMAUX_SetTranJob(stTranGlbJob);

        DSMAux_stIniDrv = FALSE;    /* Exiting the DSM IniDrv phase */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif  /* DSMBAS_REINIMETHSELN_SC == 1 */


/**
 ***************************************************************************************************
 * This function returns the current [re]initialization status of DSM
 *
 * This function can be called at any time.
 * Makes sense however only for DSM ReInit parallel to normal operation  Means:
 * - no DSM ReInit in OS_IniDrv_Task active,
 * - no Reset at ReInit (SYC_T15POSTPREDRV_SWRST_SY == 0)
 *
 *
 * \param      void
 * \return
 *             DSM_INITIALIZING (=1)    - during initialization
 *             DSM_DONE_INIT    (=2)    - initialization done
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetInitState(void)
{
    uint ret_val;

    if ((uint) DSM_stReInit == DSM_REINIT_IDLE)
    {
        ret_val = DSM_DONE_INIT;
    }
    else
    {
        ret_val = DSM_INITIALIZING;
    }
    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

