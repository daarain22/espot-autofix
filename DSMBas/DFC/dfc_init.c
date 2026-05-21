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
 *              DSM - predebouncing of fault checks: function switch.
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define REINIT_DFC_ROLLBACK 0


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#if (DSMCONF_SUPGLBDISBLMSK == 0)
    #if (DFC_CTLDISBLLAYOUT_SY == 1)
        #if (DFC_DISBLMSKBYTES_SY == 4)
          const uint32 * DFC_adDisblMsk;
        #elif (DFC_DISBLMSKBYTES_SY == 2)
          const uint16 * DFC_adDisblMsk;
        #elif (DFC_DISBLMSKBYTES_SY == 1)
          const uint8 * DFC_adDisblMsk;
        #endif
    #endif
#endif

#if (DFC_CTLDISBLLAYOUT_SY == 1)
    #if (DFC_CALPRMSTATDISBLMSK_SC == 1)
    const uint8 * DFC_adStaticDisblMsk;
    #endif
#endif

/**
 ***************************************************************************************************
 * init all checks within check status array
 *
 * Because the complete status array is non volatile at the moment, only some bits must be reset
 * within the status array.
 * If Reset of status is calibrated for a DFC the fault level and debounce level must be reset also.
 *
 * ATTENTION:
 *   Must run before DDRC initialisation!!!
 *
 *
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources     status word in status array of fault check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDFC_Init(void)
{
    uint         idx;
    uint         stRstMsk;
    uint         stRstMskExtd;
    #if (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
    DSM_SFCInt_t stDfcOld;
    #endif

    /* Bits to clear: */
    /* final and run flags in separate bist arrays initialized to default value zero */
    stRstMsk =   ~(  DSM_ST_CHECK_INT_TST_MSK        /* reset tested flag      */
    );

    /* extended Bits to clear (reset at init) */
    stRstMskExtd = ~(     DSM_ST_CHECK_INT_FAULT_MSK  /* fault level            */
                        | DSM_ST_CHECK_INT_DA_MSK     /* debounce active        */
                        | DSM_ST_CHECK_INT_LDF_MSK    /* last deb. fault state  */
                        | DSM_ST_CHECK_INT_MAXFLT_MSK /* max fault state */
    );

    /* Call function to mark all unused DFCs */
    #if (DSM_DISBLGRPSIZE_SY > 0)
    DSMAppl_DisblGrp();
    #endif

    DFC_DisblMskPtrInit();

    /* Loop over all dfc's */
    for(idx = 1; idx < ((uint) DSM_ctCfgDFCMax); idx++)
    {
        uint8 idxEntry;

        /* reset the flags specified above for all checks */
        DFC_st[idx] &= (DSM_SFCInt_t) stRstMsk ;

        /* check if reset of fault level and debounce level is calibrated for this check */
        if(DFC_GetCtlResOnInit(idx) > 0)
        {

            #if (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)

            /* detect ROE Event "ERROR to OK" only if LDF is reset (ERR2OK_ACT)
            or -alternatively - always when Reset@Init is calibrated (ERR2OK)
            ERR2OK_ACT is the real "error to OK" event but Err2OK is kept for legacy reasons */

            /* latch previous DFC state for LDF falling edge detection */
            stDfcOld = DFC_st[idx];
            #endif

            /* Clear LDF, DA and  fault level */
            DFC_st[idx] &= (DSM_SFCInt_t) stRstMskExtd;

            /* clear LDF in current order, no lock is necessary during init */
            idxEntry = DFES_GetOrdEntry((uint16)idx);
            if (idxEntry != IDX_NOT_VALID)
            {
                /* clear LDF in current order */
                DFES_UpdIntlRes(idxEntry, ((uint16)~((uint16)DFES_ORD_INTL_LDF_MSK)), 0x00);
            }

            #if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0)
            /* Call Response On Event Function (EvtType=STATUS CHANGE ERR2OK) */
            {
                DSMAUX_EvtType  Event =
                {
                        DSM_EVT_TYP_STCHNG_ERR2OK,
                        IDXFES_NOT_VALID,

                         /* MISRA RULE 1 VIOLATION: Structure Event can't be initialised with a constant expression here  */
                        (uint16)idx
                };
                DSM_EVT_TYP_STCHNG_ERR2OK_FNC(Event);
            }
            #endif

            #if (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
            if ((stDfcOld & (DSM_SFCInt_t)DSM_ST_CHECK_INT_LDF_MSK)>0u)
            /* Call Response On Event Function (EvtType=STATUS CHANGE ERR2OK_ACT) */
            {
                DSMAUX_EvtType  Event =
                {
                        DSM_EVT_TYP_STCHNG_ERR2OK_ACT,
                        IDXFES_NOT_VALID,

                         /* MISRA RULE 1 VIOLATION: Structure Event can't be initialised with a constant expression here  */
                        (uint16)idx
                };
                DSM_EVT_TYP_STCHNG_ERR2OK_ACT_FNC(Event);
            }
            #endif
        }

        /* check if DFC is unused, set the tested flag for unused fault checks
         * the DINH init must be afterwards
         * no locking is required because init is serialized */
        if ((DFC_GetCtlDisableMsk(idx) & (uint32)DSM_SetZDisblMsk) > 0u)
        {
            /* set tested and tested since clear flag for readiness calculation.
             * Lock is not necessary for unused DFCs and not necessary during init */
            DFC_st[idx] = (DSM_SFCInt_t)
                    (   DSM_ST_CHECK_INT_TSC_MSK   /* tested since clear  */
                      | DSM_ST_CHECK_INT_TST_MSK   /* tested flag         */
            );
        }

    }

    #if (DSMCONF_SUP_TNPSCPU == 1)
    /* Intialise all the bits to default state of 1 */
    for (idx = 0; idx < DSM_NUM_DFC_ADD_BITS; idx++)
    {
        DFC_stTnpsCPU[idx] = DFC_TNPSC_INIT;
    }
    #endif

    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC == 1)
    /* Initialise all Unconfirmed This KeyOn-Cycle flags */
    /* It is important that DFC initialisation is done before DDRC initialisation */
    for (idx = 0; idx < ((DSM_NUM_DFC_MAX/32)+1); idx++)
    {
        DFC_stUnCfmdThisKeyOnCyc[idx] = 0u;
    }
    #endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Do reInit handling for one particular DFC.
 *
 * \param       void
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
void DFC_ReInitDfcSerialized(uint16 numDfc)
{
    /* this function is derived from DSMDFC_ReInit() and so we may place it at dfc_init.c */
    uint32          ddrcStNew;
    uint32          ddrcStOld;
    uint32          myCnt;
    DSM_SFCInt_t    dfcStNew;
    DSM_SFCInt_t    dfcStOld;
#if (DDRC_CT_ARDEB > 0)
    uint16          idxDfcArDeb;
#endif
    uint8           dfcDebTyp;
    uint8           idxSuggEntry; // search dfc's entry without lock to speed up search within lock
#if (DDRC_CT_ARDEB > 0)
    Dem_EventStatusType stLstRprtEveOld;
#endif
    bool            stRstFlt;
    bool            stUpdt;
    #if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0) || (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
    uint8           stUpdtDINH_ROE; /* request update of response on event */
    #endif

    /* bits to clear of DFC_st (do bitwise AND with complement) : */
    const DSM_SFCInt_t rstMsk = (DSM_SFCInt_t) (
            DSM_ST_CHECK_INT_TST_MSK    // reset tested flag
    ) ;

    /* extended bits to clear of DFC_st (do bitwise AND with complement) */
    const DSM_SFCInt_t rstMskExtd = (DSM_SFCInt_t) (
              DSM_ST_CHECK_INT_FAULT_MSK    // fault level
            | DSM_ST_CHECK_INT_DA_MSK       // debounce active
            | DSM_ST_CHECK_INT_LDF_MSK      // last deb. fault state
            | DSM_ST_CHECK_INT_MAXFLT_MSK   // max fault state
    );


#if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0) || (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
    stUpdtDINH_ROE = DFC_NOCHNG;
#endif

    DFC_DisblMskPtrInit();

    stRstFlt = FALSE;
    dfcDebTyp = DFC_GetDfcDebType(numDfc);
#if (DDRC_CT_ARDEB > 0)
    idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);
    stLstRprtEveOld = DEM_EVENT_STATUS_INVALIDREPORT; // unused init value
