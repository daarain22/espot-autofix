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
#include "dfes_inf.h"


#ifndef DFES_PRVTSTRDLT_SY
  #error >>>> 'DFES_PRVTSTRDLT_SY' undefined!
#endif

/* DSMCONF_SUP_TNPSCPU              created via script - assumed under DSM control  */
/* DSM_INIT_MONITORS_FUNCTION_NR    disabled via && (0)  */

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


/* Order buffer for clear task, DFES_stClearOrder acts as a semaphore and requires lock protection!
 * clear request is in protected ram to make it reset safe, together with the transition request */
MEMLAY_USE_PROTRAM(uint16, DFES_stClearOrder);
MEMLAY_USE_PROTRAM(uint16, DFES_mskClrClsVis); /* clear visibility class mask */
MEMLAY_USE_PROTRAM(uint16, DFES_mskClrStVis);  /* clear visibility state mask */


/**
 ***************************************************************************************************
 * DFES_ClearDFC - Clear DFC from DFES
 * This function does the clear of a DFC in DFES as well as the DFC status bits
 * This function can be called directly
 *
 *
 * \param        DFC name which has to be cleared
 * \return       Status of Clear operation
 * \retval       0xFF - DFC is not in the valid range
 *               0x00 - DFC does not exist in DFES and only DFC status bits are cleared
 *               0x01 - Both DFES entry is cleared and DFC status bits are also cleared
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_ClearDFC(DSM_DFCType CName)
{
    uint stClrDFC;
    uint idxDFC;     /* DFC index number */
#if (DFES_PRVTSTRDLT_SY == 1)
    uint numClass;
#endif
    uint32  stClbDisblMsk;  /* buffer for DFC specific disable mask (application value) */
    DSM_SFCInt_t dfcStNew;
    DSM_SFCInt_t dfcStOld;
    uint8   locCntIdx;      /* local index to current "active-inhibit-update counter"         */


    idxDFC = CName.id; /* catch index of DFC */

    /* get dfc specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(idxDFC);

#if (DFES_PRVTSTRDLT_SY == 1)
    numClass = DFES_GetFltCls(idxDFC);  /* Get fault class of the check */
