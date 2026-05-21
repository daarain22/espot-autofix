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


/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - inhibit handler: monitoring of inhbit conditions.
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h" /* Project definitions                                                      */
#include "dinh_inf.h"



/* Support for forced inhibit/release of FIds via calibration is not supported in MDG1            */
#ifdef DSM_INHRLS_SY
#if (DSM_INHRLS_SY > 0)
    #error >>>> The feature to change FId permission state via calibration is requested by setting \
                DSM_INHRLS_SY != 0. But this feature is no longer supported in MDG1 and is made obsolete!!
#endif
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define INH_MON_INIT_STATE      (0u)
#define INH_MON_FCM_SCAN        (DSM_ctCfgDSQMax)
#define INH_MON_CHKPNT_WAIT     (0xFFFEu)
#define INH_MON_EVAL_STATE      (0xFFFFu)

/* FIDs scanned in one run */
#define INH_MON_MAXFIDS         (128u)
#define INH_MON_MAXFIDS_LOCK     (32u)

/* macro to set FID specific inhibit cause - optional */
#if (DSM_CONF_SUP_DINH_XWHY == 1)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define  SET_XWHY(numFId, numInhibit) (DINH_xWhy[(numFId)] = (numInhibit))
#else
#define  SET_XWHY(numFId, numInhibit)
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* not static because of extern declaration and measurement */
/* Count number of corrections happened due to the monitoring,
 * this allows to recognize problems in the inhibit handler */
uint16   DINH_ctMonCorr;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END


#if (DSM_CONF_FIDOBSV == 1)
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
static uint8   DINH_idxObsvRls;       /* next free index in DINH_xFIDObsvRls_mp                          */
static uint8   DINH_idxObsvInh;       /* next free index in DINH_xFIDObsvInh_mp                          */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
static uint16  DINH_idxInhSrcFrzRls;  /* index of inhibit source to evaluate after timer delay           */
static uint16  DINH_idxInhSrcFrzInh;  /* index of inhibit source to evaluate after timer delay           */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__RAM__s16__START
static SrvB_SWTmrS16 DINH_PageTmrRls; /* paging timer for DINH_xFIDObsvRls_mp                            */
static SrvB_SWTmrS16 DINH_PageTmrInh; /* paging timer for DINH_xFIDObsvInh_mp                            */
__PRAGMA_USE__dsm__1_5ms__RAM__s16__END
#endif

/*Variables to indicate the objects that are already scanned during the current cycle of the monitoring
  which is used by the other functions (DFC, DSQ, DFES) to determine whether update of dirty flag is
  required */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
