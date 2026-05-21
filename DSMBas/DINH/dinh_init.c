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
 *              DSM -  - Inhibit Handler: function which handles initialisation.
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

#ifndef DINH_NEWTRIPWITHFCMCLR_SC
  #error >>>> 'DINH_NEWTRIPWITHFCMCLR_SC' undefined!!
#endif

/* defines for different states of DINH_stTran */
#define DINH_ST_SRV7_RST                        0u
#define DINH_ST_NXT_TRP_RST                     1u
#define DINH_ST_ACTV_INHBT_UPD_WAIT_STRT        2u
#define DINH_ST_ACTV_INHBT_UPD_WAIT_END         3u
#define DINH_ST_TRP_UPD                         4u
#define DINH_ST_RSTRT_MON                       5u


/* Maximum number of FIds to be processed in one call of Transistion handler */
#define DINH_NUM_MAX_FID_TRAN         256u
#define DINH_NUM_MAX_FID_TRAN_LOCK     16u

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* State variable for the DINH transistion handling */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
static uint8 DINH_stTran;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

/**
 ***************************************************************************************************
 * Initialization of the inhibit handler:
 *
 * Is called during initialization, after the initialization of DFC, DSQ and DFES modules.
 * All fault paths are scanned (must be already read from eeprom!) and if they are
 * defect, the corresponding fids are inhibited and their semaphore counters incremented
 *
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources    check status fid status and counter array
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_Proc_Ini(void)
{
    uint32  allLimits;          /* buffer for all inhibit conditions   */
    uint32  inhMaskLimit;       /* mask of all inhibit reasons         */
    uint32  stDFES;             /* Inhibit state of the DFES entry     */
    uint16  idxFId;             /* loop index                          */
    uint16  numFId;             /* number of FId                       */
    uint16  idxDFES;            /* Loop index for the DFES scanning    */
    uint16  idxCheck;           /* loop index                          */
    uint16  stFId;              /* Buffer for the FId status */
    uint8   stDSQ;              /* buffer for DSQ status               */
    bool    stDFESInhbRlvt;     /* Is the DFES entry DINH relevant     */

    /* first update the pointers to the calibration parameters */
    DINH_SetCalPt();

    /* build up inhibit matrix has no lock, because it relies on the fact that only ISRs but no other tasks
     * will be active during Init. Therefore, as long as reports from ISR are not supported, no locks necessary. */

    /* first reset counters and permission for all FIds */
    for(idxFId = 1; idxFId < DSM_ctCfgFIdMax; idxFId++)
    {
        /* Set next trip flag to indicate released, set inhibit counter to (physical) zero.
         * The actual trip flag is not yet set to indicate released so that any query on the FId status while the
         * initialization is not completed will return the default result of "inhibited" which is safer than
         * resurning "released". The dirty flag is also updated at the end to prevent the background monitoring
         * from doing any "adventure" even if the other tasks can run parallel to Init in future */
        DINH_stFId[idxFId] = (uint16)(DINH_NXTTRIPPRM_MSK | DINH_CTINHSRC_OFFSET);
    }

    /* process init for all fault checks according to their actual state (I.O. paths cannot be
       skipped because the Z-Flag must be taken into account also) */
    for(idxCheck = 1; idxCheck < DSM_ctCfgDFCMax; idxCheck++)
    {
        /* compute all inhibit reasons of the current DFC */
        allLimits = DINH_EncodeInhibDFCState((uint32)DFC_st[idxCheck]);

        /* Get from the inhibit pointer array the start and end value of the loop based on the
           check/qual. no. The check/qual. number can be used direct for addressing
           because the inhibit pointers contain a fill element at the begin  */
        for
        (
            idxFId = DINH_numOffset[idxCheck]             /* from start of current check inh.list */
          ; idxFId < DINH_numOffset[idxCheck + 1u]  /* to start of next check inh.list      */
          ; idxFId++
        )
        {

            /* get current inhibit mask */
            inhMaskLimit = 1uL << (uint32)DINH_GetInhLimits(idxFId);

            if ((allLimits & inhMaskLimit) > 0uL)
            {
                /* get the number of the assigned FId */
                numFId = DINH_adFId[idxFId];

                /* if a Fid is assigned */
                if(numFId > 0u)
                {


                    /* If the inhibit counter has not reached the max */
                    if ((DINH_stFId[numFId] & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                    {
                        /* Increment the inhibit count */
                        DINH_IncInhCt(DINH_stFId[numFId]);
                    }

                    /* Update the trip bit additionally if any of the trip limits are used */
                    if((inhMaskLimit & DINH_INHTRIPMASK) > 0uL)
                    {
                        /* Remember that the trip inhibit condition was satisfied in the NextTrip flag.
                         * This will then be copied to the actual trip flag at the end of the initialization
                         * process */
                        DINH_stFId[numFId] &= (uint16)(~(DINH_NXTTRIPPRM_MSK));
                    }
                }
            }
        }
    }

    /* process init for all signal qualities according to their actual state (in init all
       signal qualities  are in state not available now) */
    for(idxCheck = DSM_ctCfgDFCMax; idxCheck < DSM_ctCfgDSQMax; idxCheck++)
    {
        /* get the Quality from array */
        stDSQ = DSQ_st[idxCheck - DSM_ctCfgDFCMax];

        /* Get from the inhibit pointer array the start and end value of the loop based on the
           quality number  */
        for
        (
            idxFId = DINH_numOffset[idxCheck]            /* from start of acutal check/qual   */
          ; idxFId < DINH_numOffset[idxCheck + 1u] /* to start of next check/qual.      */
          ; idxFId++
        )
        {
            /* get the number of the assigned FId */
            numFId = DINH_adFId[idxFId];

            /* if a FId is assigned (!= unassigned) */
            if(numFId > 0u)
            {

                {
                    if(DINH_GetInhLimits(idxFId) <= stDSQ)   /* if Fid must be locked */
                    {
                        /* increment number of checks/qual. inhibiting this fid */
                        if ((DINH_stFId[numFId] & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                        {
                            /* Increment the inhibit count */
                            DINH_IncInhCt(DINH_stFId[numFId]);
                        }
                    }
                }
            }
        }
    }


    /* Scanning of all inhibitor relevant entries in DFES and processing the associated FIds */

    idxDFES = 0;    /* Initialize to start with the first DINH relevant entry in DFES */

    do
    {
        stDFESInhbRlvt =  DFES_GetNxtInhbRlv(&idxDFES, &idxCheck, &stDFES);

        /* If an inhibit relevant entry is found */
        if(stDFESInhbRlvt)
        {
            /* If entry in Debounced state and check state is faulty -> Conditions for activating
             * the inhibit when MILOn inhibit limit is chosen */
            if((stDFES & (DFES_STINH_ENTRY_DEBOUNCED_MSK | DFES_STINH_CHK_FLT_MSK)) ==
                         (DFES_STINH_ENTRY_DEBOUNCED_MSK | DFES_STINH_CHK_FLT_MSK))
            {
                for
                (
                    idxFId = DINH_numOffset[idxCheck]            /* from start of acutal check/qual   */
                  ; idxFId < DINH_numOffset[idxCheck + 1u] /* to start of next check/qual.      */
                  ; idxFId++
                )
                {
                    numFId = DINH_adFId[idxFId];    /* Get the FId number */

                    /* If FId assigned */
                    if(numFId > 0u)
                    {
                        /* If the applied inhibit limit is DFES relevant */
                        if(DINH_GetInhLimits(idxFId) == InhLimit_Def50_Deb100_MILOn)


                        {
                            /* increment number of checks/qual. inhibiting this fid */
                            if ((DINH_stFId[numFId] & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                            {
                                /* Increment the inhibit count */
                                DINH_IncInhCt(DINH_stFId[numFId]);
                            }
                        }

                    }
                }
            }
        }
    } while (stDFESInhbRlvt); /* repeat until all the relevant DFES entries are not processed */


    /* Now, all the inhibit reasons are scanned. It is time to update the trip flag status of the FIds
     * by checking the next trip flag status and finally, reset the NextTrip flag. No need to lock since only
     * ISRs can execute during init and the diagnostic reports from ISRs are not supprted currently. Therefore,
     * it is not expected that the FId status is changed while we are in this process */
    for(numFId = 1u; numFId < DSM_ctCfgFIdMax; numFId++)
    {
        stFId = DINH_stFId[numFId];

        /* If next trip inhibit condition is set --> An active inhibit trip condition has been found above */
        if((stFId & DINH_NXTTRIPPRM_MSK) == 0u)
        {
            /* Transfer the trip condition from the next trip flag to the actual trip flag and then, clear the next
               trip condition and also reset the dirty flag */
            /* stFId &= (uint16)(~(DINH_TRIPPRM_MSK)); --> Not required since the trip flag was already 0 to begin with */

            stFId |= (uint16)(DINH_MON_UNCHG_MSK | DINH_NXTTRIPPRM_MSK);
        }
        else
        {
            /* No active inhibit trip condition was found, therefore, update the trip flag accordingly now.
             * Also, the dirty flag is reset now */
            stFId |= (uint16)(DINH_MON_UNCHG_MSK | DINH_TRIPPRM_MSK);
        }

        /* Copy the temporary value to the actual FId status */
        DINH_stFId[numFId] = stFId;
    }

    /* Reset Monitoring scan */
    DINH_MonInhReset();

    /* Reset indication status of the first completed calculation of mode7 visibility */
    DINH_stMod7VisyCmpl = FALSE;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Transition function of the inhibit handler:
 *
 * This function is called by the ReInit handler and during clear request.
 * First call is made before the start of DFCs transitions, as long as the return value is not true.
 * The function is called second time after the transitions of all DFCs, again as long as the function does not return True.
 *
 * During the first call, the service $07 visibility is cleared and the next trip bits are reset.
 * During the second call, the next trip bits are copied to actual trip bits. Here, the next trip bits
 * are used similar to a secondary order buffer where in they collect the "active trip inhibits" that
 * arrive during the reinit or clear handling of DSM.
 *
 * If the feature to handle trip transition with FCM clear is disabled, during clear request
 * service $07 information related to all FIDs and DSQs is cleared and DINH monitoring is restarted.
 * Trip bits remain unchanged.
 *
 * param             void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources    fid status array, conflicts are locked by interrupt disable
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DINH_TranFct(uint8 stMode)
{
    __PRAGMA_USE__dsm__1_5ms__RAM__x8__START
    static uint16  DINH_ctLoop;    /* static counter to count across calls */
    __PRAGMA_USE__dsm__1_5ms__RAM__x8__END

    uint16  idxEnd;         /* End point for the loop */
    uint16  idxLoop;        /* Loop iterator */
    uint16  stFId;          /* Variable to buffer FId state */
    bool    retVal;         /* Buffer for return value */

    retVal = FALSE; /* Default value */

    switch (stMode)
    {
        case DINH_ST_TRAN_PART1:
        {
            switch(DINH_stTran)
            {
                case DINH_ST_SRV7_RST :
                {
                    /* Clear the service $07 information related to all FIDs and DSQs */
                    DINH_ClrSrv7Info();

                    /* prepare for the next step */
                    DINH_ctLoop = 1u; /* Do explicit initialization to exclude FId_Unused */

                    /* Feature to handle DINH trip transition with FCM clear disabled */
                    #if(DINH_NEWTRIPWITHFCMCLR_SC == 0)
                    /* Check transition function is called due to clear request */
                    if(DSMAUX_stTranGlbJob == DSM_TRAN_CLEAR)
                    {
                        /* service $07 information is already cleared, set next state to restart DINH monitoring */
                        DINH_stTran = DINH_ST_RSTRT_MON;

                        /* Prepare return value to indicate first part of DINH Transition function is now finished */
                        retVal = TRUE;
                    }
                    else
                    #endif
                    {
                        /* Move to next state */
                        DINH_stTran = DINH_ST_NXT_TRP_RST;
                    }

                    break;
                }

                case DINH_ST_NXT_TRP_RST :
                {
                    /* compute the end point for the loop */
                    idxEnd = DINH_ctLoop + DINH_NUM_MAX_FID_TRAN;

                    /* limit to max possible value */
                    if(idxEnd > DSM_ctCfgFIdMax)
                    {
                        idxEnd = DSM_ctCfgFIdMax;
                    }

                    /* set the next trip permission bits under lock */
                    for(idxLoop = DINH_ctLoop; idxLoop < idxEnd; ) // increment is at inner loop
                    {
                        uint16 idxLck;

                        /* do a limited number of actions per lock */
                        DSM_LCK_START();
                        for (idxLck = 0; ((idxLck < DINH_NUM_MAX_FID_TRAN_LOCK)&&(idxLoop < idxEnd)); idxLck++)
                        {
                            stFId  = DINH_stFId[idxLoop];
                            stFId |= DINH_NXTTRIPPRM_MSK;
                            DINH_stFId[idxLoop] = stFId;

                            /* increment outer loop index */
                            /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
                            idxLoop++;
                        }
                        DSM_LCK_END();
                    }

                    DINH_ctLoop = idxEnd; /* prepare for the next run of the loop */

                    if(DINH_ctLoop >= DSM_ctCfgFIdMax)
                    {
                        DINH_ctLoop = 1u; /* Do explicit initialization to exclude FId_Unused */

                        DINH_stTran = DINH_ST_ACTV_INHBT_UPD_WAIT_STRT; /* Next sub state */

                        /* Prepare return value to indicate first part of DINH Transition function is now finished */
                        retVal = TRUE;

                    }

                    break;
                }

                default:
                {
                    /* This should not be reached usually */

                    DINH_ctLoop = 1u;

                    DINH_stTran = DINH_ST_SRV7_RST;   /* Start afresh?? */

                    retVal = TRUE;
                    break;
                }
            }

            break;
        }

        case DINH_ST_TRAN_PART2:
        {
            switch(DINH_stTran)
            {
                /* This state (setting of check point) can be run directly in the DSMAUX at the end of
                 * reinit/clear of all DFCs. But just to keep the modularity, it is being done here */
                case DINH_ST_ACTV_INHBT_UPD_WAIT_STRT :
                {
                    /* Set a check point to detect when all "active inhibit update " are finished */
                    DINH_SetFidUpdIntl();

                    /* Next state */
                    DINH_stTran = DINH_ST_ACTV_INHBT_UPD_WAIT_END;

                    break;
                }

                case DINH_ST_ACTV_INHBT_UPD_WAIT_END :
                {
                    /* If all active inhibit updates at last check point are now completed */
                    if(DINH_IsFidUpdIntlFinshd() != FALSE)
                    {
                        /* Prepare for next state */
                        DINH_ctLoop = 1u;

                        /* Move to next state */
                        DINH_stTran = DINH_ST_TRP_UPD;

                        /* No break so that next step is reached immediately */
                    }
                    else
                    {
                        break;
                    }
                }

                /* MISRA RULE 16.3 VIOLATION: The fall through of switch statement is intentional */
                case DINH_ST_TRP_UPD :
                {
                    /* compute the end point for the loop */
                    idxEnd = DINH_ctLoop + DINH_NUM_MAX_FID_TRAN;

                    /* limit to max possible value */
                    if(idxEnd > DSM_ctCfgFIdMax)
                    {
                        idxEnd = DSM_ctCfgFIdMax;
                    }

                    /* copy next trip bit to "this" trip bit under lock*/
                    for(idxLoop = DINH_ctLoop; idxLoop < idxEnd; ) // increment is at inner loop
                    {
                        uint16 idxLck;

                        /* do a limited number of actions per lock */
                        DSM_LCK_START();
                        for (idxLck = 0; ((idxLck < DINH_NUM_MAX_FID_TRAN_LOCK)&&(idxLoop < idxEnd)); idxLck++)
                        {
                            stFId = DINH_stFId[idxLoop];

                            /* if next trip flag was set (i.e., no trip inhibit active )*/
                            if((stFId & DINH_NXTTRIPPRM_MSK) > 0u)
                            {
                                /* set the "this" trip flag */
                                stFId |= DINH_TRIPPRM_MSK;
                            }
                            else
                            {
                                /* clear the "this" trip flag --> Inhibit also in the new trip */
                                stFId &= (uint16)(~DINH_TRIPPRM_MSK);
                            }

                            DINH_stFId[idxLoop] = stFId;

                            /* increment outer loop index */
                            /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
                            idxLoop++;
                        }
                        DSM_LCK_END();
                    }

                    DINH_ctLoop = idxEnd; /* Update for the next run of the loop */

                    if(DINH_ctLoop >= DSM_ctCfgFIdMax)
                    {
                        /* Move to next state */
                        DINH_stTran = DINH_ST_RSTRT_MON;

                        /* no break; continue with next state immediately */
                    }
                    else
                    {
                        break;
                    }
                }

                /* MISRA RULE 16.3 VIOLATION: The fall through of switch statement is intentional */
                case DINH_ST_RSTRT_MON :
                {
                    DINH_ctLoop = 1u; /* Do explicit initialization to exclude FId_Unused */

                    /* Restart inhibit monitoring */
                    DINH_MonInhReset();

                    DINH_stTran = DINH_ST_SRV7_RST;

                    /* Prepare return value to indicate second part of DINH transition function is now finished */
                    retVal = TRUE;

                    break;
                }

                default :
                {
                    /* This should not be reached usually */

                    DINH_ctLoop = 1u;

                    DINH_stTran = DINH_ST_ACTV_INHBT_UPD_WAIT_STRT;   /* Start afresh?? */

                    retVal = TRUE;
                    break;
                }
            }

            break;
        }

        default:
        {
            /* Something went wrong if the control reached here, but can't do anything about it */
            retVal = TRUE;
            break;
        }

    }

    return retVal;

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
