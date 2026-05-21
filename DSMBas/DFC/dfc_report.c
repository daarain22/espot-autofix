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
 *  DSM Native fault check interface implementation.
 *
 *  This function reports new fault state informations to the DSM and distributes this information
 *  if necessary to other DSM Sub modules.
 *  updates the status array, calls depending function.
 *  This function is also used by the legacy interface and the
 *  interface with integrated predebouncing for report.
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"   /* Project definitions  */
#include "dfc_inf.h"  /* DFC interface header */

/* If Unconfirmed This KeyOn-Cycle flag is enabled, encoding of DFC_st must be stable */
/* Thus the encoding will be checked and the build will break if changed.             */
/* This check will be done independent from activation of Unconfirmed This KeyOn-     */
/* Cycle flag feature to prevent change of DFC_st encoding in a project where the     */
/* feature is not enabled and checks are not active.                                  */
#if (((DSM_ST_CHECK_INT_DA_MSK  >> 1u) != DEB_STATE_DA_OLD_MSK)  || \
     ((DSM_ST_CHECK_INT_TST_MSK >> 1u) != DEB_STATE_TST_OLD_MSK) || \
     ((DSM_ST_CHECK_INT_LDF_MSK >> 1u) != DEB_STATE_LDF_OLD_MSK) || \
     ((DSM_ST_CHECK_INT_DA_MSK  << 2u) != DEB_STATE_DA_NEW_MSK)  || \
     ((DSM_ST_CHECK_INT_TST_MSK << 2u) != DEB_STATE_TST_NEW_MSK) || \
     ((DSM_ST_CHECK_INT_LDF_MSK << 2u) != DEB_STATE_LDF_NEW_MSK) || \
     (DSM_ST_CHECK_INT_FAULT_MSK != 3u)                          || \
     (DSM_ST_CHECK_INT_FAULT_POS != 0u))

    #error >>>> Encoding of DFC status and internal debounce status is incompatible!!

#endif

/**
 ***************************************************************************************************
 * Native fault check report interface.
 *
 *  This function reports new fault state informations to the DSM,
 *  It does a filtering of changes. Only if changes against the status array have happened
 *  the update of the inhibit handler and the fault code memory is called after this calls the
 *  status array is updated to the new value.
 *  This function is also used by the legacy interface and the
 *  interface with integrated predebouncing for report.
 *
 *  This function should be used to report a new test result. If the function is used internally
 *  without diagnostic activity the attribute DSM_ATTR_NO_RUN must be used.
 *  Otherwise the run-flag will be set by mistake which indicates diagnostic activity
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = defect status 0 - 15 (0 ok, 15 defect, >8 FCM entry)
 * \param            stTst = Tested status of check 0 test not completed, 1 completed
 * \param            stDeb = Debounce state 0 - 15 (0 not debounced, 15 debounce completed)
 * \return           void
 * \retval
 * \retval
 * \seealso          DSM-API Description
 * \usedresources    status word in status array of fault check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepCheck
    (
        DSM_DFCType CName,
        uint        stResult,
        uint        stTst,
        uint        stDeb,
        uint        stAttrib
    )
{
    uint32 myCnt;
    bool stUpdt;


    myCnt = 0;
    stUpdt = FALSE;
    while (stUpdt == FALSE)
    {
        /* If the ASW configures the DFC with DDRC / Ar debounce method
         * but reports via native interface,
         * the report will not change the debounce level so a inconsistency can occur!
         * */
        stUpdt = DSM_RepCheckInt
            (
                CName,
                stResult,
                stTst,
                stDeb,
                stAttrib,
                FALSE,
                0,  // stDdrcOld is irrelevant, because writeDdrc is FALSE
                0,  // stDdrcNew is irrelevant, because writeDdrc is FALSE
                0,  // stLstRprtEveOld is irrelevant, because writeDdrc is FALSE
                0   // stLstRprtEveNew is irrelevant, because writeDdrc is FALSE
            );

        if (stUpdt == FALSE)
        {

            DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)CName.id);

            if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
            {
                /* drop the event by leaving the loop */
                stUpdt = TRUE;
                DFES_MON(DSM_ROLLBACK_LIMIT, CName.id, 0);

            }
        }
    }
}

/**
 ***************************************************************************************************
 * Update collision counter.
 *
 *  This function increments the passed collision counters.
 *  The DFC causing the [up to now] longest collision is stored.
 *
 *
 * \param            uint32* glbCnt  global collision counter
 * \param            uint32* locCnt  local collision counter
 * \param            uint16 numDfc   DFC-Id causing the collision
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources    DFC_lenMaxCllsn      stored max. collision length
 * \usedresources    DFC_numDfcMaxCllsn   DFC causing the max. collision length
 ***************************************************************************************************
 */

void DFC_CntCllsn(uint32* glbCnt, uint32* locCnt, uint16 numDfc)
{
    /* update collision counter under lock */
    DSM_LCK_START();

    (*glbCnt)++;
    (*locCnt)++;

    if (*locCnt > DFC_lenMaxCllsn)
    {
        DFC_lenMaxCllsn = *locCnt;
        DFC_numDfcMaxCllsn = numDfc;
    }

    DSM_LCK_END();
}