#endif
    ddrcStOld = 0; // default value for DSM_DEB_NATIVE

    myCnt = 0;
    stUpdt = FALSE;

    /* search for entry before lock */
    idxSuggEntry = DFES_GetOrdEntry(numDfc);

    while (stUpdt == FALSE)
    {
    /* loop body without indent on purpose */
    #if (REINIT_DFC_ROLLBACK == 0)
    /* do a global lock over the complete read-update-write sequence */
    DSM_LCK_START();
    #endif

    switch(dfcDebTyp)
    {
        /* lock inside each case provides:
         * multi variable consistency (DDRC_st + DFC_st)
         */
        case DSM_DEB_LARGE:
        {
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            ddrcStOld = ctPreDeb(numDfc);
            dfcStOld = DFC_st[numDfc];
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }

        case DSM_DEB_SMALL:
        {
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            ddrcStOld = ctPreDebSmall(numDfc);
            dfcStOld = DFC_st[numDfc];
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }

#if (DDRC_CT_ARDEB > 0)
        case DSM_DEB_AUTOSAR:
        {
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            ddrcStOld = (uint32) DDRC_ctArDebLvl[idxDfcArDeb];
            stLstRprtEveOld = DDRC_stLstRprtEve[idxDfcArDeb];
            dfcStOld = DFC_st[numDfc];
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }
#endif

        case DSM_DEB_NATIVE:
        default:
        {
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            dfcStOld = DFC_st[numDfc];
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }

    }; /* end of switch */

    /* reset the flags specified above for all checks */
    /* MISRA RULE 21.1 VIOLATION: all operands are of DSM_SFCInt_t type, which is unsigned */
    dfcStNew = dfcStOld & ( (DSM_SFCInt_t) (~(rstMsk)) ) ;

    /* check if reset of fault is necessary */
    if (   ((dfcStNew & (rstMskExtd)) > 0)
         &&((DFC_GetCtlResOnCancle(numDfc) > 0))
        )
    {
        stRstFlt = TRUE;

        #if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0) || (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
        /* check for update inhibit handler due to LDF,DA or fault level */
        if (dfcStNew & (DSM_SFCInt_t)DSM_ST_CHECK_INT_LDF_MSK)
        {
            /* if LDF is really set then trigger
               (the real one...) "ERROR to OK" ROE callback (ERR2OK_ACT) */
            stUpdtDINH_ROE = DFC_ERR2OK_ACT;
        }
        else
        {
            /* otherwise trigger ERR2OK ROE callback as used in the past,
               even if LDF was not necessarily set (legacy behaviour) */
            stUpdtDINH_ROE = DFC_ERR2OK;
        }
        #endif

        /* reset fault level, debounce active, LDF status, maxFlt */
        /* MISRA RULE 21.1 VIOLATION: all operands are of DSM_SFCInt_t type, which is unsigned */
        dfcStNew &= (DSM_SFCInt_t) (~(rstMskExtd));
    }

    switch(dfcDebTyp)
    {
        case DSM_DEB_LARGE:
        {
            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
            bool stClrUnCfmd;    /* TRUE if Unconfirmed This KeyOn-Cycle flag needs to be cleared */

            /* Initialize with TRUE (== clear Unconfirmed This KeyOn-Cycle flag) */
            stClrUnCfmd = TRUE;
            #endif

            if (stRstFlt == FALSE)
            {
                ddrcStNew = DFC_GetReInitDebStLarge(numDfc, ddrcStOld);

                #if ((DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)&&(DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0)&&(DDRC_CT_MULCYCL_DEB > 0))
                /* When multiple cycle debouncing is active for current DFC keep a possibly already */
                /* active Unconfirmed This KeyOn-Cycle flag due to active debounce counter  */
                if (DSM_idxDebEnvram[numDfc] != DSM_NO_MULCYCLE_DEB)
                {
                    /* Check if the Unconfirmed This KeyOn-Cycle flag needs to be kept */
                    if (/* Debounce counter is running */
                        (GetDebTi(ddrcStNew) != DSM_CHECK_DEB_TI_MAX)
                        /* AND */
                        &&
                        (
                            /* Debouncing from OK to fault (LAST_RES = 0 and TST_ACT = 0) */
                            ((ddrcStNew & DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK) == 0u)
                            /* OR */
                            ||
                            /* Tested debouncing while fault (LAST_RES = 1 and TST_ACT = 1) */
                            ((ddrcStNew & DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK) == DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK)
                        )
                       )
                    {
                        /* Is Unconfirmed Limit reached */
                        if (DFC_IsUncfmdLimReachd(ddrcStNew, numDfc))
                        {
                            /* Prevent clear of Unconfirmed This KeyOn-Cycle flag */
                            stClrUnCfmd = FALSE;
                        }
                    }
                }
                #endif
            }
            else
            {
                /* DDRC state:
                 *  clear "last fault state" flag,
                 *  clear "Tested debouncing/detection active" flag,
                 *  clear "Tested" flag,
                 *  reset the debounce counter to start value
                 *  multiple cycle debouncing has no effect
                 * */
                ddrcStNew = DSM_CHECK_DEB_TI_MAX;
            }
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stTnpsCPU
             * multi variable consistency (DFC_St + DDRC_St + DFC_stFinal + DFC_stTnpsCPU )
             */
            if (  (DFC_st[numDfc] == dfcStOld)
                &&(ctPreDeb(numDfc) == ddrcStOld) )
            {
                stUpdt = TRUE;

                DFC_st[numDfc] = dfcStNew;
                ctPreDeb(numDfc) = ddrcStNew;

                /* reset final flag */
                DFC_clrStFinal(numDfc);

                #if (DSMCONF_SUP_TNPSCPU == 1)
                /* reset testNotPassedSinceCurrentPowerUp */
                DFC_setStTnpsCPU(numDfc);
                #endif

                #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                /* Check if Unconfirmed This KeyOn-Cycle flag shall be cleared */
                if (stClrUnCfmd)
                {
                    /* Reset Unconfirmed This KeyOn-Cycle flag */
                    DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                }
                #endif

                DFC_SetStTripTran(numDfc);

                /* validate suggested entry */
                idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                if (idxSuggEntry != IDX_NOT_VALID)
                {
                    DFES_SetOrdTran(idxSuggEntry,
                                    ((dfcStNew & (DSM_SFCInt_t)DSM_ST_CHECK_INT_LDF_MSK)>0) );
                }

            }
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }

        case DSM_DEB_SMALL:
        {
            #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
            bool stClrUnCfmd;    /* TRUE if Unconfirmed This KeyOn-Cycle flag needs to be cleared */

            /* Initialize with TRUE (== clear Unconfirmed This KeyOn-Cycle flag) */
            stClrUnCfmd = TRUE;
            #endif

            if (stRstFlt == FALSE)
            {
                ddrcStNew = DFC_GetReInitDebStSmall(numDfc, (uint16)ddrcStOld);

                #if ((DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)&&(DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0)&&(DDRC_CT_MULCYCL_DEBSM > 0))
                /* When multiple cycle debouncing is active for current DFC keep a possibly already */
                /* active Unconfirmed This KeyOn-Cycle flag due to active debounce counter  */
                if (DSM_idxDebEnvram[numDfc] != DSM_NO_MULCYCLE_DEB)
                {
                    /* Check if the Unconfirmed This KeyOn-Cycle flag needs to be kept */
                    if (/* Debounce counter is running */
                        (GetDebSmTi(ddrcStNew) != DSM_CHECK_DEBSM_TI_MAX)
                        /* AND */
                        &&
                        (
                            /* Debouncing from OK to fault (LAST_RES = 0 and TST_ACT = 0) */
                            ((ddrcStNew & DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK) == 0u)
                            /* OR */
                            ||
                            /* Tested debouncing while fault (LAST_RES = 1 and TST_ACT = 1) */
                            ((ddrcStNew & DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK) == DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK)
                        )
                       )
                    {
                        /* Is Unconfirmed Limit reached? */
                        if (DFC_IsUncfmdLimReachd(ddrcStNew, numDfc))
                        {
                            /* Prevent clear of Unconfirmed This KeyOn-Cycle flag */
                            stClrUnCfmd = FALSE;
                        }
                    }
                }
                #endif
            }
            else
            {
                /* DDRC state:
                 *  clear "last fault state" flag,
                 *  clear "Tested debouncing/detection active" flag,
                 *  clear "Tested" flag,
                 *  reset the debounce counter to start value
                 *  multiple cycle debouncing has no effect
                 * */
                ddrcStNew = DSM_CHECK_DEBSM_TI_MAX;
            }
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stTnpsCPU
             * multi variable consistency (DFC_St + DDRC_St + DFC_stFinal + DFC_stTnpsCPU )
             */
            if (  (DFC_st[numDfc] == dfcStOld)
                &&(ctPreDebSmall(numDfc) == (uint16)ddrcStOld) )
            {
                stUpdt = TRUE;

                DFC_st[numDfc] = dfcStNew;
                ctPreDebSmall(numDfc) = (uint16)ddrcStNew;

                /* reset final flag */
                DFC_clrStFinal(numDfc);

                #if (DSMCONF_SUP_TNPSCPU == 1)
                /* reset testNotPassedSinceCurrentPowerUp */
                DFC_setStTnpsCPU(numDfc);
                #endif

                #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                /* Check if the Unconfirmed This KeyOn-Cycle flag shall be cleared */
                if (stClrUnCfmd)
                {
                    /* Reset Unconfirmed This KeyOn-Cycle flag */
                    DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                }
                #endif

                DFC_SetStTripTran(numDfc);

                /* validate suggested entry */
                idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                if (idxSuggEntry != IDX_NOT_VALID)
                {
                    DFES_SetOrdTran(idxSuggEntry,
                                    ((dfcStNew & (DSM_SFCInt_t)DSM_ST_CHECK_INT_LDF_MSK)>0) );
                }

            }
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }

#if (DDRC_CT_ARDEB > 0)
        case DSM_DEB_AUTOSAR:
        {
            Dem_EventStatusType stLstRprtEveNew;

            /* AUTOSAR debounce level does not care about reset of LDF */
            ddrcStNew = 0;
            stLstRprtEveNew = DEM_EVENT_STATUS_INVALIDREPORT;

            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stTnpsCPU,
             * multi variable consistency (DFC_St + DDRC_St + DFC_stFinal + DFC_stTnpsCPU + DFC_stDcyTran)
             */
            if(  (DFC_st[numDfc] == dfcStOld)
               &&(DDRC_ctArDebLvl[idxDfcArDeb]   == (sint16)ddrcStOld)
               &&(DDRC_stLstRprtEve[idxDfcArDeb] == stLstRprtEveOld)
            )
            {
                stUpdt = TRUE;

                DFC_st[numDfc] = dfcStNew;
                DDRC_ctArDebLvl[idxDfcArDeb]   = (sint16)ddrcStNew;
                DDRC_stLstRprtEve[idxDfcArDeb] = stLstRprtEveNew;

                /* reset final flag */
                DFC_clrStFinal(numDfc);

                #if (DSMCONF_SUP_TNPSCPU == 1)
                /* reset testNotPassedSinceCurrentPowerUp */
                DFC_setStTnpsCPU(numDfc);
                #endif

                #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                /* Reset Unconfirmed This KeyOn-Cycle flag */
                DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                #endif

                DFC_SetStTripTran(numDfc);

                /* validate suggested entry */
                idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                if (idxSuggEntry != IDX_NOT_VALID)
                {
                    DFES_SetOrdTran(idxSuggEntry,
                                    ((dfcStNew & (DSM_SFCInt_t)DSM_ST_CHECK_INT_LDF_MSK)>0) );
                }

            }
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif
            break;
        }
#endif

        case DSM_DEB_NATIVE:
        default:
        {
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_START();
            #endif
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stTnpsCPU
             * multi variable consistency (DFC_St + [DDRC_St] +  DFC_stFinal + DFC_stTnpsCPU)
             */
            if (DFC_st[numDfc] == dfcStOld)
            {
                stUpdt = TRUE;

                DFC_st[numDfc] = dfcStNew;
                /* reset final flag */
                DFC_clrStFinal(numDfc);

                #if (DSMCONF_SUP_TNPSCPU == 1)
                /* reset testNotPassedSinceCurrentPowerUp */
                DFC_setStTnpsCPU(numDfc);
                #endif

                #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                /* Reset Unconfirmed This KeyOn-Cycle flag */
                DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                #endif

                DFC_SetStTripTran(numDfc);

                /* validate suggested entry */
                idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                if (idxSuggEntry != IDX_NOT_VALID)
                {
                    DFES_SetOrdTran(idxSuggEntry,
                                    ((dfcStNew & (DSM_SFCInt_t)DSM_ST_CHECK_INT_LDF_MSK)>0) );
                }

            }
            #if (REINIT_DFC_ROLLBACK > 0)
            DSM_LCK_END();
            #endif

            break;
        }
    }

    #if (REINIT_DFC_ROLLBACK == 0)
    /* end of global lock over the complete read-update-write sequence */
    DSM_LCK_END();
    #endif

    if (stUpdt == FALSE)
    {
        DFC_CntCllsn(&DFC_nrCllsnReInit, &myCnt, (uint16)numDfc);
    }

    } // end of while loop

    /* check if DFC is unused, set the tested flag for unused fault checks
     * the DINH_UdtDFCInh() must be afterwards,
     * usually a static unused DFC does no state transition here, TST and TSC were =1 before.
     * No locking is required because static unused DFCs have a stable state. */
    if ((DFC_GetCtlDisableMsk(numDfc) & (uint32)DSM_SetZDisblMsk) > 0)
    {
        uint32 stBuf; /* buffer for DDRC_st value */

        /* set tested and tested since clear flag for readiness calculation */
        dfcStNew = (DSM_SFCInt_t) (  DSM_ST_CHECK_INT_TSC_MSK /* tested since clear*/
                                   | DSM_ST_CHECK_INT_TST_MSK /* tested flag       */
        );
        DFC_st[numDfc] = dfcStNew;

        /* Also write initial values to DDRC_st and set TST-flag in DDRC_st */
        if(numDfc < DSM_ctCfgPreDebEvntUDMax) /* 32 bit Ram access */
        {
            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = DSM_CHECK_DEB_TI_MAX;

            /* set tested flag */
            SetDebTst(stBuf);

            /* Write local copy of DDRC status back to global variable */
            ctPreDeb(numDfc) = stBuf;
        }
        else if(numDfc < DSM_ctCfgPreDebEvntSmMax) /* 16 bit Ram access */
        {
            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = (uint32) DSM_CHECK_DEBSM_TI_MAX;

            /* set tested flag */
            SetDebSmTst(stBuf);

            /* Write local copy of DDRC status back to global variable */
            ctPreDebSmall(numDfc) = (uint16) stBuf;
        }
        else
        {
            /* Native or No-Debounce DFC, so no action necessary */
        }
    }

    /* update inhibit handler after DFC_st change, lock is not necessary */
    /* DINH filters for relevant changes --> Monitoring is stopped during reinit and restarted
     * newly after the transition finishes. Also, update of the fault state due to new driving
     * cycle start shall be counted as belonging to the new trip. Hence, last two arguments
     * are passed hardcoded as FALSE and TRUE respectively */
    DINH_UdtDFCInh(numDfc, dfcStOld, dfcStNew, FALSE, TRUE);


    /* trigger callbacks like InitMonitor() after central reset,
     * old state is no longer available (see AUTOSAR spec 403 Sequence diagram of Dem_ClearDTC).
     */

    #if (DSM_INIT_MONITORS_FUNCTION_NR >0)
    if (DFC_GetInitMonEvtFuncIdx(numDfc) != DSM_NO_INITMONITOR_CALLBACK)
    {
        (*DSM_InitMonEvtFunc[DFC_GetInitMonEvtFuncIdx(numDfc)])(DEM_INIT_MONITOR_RESTART);
    }
    #endif

    #if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0)
    if ((stUpdtDINH_ROE == (uint)DFC_ERR2OK) || (stUpdtDINH_ROE == (uint)DFC_ERR2OK_ACT))
    {
        /* Call Response On Event Function (EvtType=STATUS CHANGE ERR2OK) */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_STCHNG_ERR2OK,
            IDXFES_NOT_VALID,
            /* MISRA RULE 1 VIOLATION: Structure Event can't be initialised with a
            constant expression here  */
            (uint16)numDfc
        };
        /* Call Response On Event Function (EvtType=STATUS CHANGE ERR2OK) */
        DSM_EVT_TYP_STCHNG_ERR2OK_FNC(Event);
    }
    #endif

    #if (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
    if (stUpdtDINH_ROE == (uint)DFC_ERR2OK_ACT)
    {
        /* Call Response On Event Function (EvtType=STATUS CHANGE ERR2OK) */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_STCHNG_ERR2OK_ACT,
            IDXFES_NOT_VALID,
            /* MISRA RULE 1 VIOLATION: Structure Event can't be initialised with a
            constant expression here  */
            (uint16)numDfc
        };
        /* Call Response On Event Function (EvtType=STATUS CHANGE ERR2OK) */
        DSM_EVT_TYP_STCHNG_ERR2OK_ACT_FNC(Event);
    }
    #endif
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END

/**
 ***************************************************************************************************
 * Return debounce type of DFC
 *
 * \param       DFC number
 * \return      type of debouncing {large, small, native}
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
uint8 DFC_GetDfcDebType(uint16 numDfc)
{
    uint8 dfcDebTyp;


    if (numDfc < ((uint16) DSM_ctCfgPreDebEvntUDMax))
    {
        dfcDebTyp = DSM_DEB_LARGE;
    }
    else if (numDfc < ((uint16) DSM_ctCfgPreDebEvntSmMax))
    {
        dfcDebTyp = DSM_DEB_SMALL;
    }
    else if (numDfc < ((uint16) DSM_ctCfgPreDebNoDebMax))
    {
        dfcDebTyp = DSM_DEB_NATIVE;
    }
    else if (numDfc < ((uint16) DSM_ctCfgPreDebArCtrBaseClassMax))
    {
        dfcDebTyp = DSM_DEB_AUTOSAR;
    }
    else /* ArMonInternal, Native */
    {
        dfcDebTyp = DSM_DEB_NATIVE;
    }

    return (dfcDebTyp);
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END

/**
 ***************************************************************************************************
 * Return re-initialized debounce counter value of DFC, respecting multiple cycle debouncing
 *
 * \param       DFC number
 * \return      DDRC counter value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
uint32 DFC_GetReInitDebStLarge(uint16 numDfc, uint32 oldDebCntr)
{
    uint32 tmpDebCntr;

    /* fetch DDRC state */
    tmpDebCntr = oldDebCntr;

    if (DFC_GetDebEnvramIdx(numDfc) == DSM_NO_MULCYCLE_DEB)
    {
        /* DDRC state:
         *  keep "last fault state" flag,
         *  clear "Tested debouncing/detection active" flag,
         *  clear "Tested" flag,
         *  reset the debounce counter to start value
         * */
        tmpDebCntr = ((tmpDebCntr & (0x01ul << DSM_CHECK_DEB_LAST_RES_POS)) | DSM_CHECK_DEB_TI_MAX);
    }
    else
    {
        /* DDRC state: clear "Tested" flag */
        ClrDebTst(tmpDebCntr);
    }


    return (tmpDebCntr);
}