#endif
    /* MISRA RULE 12.4 VIOLATION: none of the called macros/functions have any side effects */
    if (    (idxDFC < DSM_ctCfgDFCMax )
         && (idxDFC != 0u)
         &&(!SrvB_GetBitU32_B(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
#if (DFES_PRVTSTRDLT_SY == 1)
         && (DFES_GetDLCOBDTrigger(numClass) != DTRG_NoTstrDlt.id)
#endif
       )

    {
#if (DDRC_CT_ARDEB > 0)
        uint16 idxDfcArDeb;
#endif
        uint8  dfcDebTyp;
        uint8  idxSuggEntry;   /* search dfc's entry without lock to speed up search within lock */

        stClrDFC = DFES_DFCCLR_STATUS;  /* default: only DFC status bits are cleared */
        dfcDebTyp = DFC_GetDfcDebType((uint16)idxDFC);
#if (DDRC_CT_ARDEB > 0)
        idxDfcArDeb  = ((uint16)idxDFC - DSM_ctCfgPreDebNoDebMax);
#endif

        /* search for entry before lock */
        idxSuggEntry = DFES_GetOrdEntry((uint16)idxDFC);

        DSM_LCK_START();
        /* lock provides:
         * single bit array protection for DFC_stFinal, DFC_stRdy, DFC_stTnpsCPU
         * multiple variable consistency (DFC_St + [DDRC_St]? + DFC_stFinal + DFC_stRdy + DFC_stTnpsCPU)
         */
        dfcStOld = DFC_st[idxDFC];
        dfcStNew = 0u;

        /* remember, that [potential] inhibit change in progress -
         * increment current "inhibit update active" counter,
         * and store counter instance */
        locCntIdx = DINH_InctFidUpds();
        DFC_st[idxDFC] = dfcStNew;

        /* deb type decision could be done outside of the lock -
         * since no long lock implemented for overall reduction  */
        if (dfcDebTyp == DSM_DEB_LARGE)
        {
            /* reset to timer inactive */
            ctPreDeb(idxDFC) = DSM_CHECK_DEB_TI_MAX;
        }
        else if (dfcDebTyp == DSM_DEB_SMALL)
        {
            /* reset to timer inactive */
            ctPreDebSmall(idxDFC) = DSM_CHECK_DEBSM_TI_MAX;
        }
#if (DDRC_CT_ARDEB > 0)
        else if (dfcDebTyp == DSM_DEB_AUTOSAR)
        {
            /* reset debouncing */
            DDRC_ctArDebLvl[idxDfcArDeb]   = (sint16)0;
            DDRC_stLstRprtEve[idxDfcArDeb] = DEM_EVENT_STATUS_INVALIDREPORT;
        }
#endif
        else
        {
            ;
        }

        DFC_clrStFinal(idxDFC);
        DFC_clrStRdy(idxDFC);

        #if (DSMCONF_SUP_TNPSCPU == 1)
        /* TestNotPassedSinceCurrentPowerUp */
        DFC_setStTnpsCPU(idxDFC);    /* Bit set to 1  */
        #endif

        #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
        /* When DFC_st[] was cleared completely, */
        /* also the Unconfirmed This KeyOn-Cycle flag will be reset in any case. */
        DFC_clrStUnCfmdThisKeyOnCyc(idxDFC);
        #endif

        /* validate suggested entry */
        idxSuggEntry = DFES_GetOrdValidEntry((uint16)idxDFC, idxSuggEntry);
        if (idxSuggEntry != IDX_NOT_VALID)
        {
            DFES_SetOrdTran(idxSuggEntry, FALSE); /* new LDF is fixed to zero */
            DFES_stOrdImdt[idxSuggEntry] |= DFES_ORD_CLR_IND_MSK;

            /* Both DFC entry and DFC status bits are cleared */
            stClrDFC = DFES_DFCCLR_STATUS_HISTORY;
        }

        DSM_LCK_END();

        /* DINH_NEWTRIPWITHFCMCLR_SC is irrelevant because it applies only to tester clear */
        DINH_UdtDFCInh((uint16)idxDFC, dfcStOld, dfcStNew, FALSE, FALSE);
        DINH_DecFidUpds(locCntIdx);

#if (DSM_INIT_MONITORS_FUNCTION_NR >0) && (0)
        /* we must trigger the callback here, but we cannot provide the callback's context to RTE
         * because it is from via API i.e. from any context                                       */
        if (DFC_GetInitMonEvtFuncIdx((uint16)idxDFC) != DSM_NO_INITMONITOR_CALLBACK)
        {
            (*DSM_InitMonEvtFunc[DFC_GetInitMonEvtFuncIdx((uint16)idxDFC)])(DEM_INIT_MONITOR_CLEAR);
        }
#endif

    }
    else
    {
        stClrDFC = DFES_DFCCLR_INVALID;  /* DFC is not in the valid range */
    }
    return (stClrDFC);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Do clear handling for one particular DFC implying no parallel reports of that DFC.
 *
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
void DFES_ClearDfcSerialized(uint16 numDfc)
{
    uint32 ddrcStNew;
    uint32 ddrcStOld;
    uint32 myCnt;
    DSM_SFCInt_t dfcStNew;
    DSM_SFCInt_t dfcStOld;
    DSM_SFCInt_t myDfcStClrMsk;
#if (DDRC_CT_ARDEB > 0)
    uint16 idxDfcArDeb;
#endif
    uint8 dfcDebTyp;
    uint8 idxSuggEntry;   /* search dfc's entry without lock to speed up search within lock  */
#if (DDRC_CT_ARDEB > 0)
    Dem_EventStatusType stLstRprtEveOld;
#endif
    bool clrDfcReq;         /* clear job addresses the current DFC */
    bool clrStRdy;          /* clear PID01 readiness */
    bool clrSt_Final_TnpsCPU; /* multiple bits are handled equally */
    bool stUpdt;            /* update of DFC state was successful */

    /* bits to keep of DFC_st (do bitwise AND) */
    myDfcStClrMsk = 0xFF; /* default keep all bits */
    clrStRdy = FALSE;
    clrDfcReq = FALSE;
    clrSt_Final_TnpsCPU = FALSE;

    if (DFES_stClearOrder == DFES_CLEAR_ALL_INIT)
    {
        myDfcStClrMsk = 0u;
        clrStRdy = TRUE;
        clrDfcReq = TRUE;
        clrSt_Final_TnpsCPU = TRUE;
    }
    else if (DFES_stClearOrder == DFES_CLEAR_ALL)
    {
#if (DFES_PRVTSTRDLT_SY == 1)
        uint8 numClass;

        numClass = (uint8) DFES_GetFltCls(numDfc);

        /* if DFES_PRVTSTRDLT_SY = 1, then the DFC status will be reset for all DFCs only in
         end of line clear. In other clear modes, only the checks which are allowed for
         deletion by the tester will have the DFC status reset */
        if (DFES_GetDLCOBDTrigger(numClass) != DTRG_NoTstrDlt.id)
#endif
        {
            myDfcStClrMsk = 0u;
            clrStRdy = TRUE;
            clrDfcReq = TRUE; /* visibility is not checked here, it will be checked by central actor */
            clrSt_Final_TnpsCPU = TRUE;
        }
        /* we do not delete and partially restore maxFlt for DFCs with DTRG_NoTstrDlt */

    }
    else if (   (DFES_stClearOrder == DFES_CLEAR_LIST)
             || (DFES_stClearOrder == DFES_CLEAR_LIST_DTCGROUP)
             || (DFES_stClearOrder == DFES_CLEAR_LIST_DTCORIGIN))
    {
#if (DFES_PRVTSTRDLT_SY == 1)
        uint8 numClass;

        numClass = (uint8) DFES_GetFltCls(numDfc);

        /* if DFES_PRVTSTRDLT_SY = 1, then the DFC status will be reset for all DFCs only in
         end of line clear. In other clear modes, only the checks which are allowed for
         deletion by the tester will have the DFC status reset */
        if (DFES_GetDLCOBDTrigger(numClass) != DTRG_NoTstrDlt.id)
#endif
        {
            if (DFES_DFCClrListEntry(numDfc))
            {
                myDfcStClrMsk = 0u;
                clrDfcReq = TRUE;
                clrSt_Final_TnpsCPU = TRUE;
            }
            else
            {
                myDfcStClrMsk = ~((DSM_SFCInt_t)(
                          DSM_ST_CHECK_INT_TSC_MSK /* clear testSinceClear */
                        | DSM_ST_CHECK_INT_TST_MSK /* clear tested         */
                ));
            }
            /* clear readiness independent from DFC is addressed by clear or not */
            clrStRdy = TRUE;
        }
    }
    else if (DFES_stClearOrder < (uint) DSM_ctCfgDFCMax)
    {
#if (DFES_PRVTSTRDLT_SY == 1)
        uint8 numClass;

        numClass = (uint8) DFES_GetFltCls(numDfc);

        /* if DFES_PRVTSTRDLT_SY = 1, then the DFC status will be reset for all DFCs only in
         end of line clear. In other clear modes, only the checks which are allowed for
         deletion by the tester will have the DFC status reset */
        if (DFES_GetDLCOBDTrigger(numClass) != DTRG_NoTstrDlt.id)
#endif
        {
            if (DFES_stClearOrder == numDfc)
            {
                myDfcStClrMsk = 0u;
                clrDfcReq = TRUE;
                clrSt_Final_TnpsCPU = TRUE;
            }
            else
            {
                myDfcStClrMsk = ~((DSM_SFCInt_t)(
                           DSM_ST_CHECK_INT_TSC_MSK /* clear testSinceClear */
                         | DSM_ST_CHECK_INT_TST_MSK /* clear tested         */
                ));
            }
            /* clear readiness independent from DFC is addressed by clear or not */
            clrStRdy = TRUE;
        }
    }
    else
    {
        /* satisfy MISRA */
        ;
    }

    /* process the complete DFC state */
    dfcDebTyp = DFC_GetDfcDebType(numDfc);
#if (DDRC_CT_ARDEB > 0)
    idxDfcArDeb  = (numDfc - DSM_ctCfgPreDebNoDebMax);
    stLstRprtEveOld = DEM_EVENT_STATUS_INVALIDREPORT; // unused init value
#endif
    ddrcStOld = 0; /* default value for DSM_DEB_NATIVE */

    myCnt = 0;
    stUpdt = FALSE;

    /* search for entry before lock */
    idxSuggEntry = IDX_NOT_VALID;
    if (clrDfcReq)
    {
        idxSuggEntry = DFES_GetOrdEntry(numDfc);
    }

    while (stUpdt == FALSE)
    {
        /* do a global lock over the complete read-update-write sequence */
        DSM_LCK_START();

        switch (dfcDebTyp)
        {
            /* lock inside each case provides:
             * multiple variable consistency (DDRC_st + DFC_st)
             */
            case DSM_DEB_LARGE:
            {
                ddrcStOld = ctPreDeb(numDfc);
                dfcStOld = DFC_st[numDfc];
                break;
            }

            case DSM_DEB_SMALL:
            {
                ddrcStOld = ctPreDebSmall(numDfc);
                dfcStOld = DFC_st[numDfc];
                break;
            }

#if (DDRC_CT_ARDEB > 0)
            case DSM_DEB_AUTOSAR:
            {
                ddrcStOld = (uint32) DDRC_ctArDebLvl[idxDfcArDeb];
                stLstRprtEveOld = DDRC_stLstRprtEve[idxDfcArDeb];
                dfcStOld = DFC_st[numDfc];
                break;
            }
#endif

            case DSM_DEB_NATIVE:
            default:
            {
                dfcStOld = DFC_st[numDfc];
                break;
            }

        }; /* end of switch */

        /* calculate dfcStNew first to derive ddrcStNew and set both consistently under lock */
        dfcStNew = dfcStOld & (myDfcStClrMsk);

        if (dfcDebTyp == DSM_DEB_LARGE)
        {
            ddrcStNew = DFC_GetClrDebStLarge(numDfc, ((dfcStNew & DSM_ST_CHECK_INT_LDF_MSK) > 0));
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stRdy, DFC_stTnpsCPU
             * multiple variable consistency (DFC_St + DDRC_St + DFC_stFinal + DFC_stRdy + DFC_stTnpsCPU)
             */
            if ((DFC_st[numDfc] == dfcStOld) && (ctPreDeb(numDfc) == ddrcStOld))
            {
                stUpdt = TRUE;
                DFC_st[numDfc] = dfcStNew;
                ctPreDeb (numDfc) = ddrcStNew;

                if (clrSt_Final_TnpsCPU)
                {
                    /* reset Final=0, TnpsCPU=1 */
                    DFC_clrStFinal(numDfc);
#if (DSMCONF_SUP_TNPSCPU == 1)
                    DFC_setStTnpsCPU(numDfc);
#endif
                }

                if (clrStRdy)
                {
                    DFC_clrStRdy(numDfc);
                }

                if (clrDfcReq)
                {
                    /* validate suggested entry */
                    idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                    if (idxSuggEntry != IDX_NOT_VALID)
                    {
                        DFES_SetOrdTran(idxSuggEntry, FALSE); /* new LDF is fixed to zero */
                        DFES_stOrdImdt[idxSuggEntry] |= DFES_ORD_CLR_CTRCLD_MSK;
                    }

                    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                    /* When DFC_st[] was cleared completely and DFES entry would also be cleared, */
                    /* also the Unconfirmed This KeyOn-Cycle flag will be reset in any case. */
                    DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                    #endif
                }

                #if(DINH_NEWTRIPWITHFCMCLR_SC == 1)
                DFC_SetStTripTran(numDfc);
                #endif
            }
        }
        else if (dfcDebTyp == DSM_DEB_SMALL)
        {
            ddrcStNew = DFC_GetClrDebStSmall(numDfc, ((dfcStNew & DSM_ST_CHECK_INT_LDF_MSK) > 0));
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stRdy, DFC_stTnpsCPU
             * multiple variable consistency (DFC_St + DDRC_St + DFC_stFinal + DFC_stRdy + DFC_stTnpsCPU)
             */
            if (   (DFC_st[numDfc] == dfcStOld)
                 &&(ctPreDebSmall(numDfc) == (uint16) ddrcStOld))
            {
                stUpdt = TRUE;

                DFC_st[numDfc] = dfcStNew;
                ctPreDebSmall (numDfc) = (uint16) ddrcStNew;

                if (clrSt_Final_TnpsCPU)
                {
                    /* reset Final=0, TnpsCPU=1 */
                    DFC_clrStFinal(numDfc);
#if (DSMCONF_SUP_TNPSCPU == 1)
                    DFC_setStTnpsCPU(numDfc);
#endif
                }

                if (clrStRdy)
                {
                    DFC_clrStRdy(numDfc);
                }

                if (clrDfcReq)
                {
                    /* validate suggested entry */
                    idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                    if (idxSuggEntry != IDX_NOT_VALID)
                    {
                        DFES_SetOrdTran(idxSuggEntry, FALSE); /* new LDF is fixed to zero */
                        DFES_stOrdImdt[idxSuggEntry] |= DFES_ORD_CLR_CTRCLD_MSK;
                    }

                    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                    /* When DFC_st[] was cleared completely and DFES entry would also be cleared, */
                    /* also the Unconfirmed This KeyOn-Cycle flag will be reset in any case. */
                    DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                    #endif
                }

                #if(DINH_NEWTRIPWITHFCMCLR_SC == 1)
                DFC_SetStTripTran(numDfc);
                #endif
            }
        }

#if (DDRC_CT_ARDEB > 0)
        else if (dfcDebTyp == DSM_DEB_AUTOSAR)
        {
            Dem_EventStatusType stLstRprtEveNew;

            ddrcStNew = 0;
            stLstRprtEveNew = DEM_EVENT_STATUS_INVALIDREPORT;
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stRdy, DFC_stTnpsCPU
             * multiple variable consistency (DFC_St + DDRC_St + DFC_stFinal + DFC_stRdy + DFC_stTnpsCPU)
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

                if (clrSt_Final_TnpsCPU)
                {
                    /* reset Final=0, TnpsCPU=1 */
                    DFC_clrStFinal(numDfc);
#if (DSMCONF_SUP_TNPSCPU == 1)
                    DFC_setStTnpsCPU(numDfc);
#endif
                }

                if (clrStRdy)
                {
                    DFC_clrStRdy(numDfc);
                }

                if (clrDfcReq)
                {
                    /* validate suggested entry */
                    idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                    if (idxSuggEntry != IDX_NOT_VALID)
                    {
                        DFES_SetOrdTran(idxSuggEntry, FALSE); /* new LDF is fixed to zero */
                        DFES_stOrdImdt[idxSuggEntry] |= DFES_ORD_CLR_CTRCLD_MSK;
                    }

                    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                    /* When DFC_st[] was cleared completely and DFES entry would also be cleared, */
                    /* also the Unconfirmed This KeyOn-Cycle flag will be reset in any case. */
                    DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                    #endif
                }

                #if(DINH_NEWTRIPWITHFCMCLR_SC == 1)
                DFC_SetStTripTran(numDfc);
                #endif
            }
        }
#endif

        else
        {
            /* lock provides:
             * single bit array protection for DFC_stFinal, DFC_stRdy, DFC_stTnpsCPU
             * multiple variable consistency (DFC_St + [DDRC_St] + DFC_stFinal + DFC_stRdy + DFC_stTnpsCPU)
             */
            if (DFC_st[numDfc] == dfcStOld)
            {
                stUpdt = TRUE;

                DFC_st[numDfc] = dfcStNew;

                if (clrSt_Final_TnpsCPU)
                {
                    /* reset Final=0, TnpsCPU=1 */
                    DFC_clrStFinal(numDfc);
#if (DSMCONF_SUP_TNPSCPU == 1)
                    DFC_setStTnpsCPU(numDfc);
#endif
                }

                if (clrStRdy)
                {
                    DFC_clrStRdy(numDfc);
                }

                if (clrDfcReq)
                {
                    /* validate suggested entry */
                    idxSuggEntry = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);
                    if (idxSuggEntry != IDX_NOT_VALID)
                    {
                        DFES_SetOrdTran(idxSuggEntry, FALSE);  /* new LDF is fixed to zero */
                        DFES_stOrdImdt[idxSuggEntry] |= DFES_ORD_CLR_CTRCLD_MSK;
                    }

                    #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
                    /* When DFC_st[] was cleared completely and DFES entry would also be cleared, */
                    /* also the Unconfirmed This KeyOn-Cycle flag will be reset in any case. */
                    DFC_clrStUnCfmdThisKeyOnCyc(numDfc);
                    #endif
                }

                #if(DINH_NEWTRIPWITHFCMCLR_SC == 1)
                DFC_SetStTripTran(numDfc);
                #endif
            }
        }

        /* end of global lock over the complete read-update-write sequence */
        DSM_LCK_END();

        if (stUpdt == FALSE)
        {
            DFC_CntCllsn(&DFC_nrCllsnClear, &myCnt, (uint16) numDfc);
        }

    } /* end of while loop */

    /* Check if DFC is unused, set the tested flag for unused fault checks
     * and call DSM_UdtDFCInh() afterwards,
     * Usually a static unused DFC does no state transition here, TST and TSC were =1 before.
     * No locking is required because static unused DFCs have a stable state. */
    if ((DFC_GetCtlDisableMsk(numDfc) & (uint32) DSM_SetZDisblMsk) > 0)
    {
        uint32 stBuf; /* buffer for DDRC_st value */

        /* set tested and tested since clear flag for readiness calculation */
        dfcStNew = (DSM_SFCInt_t)(DSM_ST_CHECK_INT_TSC_MSK /* tested since clear*/
        | DSM_ST_CHECK_INT_TST_MSK /* tested flag       */
        );
        DFC_st[numDfc] = dfcStNew;

        /* Also write initial values to DDRC_st and set TST-flag in DDRC_st */
        if (numDfc < DSM_ctCfgPreDebEvntUDMax) /* 32 bit Ram access */
        {
            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = DSM_CHECK_DEB_TI_MAX;

            /* set tested flag */
            SetDebTst(stBuf);

            /* Write local copy of DDRC status back to global variable */
            ctPreDeb (numDfc) = stBuf;
        }
        else if (numDfc < DSM_ctCfgPreDebEvntSmMax) /* 16 bit Ram access */
        {
            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = (uint32) DSM_CHECK_DEBSM_TI_MAX;

            /* set tested flag */
            SetDebSmTst(stBuf);

            /* Write local copy of DDRC status back to global variable */
            ctPreDebSmall (numDfc) = (uint16) stBuf;
        }
        else
        {
            /* Satisfy MISRA */
        }
    }

    #if(DINH_NEWTRIPWITHFCMCLR_SC == 0)
    /* update inhibit handler after DFC_st change, lock is not necessary */
    /* DINH filters for relevant changes --> FCM clear does not start a new trip and
     * also, monitoring is blocked during FCM clear and started newly after FCM clear.
     * Thus, the last two arguments are directly passed as FALSE */
    DINH_UdtDFCInh(numDfc, dfcStOld, dfcStNew, FALSE, FALSE);
    #else
    /* update inhibit handler after DFC_st change, lock is not necessary */
    /* DINH filters for relevant changes --> Monitoring is stopped during FCM clear and restarted
     * newly after the transition finishes. Also, update of the fault state due to FCM clear
     * shall be counted as belonging to the new trip. Hence, last two arguments
     * are passed hardcoded as FALSE and TRUE respectively */
    DINH_UdtDFCInh(numDfc, dfcStOld, dfcStNew, FALSE, TRUE);
    #endif

    /* trigger callbacks like InitMonitor() after central reset,
     * old state is no longer available (see AUTOSAR spec 403 Sequence diagram of Dem_ClearDTC).
     */
#if (DSM_INIT_MONITORS_FUNCTION_NR >0)
    if (clrDfcReq)
    {
        if (DFC_GetInitMonEvtFuncIdx(numDfc) != DSM_NO_INITMONITOR_CALLBACK)
        {
            (*DSM_InitMonEvtFunc[DFC_GetInitMonEvtFuncIdx(numDfc)])(DEM_INIT_MONITOR_CLEAR);
        }
    }
#endif
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END
