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

/*
 ***************************************************************************************************
 * Process prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_DSMClearTaskEnd_Proc_DSM_Clear(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc_TranCoorn(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* DSMAux_stTran* variables are serialized by protocoll:
 *
 * DSMAUX_stTranGlbJob assures only one user of transition mechanism (acts as semaphore)
 * see SetTranJob() / TeminateTranJob()
 *
 * StartTranRun() activates the global transition run on DFC states.
 * DSMAUX_TranFct() does the individual DFC transitions.
 * DSMAUX_Proc_TranCoorn() processes the global run request.
 * DSMAUX_IsTranRunFinished() returns TRUE when all individual DFC transitions have been processed.
 *
 */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* only cooperative (serialized central DSM actor) access to DSMAUX_stTranGlb* is allowed */
uint8 DSMAUX_stTranGlbJob;
uint8 DSMAUX_stTranGlbRun;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

/* DSMAUX_stTranReq is protected to make transition request reset safe
 * an interrupted request will be repeated later after init
 */
MEMLAY_USE_PROTRAM(uint8, DSMAUX_stTranReq[DSMAUX_NUM_TRAN_REQ]); /* could be reduced to a bitfield */

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DSMAUX_stClrProc;
uint8 DSMAUX_stClrTaskFin;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


/**
 ***************************************************************************************************
 * DSMAUX_TranFct() processes the central transition event for each DFC.
 * The serialization takes place within the single DFC transition function (via TryAndRollback)
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_TranFct(void)
{
    if ( DSMAUX_stTranGlbRun != 0u )
    {
        /* there is a global run request */

        /* idxDfc is logically limited to the number of dfcs (uint16),
         * uint32 is only temporary necessary because of the dfcStart / dfcEnd arithmetic
         * */
        uint32 idxDfc;
        uint32 dfcStart;
        uint32 dfcEnd;
        static uint16 DFC_idxDfcTrans = 0; // init value is set only once for static variables
        uint8  myJob;


        myJob  = DSMAUX_stTranGlbJob;

        /* compute start/end DFC index for DFC array portion to process this step */
        dfcStart = (uint32)DFC_idxDfcTrans + 1uL;
        dfcEnd = SrvB_Min_U32((uint32)dfcStart + (uint32)DFC_REINIT_MAX_DFC_PER_STEP, (uint32)DSM_NUM_DFC_MAX);

        for (idxDfc=dfcStart; idxDfc < dfcEnd; idxDfc++)
        {
            switch (myJob)
            {
                case DSM_TRAN_REINI:
                {
                    DSMAUX_ReInitDfcSerialized((uint16)idxDfc);
                    break;
                }
                case DSM_TRAN_CLEAR:
                {
                    DSMAUX_ClearDfcSerialized((uint16)idxDfc);
                    break;
                }
                default:
                {
                    /* should not happen */
                    break;
                }
            }
            /* idxDfc is logically limited to the number of dfcs,
             * uint32 is only temporary necessary because of the dfcStart / dfcEnd arithmetic
             * */
            DFC_idxDfcTrans = (uint16)idxDfc;
        }

        if (dfcEnd >= DSM_NUM_DFC_MAX)
        {
            /* init next request processing */
            DFC_idxDfcTrans = 0;

            /* Reset global run request here, because it would be too late at DSMAUX_Proc_TranCoorn(),
             * if next DSMAUX_TranFct() call took place before DSMAUX_Proc_TranCoorn().
             * It also speeds up the result of DSMAUX_IsTranRunFinished().
             *  */
            DSMAUX_stTranGlbRun = 0;
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DSMAUX_Proc_TranCoorn() processes the queued transition jobs.
 * The scheduling must be cooperative (serialized central DSM actor) because of DSMAUX_stTranGlbJob.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Proc_TranCoorn(void)
{
    /* cyclic calls of DSMAUX_TranFct() */
    DSMAUX_TranFct();

    if ((DSMAUX_stTranGlbJob == DSM_TRAN_IDLE))
    /* no current transition job, check for new reqests */
    {
        uint8 reqLoop;
        for (reqLoop = DSMAUX_FIRST_TRAN_REQ; reqLoop < DSMAUX_NUM_TRAN_REQ; reqLoop++)
        {
            /* simple priorisation by the job numbers */
            if (DSMAUX_stTranReq[reqLoop] > 0u)
            {
                DSMAUX_SetTranJob(reqLoop);
                break;
            }
        }
    }
    else
    {
        ; /* misra */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DSMAUX_AddTranReq() stores a transition request for later processing.
 *
 * \param      newJob to place using index coding
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_AddTranReq(uint8 newJob)
{
    if (newJob > DSM_TRAN_IDLE)
    {
        /* store a new transition request
         * do not care if the request is already set:
         * DSM merges multiple reInit request to one.
         * DFES_stClearOrder already prevents multiple clear requests.
         * Locks are not necessary.
         * */
        DSMAUX_stTranReq[newJob] = 1;
    }
}


/**
 ***************************************************************************************************
 * DSMAUX_SetTranJob() sets a transition job to process. Only one job can
 * be active at a time.
 * Only calls from cooperative and serialized processes/task are allowed!
 *
 * DSM uses the jobs to separate the system transitions completely,
 * the dfc state transitions and the central reset actions.
 * A placed job cannot be removed.
 *
 * \param      newJob to place
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DSMAUX_SetTranJob(uint8 newJob)
{
    /* is already assured by caller DSMAUX_Proc_TranCoorn() */
    if (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)
    {
        DSMAUX_stTranGlbJob = newJob;
    }
}


/**
 ***************************************************************************************************
 * DSMAUX_StartTranRun() activates the individual DFC transition processing.
 * The job to start must have been placed before by DSMAUX_SetTranJob().
 *
 *
 * \param      placedJob
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DSMAUX_StartTranRun(uint8 placedJob)
{
    PARAM_UNUSED(placedJob); /* no protocoll verification against DSMAUX_stTranGlbJob */
    DSMAUX_stTranGlbRun = 1;
}


/**
 ***************************************************************************************************
 * DSMAUX_IsTranJobFinished() checks for (DSMAUX_stTranGlbRunReq==0) which should be set
 * by DSMAUX_TranFct()-->DSMAUX_Proc_TranCoorn() after all DFCs have been handled.
 *
 *
 * \param      startedRun
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
bool DSMAUX_IsTranRunFinished(uint8 startedRun)
{
    PARAM_UNUSED(startedRun); /* no protocoll verification against DSMAUX_stTranGlbJob */
    return (DSMAUX_stTranGlbRun==0u);
}