uint16 DFC_GetReInitDebStSmall(uint16 numDfc, uint16 oldDebCntrSm)
{
    uint32 tmpDebCntrSm;

    /* fetch DDRC state */
    tmpDebCntrSm = oldDebCntrSm;


    if (DFC_GetDebEnvramIdx(numDfc) == DSM_NO_MULCYCLE_DEB)
    {
        /* DDRC state:
         *  keep "last fault state" flag,
         *  clear "Tested debouncing/detection active" flag,
         *  clear "Tested" flag,
         *  reset the debounce counter to start value
         * */
        tmpDebCntrSm = ((tmpDebCntrSm & (0x01u << DSM_CHECK_DEBSM_LAST_RES_POS)) | DSM_CHECK_DEBSM_TI_MAX);
    }
    else
    {
        /* DDRC state: clear "Tested" flag */
        ClrDebSmTst(tmpDebCntrSm);
    }

    return (uint16)(tmpDebCntrSm);
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END

/**
 ***************************************************************************************************
 * Return clear debounce counter value of DFC
 *
 * \param       DFC number
 * \return      DDRC counter value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
uint32 DFC_GetClrDebStLarge(uint16 numDfc, bool stLDF)
{
    uint32 tmpDebCntr;

    PARAM_UNUSED(numDfc);
    /* set all timer bits in the debounce ram = timer inactive */
    tmpDebCntr = DSM_CHECK_DEB_TI_MAX;
    if(stLDF)
    {
        /* set last state fault */
        SetDebLastRes(tmpDebCntr);
    }

    return (tmpDebCntr);
}

uint16 DFC_GetClrDebStSmall(uint16 numDfc, bool stLDF)
{
    uint16 tmpDebCntrSm;

    PARAM_UNUSED(numDfc);
    /* set all timer bits in the debounce ram = timer inactive */
    tmpDebCntrSm = DSM_CHECK_DEBSM_TI_MAX;
    /* if previous state was debounced fault */
    if(stLDF)
    {
        /* set last state fault */
        SetDebSmLastRes(tmpDebCntrSm);
    }

    return (tmpDebCntrSm);
}


/* No inline function because DSM_CONF_DEB_MUL_DRIVING_CYCLES, DDRC_CT_MULCYCL_DEB_TOT would require additional includes */
uint16 DFC_GetDebEnvramIdx(uint16 numDfc)
{
    /* We reduce the variant handling for muldeb yes/no to this single point to make the code more readable
     * but this requires the runtime check for multiple debounce even in systems with no multiple debounce
     * configuration. Hopefully, compiler optimization ensures efficient handling.
     */
    #if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
    return (DSM_idxDebEnvram[numDfc]);
    #else
    PARAM_UNUSED(numDfc);
    return (DSM_NO_MULCYCLE_DEB);
    #endif
}


/* No inline function because DSM_INIT_MONITORS_FUNCTION_NR would require additional includes */
uint16 DFC_GetInitMonEvtFuncIdx(uint16 numDfc)
{
    #if(DSM_INIT_MONITORS_FUNCTION_NR >0)
    return (DSM_idxInitMonEvtFunc[numDfc]);
    #else
    PARAM_UNUSED(numDfc);
    return (DSM_NO_INITMONITOR_CALLBACK);
    #endif
}

