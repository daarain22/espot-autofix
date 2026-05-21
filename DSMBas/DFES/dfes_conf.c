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
 *************************************************************************************************
 * \moduledescription
 *              DSM - DFES Fault event storage
 *              Definition of the fault event storage
 *
 * \scope       CONF
 *************************************************************************************************
 */

/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"


/*
 *************************************************************************************************
 * Defines
 *************************************************************************************************
 */

/* Abort make if the project has enabled the obsolete features.
 * No action is necessary if the system constant is not defined at all or set to 0 */
#ifdef DFES_BLKENTRY_SY
#if (DFES_BLKENTRY_SY > 0)
    #error >>>> The feature to block update of DFES is requested by setting 'DFES_BLKENTRY_SY' > 0. \
                But this feature is no longer supported in MDG1 and is made obsolete!!
#endif
#endif

#ifdef DFES_IRV_SY
#if (DFES_IRV_SY > 0)
    #error >>>> MDG1 does not support 'DFES_IRV_SY' > 0!
#endif
#endif

/*
 *************************************************************************************************
 * Constants
 *************************************************************************************************
 */
/* This constants are mainly used to transfer configuration information into the library code */

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
/* size of all environment blocks of one entry */
const uint16 DFES_numSizeEnvBlks    =    (DFES_CNF_NUM_ENV_BLOCKS * DFES_CNF_NUM_ENV_BYTES);
/* Summ of regular freeze frame and extended freeze frame bytes (Total freeze frame bytes) */
const uint16 DFES_numSumTotFrzFrRAM  =    (DFES_CNF_NUM_FRZFR_BYTES + DFES_CNF_NUM_EFFR_BYTES);
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

/* Number of fault event storage entries */
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
const uint8 DFES_numEntries           =    DFES_CNF_NUM_ENTRIES;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END

/* Number of environment blocks */
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
const uint8 DFES_numEnvBlk            =    DFES_CNF_NUM_ENV_BLOCKS;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END

__PRAGMA_USE__dsm__1_5ms__constant__x8__START
/* Number of Check individual environment signals or DIDs */
#if (DFES_CNF_NUM_ENV_DID == 0)
const uint8 DFES_numSizeEnv           =    DFES_CNF_NUM_ENV_SIG;
#else
const uint8 DFES_numSizeEnv           =    DFES_CNF_NUM_ENV_DID;
#endif

#if (DFES_CNF_NUM_FRZFR_DID == 0)
/* Number of freeze frame environment signals or DIDs */
const uint8 DFES_numSizeFrzFr         =    DFES_CNF_NUM_FRZFR_SIG;
/* Number of freeze frame extension environment signals or DIDs */
const uint8 DFES_numSizeExtdFrzFr     =    DFES_CNF_NUM_EFFR_SIG;
#else
/* Number of freeze frame environment signals or DIDs */
const uint8 DFES_numSizeFrzFr         =    DFES_CNF_NUM_FRZFR_DID;
/* Number of freeze frame extension environment signals or DIDs */
const uint8 DFES_numSizeExtdFrzFr     =    DFES_CNF_NUM_EFFR_DID;
#endif
__PRAGMA_USE__dsm__1_5ms__constant__x8__END

/* Number of Check individual environment bytes */
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
const uint8 DFES_numSizeEnvRAM        =    DFES_CNF_NUM_ENV_BYTES;
/* Number of freeze frame environment bytes */
const uint8 DFES_numSizeFrzFrRAM      =    DFES_CNF_NUM_FRZFR_BYTES;
/* Number of freeze frame extension environment bytes */
const uint8 DFES_numSizeExtdFrzFrRAM  =    DFES_CNF_NUM_EFFR_BYTES;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END


/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */

/*************************************************************************************************
 * immediate updated DFES order data, naming convention DFES_*Imdt
 * access is always lock protected, all elements build one consistent group
 *************************************************************************************************
 */

/* immediate entry to dfc relation */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16, DFES_numDFCImdt[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* immediate entry priority for overflow handling */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_prioEntryImdt[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* the immediate order pushes the OBD state machines processor */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16, DFES_stOrdImdt[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* the immediate data order pushes the data capture processor
 * and serves as entry state machine until entry is OBD visible */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_stDataImdt[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* the transition data order does the parallel alternative data state handling during transition
 * normal RAM is sufficient, because in case of reset the global transition job is repeated */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8  DFES_stDataImdtTrans[DFES_CNF_NUM_ENTRIES];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* DFC number of ISO14229 first failed DTC, API writes immediately */
MEMLAY_USE_ENVRAM(uint16, DFES_ISOFrstFailDFC);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* DFC number of ISO14229 most recent failed DTC, API writes immediately */
MEMLAY_USE_ENVRAM(uint16, DFES_ISORcntFailDFC);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/******************  Buffer for (sorted) clear list (DFCs to be reset/cleared *********************/
/* clear list request is place in protected ram to make it reset safe, together with the transition request */

/* list of DFC-Ids to reset */
MEMLAY_USE_PROTRAM(uint16, DFES_ClrDFCList[DFES_CNF_NUM_ENTRIES]);
/* number of valid entries in clear list */
MEMLAY_USE_PROTRAM(uint8, DFES_ClrListCnt);


/*************************************************************************************************
 * serial updated DFES data
 * the order processing at DSM cooperative central actor writes these data
 *************************************************************************************************
 */

/* accumulated cycle state of current and last cycle, similar cond ...
 * former Check status included                                                   */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16, DFES_chkSt[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* entry state */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_entrySt[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#if (DFES_PDTC_SY > 0)
/* physical EEP storage state of PDTC entries
 * it is a logical extension of DFES_entrySt
 * PROTRAM is enough because the data is rebuild after PROTRAM lost via DFES_CreatPdtcFromBlk() */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_PROTRAM(uint8, DFES_entryStPdtcStrd[DFES_NUM_ENTRY_U8_BITBASE]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif
#endif

/**
 serial fault event storage: check reference number
 Only the number without debounce type is stored.
 NONVOLATILE
 */
/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16, DFES_numDFC[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: check status
 4 bit status variable for check state machine
 NOTE: preserved for legacy measurement reasons and legacy function access (including DSM itself);
       Usage/Access in new code is not recommended!
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_stChk[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: Status of entry state machine
 4 bit state of entry state machine
 NOTE: preserved for legacy measurement reasons and legacy function access (including DSM itself);
       Usage/Access in new code is not recommended!
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_stEntry[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: status of FLC and HLC counters (OBD and Manufactuer specific)
 3 bit state variable of OBD counters
 3 bit state variable of SVS counters
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_stCounters[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: FLC OBD = fault counter MIL
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctDef[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: HLC OBD = healing counter MIL
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctOk[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: FLC Manufacturer = fault counter SVS
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctManuDef[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: HLC Manufacturer = healing counter SVS
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctManuOk[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 serial fault event storage: delete counter
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctDel[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 fault event storage: acknowleged DFC Id (acknowleged by scanning DFES handler)
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint16,  DFES_numDFCAck[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 fault event storage: inhibit relevant state per entry
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8,  DFES_stInh[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 fault event storage: out Lamp state of each entry
 */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8  DFES_OutLamps[DFES_CNF_NUM_ENTRIES];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16  DFES_StateVisibility[DFES_CNF_NUM_ENTRIES];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

/**
 serial fault event storage: sequence number of entry
  */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM (uint8, DFES_idxSequence[DFES_CNF_NUM_ENTRIES + 1]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif
/**
 counter for the sequence of the entries is in last element of array
 */

#if (DSM_FAULTSEQ_SY > 0)
/**
 serial fault event storage: sequence of fault (to get the Env data of faults with same DTC number).
 This array gives the sequence in which the fault (re)appeared. This array allows
 to get the oldest fault and the most recent failed fault even when they have the same DTC number.
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM (uint8, DFES_faultSeq[DFES_CNF_NUM_ENTRIES + 1]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif
/**
 counter for the fault sequence is included as last element of the array above.
 */

#endif


#if DSM_CONF_SUP_AGING_COUNTER == DFES_AGING_COUNTER_TDCWOE
/**
 serial fault event storage: aging counter
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctAging[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#endif


#if (DSM_FAILCNT_SY > 0)
/**
 Failure record counters
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* No. of ignition cycles with a failure reported since the first ignition cycle with a failure
   reported */
MEMLAY_USE_ENVRAM(uint8, DFES_ctFail[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* Number of ignition cycles with a pass reported and no failures reported since the first ignition
   cycle with a failure reported */
MEMLAY_USE_ENVRAM(uint8, DFES_ctPass[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* Number of ignition cycles without a pass or failure reported since the first ignition cycle with
   a failure reported */
MEMLAY_USE_ENVRAM(uint8, DFES_ctNoTst[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#endif  /* DSM_FAILCNT_SY */


#if (DFES_EXTDFLT_SY > 0)
/**
 serial fault event storage: out tester visibility of each entry
 */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8  DFES_stFltr[DFES_CNF_NUM_ENTRIES];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DFES_stExtdFltr;             /* status of extended filtering computation (initial done?)    */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
#endif


/********************* Buffers and status for environment condition handling **********************/
/*************************************************************************************************
 * the environment data processor actor writes these data
 *************************************************************************************************
 */

/**
 data processing: freeze frame storage
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_FrzFrVal[  (DFES_CNF_NUM_ENTRIES
                                       * (DFES_CNF_NUM_FRZFR_BYTES + DFES_CNF_NUM_EFFR_BYTES) )]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 data processing: environment block
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_EnvBlock[ ( DFES_CNF_NUM_ENTRIES
                                        * DFES_CNF_NUM_ENV_BLOCKS
                                        * DFES_CNF_NUM_ENV_BYTES  )]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 data processing: frequency counter (LDF 0-->1 since entry allocation transitions counted)
 NONVOLATILE
 */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ctFrq[DFES_CNF_NUM_ENTRIES]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/**
 data processing: memory bytes used by common env data */
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
uint8 DFES_xAsgnEnvAllDataSize;
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END




/**
 buffers to support ISO14229
 */

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* DFC number of ISO14229 first confirmed DTC */
MEMLAY_USE_ENVRAM(uint16, DFES_ISOFrstCnfDFC);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* DFC number of ISO14229 most recent confirmed DTC */
MEMLAY_USE_ENVRAM(uint16, DFES_ISORcntCnfDFC);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif


/* DFES_DataProc samples similar conditions for evaluation at central cooperative actor */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
DFES_dataEnvSimrCdnType DFES_dataEnvSimrCdn;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END


/**
 ***************************************************************************************************
 * This function activates the clear task in the operating system
 *
 * Clearing of all DSM contents take place in a special task of the operating system.
 * This allows also other functions to implement own functions which should be called in case
 * of clear request.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_ActvClrTsk(void)
{
    /* Handle DSM Fault Memory delete management */
    DFES_DltDemMnmt();

    /* Choose the method of activation depending on HW-SW independence */
/* MISRA RULE 19.11 VIOLATION: Definition is checked before evaluation of HWDPD_SC */
#if defined(HWDPD_SC) && (HWDPD_SC == 1)
    /* activate the DSM clear task through API request*/
    (void)Ext_ActivateDsmClearTask();
#else
    /* activate the DSM Clear Task through OS request*/
    /* MISRA RULE 86 VIOLATION: Return value is not necessary here*/
    ActivateTask(OS_DSM_Clear_Task);
#endif
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function gets the current status of the clear task in the operating system. Just to be safe,
 * this function must not be called while interrupts are disabled (eg: under a spinlock) since the
 * OS API GetTaskState() might return an error otherwise based on OS configuration. Therefore
 * DFES_IsClrTskActv should always be called outside of any lock.
 *
 * \param      void
 * \return     true: task is currently "active" ( any of the states READY, WAITING, RUNNING)
 *             false: task is in suspended state
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
bool DFES_IsClrTskActv(void)
{
    TaskStateType stClearTask; /* variable to hold the status of the DSM clear task */
    bool retval; /* variable to hold the return value of the function */

    retval = TRUE; /* default value = Task active */

    /* Choose the method of task state query depending on HW-SW independence */
/* MISRA RULE 19.11 VIOLATION: Definition is checked before evaluation of HWDPD_SC */
#if defined(HWDPD_SC) && (HWDPD_SC == 1)
    /* query the DSM clear task status through API request*/
    if(Ext_StatusDSMClearActive() == FALSE)
    {
        /* if the status of the task is SUSPENDED*/
        retval = FALSE;
    }
    else
    {
        /*if the status of the task is ACTIVE */
    }
    PARAM_UNUSED(stClearTask);
#else
    /* query the DSM clear task status through OS request*/
    if(GetTaskState(OS_DSM_Clear_Task, &stClearTask) == E_OK)
    {
        if(stClearTask == SUSPENDED)
        {
            /* if the status of the task is SUSPENDED*/
            retval = FALSE;
        }
    }
    else
    {
        /* No errors expected as long as the function is called outside of any interrupt locks
         * and from the same OS application to which the DSM_Clear_Task belongs to or at least
         * from an application that has access to this task */
    }
#endif
    return (retval);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/* Without obligation to support libraribility:
 * The following functions could be moved to more appropriate files
 *   dfes_entry_sate.c or dfes_scanorder.c  */

/**
 ***************************************************************************************************
 * This function resets the selected aging counter, if configured
 * NOTE: function is NOT REENTRANT!
 *       must by called in serialized context only (DFES line must not change!)
 *
 * \param      DFES index
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_ClrAgingCtr(uint idxFES)
{
    PARAM_UNUSED(idxFES);
#if DSM_CONF_SUP_AGING_COUNTER == DFES_AGING_COUNTER_TDCWOE
    DFES_ctAging[idxFES] = 0;
#endif
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/**
 ***************************************************************************************************
 * This function increments the selected aging counter, if configured
 * NOTE: function is NOT REENTRANT!
 *       must by called in serialized context only (DFES line must not change!)
 *
 * \param      DFES index
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_IncAgingCtr(uint idxFES)
{
    PARAM_UNUSED(idxFES);
#if DSM_CONF_SUP_AGING_COUNTER == DFES_AGING_COUNTER_TDCWOE
    if ((uint)DFES_ctAging[idxFES] < 0xFFu)
    {
        DFES_ctAging[idxFES]++;
    }
#endif
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the selected aging counter, if configured
 * NOTE: function is NOT REENTRANT!
 *       must by called in serialized context only (DFES line must not change!)
 *
 * \param      DFES index
 * \return     aging counter of selected error entry
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint8 DFES_GetAgingCtr(uint idxFES)
{
    uint8 retval;
#if DSM_CONF_SUP_AGING_COUNTER == DFES_AGING_COUNTER_TDCWOE
    retval = DFES_ctAging[idxFES];
#elif DSM_CONF_SUP_AGING_COUNTER == DFES_AGING_COUNTER_DELTRG
    retval = (uint8)DFES_GetInvDelCnt(idxFES);
#else
    PARAM_UNUSED(idxFES);
    retval = 0u;
#endif
    return (retval);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