__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * internal diagnostic report.
 *
 *  This function reports the passed diagnostic state.
 *  The function is called by DSM_RepCheck() which contributes the first 5 parameters.
 *  In order to detect update violations additional parameters storing the context (previous state)
 *  of the diagnostic function (the DFC).
 *
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = defect status 0 - 15 (0 ok, 15 defect, >8 FCM entry)
 * \param            stTst = Tested status of check 0 test not completed, 1 completed
 * \param            stDeb = Debounce state 0 - 15 (0 not debounced, 15 debounce completed)
 * \param            stAttrib = additional hints for processing
 * \param            writeDdrc = is debounce level update required?
 * \param            stDdrcOld = previous DDRC state
 * \param            stDdrcNew = new DDRC state
 * \param            stLstRprtEveOld = previous lastReportedEvent in case of Ar Dem debouncing
 * \param            stLstRprtEveNew = new lastReportedEvent in case of Ar Dem debouncing
 * \return           bool: Did update succeed (TryAndRollback)?
 * \retval
 * \retval
 * \seealso          DSM-API Description
 * \usedresources    status word in status array of fault check
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__HighSpeed__START
bool DSM_RepCheckInt
    (
        DSM_DFCType CName,
        uint        stResult,
        uint        stTst,
        uint        stDeb,
        uint        stAttrib,
        bool        writeDdrc,
        uint32      stDdrcOld,
        uint32      stDdrcNew,
        Dem_EventStatusType stLstRprtEveOld,
        Dem_EventStatusType stLstRprtEveNew
    )
{

    uint    stCheckNew;     /* buffer to assemble new DFC status */
    uint    stCheckNewMerged;
    uint    stCheckOld;     /* buffer the old DFC status result */
    uint    numChk;         /* buffer for check number                                        */
    uint32  stEnMode;       /* buffer for enable status of disable handling                   */
    uint32  stClbDisblMsk;  /* buffer for DFC specific disable mask (application value)       */
    uint    stDebActvNew;   /* new debounce active status */
    uint    stLDFNew;       /* new last debounced fault state */
    uint    stUpdDFES;      /* force update of fault event storage                            */
    uint    stUpdDINH;      /* force update of inhibit handler                                */
    uint    stUpdOnlyDDRC;  /* update only DDRC_St, job is inherited from debounce method     */
    uint    stResultBool;   /* boolean interpretation of fault level                          */
    uint    stMaxFltNew;    /* state of "max fault occurred" - new                            */
    uint8   locCntIdx;      /* local index to current "active-inhibit-update counter"         */
    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
    uint8   stDebState;     /* Current debounce mode                                          */
    uint8   stValUnCfmd;    /* New value of Unconfirmed This KeyOn-Cycle flag after report    */
    bool    stUpdUnCfmd;    /* TRUE if Unconfirmed This KeyOn-Cycle flag needs to be updated  */
    #endif
    bool    stDfcEnad;      /* DFC is enabled for usual report */
    bool    stDfcDinhEnad;  /* DFC is at least enabled for DINH update                        */
    bool    stReturn;
    bool    isNxtTrip;      /* Has the DFC done its trip transition                           */
    bool    isScndByDINHMon;/* Has DINH monitoring already scanned the previous DFC_st ?      */
    #if (DSMCONF_SUP_TNPSCPU == 1)
    bool    clrSt_TnpsCPU_TnpsDTCc; /* we support only TnpsCPU, TSC replaces TnpsDTCc  */
    #endif
    #if (DSM_EVT_TYP_IMDTDETN_ERR_CALL > 0)
    uint    stOldDFCCond;   /* fault level, DA and LDF status of old DFC status               */
    #endif


    PARAM_UNUSED(stAttrib);

    /* stLstRprtEveXXX are unused in some configurations */
    PARAM_UNUSED(stLstRprtEveOld);
    PARAM_UNUSED(stLstRprtEveNew);

    stReturn = FALSE;
    isNxtTrip   = FALSE;
    isScndByDINHMon = FALSE;
    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
    /* Initialize the variables with neutral values */
    stDebState  = 0u;
    stUpdUnCfmd = FALSE;
    stValUnCfmd = 0u;
    #endif

    /* buffer the check number */
    numChk = CName.id;

    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(numChk);

    if (  (numChk != 0u)
        /* ignore reports from static unused DFCs completely */
        &&(!SrvB_GetBit(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
       )
    {
        uint8   dfcDebTyp;


        /**************************************************************************************************
         * restructure report 1): independent init actions without consistency requirements
         **************************************************************************************************/
        dfcDebTyp = DFC_GetDfcDebType((uint16)numChk);
        if (writeDdrc == FALSE)
        {
            /* use case: native interface used by ASW for DDRC DFC */
            dfcDebTyp = DSM_DEB_NATIVE;
        }

        /* limit fault and debounce level input to maximum values */
        stResult = (uint)SrvB_Min_U32((uint32)stResult , DSM_FAULT_PERCENT_100);
        stDeb    = (uint)SrvB_Min_U32((uint32)stDeb    , DSM_DEBOUNCE_PERCENT_100);

        /* transform ext. result to int. result
           0% 0000 -> 00, 25% 0100 -> 01, 50% 1000 -> 10, 100% 1111 -> 11 */
        stResult >>= 2;

        /* get boolean interpretation of fault level */
        stResultBool = (stResult >= DSM_FAULT_INT_PERCENT_50) ? 1u : 0u;

        stDebActvNew = 0u;
        stUpdDFES = stUpdDINH = stUpdOnlyDDRC= 0u;
        #if (DSMCONF_SUP_TNPSCPU == 1)
        clrSt_TnpsCPU_TnpsDTCc = FALSE;
        #endif

        /* capture current enable modes */
        #if (DFC_DISBLMSKBYTES_SY != 4)
        stEnMode = (uint32)DFC_GetEnModes();
        #else
        stEnMode = DFC_GetEnModes32();
        #endif

        /* calculate enable status */
        stDfcEnad = FALSE;
        stDfcDinhEnad = FALSE;

        /* check the general enable conditions for the dfc.
         * If no disable bit is set and no internal disable request.
         * */
        if(  ((stEnMode & stClbDisblMsk) == 0u)
           &&(!SrvB_GetBit(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
           &&((uint)DFES_stCtlSetting == 0u)
           )
        {
            stDfcEnad = TRUE;
        }
        else if(  (!SrvB_GetBit(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
                &&(!DFC_GetCtlDisblBehvMsk(numChk))
                )
        /* check if update of fault level and inhibit is still needed
         * update is not required for unused DFCs,
         * otherwise the control mask (application) decides about an update
         * */
        {
            stDfcDinhEnad = TRUE;
        }
        else
        {
            ; /* MISRA */
        }

        /**************************************************************************************************
         * restructure report 2): reading old DFC_st starts the critical read-update-write
         * section of DFC_st. Calculations which require old DFC_st as input belong to this section.
         **************************************************************************************************/

        stCheckOld = DFC_st[numChk];

        #if (DSM_EVT_TYP_IMDTDETN_ERR_CALL > 0)
        /* calculating faulty condition for old DFC status which contributes to ROE trigger condition*/
        stOldDFCCond = (((stCheckOld & DSM_ST_CHECK_INT_MSB_FLT_MSK) == 0u) &&
                        ((stCheckOld & DSM_ST_CHECK_INT_DA_MSK) == 0u) &&
                        ((stCheckOld & DSM_ST_CHECK_INT_LDF_MSK) == 0u));
        #endif

        #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
        /* Get old DA, TST and LDF flag from old DFC_st. Shift to the right by   */
        /* one to align the bits according to stDebState encoding.               */
        /* (Hint: This code depends on stable encoding in DFC_st. The encoding   */
        /* of DFC_st is validated earlier in this file using #if structures.)    */
        stDebState = (uint8)((stCheckOld & (DSM_ST_CHECK_INT_DA_MSK    |
                                            DSM_ST_CHECK_INT_TST_MSK   |
                                            DSM_ST_CHECK_INT_LDF_MSK)) >> 1u);
        #endif

        /* check if tested flag already set in DFC status
           the DSM is not prepared to reset a tested flag
           once set means set for all further reports.
           Especially to start the trigger for the check state machine the tested flag is required.
           Therefore the report information is merged with the current test status */
        if ((stCheckOld & DSM_ST_CHECK_INT_TST_MSK) > 0u)
        {
            stTst = DSM_TST_READY;
        }
        else
        {
            /* check for tested state transition 0 -> 1 */
            if (stTst > 0u)
            {
                /* set marker to update DFES */
                stUpdDFES = 1;
            }
        }

        /* calculate debounce active and LDF flag */
        stLDFNew = ((stCheckOld & DSM_ST_CHECK_INT_LDF_MSK) > 0u) ? 1u : 0u; /* init to old state */

        /* check if fault level >= 50% */
        /* MISRA RULE 52 VIOLATION: Bug in MISRA Tool, statement can be reached */
        if (stResultBool > 0u)
        {
            /* set debounce active if debounce level below 100% */
            if (stDeb >= DSM_DEBOUNCE_PERCENT_100)
            {
                /* check for LDF transition 0 -> 1 */
                if (stLDFNew == 0u)
                {
                    /* set marker to update DFES */
                    stUpdDFES = 1;
                }
                /* FL >= 50% and DL >= 100% -> set last debounced state to fault */
                stLDFNew = 1u;
            }
            else
            {
                /* set debounce active */
                stDebActvNew = 1u;
            }

            if ( (stDebActvNew > 0u) && ( (stCheckOld & DSM_ST_CHECK_INT_LDF_MSK) == 0u) )
            {
                /* update DFES for DFES entries based on debounce threshold */
                stUpdDFES = 1;
            }
        }
        else
        /* fault level < 50% */
        {
            /* set debounce active if debounce level above 0% */
            /* MISRA RULE 52 VIOLATION: Bug in MISRA Tool, statement can be reached */
            if (stDeb == DSM_DEBOUNCE_PERCENT_00)
            {
                /* FL < 50% and DL = 00% -> set last debounced state to passed */
                stLDFNew = 0u;

                if (stTst > 0u)
                {
                    /* Each ok-passed result is relevant for DFES to trigger central similar conditions
                     * and to remove suspected freeze frames;
                     *
                     * Each ok-passed result will enter the try and rollback of DFC_st, even if it does not
                     * change DFC_st. This is necessary to assure that the ok-passed result reported to DFES
                     * is matching to current DFC_st. To check inside lock if "(stDfcNew != stDfcOld)" before
                     * writing stDfcNew is not more efficient than simply writing an unchanged stDfcNew.
                     * */
                    stUpdDFES = 1;
                }
            }
            else
            {
                /* set debounce active */
                stDebActvNew = 1u;
            }
        }

        /* handle maxFltFlag, starting from last stored state */
        stMaxFltNew = ((stCheckOld & DSM_ST_CHECK_INT_MAXFLT_MSK) > 0u) ? 1u : 0u;
        if ((uint)(stResult == DSM_ST_CHECK_INT_FAULT_MSK))
        {
            stMaxFltNew = 1; /* condition just reached - set max flag */
        }
        else
        {
            if ((stDebActvNew == 0) && (stLDFNew == 0))
            {
                /* LDF and DA  are not set --> clear MaxFlt.
                 * MaxFlt 0-->1 does not include LDF 0-->1, if fault debounce is still in progress.
                 * Hence LDF==0 is not sufficient to reset MaxFlt. */
                stMaxFltNew = 0;
            }
        }

        /* assemble inhibit relevant part of new status from reported parameters */
        stCheckNew =
        (
            ((stResult      << DSM_ST_CHECK_INT_FAULT_POS)  & DSM_ST_CHECK_INT_FAULT_MSK)   |
            ((stDebActvNew  << DSM_ST_CHECK_INT_DA_POS)     & DSM_ST_CHECK_INT_DA_MSK)      |
            ((stTst         << DSM_ST_CHECK_INT_TST_POS)    & DSM_ST_CHECK_INT_TST_MSK)     |
            ((stLDFNew      << DSM_ST_CHECK_INT_LDF_POS)    & DSM_ST_CHECK_INT_LDF_MSK)     |
            ((stMaxFltNew   << DSM_ST_CHECK_INT_MAXFLT_POS) & DSM_ST_CHECK_INT_MAXFLT_MSK)
        );

        #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
        /* Get new DA, TST and LDF flag and high bit of current fault level from new DFC_st   */
        /* Shift the two-bit fault-level from DFC_st to the right by one to cut the lower-bit */
        /* of the fault level and to align the higher bit according to stDebState encoding.   */
        /* Shift DA, TST and LDF to the left by two to align the bits according to stDebState */
        /* encoding (Hint: This code depends on stable encoding in DFC_st. The encoding of    */
        /* DFC_st is validated earlier in this file using #if structures.)                    */

        /* Copy current FL high bit and new DA, TST and LDF flag */
        stDebState |= (uint8)((stCheckNew & DSM_ST_CHECK_INT_FAULT_MSK) >> 1u) |
                      (uint8)((stCheckNew & (DSM_ST_CHECK_INT_DA_MSK    |
                                             DSM_ST_CHECK_INT_TST_MSK   |
                                             DSM_ST_CHECK_INT_LDF_MSK)) << 2u);

        /* Decide debending on current debounce state if Unconfirmed This KeyOn-Cycle flag needs to */
        /* be changed (set or clr). If none of the mentioned debounce states is present, no change  */
        /* of Unconfirmed This KeyOn-Cycle flag is necessary.                                       */
        if (((stDebState & DEB_STATE_FIRST_DEBOUNCED_OK_RISING_TST_EVAL_MSK) == DEB_STATE_FIRST_DEBOUNCED_OK_RISING_TST_VALUE) ||
            ((stDebState & DEB_STATE_FIRST_DEBOUNCED_OK_FALLING_LDF_EVAL_MSK) == DEB_STATE_FIRST_DEBOUNCED_OK_FALLING_LDF_VALUE) ||
            ((stDebState & DEB_STATE_FIRST_DEBOUNCED_OK_INCMPL_FAILED_DEB_EVAL_MSK) == DEB_STATE_FIRST_DEBOUNCED_OK_INCMPL_FAILED_DEB_VALUE))
        {
            /* Unconfirmed This KeyOn-Cycle flag must be cleared */
            stUpdUnCfmd = TRUE;
            stValUnCfmd = 0u;
        }
        else if (((stDebState & DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_TST_EVAL_MSK) == DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_TST_VALUE) ||
                 ((stDebState & DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_LDF_EVAL_MSK) == DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_LDF_VALUE))
        {
            /* Unconfirmed This KeyOn-Cycle flag must be set */
            stUpdUnCfmd = TRUE;
            stValUnCfmd = 1u;
        }
        else if ((stDebState & DEB_STATE_DEB_TOWARDS_FAILED_EVAL_MSK) == DEB_STATE_DEB_TOWARDS_FAILED_VALUE)
        {
            /* Check if Shadow Limit is reached */
            if(stDeb >= DFES_GetSdwDebLimit(numChk))
            {
                /* Unconfirmed This KeyOn-Cycle flag must be set */
                stUpdUnCfmd = TRUE;
                stValUnCfmd = 1u;
            }
        }
        else if ((stDebState & DEB_STATE_TSTDEB_WHILE_FAILED_EVAL_MSK) == DEB_STATE_TSTDEB_WHILE_FAILED_VALUE)
        {
            /* Check for debounce method */
            if (dfcDebTyp == DSM_DEB_NATIVE)
            {
                /* For native debouncing the function argument stDeb contains */
                /* the already scaled debounce value. It can be directly      */
                /* compared with DFES Shadow Limit.                           */
                if(stDeb >= DFES_GetSdwDebLimit(numChk))
                {
                    /* Unconfirmed This KeyOn-Cycle flag must be set */
                    stUpdUnCfmd = TRUE;
                    stValUnCfmd = 1u;
                }
            }
            else
            {
                /* For DDRC debouncing the DDRC debounce counter value needs  */
                /* to be checked and rescaled to be able to compare it with   */
                /* DFES Shadow Limit.                                         */
                if (DFC_IsUncfmdLimReachd(stDdrcNew, numChk))
                {
                    /* Unconfirmed This KeyOn-Cycle flag must be set */
                    stUpdUnCfmd = TRUE;
                    stValUnCfmd = 1u;
                }
            }
        }
        else
        {
            /* Nothing to do */
        }
        #endif

        /* compare to relevant bits of old status */
        if ( (stCheckNew != (stCheckOld & (    DSM_ST_CHECK_INT_FAULT_MSK
                                          |  DSM_ST_CHECK_INT_DA_MSK
                                          |  DSM_ST_CHECK_INT_TST_MSK
                                          |  DSM_ST_CHECK_INT_LDF_MSK
                                          /* MAXFLT change implies FAULT, DA, LDF change */
                                          |  DSM_ST_CHECK_INT_MAXFLT_MSK)))
              #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
              /* If the value of Unconfirmed This KeyOn-Cycle flag will change, and the     */
              /* inhibit limit based on this bit is supported (not yet implemented) this    */
              /* will also require an inhibit Update. This part is implemented already now  */
              /* to ensure, that the following if-condition (if((stUpdDFES != 0u) ||        */
              /* (stUpdDINH != 0u))) is always fulfilled whenever the Unconfirmed This      */
              /* KeyOn-Cycle flag will be changed.                                          */
              || (stUpdUnCfmd)
              #endif
           )
        {
            /* set marker to update DINH */
            stUpdDINH = 1;
        }

        /* check for DFES or DINH relevant changes */
        if((stUpdDFES != 0u) || (stUpdDINH != 0u))
        {
            if(stDfcEnad)
            {
                DFES_stPrepRprtType stDfesRprt;

                if (stResultBool > 0u)
                {
                    if(stDebActvNew == 0u)
                    {
                        /* set the flag fault since clear */
                        stCheckNew |= (DSM_ST_CHECK_INT_FSC_MSK);
                    }
                }
                else
                {
                    /* fault level below 50% */
                    if(stDebActvNew == 0u)
                    {
                        if(stTst > 0u)
                        {
                            #if (DSMCONF_SUP_TNPSCPU == 1)
                            clrSt_TnpsCPU_TnpsDTCc = TRUE;
                            #endif

                            /* Test Since Clear handling
                             * Set TSC with (no fault and tested)-report, independent from DFES
                             */
                            stCheckNew |= (DSM_ST_CHECK_INT_TSC_MSK);
                        }
                    }
                }

                /*********************************************************************************************
                 * restructure report 3a (stDfcEnad branch): New DFC_st value is available.
                 * DINH update is outside of lock, but uses some information from DFC_st change under lock
                 * DFES update is split into unlocked and locked part.
                 *********************************************************************************************/

                /* check for DFES relevant change and no block via special tester mode */
                /* init value is no DFES update under lock */
                stDfesRprt.stResTrig = DFES_RPRT_NO;

                if(stUpdDFES != 0u)
                {
                    /* prepare input result for fault code memory
                     * call is within critical read-update-write section of DFC_st,
                     * because it is conditioned by stUpdDFES.
                     * We can calculate it unconditioned outside of the critical section */
                    stDfesRprt = DFES_PrepRprtUnLockd((uint16)numChk,
                                                      stResult,
                                                      stTst,
                                                      stDeb);
                }

                stCheckNewMerged = (DSM_SFCInt_t) (
                    (
                        (DSM_SFCInt_t) stCheckOld & (DSM_SFCInt_t)
                        (
                              DSM_ST_CHECK_INT_TSC_MSK  /* keep test since clear    */
                            | DSM_ST_CHECK_INT_FSC_MSK  /* keep fault since clear   */
                        )
                    )
                    |  (DSM_SFCInt_t) stCheckNew        /* merge new results        */
                   );

                switch(dfcDebTyp)
                {
                    /* lock inside each case provides:
                     * atomic transition of (DDRC_st + DFC_st)
                     * single bit array protection for DFC_stTnpsCPU,
                     * multi variable consistency (DDRC_st + DFC_st + DFC_stTnpsCPU),
                     */
                    case DSM_DEB_LARGE:
                    {
                        DSM_MEAS_LCK_START(DFC_REPORT_1);
                        if (  (DFC_st[numChk] == stCheckOld)
                            &&(ctPreDeb(numChk) == stDdrcOld) ) //DDRC_st can change without DFC_st changing
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            /* update the status array, DFES handles memFlag outside of DFC_st */
                            ctPreDeb(numChk) = stDdrcNew;
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNewMerged;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_TNPSCPU == 1)
                            if (clrSt_TnpsCPU_TnpsDTCc)
                            {
                                #if (DSMCONF_SUP_TNPSCPU == 1)
                                /* TestNotPassedSinceCurrentPowerUp          */
                                /* Only respective bit of the DFC is cleared */
                                DFC_clrStTnpsCPU(numChk);
                                #endif
                            }
                            #endif

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif

                            if (stDfesRprt.stResTrig > DFES_RPRT_NO)
                            {
                                DFES_ReportLocked((uint16)numChk,
                                                  stDfesRprt);
                            }
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_1);

                        break;
                    }


                    case DSM_DEB_SMALL:
                    {
                        DSM_MEAS_LCK_START(DFC_REPORT_2);
                        if (  (DFC_st[numChk] == stCheckOld)
                            &&(ctPreDebSmall(numChk) == (uint16)stDdrcOld) ) //DDRC_st can change without DFC_st changing
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            /* update the status array, DFES handles memFlag outside of DFC_st */
                            ctPreDebSmall(numChk) = (uint16) stDdrcNew;
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNewMerged;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_TNPSCPU == 1)
                            if (clrSt_TnpsCPU_TnpsDTCc)
                            {
                                #if (DSMCONF_SUP_TNPSCPU == 1)
                                /* TestNotPassedSinceCurrentPowerUp          */
                                /* Only respective bit of the DFC is cleared */
                                DFC_clrStTnpsCPU(numChk);
                                #endif
                            }
                            #endif

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif

                            if (stDfesRprt.stResTrig > DFES_RPRT_NO)
                            {
                                DFES_ReportLocked((uint16)numChk,
                                                  stDfesRprt);
                            }
                        }
                        DSM_MEAS_LCK_END( DFC_REPORT_2);

                        break;
                    }

#if (DDRC_CT_ARDEB > 0)
                    case DSM_DEB_AUTOSAR:
                    {
                        uint16 idxDfcArDeb;

                        idxDfcArDeb  = ((uint16)numChk - DSM_ctCfgPreDebNoDebMax);

                        DSM_MEAS_LCK_START(DFC_REPORT_3);
                        if(  (DFC_st[numChk] == stCheckOld)
                           &&(DDRC_ctArDebLvl[idxDfcArDeb]   == (sint16)stDdrcOld) //debounce status can change without DFC_st changing
                           &&(DDRC_stLstRprtEve[idxDfcArDeb] == stLstRprtEveOld)
                        )
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            /* update the status array, DFES handles memFlag outside of DFC_st */
                            DDRC_ctArDebLvl[idxDfcArDeb]   = (sint16)stDdrcNew;
                            DDRC_stLstRprtEve[idxDfcArDeb] = stLstRprtEveNew;
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNewMerged;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_TNPSCPU == 1)
                            if (clrSt_TnpsCPU_TnpsDTCc)
                            {
                                #if (DSMCONF_SUP_TNPSCPU == 1)
                                /* TestNotPassedSinceCurrentPowerUp          */
                                /* Only respective bit of the DFC is cleared */
                                DFC_clrStTnpsCPU(numChk);
                                #endif
                            }
                            #endif

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif

                            if (stDfesRprt.stResTrig > DFES_RPRT_NO)
                            {
                                DFES_ReportLocked((uint16)numChk,
                                                  stDfesRprt);
                            }
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_3);

                        break;
                    }
#endif

                    case DSM_DEB_NATIVE:
                    default:
                    {
                        DSM_MEAS_LCK_START(DFC_REPORT_4);
                        if (DFC_st[numChk] == stCheckOld)
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }
                            /* update the status array, DFES handles memFlag outside of DFC_st */
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNewMerged;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_TNPSCPU == 1)
                            if (clrSt_TnpsCPU_TnpsDTCc)
                            {
                                #if (DSMCONF_SUP_TNPSCPU == 1)
                                /* TestNotPassedSinceCurrentPowerUp          */
                                /* Only respective bit of the DFC is cleared */
                                DFC_clrStTnpsCPU(numChk);
                                #endif
                            }
                            #endif

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif

                            if (stDfesRprt.stResTrig > DFES_RPRT_NO)
                            {
                                DFES_ReportLocked((uint16)numChk,
                                                  stDfesRprt);
                            }
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_4);

                        break;
                    }

                } /* end of switch */

                /* check if rollback is required */
                if (stReturn == FALSE)
                {
                    return (stReturn);
                }

                /**************************************************************************************************
                 * restructure report 4a (stDfcEnad branch): writing new DFC_st has finished the critical
                 * read-update-write section of DFC_st.
                 **************************************************************************************************/

                /* update inhibit handler after DFC_st change, lock is not necessary */
                if(stUpdDINH != 0u)
                {
                    DINH_UdtDFCInh((uint16)numChk, (uint32)stCheckOld, (uint32)stCheckNew, isScndByDINHMon, isNxtTrip);
                    /* inhibit update finished - decrement stored counter */
                    /* MISRA RULE 9.1 VIOLATION: locCntPtr is initialized at this point since the same condition
                     *                           causes a DINH_InctFidUpds() call which initializes locCntPtr
                     */
                    DINH_DecFidUpds(locCntIdx);
                }

            } /* end of general enable conditions */
            else if(stDfcDinhEnad)
            {
                /* update fault level only for inhibit monitoring */
                /* setting of debounce active disables DFES monitoring */
                stCheckNew =
                (
                    (
                        stCheckOld &
                        (
                              DSM_ST_CHECK_INT_TST_MSK      /* keep tested state            */
                            | DSM_ST_CHECK_INT_LDF_MSK      /* keep last deb. fault state   */
                            | DSM_ST_CHECK_INT_MAXFLT_MSK   /* keep maxFlt                  */
                            | DSM_ST_CHECK_INT_TSC_MSK      /* keep test since clear        */
                            | DSM_ST_CHECK_INT_FSC_MSK      /* keep fault since clear       */
                        )
                    )
                    |
                    (
                        stCheckNew & DSM_ST_CHECK_INT_FAULT_MSK  /* merge new fault level */
                    )
                );

                /* handle last debounced fault state */
                /* set DA flag if LDF differs from current boolean fault result */
                if ( ((stResultBool << DSM_ST_CHECK_INT_LDF_POS) ^ stCheckOld)
                     & DSM_ST_CHECK_INT_LDF_MSK)
                {
                    stCheckNew |= DSM_ST_CHECK_INT_DA_MSK;    /* set debounce activ */
                }

                /* handle maxFltFlag, starting from last stored state.
                 * Different LDF input to stDfcEnad branch requires recalculation
                 * */
                if ((uint)((stCheckNew & DSM_ST_CHECK_INT_FAULT_MSK) == DSM_ST_CHECK_INT_FAULT_MSK))
                {
                    /* condition just reached - set max flag */
                    stCheckNew |= DSM_ST_CHECK_INT_MAXFLT_MSK;
                }
                else
                {
                    if ((stCheckNew & (DSM_ST_CHECK_INT_DA_MSK | DSM_ST_CHECK_INT_LDF_MSK)) == 0)
                    {
                        /* LDF and DA not set - clear max flag */
                        stCheckNew &= (DSM_SFCInt_t) (~(DSM_ST_CHECK_INT_MAXFLT_MSK));
                    }
                }

                /*************************************************************************************************
                 * restructure report 3b (stDfcDinhEnad branch): New DFC_st value is available.
                **************************************************************************************************/

                switch(dfcDebTyp)
                {
                    /* lock inside each case provides:
                     * atomic transition of (DDRC_st + DFC_st)
                     */
                    case DSM_DEB_LARGE:
                    {
                        DSM_MEAS_LCK_START(DFC_REPORT_5);
                        if (  (DFC_st[numChk] == stCheckOld)
                            &&(ctPreDeb(numChk) == stDdrcOld) ) //DDRC_st can change without DFC_st changing
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            ctPreDeb(numChk) = stDdrcNew;
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNew;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_5);

                        break;
                    }


                    case DSM_DEB_SMALL:
                    {
                        DSM_MEAS_LCK_START(DFC_REPORT_6);
                        if (  (DFC_st[numChk] == stCheckOld)
                            &&(ctPreDebSmall(numChk) == (uint16)stDdrcOld) ) /* DDRC_st can change without DFC_st
                                                                                changing */
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            ctPreDebSmall(numChk) = (uint16) stDdrcNew;
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNew;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_6);

                        break;
                    }



#if (DDRC_CT_ARDEB > 0)
                    case DSM_DEB_AUTOSAR:
                    {
                        uint16 idxDfcArDeb;

                        idxDfcArDeb  = ((uint16)numChk - DSM_ctCfgPreDebNoDebMax);

                        DSM_MEAS_LCK_START(DFC_REPORT_7);
                        if(  (DFC_st[numChk] == stCheckOld)
                           &&(DDRC_ctArDebLvl[idxDfcArDeb]   == (sint16)stDdrcOld) //debounce status can change without DFC_st changing
                           &&(DDRC_stLstRprtEve[idxDfcArDeb] == stLstRprtEveOld)
                        )
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            DDRC_ctArDebLvl[idxDfcArDeb]   = (sint16)stDdrcNew;
                            DDRC_stLstRprtEve[idxDfcArDeb] = stLstRprtEveNew;
                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNew;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_7);

                        break;
                    }
#endif

                    case DSM_DEB_NATIVE:
                    default:
                    {
                        DSM_MEAS_LCK_START(DFC_REPORT_8);
                        if (DFC_st[numChk] == stCheckOld)
                        {
                            stReturn = TRUE;
                            if (stUpdDINH > 0u)
                            {
                                /* remember, that [potential] inhibit change in progress -
                                 * increment current "inhibit update active" counter,
                                 * and store counter instance */
                                locCntIdx = DINH_InctFidUpds();
                            }

                            DFC_st[numChk] = (DSM_SFCInt_t) stCheckNew;

                            isNxtTrip   = (bool) DFC_GetStTripTran(numChk);
                            isScndByDINHMon = (bool) (numChk <= DINH_numInhSrcScnd);

                            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                            /* Check if Unconfirmed This KeyOn-Cycle flag needs to be changed */
                            if (stUpdUnCfmd == TRUE)
                            {
                                /* Check which should be the new value of Unconfirmed This KeyOn-Cycle flag */
                                if (stValUnCfmd > 0u)
                                {
                                    /* set Unconfirmed This KeyOn-Cycle flag */
                                    DFC_setStUnCfmdThisKeyOnCyc(numChk);
                                }
                                else
                                {
                                    /* clear Unconfirmed This KeyOn-Cycle flag */
                                    DFC_clrStUnCfmdThisKeyOnCyc(numChk);
                                }
                            }
                            #endif
                        }
                        DSM_MEAS_LCK_END(DFC_REPORT_8);

                        break;
                    }

                } /* end of switch */

                if (stReturn == FALSE)
                {
                    return (stReturn);
                }

                /*************************************************************************************************
                 * restructure report 4b (stDfcDinhEnad branch): writing new DFC_st has finished the critical
                 * read-update-write section of DFC_st.
                **************************************************************************************************/

                /* update inhibit handler after DFC_st change, lock is not necessary */
                if(stUpdDINH != 0u)
                {
                    DINH_UdtDFCInh((uint16)numChk, (uint32)stCheckOld, (uint32)stCheckNew, isScndByDINHMon, isNxtTrip);
                    /* inhibit update finished - decrement stored counter */
                    /* MISRA RULE 9.1 VIOLATION: locCntPtr is initialized at this point since the same condition
                     *                           causes a DINH_InctFidUpds() call which initializes locCntPtr
                     */
                    DINH_DecFidUpds(locCntIdx);
                }
            }
            else
            {
                /* DFC is fully disabled, includes static unused DFC */
                /* check whether at least DDRC_st must be updated */
                stUpdOnlyDDRC= 1u;
            }
        } /* end of something has changed */
        else
        {
            /* check whether at least DDRC_st must be updated */
            stUpdOnlyDDRC= 1u;
        }

        /* check whether at least DDRC_st must be updated */
        if (stUpdOnlyDDRC > 0u)
        {
            if (  (dfcDebTyp != DSM_DEB_NATIVE)
                &&(  (stDdrcNew != stDdrcOld)
                   ||(stLstRprtEveNew != stLstRprtEveOld)
                  )
               )
            {
                switch(dfcDebTyp)
                {
                    /* lock inside each case provides:
                     * atomic transition of (DDRC_st)
                     */
                    case DSM_DEB_LARGE:
                    {
                        DSM_LCK_START();
                        if (ctPreDeb(numChk) == stDdrcOld)
                        {
                            stReturn = TRUE;

                            ctPreDeb(numChk) = stDdrcNew;
                        }
                        DSM_LCK_END();

                        break;
                    }

                    case DSM_DEB_SMALL:
                    {
                        DSM_LCK_START();
                        if (ctPreDebSmall(numChk) == (uint16)stDdrcOld)
                        {
                            stReturn = TRUE;

                            ctPreDebSmall(numChk) = (uint16)stDdrcNew;
                        }
                        DSM_LCK_END();

                        break;
                    }

#if (DDRC_CT_ARDEB > 0)
                    case DSM_DEB_AUTOSAR:
                    {
                        uint16 idxDfcArDeb;

                        idxDfcArDeb  = ((uint16)numChk - DSM_ctCfgPreDebNoDebMax);

                        DSM_LCK_START();
                        if(  (DDRC_ctArDebLvl[idxDfcArDeb]   == (sint16)stDdrcOld) //debounce status can change without DFC_st changing
                           &&(DDRC_stLstRprtEve[idxDfcArDeb] == stLstRprtEveOld)
                        )
                        {
                            stReturn = TRUE;
                            DDRC_ctArDebLvl[idxDfcArDeb]   = (sint16)stDdrcNew;
                            DDRC_stLstRprtEve[idxDfcArDeb] = stLstRprtEveNew;
                        }
                        DSM_LCK_END();

                        break;
                    }
#endif

                    case DSM_DEB_NATIVE: /* cannot be reached due to (dfcDebTyp != DSM_DEB_NATIVE) */
                    default:
                    {
                        stReturn = TRUE;
                        break;
                    }

                } /* end of switch */

                if (stReturn == FALSE)
                {
                    return (stReturn);
                }

            }
            else
            {
                stReturn = TRUE;
            }
        }


        /**************************************************************************************************
         * restructure report 5): redo some logic of critical read-update-write section of DFC_st.
         * Those ResponseOnEvent actions do not require consistency to DFC_st so we can decrease the
         * critical section. Behavior changes for direct callbacks, because new DFC_st is visible now.
         **************************************************************************************************/
        if((stUpdDFES != 0u) || (stUpdDINH != 0u))
        {
            if(stDfcEnad)
            {
                #if (DSM_EVT_TYP_IMDTDETN_ERR_CALL > 0)
                /* Trigger ROE when sporadic errors are detected */
                if ((stOldDFCCond > 0u) && (stResultBool > 0u))
                {
                    /* Call Response On Event Function (EvtType=IMDTDETN_ERR) */
                    /* MISRA RULE 1 VIOLATION: Structure Event can't be initialised with a constant
                                       expression here  */
                    DSMAUX_EvtType  Event =
                    {
                        DSM_EVT_TYP_IMDTDETN_ERR,
                        IDXFES_NOT_VALID,
                        /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                     expression here  */
                        (uint16)numChk
                    };
                    DSM_EVT_TYP_IMDTDETN_ERR_FNC(Event);
                }
                #endif
            } /* end of general enable conditions */
            else if(stDfcDinhEnad)
            {
                #if (DSM_EVT_TYP_IMDTDETN_ERR_CALL > 0)
                /* Trigger ROE when sporadic errors are detected */
                if ((stOldDFCCond > 0u) && (stResultBool > 0u))
                {
                    /* Call Response On Event Function (EvtType=IMDTDETN_ERR) */
                    /* MISRA RULE 1 VIOLATION: Structure Event can't be initialised with a constant
                                   expression here  */
                    DSMAUX_EvtType  Event =
                    {
                        DSM_EVT_TYP_IMDTDETN_ERR,
                        IDXFES_NOT_VALID,
                        /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                     expression here  */
                        (uint16)numChk
                    };
                    DSM_EVT_TYP_IMDTDETN_ERR_FNC(Event);
                }
                #endif
            }
            else
            {
                /* DFC is fully disabled, includes static unused DFC */
            }
        } /* end of something has changed */
    } /* end of valid DFC number */
    else
    {
        stReturn = TRUE;
    }
    return (stReturn);
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END