void DFC_ClrAllDfcInNewTrip(void)
{
    DFC_idxTripTran = 0;
}

__PRAGMA_USE__CODE__dsm__HighSpeed__END


/**
 ***************************************************************************************************
 * This function tells if DFC is currently in reinitialization
 *
 * This function can be called at any time (only a call from preemptive task makes sense however)
 * and will return TRUE if DFC is currently in ReInit, i.e.an DFC report would be ignored.
 *
 * Multicore DSM does not ignore any DFC reports, so return value is always FALSE
 *
 *
 * \param      numCheck  Index of DFC in question
 * \return
 *             TRUE   - DFC in ReInit
 *             FALSE  - DFC not In ReInit
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DFC_GetInitState(uint numCheck)
{
    PARAM_UNUSED(numCheck);
    return (FALSE);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Return pointer to the DFC specific static disable mask array.
 *
 * \param       void
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFC_DisblMskPtrInit(void)
{
#if (DSMCONF_SUPGLBDISBLMSK == 0)
    #if (DFC_CTLDISBLLAYOUT_SY == 1)
        /* MISRA RULE 45 VIOLATION: pointer cast required to convert calibration structure -> array */
        DFC_adDisblMsk = &(DFC_DisblMsk2.DFC_Unused_C);

        #if (DFC_CALPRMSTATDISBLMSK_SC == 1)
          /* MISRA RULE 45 VIOLATION: pointer cast required to convert calibration structure -> array */
          DFC_adStaticDisblMsk = &(DFC_StaticDisblMsk.DFC_Unused_C);
        #endif
    #endif
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