/**
 ***************************************************************************************************
 * DSMAUX_TeminateTranJob() releases the transition mechanism for the next system request.
 * Only calls from cooperative and serialized processes/task are allowed!
 *
 *
 * \param      finishedJob
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DSMAUX_TeminateTranJob(uint8 finishedJob)
{
    /* terminate 1st) the request,  2nd) the global job, order is important see DSMAUX_Proc_TranCoorn() */
    if (finishedJob > DSM_TRAN_IDLE) // DSM_TRAN_IDLE is 0
    {
        /* no protocoll verification against DSMAUX_stTranGlbJob */
        DSMAUX_stTranReq[finishedJob] = 0;
    }
    DSMAUX_stTranGlbJob = DSM_TRAN_IDLE;

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Do reInit handling for one particular dfc implying no parallel reports of that dfc.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
void DSMAUX_ReInitDfcSerialized(uint16 numDfc)
{
    /* this function is derived from DSMDFC_ReInit() and so we may place it at dfc_init.c */
    DFC_ReInitDfcSerialized(numDfc);
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END


/**
 ***************************************************************************************************
 * Do clear handling for one particular dfc implying no parallel reports of that dfc.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
void DSMAUX_ClearDfcSerialized(uint16 numDfc)
{
    DFES_ClearDfcSerialized(numDfc);
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END


/**
 ***************************************************************************************************
 * DSMAUX_Clear_Proc() replaces the DFES_Clear() handling because the transition concept requires
 * cyclic coordination. In case of runtime problems we can move this process to the
 * fastest cooperative raster.
 *
 * This process must be treated as part of ASW to ensure that it is "skipped" during IniDrv even if
 * the task itself was executed.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Clear_Proc(void)
{
    /* Protocoll for clear requests:
     * 1st) reserve DFES_stClearOrder
     * 2nd) DSMAUX_AddTranReq(DSM_TRAN_CLEAR)
     * The processing is postponed and DFES_stClearOrder is blocked
     * until transition job is free to process clear.
     */
    if(DSMAUX_stTranGlbJob == DSM_TRAN_CLEAR)
    {
        switch (DSMAUX_stClrProc)
        {
            case DSM_CLEAR_IDLE :
            {
                SET_DSMAUX_stDsmClrActv;
                DSMAUX_stClrTaskFin = 0;

                /* Delay postdrive handling until clear is completed to avoid DSM data being
                 * updated when it might be written to NVRAM */
                DSM_stPostDrive = DSM_PSTDRV_BLOCKED;

                DFES_ActvClrTsk();

                DSMAUX_stClrProc = DSM_CLEAR_DINH_TRAN_PART1;
                break;
            }

            case DSM_CLEAR_DINH_TRAN_PART1 :
            {
                /* handle part1 DINH trip transition */
                if(DINH_TranFct(DINH_ST_TRAN_PART1) != FALSE)
                {
                    DSMAUX_stClrProc = DSM_CLEAR_TRAN_START;
                }
                break;
            }

            case DSM_CLEAR_TRAN_START :
            {
                /* busy waiting until OS_DSM_Clear_Task has finished */
                if (DSMAUX_stClrTaskFin > 0u)
                {
                    DSMAUX_StartTranRun(DSM_TRAN_CLEAR);

                    DSMAUX_stClrProc = DSM_CLEAR_TRAN_END;
                }
                else
                {
                    /* When (i) The DSM_Clear_Task and IniDrv_Task run on different cores
                     * and (ii) IniDrv_Task executed between activating the DSM_Clear_Task
                     * and it actually being scheduled by the OS,
                     * then it is possible that the clear task was executed but no process
                     * within it was run (due to being marked as belonging to ASW). In this
                     * case, we must activate the DSM_Clear_Task again before proceeding
                     * with next steps. */
                    if(DFES_IsClrTskActv() == FALSE)
                    {
                        /* Reactivate the task since the previous activation is already serviced
                         * by the OS but DSM processes in it were skipped */
                        DFES_ActvClrTsk();
                    }
                }
                break;
            }

            case DSM_CLEAR_TRAN_END :
            {
                /* busy waiting until transitions have finished */
                if (!(DSMAUX_IsTranRunFinished(DSM_TRAN_CLEAR)))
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
                    DFES_SetScanAllEntriesReq();
                    DSMAUX_stClrProc = DSM_CLEAR_DINH_TRAN_PART2;
                }
                break;
            }

            case DSM_CLEAR_DINH_TRAN_PART2 :
            {
                /* handle part2 DINH trip transition */
                if(DINH_TranFct(DINH_ST_TRAN_PART2) != FALSE)
                {
                    DSMAUX_stClrProc = DSM_CLEAR_END;
                }
                break;
            }

            case DSM_CLEAR_END :
            {
                /* busy waiting until DFES entry transitions have finished */
                if (!(DFES_IsScanAllEntriesReqFinshd()))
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
                else
                {

                    /***************************************
                     * do the final central clear stuff
                     ***************************************/

                    /* reset the readiness */
                    DSMRdy_ClearProc();

                    #ifdef DSM_CONF_SUP_DFC_STCLCT
                      #if (DSM_CONF_SUP_DFC_STCLCT == 1)
                        #if (DSM_CONF_SUP_DFC_CTTSTD == 1)
                    DFC_ctTstdTmp = 0; /* Reset during the clear request */
                    DFC_ctTstd = 0;
                        #endif
                      #endif
                    #endif

                    /* reset first / most recent - failed/confirmed ISO14229 DTC    */
                    /* DFES entry and global variables should be handled by DFES maybe new internal APIs */

                    DFES_ISOFrstFailDFC = DFC_UNUSED; /* lock would be necessary if uint16 access was not atomic */
                    DFES_ISORcntFailDFC = DFC_UNUSED; /* lock would be necessary if uint16 access was not atomic */

                    DFES_ISOFrstCnfDFC = DFC_UNUSED;
                    DFES_ISORcntCnfDFC = DFC_UNUSED;

                    /* reset DIUMPR states based on (now reseted) service$07 visibilities */
                    /* reset IUMPR driving cycle conditions (newly to fullfill after any clear request) */
                    DIUMPR_FcmClear();

                    DFES_StrDltCnt();   /* store EEPROM delete counter to ENVRAM location */

                    /*
                     * finalize the state machine
                     */
                    DSM_LCK_START();
                    /*If there was a list clear request for all listed DTCs or for DTCGROUP or DTCORIGIN clear, then after the end of clear,reset the List counter*/
                    if (    ((uint)DFES_stClearOrder == DFES_CLEAR_LIST)
                          ||((uint)DFES_stClearOrder == DFES_CLEAR_LIST_DTCORIGIN)
                          ||((uint)DFES_stClearOrder == DFES_CLEAR_LIST_DTCGROUP))
                    {
                        DFES_ClrListCnt = 0;
                    }
                    DFES_stClearOrder = DFES_CLEAR_IDLE;
                    DSM_LCK_END();

                    DSMAUX_TeminateTranJob(DSM_TRAN_CLEAR);

                    DSMAUX_stClrProc = DSM_CLEAR_IDLE;

                    /* Clear "DfcInNewTrip" for all dfcs.
                     * The information is only required by DINH
                     * so no locking is required here.
                     *  */
                    DFC_ClrAllDfcInNewTrip();

                    DSM_stPostDrive = DSM_PSTDRV_IDLE; /* Release postdrive handling */

                    CLR_DSMAUX_stDsmClrActv;
                }
                break;
            }

            default :
            {
                DSMAUX_stClrProc = DSM_CLEAR_IDLE;
                DSM_LCK_START();
                DFES_stClearOrder = DFES_CLEAR_IDLE;
                DSM_LCK_END();
                DSMAUX_TeminateTranJob(DSM_TRAN_CLEAR);

                DSM_stPostDrive = DSM_PSTDRV_IDLE; /* Release postdrive handling */

                CLR_DSMAUX_stDsmClrActv;
                break;
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DSMAUX_DSMClearTaskEnd_Proc_DSM_Clear must be last process of OS_DSM_Clear_Task
 *
 * The process detects when OS_DSM_Clear_Task has finished.
 *
 * This process must be treated as part of ASW to ensure that it is "skipped" during IniDrv even if
 * the OS_DSM_Clear_Task itself was executed.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_DSMClearTaskEnd_Proc_DSM_Clear(void)
{
    DSMAUX_stClrTaskFin = 1;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