uint16 DINH_numInhSrcScnd;  /* Indicating the DFC/DSQ ID that is already scanned by monitoring */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* Flag to indicate reset request in order to start a new monitoring cycle */
static bool    DINH_stMonRstReq;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DINH_ObsvAddEntryInh(uint16 numInhSrc, uint16 idxInhibit);
static void DINH_ObsvAddEntryRls(uint16 numInhSrc, uint16 idxInhibit);
static bool DINH_ObsvClrUnusedInh(void);
static bool DINH_ObsvClrUnusedRls(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Monitoring of the inhibit status of all FId to recognize inconsistencies caused by
 * calibration changes or RAM instabilities.
 *
 * This function is called by the background task. During each call only one check/qual. is
 * processed.
 *
 * The monitoring is able to detect and correct all inhibit reasons except for the Trip based inhibit
 * limits. This is because the trip condition is encoded into a separate bit of the FId status and
 * monitoring that would need additional resources.
 *
 * Furthermore measurement values are generated which allow to document the inhibit reason for
 * a fid
 *
 * \param            void
 * \return           void
 * \retval           void
 * \retval
 * \seealso
 * \usedresources    fid status and counter array, conflicts are locked by interrupt disable
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_MonInh_Proc(void)
{
    uint32  allLimits;    /* buffer for all inhibit Limits                                        */
    uint32  inhMaskLimit; /* unencoded inhibit mask (of a fid)                                    */
    uint32  stCheck;      /* buffer for actual status of check (DFC, DSQ, DFES)                   */
    uint16  idxInh;       /* loop index for inhibit matrix                                        */
    uint16  idxFId;       /* FId number                                                           */
    uint16  idxStart;     /* start index of loop in sub-state                                     */
    uint16  stFId;        /* buffer for calculated FId state                                      */
    uint16  loopLimit;    /* limit for for loop (to export computation out of loop)               */
    uint16  idxLoop;      /* Loop index                                                           */
    uint16  idxDFC;       /* Buffer for the DFC number                                            */

    __PRAGMA_USE__dsm__1_5ms__RAM__x16__START
    static uint16   DINH_ctMonLoop; /* Loop counter for inhibit monitoring                        */
    static uint16   DINH_subSt;     /* Sub-state used to split the FId scanning                   */
    static uint16   DINH_idxFES;    /* static identifier to monoitor DINH relevant DFES entries   */
    #if (DSM_CONF_FIDOBSV == 1)
    static uint16  DINH_idxFIDObsv; /* index of FID to observe                                    */
    #endif
    __PRAGMA_USE__dsm__1_5ms__RAM__x16__END


    if(DINH_stMonRstReq != FALSE)
    {
        DINH_ctMonLoop =  0;
        DINH_subSt = 0;
        DINH_idxFES = 0;

        /* Begin lock */
        DSM_LCK_START();

        /* The results of the previous scan phase are now forotten, so must be the marker  */
        DINH_numInhSrcScnd = 0;

        /* End lock */
        DSM_LCK_END();

        #if (DSM_CONF_FIDOBSV == 1)
        DINH_idxInhSrcFrzRls = 0;
        DINH_idxInhSrcFrzInh = 0;
        DINH_idxObsvRls = 0;
        DINH_idxObsvInh = 0;
        #endif

        DINH_stMonRstReq = FALSE;
    }


    if(DSMAUX_stTranGlbJob == DSM_TRAN_IDLE) /* Monitoring only when no transition is active */
    {
        /* first update the pointers to the calibration parameters */
        DINH_SetCalPt();

        #if (DSM_CONF_FIDOBSV == 1)
        /* if calibration changed */
        if(DINH_idxFIDObsv != DINH_xFIDObsv_C)
        {
            /* copy new application value into local buffer */
            DINH_idxFIDObsv = DINH_xFIDObsv_C;

            /* Reset the observer arrays to start newly */
            for (idxLoop = 0; idxLoop < DSM_CONF_SIZE_FIDOBSV_INH ; idxLoop++ )
            {
                DINH_xFIDObsvInh_mp[idxLoop] = 0u;
            }
            for (idxLoop = 0; idxLoop < DSM_CONF_SIZE_FIDOBSV_RLS ; idxLoop++ )
            {
                DINH_xFIDObsvRls_mp[idxLoop] = 0u;
            }

            SrvB_StopSWTmrS16(&DINH_PageTmrRls);
            SrvB_StopSWTmrS16(&DINH_PageTmrInh);
            DINH_idxObsvRls = 0;
            DINH_idxObsvInh = 0;
        }


        /* Check if the FID is not inhibited till end of trip */
        if ((DINH_stFId[DINH_idxFIDObsv] & DINH_TRIPPRM_MSK) > 0u)
        {
            /* check if timer for update of DINH_xFIDObsvRls_mp running and elapsed */
            if (!SrvB_TestSWTmrS16(&DINH_PageTmrRls))
            {
                if (SrvB_DiffSWTmrS16(&DINH_PageTmrRls) > (sint16)DINH_tiUpdObsv_C)
                {
                    /* check for resumption after paging delay. The second part of the condition is because
                     * all the FCM entries are scanned in a single state, without a change in DINH_ctMonLoop */
                    if((DINH_ctMonLoop == DINH_idxInhSrcFrzRls)
                            || ((DINH_ctMonLoop == INH_MON_FCM_SCAN) && (DINH_idxInhSrcFrzRls >= DSM_ctCfgDSQMax)))
                    {
                        /* stop timer -
                         allow insertion of releasing inhibit sources (start next page) */
                        SrvB_StopSWTmrS16(&DINH_PageTmrRls);
                    }
                }
            }

            /* check if timer for update of DINH_xFIDObsvInh_mp running and elapsed */
            if (!SrvB_TestSWTmrS16(&DINH_PageTmrInh))
            {
                if (SrvB_DiffSWTmrS16(&DINH_PageTmrInh) > (sint16)DINH_tiUpdObsv_C)
                {
                    /* check for resumption after paging delay. The second part of the condition is because
                     * all the FCM entries are scanned in a single state, without a change in DINH_ctMonLoop */
                    if((DINH_ctMonLoop == DINH_idxInhSrcFrzInh)
                            || ((DINH_ctMonLoop == INH_MON_FCM_SCAN) && (DINH_idxInhSrcFrzInh >= DSM_ctCfgDSQMax )))
                    {
                        /* stop timer -
                        allow insertion of currently inhibiting sources (start next page) */
                        SrvB_StopSWTmrS16(&DINH_PageTmrInh);
                    }
                }
            }
        }
        #endif

        if(DINH_ctMonLoop == INH_MON_INIT_STATE)       /* init all variables for a new check cycle  */
        {
            /* first pass of background function  - used for initialization   */
            /* compute current loop partition to handle in one call */
            if (DINH_subSt == 0u)
            {
                idxStart = 1;

                /* Reset the complete DINH_InhMonScan[] array at once since it need not be under lock */
                for(idxLoop = 0; idxLoop < ((DSM_NUM_INH_MAX / 16u) + 1u); idxLoop++)
                {
                    DINH_ClrInhByMonWord(idxLoop);
                }

                /* Clear marker to be safe so that the FCM scanning starts from first line */
                DINH_idxFES = 0;

                /* Reset the marker to be safe here (even thought it was already cleared at the end of EVAL */
                DINH_numInhSrcScnd = 0;

            }
            else
            {
                idxStart = DINH_subSt;
            }

            DINH_subSt = (uint16)idxStart + (uint16)INH_MON_MAXFIDS;

            if (DINH_subSt > DSM_ctCfgFIdMax)
            {
                DINH_subSt = DSM_ctCfgFIdMax;
            }

            /* first reset dirty and inhibit found flag within all counters  */
            for(idxFId = idxStart; idxFId < DINH_subSt; ) // increment is at inner loop
            {
                /* Even in case of 2 ECU systems, it is not necessary to update the dirty flags
                   conditionally, based on the relevance of FId for the computation. It is sufficient
                   to handle this check in the EVAL state or even better, mark the dirty flags for all
                   the computation-irrelevant FIds so that they are automatically excluded by EVAL phase
                */

                uint16 idxLck;

                /* do a limited number of actions per lock */
                DSM_LCK_START();
                for (idxLck = 0; ((idxLck < INH_MON_MAXFIDS_LOCK)&&(idxFId < DINH_subSt)); idxLck++)
                {
                    /* Reset the dirty flags (mark as unchanged) */
                    DINH_stFId[idxFId] |= (uint16)(DINH_MON_UNCHG_MSK);

                    /* increment outer loop index */
                    /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
                    idxFId++;
                }
                DSM_LCK_END();
            }

            /* check if DINH_subSt handling has finished */
            if (DINH_subSt >= DSM_ctCfgFIdMax)
            {
                DINH_subSt = 0;

                /* switch to scan DFCs, ..., DSQs ... */
                DINH_ctMonLoop = 1;
            }
        }
        else if(DINH_ctMonLoop < DSM_ctCfgDFCMax)      /* if inhibit source is fault check       */
        {
            /* test for one fault check whether it inhibits a FId, if this is true, remember it in
               DINH_InhMonScan[] */

            /* Get from the inhibit pointer array the start and end value of the loop based on the
                check id/nr. The check number can be used direct for addressing
                because the inhibit pointers contain a fill element at the begin                 */
            loopLimit = DINH_numOffset[DINH_ctMonLoop + 1u];

            DSM_LCK_START();

            /* Update DINH_numInhSrcScnd before taking the copy of DFC state */
            DINH_numInhSrcScnd = DINH_ctMonLoop;

            /* Take a copy of the DFC status */
            stCheck = DFC_st[DINH_ctMonLoop];

            DSM_LCK_END();

            /* compute all possible inhibit reasons of the currently regarded DFC                */
            allLimits = DINH_EncodeInhibDFCState(stCheck);

            for
            (
                /* from start of current check up to start of next check */
                idxInh = DINH_numOffset[DINH_ctMonLoop]
              ; idxInh < loopLimit
              ; idxInh++
            )
            {

                /* get the number/id of the assigned FId */
                idxFId = DINH_adFId[idxInh];

                /* If FId assigned */
                if(idxFId > 0u)
                {
                    /* get current inhibit mask */
                    inhMaskLimit = (uint32)(1uL << DINH_GetInhLimits(idxInh));

                    /* If active inhibit reason found */
                    if ((allLimits & inhMaskLimit) > 0uL)
                    {
                        /* set flag - remember that this FId must be inhibited */
                        DINH_SetInhByMon(idxFId); /* No lock required */

                        /* If not inhibited by trip limit */
                        if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                        {
                            /* store id/number of inhibit source into optional measurement point  */
                            SET_XWHY(idxFId,DINH_ctMonLoop);

                            #if (DSM_CONF_FIDOBSV == 1)
                            /* optional documentation in measurement values - FID Observer            */
                            if(idxFId == DINH_idxFIDObsv)
                            {
                                DINH_ObsvAddEntryInh(DINH_ctMonLoop, DINH_ctMonLoop);
                            }
                            #endif
                        }
                        else
                        {
                            /* If FId is inhibited by a trip condition, then the FId observer measurement
                             * points should be updated accordingly, ideally. However, it would be handled
                             * during the EVAL phase of the FIds and hence, not necessary to do here again
                             * to keep the code size minimal */
                        }
                    }
                    #if (DSM_CONF_FIDOBSV == 1)
                    else
                    {
                        /* If not inhibited by trip limit */
                        if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                        {
                            /* optional documentation in measurement values - FID Observer            */
                            if(idxFId == DINH_idxFIDObsv)
                            {
                                /* Process here only if the fault has no FCM entry OR the inhibit limit chosen
                                 * is not related to DFES. If this condition is not met, the release can be determined only
                                 * during the FCM scan phase and hence, the release must be handled there */
                                if((DFC_GetStMem(DINH_ctMonLoop) == 0u) || (inhMaskLimit != ((uint32)(1uL << InhLimit_Def50_Deb100_MILOn))))
                                {
                                    DINH_ObsvAddEntryRls(DINH_ctMonLoop, DINH_ctMonLoop);
                                }
                            }
                        }
                        else
                        {
                            /* If FId is inhibited by a trip condition, then the FId observer measurement
                             * points should be updated accordingly, ideally. However, it would be handled
                             * during the EVAL phase of the FIds and hence, not necessary to do here again
                             * to keep the code size minimal */
                        }
                    }
                    #endif
                }
            }

            /* Scan the next DFC if available or move to the next phase */
            DINH_ctMonLoop++;
        }
        else if(DINH_ctMonLoop < DSM_ctCfgDSQMax)                  /* it must be a signal quality */
        {
            /* check for one signal quality whether it inhibits a FId, if this is true
              remember it                                           */

            loopLimit = DINH_numOffset[DINH_ctMonLoop + 1u];

            DSM_LCK_START();

            /* Update DINH_numInhSrcScnd before taking the copy of DSQ state */
            DINH_numInhSrcScnd = DINH_ctMonLoop;

            /* Get status of the signal quality from the status array */
            stCheck = DSQ_st[DINH_ctMonLoop - DSM_ctCfgDFCMax];

            DSM_LCK_END();

            for
            (
                idxInh = DINH_numOffset[DINH_ctMonLoop]            /* from start of current qualty    */
              ; idxInh < loopLimit                                 /* to start of next quality        */
              ; idxInh++
            )
            {
                /* get the number of the assigned FId */
                idxFId = DINH_adFId[idxInh];

                /* if a FId is assigned (!= unassigned) */
                if(idxFId > 0u)
                {
                    inhMaskLimit = DINH_GetInhLimits(idxInh);

                    if(inhMaskLimit <= stCheck)   /* if FId must be locked */
                    {
                        /* Remember that this FId must be locked */
                        DINH_SetInhByMon(idxFId);

                        /* If not inhibited by trip limit */
                        if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                        {
                            /* store id/number of inhibit source into optional measurement point  */
                            SET_XWHY(idxFId,DINH_ctMonLoop);

                            #if (DSM_CONF_FIDOBSV == 1)
                            /* optional documentation in measurement values - FID Observer        */
                            if (idxFId == DINH_idxFIDObsv)
                            {
                                DINH_ObsvAddEntryInh(DINH_ctMonLoop, DINH_ctMonLoop);
                            }
                            #endif
                        }
                        else
                        {
                            /* If FId is inhibited by a trip condition, then the FId observer measurement
                             * points should be updated accordingly, ideally. However, it would be handled
                             * during the EVAL phase of the FIds and hence, not necessary to do here again
                             * to keep the code size minimal */
                        }
                    }
                    #if (DSM_CONF_FIDOBSV == 1)
                    else
                    {
                        /* Not inhibited by trip condition */
                        if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                        {
                            /* optional documentation in measurement values - FID Observer        */
                            if (idxFId == DINH_idxFIDObsv)
                            {
                                DINH_ObsvAddEntryRls(DINH_ctMonLoop, DINH_ctMonLoop);
                            }
                        }
                        else
                        {
                            /* If FId is inhibited by a trip condition, then the FId observer measurement
                             * points should be updated accordingly, ideally. However, it would be handled
                             * during the EVAL phase of the FIds and hence, not necessary to do here again
                             * to keep the code size minimal */
                        }
                    }
                    #endif
                }
            }

            DINH_ctMonLoop++;
        }
        else if(DINH_ctMonLoop == INH_MON_FCM_SCAN)   /* Scan all FCM entries */
        {
            /* If there exists an inhibit relevant entry in DFES */
            if(DFES_GetNxtInhbRlv(&DINH_idxFES, &idxDFC, &stCheck))
            {
                loopLimit = DINH_numOffset[idxDFC + 1u];

                for
                (
                    idxInh = DINH_numOffset[idxDFC]            /* from start of acutal check/qual   */
                  ; idxInh < loopLimit                         /* to start of next check/qual.      */
                  ; idxInh++
                )
                {
                    idxFId = DINH_adFId[idxInh];    /* Get the FId number */

                    /* If FId assigned */
                    if(idxFId > 0u)
                    {
                        if(DINH_GetInhLimits(idxInh) == InhLimit_Def50_Deb100_MILOn)
                        {
                            /* If entry in Debounced state and check state is faulty -> Conditions for activating
                             * the inhibit when MILOn inhibit limit is chosen */
                            if((stCheck & (DFES_STINH_ENTRY_DEBOUNCED_MSK | DFES_STINH_CHK_FLT_MSK))
                                       == (DFES_STINH_ENTRY_DEBOUNCED_MSK | DFES_STINH_CHK_FLT_MSK))
                            {
                                /* Remember that this FId must be locked */
                                DINH_SetInhByMon(idxFId);

                                /* If not inhibited by trip limit */
                                if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                                {
                                    /* store id/number of inhibit source into optional measurement point  */
                                    SET_XWHY(idxFId,idxDFC);

                                    #if (DSM_CONF_FIDOBSV == 1)
                                    /* optional documentation in measurement values - FID Observer            */
                                    if(idxFId == DINH_idxFIDObsv)
                                    {
                                        /* Only if the line was not handled already in the previous page */
                                        if((DINH_ctMonLoop + DINH_idxFES) >= DINH_idxInhSrcFrzInh)
                                        {
                                            DINH_ObsvAddEntryInh(idxDFC, (DINH_ctMonLoop + DINH_idxFES));
                                        }
                                    }
                                    #endif
                                }
                                else
                                {
                                    /* If FId is inhibited by a trip condition, then the FId observer measurement
                                     * points should be updated accordingly, ideally. However, it would be handled
                                     * during the EVAL phase of the FIds and hence, not necessary to do here again
                                     * to keep the code size minimal */
                                }
                            }
                            #if (DSM_CONF_FIDOBSV == 1)
                            else
                            {
                                if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                                {
                                    /* optional documentation in measurement values - FID Observer            */
                                    if(idxFId == DINH_idxFIDObsv)
                                    {
                                        /* Only if the line was not handled already in the previous page */
                                        if((DINH_ctMonLoop + DINH_idxFES) >= DINH_idxInhSrcFrzRls)
                                        {
                                            DINH_ObsvAddEntryRls(idxDFC, (DINH_ctMonLoop + DINH_idxFES));
                                        }
                                    }
                                }
                                else
                                {
                                    /* If FId is inhibited by a trip condition, then the FId observer measurement
                                     * points should be updated accordingly, ideally. However, it would be handled
                                     * during the EVAL phase of the FIds and hence, not necessary to do here again
                                     * to keep the code size minimal */
                                }
                            }
                            #endif
                        }
                    }
                }
            }
            else
            {
                DINH_idxFES = 0; /* Reset so that starts from first entry next time */

                /* Set a check point to detect when all "active inhibit update " are finished */
                DINH_SetFidUpdIntl();

                DINH_ctMonLoop = INH_MON_CHKPNT_WAIT; /* Move to next state */
            }
        }
        else if(DINH_ctMonLoop == INH_MON_CHKPNT_WAIT)
        {
            /* If all active inhibit updates at last check point are now completed */
            if(DINH_IsFidUpdIntlFinshd() != FALSE)
            {
                /* Move to next state which is EVAL */
                DINH_ctMonLoop = INH_MON_EVAL_STATE;
            }
        }
        else if(DINH_ctMonLoop == INH_MON_EVAL_STATE)
        {
            /* last pass - all inhibit sources checked; used to evaluate/copy results      */
            /* compare for all FId the help flags with the actual counter values and correct
             actual status if necessary and not marked dirty (dirty means that during this
             scan cycle the inhibit condition was touched by an event and so the scan result
             may be erroneous */
            /* compute current loop partition to handle in one call */
            if (DINH_subSt == 0u)
            {
                idxStart = 1;
            }
            else
            {
                idxStart = DINH_subSt;
            }


            DINH_subSt = (uint16)idxStart + (uint16)INH_MON_MAXFIDS;

            if (DINH_subSt > DSM_ctCfgFIdMax)
            {
                DINH_subSt = DSM_ctCfgFIdMax;
            }

            for(idxFId = idxStart; idxFId < DINH_subSt; idxFId++)  /* for all FIds */
            {

                /* handling for this FId only if FId is not marked as dirty (i.e, marked as unchanged),
                 * otherwise skip it */
                if((DINH_stFId[idxFId] & DINH_MON_UNCHG_MSK) > 0u)
                {
                    /* encoding inverted :
                       DINH_GetInhByMon() is set if inhibited but, DINH_CTINHSRCPRM_MSK is set if released
                       DINH_GetInhByMon()   DINH_CTINHSRCPRM_MSK         action
                            0                       0                   release!  (no inh. found, but inhibited)
                            0                       1                     ok      (no inh. found, released)
                            1                       0                     ok      (inh. found, inhibited)
                            1                       1                   inhibit!  (inh. found, released)
                       */

                    /* If FId is currently released */
                    if((DINH_stFId[idxFId] & DINH_CTINHSRCPRM_MSK) > 0u)
                    {
                        if(DINH_GetInhByMon(idxFId) == 0u)
                        {
                            /* Monitoring detects released and so is the actual FId state. No problem with
                               the permission state but we can still correct the inhibit counter (set to 0)
                               if it's currently negative */
                            if((DINH_stFId[idxFId] & DINH_CTINHSRC_MSK) > DINH_CTINHSRC_OFFSET)
                            {
                                /* Correction of inhibit counter necessary, do under lock */
                                DSM_LCK_START();

                                if((DINH_stFId[idxFId] & DINH_MON_UNCHG_MSK) > 0u) /* Still not dirty */
                                {
                                    /* Take a copy of the FId status */
                                    stFId = DINH_stFId[idxFId];

                                    /* Just reset the inhibit counter to 0 without affecting any other bits.
                                     * It is not really necessary to protect the dirty and NextTrip flags, nevertheless
                                     * do it to avoid any surprises since it costs no overhead in code/runtime */
                                    stFId &= (DINH_MON_UNCHG_MSK | DINH_NXTTRIPPRM_MSK | DINH_TRIPPRM_MSK | DINH_CTINHSRCPRM_MSK);

                                    DINH_stFId[idxFId] = stFId;

                                    /* Also increment DINH_ctMonCorr here even though the FId permission state itself
                                       was not corrected but only the inhibit counter value. Because even an inconsistent
                                       counter value indicates that something has gone wrong */
                                    DINH_ctMonCorr++;

                                }

                                /* Release lock */
                                DSM_LCK_END();
                            }
                        }
                        else
                        {
                            /* FId currently released but the monitoring detected an active inhibit. So correct if
                              the FId is still not dirty(check under lock) */
                            /* Correction of inhibit counter necessary, do under lock */
                            DSM_LCK_START();

                            if((DINH_stFId[idxFId] & DINH_MON_UNCHG_MSK) > 0u) /* Still not dirty */
                            {
                                stFId = DINH_stFId[idxFId];

                                /* Set the inhibit counter to Max value without touching other bits */
                                stFId &= (DINH_MON_UNCHG_MSK | DINH_NXTTRIPPRM_MSK | DINH_TRIPPRM_MSK | DINH_MAX_INHSRC);

                                DINH_stFId[idxFId] = stFId;

                                DINH_ctMonCorr++;                 /* increment correction counter */
                            }

                            /* Release lock */
                            DSM_LCK_END();
                        }

                    }
                    else /* FId currently locked */
                    {
                        /* But monitoring detected no active inhibit reason */
                        if(DINH_GetInhByMon(idxFId) == 0u)
                        {
                            /* Start lock */
                            DSM_LCK_START();

                            if((DINH_stFId[idxFId] & DINH_MON_UNCHG_MSK) > 0u) /* Still not dirty */
                            {
                                stFId = DINH_stFId[idxFId];

                                /* increment correction counter only if the inhibit count was not
                                 * saturated at max value */
                                if((stFId & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                                {
                                    DINH_ctMonCorr++;
                                }

                                /* Clear the inhibit counter bits without touching other bits */
                                stFId &= (DINH_MON_UNCHG_MSK | DINH_NXTTRIPPRM_MSK | DINH_TRIPPRM_MSK);

                                /* Set the inhibit counter to (physical) 0 */
                                stFId |= DINH_CTINHSRC_OFFSET;

                                DINH_stFId[idxFId] = stFId;
                            }

                            /* Release lock */
                            DSM_LCK_END();
                        }
                        else
                        {
                            /* Nothing to do here since the monitoring scan result matches with the current FId status.
                             * The absolute value of the inhibit counter itself may not be corrected by the trivial binary
                             * monitoring */
                        }
                    }
                }


                #if (DSM_CONF_SUP_DINH_XWHY == 1)
                /* Update of optional measurement points per FId */
                if((DINH_stFId[idxFId] & DINH_TRIPPRM_MSK) > 0u)
                {
                    /* No active inhibit source found */
                    if ((DINH_stFId[idxFId] & DINH_CTINHSRCPRM_MSK) > 0u)
                    {
                        /* clear optional measurement DINH_xWhy */
                        SET_XWHY(idxFId,0);
                    }
                }
                else
                {
                    /* update optional measurement DINH_xWhy */
                    SET_XWHY(idxFId,(uint16)INHIBITED_TRIP);
                }
                #endif
            }


            #if (DSM_CONF_FIDOBSV == 1)
            /* Check if the FID is not inhibited till end of trip. If the FID is inhibited till end of
               trip then all the entries in observer are filled with the value Inhibited_Trip. Hence
               refreshing not necessary */
            if ((DINH_stFId[DINH_idxFIDObsv] & DINH_TRIPPRM_MSK) > 0u)
            {
                /* all inhibit sources regarded - display pages either-
                  full(then additional pages possible or must be filled with empty entries/cleared
                  and next cycle started if delay timer not activ then
                  clear unused entries in DINH_xFIDObsvRls_mp */
                if (SrvB_TestSWTmrS16(&DINH_PageTmrRls) != FALSE)
                {
                    /* clear unused entries and check for remaining entries in DINH_xFIDObsvRls_mp */
                    if (DINH_ObsvClrUnusedRls() != FALSE)
                    {
                        /* start timer */
                        SrvB_StartSWTmrS16(&DINH_PageTmrRls);
                    }

                    /* set index on first inhibit source for resume after timer delay */
                    DINH_idxInhSrcFrzRls = 1u;
                }

                /* if delay timer not activ clear unused entries in DINH_xFIDObsvInh_mp */
                if (SrvB_TestSWTmrS16(&DINH_PageTmrInh) != FALSE)
                {
                    /* clear unused entries and check for remaining entries in DINH_xFIDObsvInh_mp */
                    if (DINH_ObsvClrUnusedInh() != FALSE)
                    {
                        /* start timer if usefull content only */
                        SrvB_StartSWTmrS16(&DINH_PageTmrInh);
                    }

                    /* set index on first inhibit source for resume after timer delay     */
                    DINH_idxInhSrcFrzInh = 1u;
                }
            }
            else /* Inhibited by trip condition */
            {
                /* optional documentation in measurement values - FID Observer            */
                for (idxLoop = 0; idxLoop < DSM_CONF_SIZE_FIDOBSV_INH; idxLoop++)
                {
                    DINH_xFIDObsvInh_mp[idxLoop] = (uint16)INHIBITED_TRIP;
                }

                for (idxLoop = 0; idxLoop < DSM_CONF_SIZE_FIDOBSV_RLS ; idxLoop++)
                {
                    DINH_xFIDObsvRls_mp[idxLoop] = (uint16)INHIBITED_TRIP;
                }
            }
            #endif  /* DSM_CONF_FIDOBSV */


            /* correct substate if all FIDs are handled */
            if (DINH_subSt >= DSM_ctCfgFIdMax)
            {
                DINH_subSt = 0;
                DINH_ctMonLoop = 0;             /* start next monitoring cycle */

                DSM_LCK_START();

                /*Update of FIds based on the states during SCAN phase is complete, so no need to mark
                  the dirty flag from now on in the FId state (until the next scan phase starts) */
                DINH_numInhSrcScnd = 0;

                DSM_LCK_END();
            }
        }
        else
        {
            /* This state should never be reached. But if it does, it means something has gone wrong and then,
             * restart the monitoring */
            DINH_ctMonLoop = 0;
        }

        if ((DINH_ctMonLoop != INH_MON_INIT_STATE) &&
            (DINH_ctMonLoop != INH_MON_EVAL_STATE) )
        {
            DINH_subSt = 0;
        }
    }
    else
    {
        /* Reset monitoring explicitly, just to be safe (at the cost of slightly high runtime) */
        DINH_MonInhReset();
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 *************************************************************************************************
 * Request for reset of the inhibit monitoring cycle. With next call of monitoring function it will
 * start with a new initialisation. This function can also be called from pre-emptive tasks.
 *
 * \param            void
 * \return           void
 * \retval           void
 * \retval
 * \seealso
 * \usedresources    Flag for requesting restart of monitoring (DINH_stMonRstReq)
 *************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_MonInhReset(void)
{
    DINH_stMonRstReq = TRUE;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 *************************************************************************************************
 * Add inhibit source to measurements points DINH_xFIDObsvRls_mp of FID observer.
 *
 * \param            uint16 numInhSrc  (internal number of inhibit source to be displayed)
 * \param            uint16 idxInhibit (unique number for the inhibit source where even an FCM line
 *                                      is considered as an inhibit source )
 * \retval           void
 * \seealso
 * \usedresources
 *************************************************************************************************
 */
#if (DSM_CONF_FIDOBSV == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DINH_ObsvAddEntryRls(uint16 numInhSrc, uint16 idxInhibit)
{
    /* if delay timer not activ */
    if (SrvB_TestSWTmrS16(&DINH_PageTmrRls) != FALSE)
    {
        /* FID is not inhibited by DFC/DSQ */
        DINH_xFIDObsvRls_mp[DINH_idxObsvRls] = (uint16)numInhSrc;

        /* increment index and check for overflow */
        DINH_idxObsvRls++;

        /* check if end of observation array (page) reached */
        if (DINH_idxObsvRls >= (uint16)DSM_CONF_SIZE_FIDOBSV_RLS)
        {
            DINH_idxObsvRls = 0u;

            /* start timer (next page only after timer finished ...) */
            SrvB_StartSWTmrS16(&DINH_PageTmrRls);

            /* store index of next inhibit source to evaluate (at display next page)*/
            DINH_idxInhSrcFrzRls = (uint16)(idxInhibit + 1u);
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 *************************************************************************************************
 * Add inhibit source to measurements points DINH_xFIDObsvInh_mp of FID observer.
 *
  * \param            uint16 numInhSrc  (internal number of inhibit source to be displayed)
 * \param            uint16 idxInhibit (unique number for the inhibit source where even an FCM line
 *                                      is considered as an inhibit source )
 * \retval           void
 * \seealso
 * \usedresources
 *************************************************************************************************
 */
#if (DSM_CONF_FIDOBSV == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DINH_ObsvAddEntryInh(uint16 numInhSrc, uint16 idxInhibit)
{
    /* if delay timer not activ */
    if (SrvB_TestSWTmrS16(&DINH_PageTmrInh) != FALSE)
    {
        /* FID is inhibited by DFC/DSQ */
        DINH_xFIDObsvInh_mp[DINH_idxObsvInh] = (uint16)numInhSrc;

        /* increment index and check for overflow */
        DINH_idxObsvInh++;

        /* check if end of observation array reached */
        if (DINH_idxObsvInh >= (uint16)DSM_CONF_SIZE_FIDOBSV_INH)
        {
            DINH_idxObsvInh = 0u;

            /* start timer */
            SrvB_StartSWTmrS16(&DINH_PageTmrInh);

            /* store index of next inhibit source to evaluate */
            DINH_idxInhSrcFrzInh = (uint16)(idxInhibit + 1u);
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 *************************************************************************************************
 * Clears the unused entries in the FID observation array DINH_xFIDObsvInh_mp
 * and resets the marker for next page access
 *
 * \param            -
 * \retval           bool FALSE - no remaining entries; TRUE - remaining entries
 * \seealso
 * \usedresources
 *************************************************************************************************
 */
#if (DSM_CONF_FIDOBSV == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static bool DINH_ObsvClrUnusedInh(void)
{
    uint8  idxLoop;
    bool   retval;

    retval = FALSE;

    /* return True if there are remaining entries after the following clearing */
    if (DINH_idxObsvInh > 0u)
    {
        retval = TRUE;
    }

    /* clear unused entries in DINH_xFIDObsvInh_mp */
    for (idxLoop = DINH_idxObsvInh; idxLoop < DSM_CONF_SIZE_FIDOBSV_INH; idxLoop++)
    {
        DINH_xFIDObsvInh_mp[idxLoop] = 0u;
    }

    DINH_idxObsvInh = 0u;

    return(retval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 *************************************************************************************************
 * Clears the unused entries in the FID observation array DINH_xFIDObsvRls_mp
 * and resets the marker for next page access
 *
 * \param            -
 * \retval           bool FALSE - no remaining entries; TRUE - remaining entries
 * \seealso
 * \usedresources
 *************************************************************************************************
 */
#if (DSM_CONF_FIDOBSV == 1)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static bool DINH_ObsvClrUnusedRls(void)
{
    uint8  idxLoop;
    bool   retval;

    retval = FALSE;

    /* return True if there are remaining entries after the following clearing */
    if (DINH_idxObsvRls > 0u)
    {
        retval = TRUE;
    }

    /* clear unused entries in DINH_xFIDObsvRls_mp */
    for (idxLoop = DINH_idxObsvRls; idxLoop < DSM_CONF_SIZE_FIDOBSV_RLS; idxLoop++)
    {
        DINH_xFIDObsvRls_mp[idxLoop] = 0u;
    }

    DINH_idxObsvRls = 0u;

    return(retval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif
