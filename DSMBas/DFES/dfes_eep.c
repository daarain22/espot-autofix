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
 *              DSM - Persistent storing during drive handling
 *              Functions to monitor the delete demand via tester interface
 *              Help Functions to handle the EEPROM access
 *              Help Functions to store the delete counter
 *
 * \scope       INT
 *************************************************************************************************
 */
/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

#ifndef DSM2SG_EXCH_SC
#error >>>> 'DSM2SG_EXCH_SC' not defined!
#endif
#ifndef DFES_PDTC_SY
#error >>>> 'DFES_PDTC_SY' not defined!
#endif

/*
 *************************************************************************************************
 * Defines
 *************************************************************************************************
 */
/*
 *************************************************************************************************
 * Constants
 *************************************************************************************************
 */
/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */
/**
 Delete Counter, stored in ENVRAM, to check if last erase demand was successful.
 Updated by function DFES_Clear()
 NONVOLATILE
 */
/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8, DFES_ENVRAMDltCnt);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* Buffer for EEPROM access / shadow in RAM of EEP block
 * structure created via script (and pushed to EEP ...)
 * */
MEMLAY_USE_PROTRAM (Eep_DFES_Clear_t, DFES_RdBuf);
/* Indicates detection of interrupted clear requests at init */
MEMLAY_USE_PROTRAM (static bool, DFES_chkClrSeq);

/* indicator for power-on case - "Protected Ram is Valid"
 * Name mnemonic                  +---    - +--    + - -
 * used to trigger initial EEP block reading */
MEMLAY_USE_PROTRAM (bool, DSM_stProtdRamVld);

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
static uint16 DFES_stLstClearOrder_u16; /* DFES_Clear block mirror request - handshake variable */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

/* Delete Counter stored in EEPROM for Delete Demand Management */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* status of EEP order queue */
/* EEP operation feed back result;
 * 2 separate variables one each for Read and Write operation is used for this purpose.  
 */
static uint8 DFES_stLocEEPReadOrder;
static uint8 DFES_stLocEEPWrOrder;
/* EEP write request/repeat request state           */
static uint8 DFES_stEepWrReq;       

/* Since it was decided that variable used for EEP operation feedback result
*  should not be overwritten and used for some other operation 
*  (even though functionally it has no impact) it was decided that a new variable\flag
*  would be used for this purpose.
*/
#if (DFES_PDTC_SY > 0)
static uint8 DFES_stEepWrPdtcUpdt;
#endif

/* Flag to trigger one time actions in at first clear request of a cycle without repeat of
 * interrupted clear requests
 */
static bool  DFES_clrRdBufFlg;
static uint8 DFES_EEPROMDltCnt;     /* EEPROM delete counter */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
bool DFES_PDTCStore;        /* PDTC storage indication bit from the Postdrive handling  */
bool DFES_stPrgEvt;         /* indication bit for programming event based on ProgVersId */
#if (DSM2SG_EXCH_SC > 0)
bool DFES_stECUExch;        /* indication bit for ECU exchange                          */
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_BlkEepRead(void);
#if(DFES_PDTC_SY > 0)
static void DFES_CreatPdtcFromBlk(void);
static uint8 DFES_GetPdtcIdxInEep(uint8 idxEntry, uint8 maxPDTCBuf);
static uint8 DFES_CreatPdtcEntry(uint16 numDfc);
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Read DFES EEP block (including PDTC entries if configured)
 *
 * Is called only during the start of DFES initialization - before driving cycle evaluation process.
 * The stored PDTCs must be inserted into DFES - but the following initialization may remove them
 * immediately.
 * This is the only approach which need no prediction about the PDTC state in the next driving cycle.
 *
 * This function does the PDTC entry handling from the EEP block..
 * If a programming event is detected then the PDTC markings are removed.
 * If there was no programming event, then the function reads back the PDTCs that are stored in the
 * EEPROM (DFES_Clear) block. The PDTCs are checked against the ones in the ENVRAM. If the PDTCs
 * are also present in the ENVRAM, then they are made visible in Mode $0A. If the PDTCs are not
 * available in the ENVRAM then the old PDTC markings are removed and the PDTCs from the EEPROM
 * are placed in the ENVRAM in ERASED state with Mode $0A visibility. If the EEPROM read fails
 * then the function relies on the ENVRAM contents for PDTC marking as this is not a recoverable
 * state.
 *
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_PdtcRead(void)
{
    /* DSM_stProtdRamVld means the shadow/mirror buffer of EEP in protected RAM contains valid data.
     * DSM_stProtdRamVld is FALSE at the very first system start.
     */
    if (DSM_stProtdRamVld == FALSE)
    {
        /* Read EEP block into shadow/mirror buffer.
         * Set DSM_stProtdRamVld=TRUE with a successful EEP read.
         * Provide global flags DFES_stPrgEvt, DFES_stECUExch.
         */
        DFES_BlkEepRead();

        /* merge result of programming event detections
         * A) from program version id see DFES_BlkEepRead() --> DSM_GetPrgVersId()
         * B) from DSM_Conf interface DSM_GetPrgEvt()
         */
        if (DSM_GetPrgEvt() > 0u)
        {
            DFES_stPrgEvt = TRUE;
        }

        if(  (DSM_stProtdRamVld != FALSE)   /* EEP block has been read successfully */
           &&(DFES_stPrgEvt == FALSE)   /* no reprogramming */
#if (DSM2SG_EXCH_SC > 0)
           &&(DFES_stECUExch == FALSE)  /* no ECU exchange */
#endif
          )
        {
        /* Evaluate the refreshed shadow/mirror buffer content.
         * Skip the evaluation in case of DFES_stPrgEvt, DFES_stECUExch.
         */

#if (DFES_PDTC_SY > 0)
            /* reconstruct PDTCs based on EEP buffer
             * [priority for EEP buffer information after power-off only!] */
            DFES_CreatPdtcFromBlk();
#endif
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_PdtcWrite()    Handler for storing DFES EEP block (and updating PDTC information)
 *
 * The following informations are stored in the DFES EEP block
 *
 *   1) PDTC information
 *   2) Clear-Execution information
 *   3) Program/ECU Identification
 *
 * (DFES_PDTCStore == TRUE) requests to store 1) and 3) during Pre/Post-Drive.
 * (DFES_stLstClearOrder_u16 != DFES_CLEAR_IDLE) requests to store 2) but it writes 1) and 3), too.
 *
 * This function continuously updates the content of the EEP mirror in memory.
 * The continuous update handles partly the PDTC states of DFES (cooperative to ScanOrder!).
 * PDTC selection and promotion to stored is done here.
 * (ScanOrder does the usual healing, but this function removes PDTC via calibration).
 *
 * The function runs cyclically, triggered by DFES_100ms().
 * Clear request have a higher priority, hence clearing can delay a PDTC storage.
 * This ensures that the clear removes the most recent OkCycle attribute properly.
 * The function implements a (polling) handler to execute different types of EEP storing requests.
 * The PDTC storing/selection process must be cooperative to ScanOrder execution
 * [same actor - serialized to DFES_Proc_Orders()], since the entry state must be stable
 * during PDTC selection.
 * DFES_PdtcWrite() writes to DFES_entrySt[] - the PDTC selection is done here!
 * By centralizing the writing point (introducing a handler), it is easier to protect the structure.
 * The polling handler must be active during all SyC states in order to store the block
 * in drive, postdrive and in pre-drive.
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_PdtcWrite(void)
{
#if (DFES_PDTC_SY > 0)
    uint8 idxDfes;      /* Iterator for DFES entry index               */
    uint8 numPdtcLim;   /* Limit for the number of stored PDTCs        */
    uint8 numPdtc;      /* Iterator for PDTCs                          */

    /* PDTC selection without EEP storing
     * adding at most one PDTC per call is sufficient */
     uint8 pdtcCandidate;
     uint8 oldestSeq;


     numPdtc = 0;   /* start at first location */


    /* Based on successful storing of EEP block - the PDTC-stored flags are set.
     * These transitions are executed once after a successful writing of EEP block,
     * setting the PDTC stored property.
     * */
    if ((DFES_stLocEEPWrOrder == EEP_ORDSTAT_I_SUCCEEDED) && (DFES_stEepWrPdtcUpdt > 0u))
    {
        uint8  idxEntry;
        uint16 pdtcNumDfc;
        uint8  idxPdtcBuf;


        numPdtcLim = SrvB_Min_U8((uint8)DFES_numPDTC_C , (uint8)DFES_CNF_MAX_PDTC);

        for (idxDfes = 0; idxDfes < DFES_NUM_ENTRY_U8_BITBASE; idxDfes++)
        {
            /* temporary reset of DFES_entryStPdtcStrd is ok, because there is only cooperative access */
            DFES_entryStPdtcStrd[idxDfes] = 0;
        }

        /* Loop over all EEP stored PDTC entries
         * Entries stored to EEP acquire the PDTC-stored property.
         */
        for (idxPdtcBuf = 0; idxPdtcBuf < numPdtcLim; idxPdtcBuf++)
        {
            /* if DFC-Id is feasible - get the entry position and promote entry */
            pdtcNumDfc = (uint16) (DFES_RdBuf.pdtcNum_au16[idxPdtcBuf] & DFES_PDTC_DFC_INDEX_MSK);

            if (pdtcNumDfc < DSM_NUM_DFC_MAX) /* feasible DFC Id */
            {
                idxEntry = (uint8) DFES_ConvChkNum2Idx(pdtcNumDfc);
                if (idxEntry < DFES_CNF_NUM_ENTRIES) /* implicit check for IDX_NOT_VALID */
                {
                    /* Promote selected PDTCs to stored PDTCs
                     * if entry state has changed since EEP buffer writing,
                     * no promotion will take place */
                    if (DFES_IS_PDTC_ENTRY_ST(DFES_entrySt[idxEntry]))
                    {
                        DFES_SET_ENTRYST_PDTC_STRD(idxEntry);
                    }
                    else
                    {
                        /* Entry state has changed since selection - ignore selection (don't enter PDTC)
                         * (time healing, clear request might have outdated the PDTC-entering
                         *  condition - the OBD-confirmed state - PDTC selection)
                         */
                        ;
                    }
                }
            }
        }

        /* Reset the flag to indicate that one time Pdtc transition actions required on successful 
         * Eep Write request are now executed\completed.
         */
        DFES_stEepWrPdtcUpdt = 0u;
        /* 
         * [remaining part reacts on  != EEP_ORDSTAT_I_PENDING
         * to exclude any interference] */
    }
#endif


    /* If the EEP writing is still in progress / not yet finished
     * neither update of the EEP buffer nor a new request are allowed
     * */
    if (DFES_stLocEEPWrOrder != EEP_ORDSTAT_I_PENDING)
    {
        /* Update of EEP buffer mirror is possible
         * if the state is stable (no transition handling)
         * and no open write request
         *
         * 1st:  update PDTC part
         */
        if ((DSMAUX_stTranGlbJob == DSM_TRAN_IDLE) && (DFES_stEepWrReq == 0u))
        {
#if(DFES_PDTC_SY > 0)

            numPdtcLim = SrvB_Min_U8((uint8)DFES_numPDTC_C , (uint8)DFES_CNF_MAX_PDTC);

            pdtcCandidate = IDXFES_NOT_VALID;
            oldestSeq = DFES_IDX_SEQ_EMPTY;     /* largest value */

            /* all currently DFES entries marked as PDTC are entered into the buffer  */
            for (idxDfes = 0; idxDfes < (uint) DFES_numEntries; idxDfes++)
            {
                if (numPdtc < numPdtcLim)
                {
                    /* collect additional PDTCs - unless buffer is filled */

                    if (DFES_IS_PDTC_ENTRY_ST(DFES_entrySt[idxDfes]))
                    {
                        /* keep existing, active PDTC entries -
                         * unless (now!) calibrated as not MIL relevant */
                        if((DFES_GetMIL(DFES_GetFltCls(DFES_numDFC[idxDfes])) & DFES_LAMP_MODE_ON) > 0u)
                            /* if continuous MIL calibrated for this check   */
                        {
                            DFES_RdBuf.pdtcNum_au16[numPdtc] = DFES_EEPBUFFRMT(idxDfes);
                            numPdtc++;
                        }
                        else
                        {
                            /* in rare cases of re-calibration of active PDTC entry - clear PDTC property */
                            DFES_entrySt[idxDfes] = DFES_CLRPDTC_STATE(DFES_entrySt[idxDfes]);
                        }
                    }
                    else
                    {
                        /* look for best PDTC candidate (MIL-On must be reached!)
                         * assumed DFES_HandleOutState() updated the lamp state
                         *   --> new entries initialized with MIL-Off!
                         *
                         * candidate entered in EEP next pass only - then
                         * the (numPdtc < numPdtcLim) above will prevent additional selections ...*/
                        if ((DFES_OutLamps[idxDfes] & DFES_ST_LAMP_OUT_MIL) > 0u)
                        {
                            /* PDTC candidate found! */
                            /* best (oldest) candidate is selected by loop */
                            if (DFES_idxSequence[idxDfes] < oldestSeq)
                            {
                                pdtcCandidate = idxDfes;
                                oldestSeq = DFES_idxSequence[idxDfes];
                            }
                        }
                    }

                }
                /* no else case:
                 * do not select further PDTC if the buffer is already filled,
                 * existing PDTCs have priority!
                 * In case of decreasing numPdtcLim taking the first ones is feasible
                 * */
            }

            /* Current PDTC entries has been entered into EEP buffer
             * numPdtc entries are occupied (limited to numPdtcLim) */
            DFES_ctPDTC = numPdtc; /* publish number of current PDTCs */

            /* A slow selection is sufficient.
             * Each pass select one entry; next pass will enter the selected entry into EEP buffer */
/* MISRA RULE 12.4 VIOLATION: DSM_PDTCDisbl() delivers a return value without side effects */
            if(   (pdtcCandidate != IDXFES_NOT_VALID)
               && (numPdtc < numPdtcLim)
               && (DSM_PDTCDisbl() == 0u)
            /* API can disable the PDTC selection (use case is vehicle production process )*/
            )

            {
                /* mark entry as selected PDTC - besides MIL-On the state is now checked too */
                if (DFES_entrySt[pdtcCandidate] == DFES_ENTRYST_C_MILON)
                {
                    DFES_entrySt[pdtcCandidate] = DFES_ENTRYST_PS_CONF;
                }
                else if (DFES_entrySt[pdtcCandidate] == DFES_ENTRYST_C_MHEAL)
                {
                    DFES_entrySt[pdtcCandidate] = DFES_ENTRYST_PS_HEAL;
                }
                else
                {
                    /* entry state change impossible since selection above (cooperative handling)
                     * this else case can not be reached  */
                    ;
                }
            }

            /* fill remaining PDTC-EEP block with empty indication DFC_EMPTY_PDTC_MARKER
             * start with first not filled entry  numPdtc  until physical limit of block  */
            for (numPdtc = numPdtc; numPdtc < DFES_CNF_MAX_PDTC; numPdtc++)
            {
                DFES_RdBuf.pdtcNum_au16[numPdtc] = DFC_EMPTY_PDTC_MARKER;
            }

#endif


            /* Update clearing information upon clear request only
             *
             * Proceed with buffer update (after "1st:  update PDTC part")
             * 2nd: update Clear order
             */
            if (DFES_stLstClearOrder_u16 != DFES_CLEAR_IDLE)
            {
                if(DFES_clrRdBufFlg != FALSE)
                {
                    DFES_RdBuf.LstVisibleClsMsk_u16   = 0u;
                    DFES_RdBuf.LstVisibleStMsk_u16    = 0u;
                    DFES_RdBuf.LstClrOrdEEPDltCnt_u8  = 0u;
                    DFES_RdBuf.stClearDTCOriginMskOrder_u8 = 0u;
                }

                /* Evaluate clear request, CLEAR_ALL and CLEAR_ALL_INI are different flags */
                if (DFES_stLstClearOrder_u16 == DFES_CLEAR_ALL_INIT)
                {
                    DFES_RdBuf.LstClrOrdEEPDltCnt_u8  |= (DFES_CLR_ALLINI_BIT_MSK | DFES_EEPROMDltCnt);
                }

                if (DFES_stLstClearOrder_u16 == DFES_CLEAR_ALL)
                {
                    DFES_RdBuf.LstClrOrdEEPDltCnt_u8  |= (DFES_CLR_ALL_BIT_MSK  | DFES_EEPROMDltCnt);

                    /* Merge the information about the CLEAR_ALL request into the EEP structure */
                    /* update EEPROM Buffer */
                    DFES_RdBuf.LstVisibleClsMsk_u16   |= DFES_mskClrClsVis;
                    DFES_RdBuf.LstVisibleStMsk_u16    |= DFES_mskClrStVis;
                }

                /* In addition to DFES_CLEAR_ALL_INIT, DFES_CLEAR_ALL request,
                 * we repeat Dem_ClearDTC(primary/secondary) requests after powerfail.
                 * Therefore we track those requests separately in EEP.
                 */
                if (DFES_stLstClearOrder_u16 == DFES_CLEAR_LIST_DTCORIGIN)
                {
                    /* primary and secondary are different flags */

                    if((DFES_stClearDTCOriginMskOrder & DEM_ORIGIN_PRIMARY) == DEM_ORIGIN_PRIMARY)
                    {
                        DFES_RdBuf.stClearDTCOriginMskOrder_u8  |= (uint8)DEM_ORIGIN_PRIMARY;
                        DFES_RdBuf.LstClrOrdEEPDltCnt_u8 |=  DFES_EEPROMDltCnt;
                    }

                    if((DFES_stClearDTCOriginMskOrder & DEM_ORIGIN_SECONDARY) == DEM_ORIGIN_SECONDARY)
                    {
                        DFES_RdBuf.stClearDTCOriginMskOrder_u8  |= (uint8)DEM_ORIGIN_SECONDARY;
                        DFES_RdBuf.LstClrOrdEEPDltCnt_u8 |=  DFES_EEPROMDltCnt;
                    }
                }

                /* This is a clear request. Hence store this information into EEP immediately */
                DFES_stEepWrReq = 1u;
                /* EEP write will be requested - not finished
                 * Handshake variable DFES_stLstClearOrder_u16 is reset to be sensitive to new requests
                 * [But DFES_stLstClearOrder_u16 is not protected until consumption by DFES_PdtcWrite,
                 *  it is only protected as long as (DFES_stClearOrder!=DSM_CLEAR_IDLE)]
                 */
                DFES_stLstClearOrder_u16 = DFES_CLEAR_IDLE;
            }


            /* Update EEP buffer with new checksums / IDs
             * Reset on change (PDTC, IUMPR, DFES) must already be executed at init.
             * These IDs match to the PDTCs selected with this program version ...
             *
             * 3rd: update IDs
             */
            DFES_RdBuf.ChkSumPrgEvt_u64 = DSM_GetPrgVersId();
#if (DSM2SG_EXCH_SC > 0)
            DFES_RdBuf.EcuId_u8 = (uint8) DFC_GetECUId();
#endif

            /* DFES block shadow RAM is valid now */
            DSM_stProtdRamVld = TRUE;
        }

        /* consume DFES_PDTCStore request and transform it into
         * store EEPROM request */
        if(DFES_PDTCStore != FALSE)
        {
            DFES_stEepWrReq = 1u; /* Request for an EEPROM storage                 */

            /* Clear this bit once when this function is executed at least during the
             postdrive. Make sure that no pending clear request are available.
             This bit is set twice during the postdrive */
            DFES_PDTCStore = FALSE; /* Reset the request from DSM postdrive handling */
        }

        /* All data is prepared
         *  - current ECU/Program Ids
         *  - clear information updated  upon clear request
         *  - PDTC information upon each pass
         *
         *  Clearing requests (handshake variable DFES_stLstClearOrder_u16) and
         *  DFES_PDTCStore requests originating from DSMAux (handshake variable DFES_PDTCStore)
         *  are immediately acknowledged and create the write request    DFES_stEepWrReq
         *
         *  This request is reset by a successful EEP write acknowledge
         *  (nothing more to do ...)
         */

        if (DFES_stEepWrReq > 0u)
        {
            uint8  stRetVal;
            /* Place the request for EEP write - until entered in queue  */
            stRetVal = Eep_Write(EEP_DFES_CLEAR, &DFES_RdBuf, &DFES_stLocEEPWrOrder);
            if (stRetVal !=  EEP_WRITE_I_ACCEPTED)
            {
                /* Write request is not accepted - keep request active until accepted by EEP */
                /* Store monitor in case of wrong parameter ... (development errors) */
                DFES_MON(DFES_EEPBUF_OVF, 0u, stRetVal);
            }
            else
            {
                /* Set the flag to indicate that Eep write request is placed
                 * and subsequent one time actions related to Pdtc
                 * (Setting the Pdtc stored flags etc) needs to be triggered 
                 * once the Write request is successful.
                 */
#if(DFES_PDTC_SY > 0)
                DFES_stEepWrPdtcUpdt = 1u;
#endif                
                DFES_stEepWrReq = 0u;
            }
        }
    } /* while EEP copies the mirror - do nothing! */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Delete Demand Management via tester interface
 *
 * no protection of access is done at this time (no use of atomic)
 *
 * \param            void
 * \return           void
 * \retval
 * \seealso
 * \usedresources    no report of fault is allowed until this function is finished
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_DltDemMnmt(void)
{
    /*
     * Key points of EEP secured clear requests:
     *
     * If initialization detects interrupted clear requests, we repeat them.
     * We keep the EEP content and merge additional clear requests of the cycle into it.
     * The EEP delete counter indicates already a change compared with ENVRAM.
     *
     * If initialization does not detect interrupted clear requests, the first clear request
     * of the cycle erases the old EEP content (state and class masks, clear order)
     * and updates the EEP delete counter. We will merge further clear request of the cycle
     * without updating the EEP delete counter
     * (One update per cycle is enough to indicate a change compared with ENVRAM)
     */

    if(DFES_chkClrSeq == FALSE)
    {
        /* Init did not detect interrupted clear request
         * and this is the first normal clear request of the cycle */

        /* Trigger erase of EEP content and update of EEP delete counter once,
         * for the first clear request of this cycle
         */
        DFES_clrRdBufFlg = TRUE;
        DFES_chkClrSeq   = TRUE;
    }
    else
    {
        /* do not clear EEP content, do not update EEP delete counter */
        DFES_clrRdBufFlg = FALSE;
    }

    if(DFES_clrRdBufFlg != FALSE)
    {
       /* Update DFES_EEPROMDltCnt
        * avoid zero as counter value, because DFES_ENVRAMDltCnt gets also zero via invalid ENVRAM.
        * Counter range is 1..3 according DFES_EEP_WR_CNT_MSK
        */
        DFES_EEPROMDltCnt++;
        if ((DFES_EEPROMDltCnt & DFES_EEP_WR_CNT_MSK) == 0u)
        {
            DFES_EEPROMDltCnt = 0x01;
        }
    }

    /*
    There is no need to copy the visibility masks
    DFES_mskClrClsVis
    DFES_mskClrStVis
    because they will not change until next clear request.
    Handshake variable DFES_stLstClearOrder_u16 ensures, that at least one clear gets acknowledged.
    Multiple clears in a fast sequence (faster than processed by PDTCWrite()) are excluded.
    Only DFES_GetStClr() evaluates DFES_stLstClearOrder_u16.
    */
    DFES_stLstClearOrder_u16 = DFES_stClearOrder;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Store Delete Counter to ENVRAM Location
 *
 * Is called at last step in DSMAUX_Clear_Proc() after clearing is finished.
 *
 * no protection of access is done at this time (no use of atomic)
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources    no report of fault is allowed until this function is finished
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_StrDltCnt(void)
{
    /* store EEPROM delete counter to ENVRAM location  */
    DFES_ENVRAMDltCnt = DFES_EEPROMDltCnt;

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#if(DFES_PDTC_SY > 0)
/**
 ***************************************************************************************************
 * Restores the PDTC entries from DFES EEP block into the DFES NVRAM variables.
 * Called at power-on initialization only
 * \param            void
 * \return           void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_CreatPdtcFromBlk(void)
{

    /* Pushes  PDTCs based on  EEP block  information into DFES
     *
     * Only the EEP content is base of Service$0A (has priority since latest update!)
     *
     * Approach:
     * 1) If PDTC according DFES state, but not listed in EEP-Buffer
     *    enter most likely DFES state without PDTC property, update priority
     *    (MEM flag in case of entering erased)
     *    [if-then in 1st loop over DFES entries]
     *
     * 2) If PDTC according DFES state AND EEP Buffer
     *    Update/Merge PDTC substates based on DFES and EEP information
     *    (sub-state information - (like qualified DCY, ok tested -
     *     are restored from EEP; progress from last cycle are merged here)
     *    [if-else in 1st loop over DFES entries]
     *
     * 3) If PDTC according EEP Buffer, but not in DFES stored
     *    Insert new entry based in PDTC state (according stored EEP qualifications)
     *    Do no merge information from previous DFES cycle
     *    [2nd loop over EEP buffer entries]
     *
     * If neither in DFES nor in EEP buffer listed as PDTC - ignored.
     *
     *
     * This code is executed only once per power-up at initialization
     * Special handling for 2ECU
     * (storing PDTCs for both ECUs; restoring entries according to the current ECU-Id)
     *  is currently not implemented.)
     *
     *
     *  EEP encoding of PDTCs
     *
     *
     *
     */

    uint16 idxDFC;
    uint8  numPdtcLim;
    uint8  idxDfes;
    uint8  numPdtc;

    /* Evaluate the maximal number of active PDTCs,
     * make sure that the validated limit is not larger than the number of PDTCs
     * configured/calibrated in the project
     * */
    numPdtcLim = SrvB_Min_U8((uint8)DFES_numPDTC_C , (uint8)DFES_CNF_MAX_PDTC);

    /* reset number of active PDTCs  - explicit initialization
     * updating of global variable OK since executed during initialization only */
    DFES_ctPDTC = 0;

    for (idxDfes = 0; idxDfes < (uint) DFES_numEntries; idxDfes++)
    {
        /* If     entry in state PDTC
         *    and not listed in EEP buffer
         *
         * --> remove PDTC property of entry (otherwise untouched)
         *
         * Note: the sequence number and dlc are not updated in case of entrySt changes
         */


         /* Temporary reset of ENTRYST_PDTC_STRD is ok, because there is only cooperative access.
          * We set the stored flag again during EEP evaluation.
          * DFES_entryStPdtcStrd[] is already cleared because we call DFES_CreatPdtcFromBlk() only
          * in context of protected RAM lost.
          * We reclear here for robustness. */
         DFES_CLR_ENTRYST_PDTC_STRD(idxDfes);


        if (DFES_IS_PDTC_ENTRY_ST(DFES_entrySt[idxDfes]))
        {
            /* look up for this DFC in EEP buffer */
            numPdtc = DFES_GetPdtcIdxInEep(idxDfes, numPdtcLim);
            if (numPdtc == IDX_NOT_VALID)
            {
                /* PDTC according to DRAM , but not listed in EEP block
                 * --> erase PDTC property of entry
                 * [in case of current MIL-On only selection vanishes]
                 * */
                DFES_entrySt[idxDfes] = DFES_CLRPDTC_STATE(DFES_entrySt[idxDfes]);

                if (DFES_entrySt[idxDfes] == DFES_ENTRYST_ERASED)
                {
                    /* had PDTC property - now erased  --> remove DFC mem flag */
                    DFES_numDFCImdt[idxDfes]    = 0u;
                    DFC_clrStMem(DFES_numDFC[idxDfes]);
                }
                DFES_prioEntryImdt[idxDfes] = DFES_GetPrioDfcEntrySt(DFES_numDFC[idxDfes], DFES_entrySt[idxDfes]);
                /* priority updated to allow best selection for new entries
                 * since called in initialization writing to lock-protected element allowed */
            }
            else
            {
                /* in DFES and in EEP block - both marked as PDTC remains active
                 * in case of erased PDTC ensure the quality states are merged (ok, qualified) from EEP block
                 *  (under normal circumstances RAM written later - information preserved) */
                if (DFES_entrySt[idxDfes] < DFES_ENTRYST_PENDING)
                /* the PDTC attributes (ok, qualified) do not apply to states >= DFES_ENTRYST_PENDING */
                {
                    /* using a property of the state encoding of DFES_entrySt[] must be preserved  */
                    if ((DFES_RdBuf.pdtcNum_au16[numPdtc] & DFES_PDTC_MINIMUM_RATIO_DC_MSK) > 0u)
                    {
                        /* ensure that cycle qualification is set */
                        DFES_entrySt[idxDfes] =  DFES_ENTRY_PDTC_QUALIF(DFES_entrySt[idxDfes]);
                    }
                    if ((DFES_RdBuf.pdtcNum_au16[numPdtc] & DFES_PDTC_MOST_RECENT_OK_DC_MSK) > 0u)
                    {
                        /* ensure that ok tested (most recent cycle)  is set */
                        DFES_entrySt[idxDfes] =  DFES_ENTRY_PDTC_OKTST(DFES_entrySt[idxDfes]);
                    }
                }

                /* set ENTRYST_PDTC_STRD because EEP storage is verified */
                DFES_SET_ENTRYST_PDTC_STRD(idxDfes);

                /* mark entry in EEP mirror as already handled - PDTC entry already exists */
                DFES_RdBuf.pdtcNum_au16[numPdtc] |= DFES_PDTC_TEMPOR_MARKED_MSK;

                DFES_ctPDTC++;
            }
        }
    }

    /* Enter new PDTC entries based on EEP buffer contents (not already handled) */
    for (numPdtc = 0; numPdtc < (uint) numPdtcLim; numPdtc++)
    {
        if ((DFES_RdBuf.pdtcNum_au16[numPdtc] & DFES_PDTC_TEMPOR_MARKED_MSK) == 0u)
        {
            idxDFC = ((DFES_RdBuf.pdtcNum_au16[numPdtc]) & DFES_PDTC_DFC_INDEX_MSK) ;
            if ((idxDFC != DFC_UNUSED) && (idxDFC < (uint) DSM_ctCfgDFCMax))
            {
                /* valid DFC-Id
                 * limitation concerning DFES_ctPDTC < numPdtcLim implicitly fulfilled
                 * due to size of regarded buffer - no need for additional check:
                 * valid DFC-Id (no EEP Marker as invalid DFC-Id for empty line)
                 * PDTCs are entered starting with index 0 -
                 * considering only the first entries is therefore sufficient     */
                idxDfes = (uint8) DFES_ConvChkNum2Idx(idxDFC);
                if (idxDfes == IDX_NOT_VALID)
                {
                    /* create new entry in state PDTC erased
                     * The entry is created here - this is an exception from the
                     * otherwise strictly rule "all state changes introduced via order[] by scan_order()"
                     * Reason:
                     *     all data executed only after power-fail initialization (no multicore!)
                     *       --> feasible (unless context gets changed)
                     *     all data available, which need otherwise storing in order
                     *       (or with slightly less rule violation - passed in DFES entry variables)
                     *       --> less ressources used
                     */
                    idxDfes = DFES_CreatPdtcEntry(idxDFC);
                    /* update if idxDfes - therefore now condition below feasible  */
                }
                else
                {
                    /* entry exists, but PDTC property is missing */
                    if (DFES_IS_PDTC_ENTRY_ST(DFES_entrySt[idxDfes]) == FALSE)
                    {
                        /* go to closest stored PDTC state
                         * in case of erased state - reset cycle qualification/healing property    */
                        DFES_entrySt[idxDfes] = DFES_NXTPDTC_STATE(DFES_entrySt[idxDfes]);

                        /* priority updated to compete with next enforced new PDTC ...  */
                        DFES_prioEntryImdt[idxDfes] =
                                DFES_GetPrioDfcEntrySt(DFES_numDFC[idxDfes], DFES_entrySt[idxDfes]);
                    }
                }
                /* ensure that EEP stored qualities are preserved - if entry exists/got created    */
                if (idxDfes != IDX_NOT_VALID)
                {
                    /* using a property of the state encoding of DFES_entrySt[] must be preserved  */
                    if ((DFES_RdBuf.pdtcNum_au16[numPdtc] & DFES_PDTC_MINIMUM_RATIO_DC_MSK) > 0u)
                    {
                        /* ensure that cycle qualification is set */
                        DFES_entrySt[idxDfes] =  DFES_ENTRY_PDTC_QUALIF(DFES_entrySt[idxDfes]);
                    }
                    if ((DFES_RdBuf.pdtcNum_au16[numPdtc] & DFES_PDTC_MOST_RECENT_OK_DC_MSK) > 0u)
                    {
                        /* ensure that ok tested (most recent cycle)  is set */
                        DFES_entrySt[idxDfes] =  DFES_ENTRY_PDTC_OKTST(DFES_entrySt[idxDfes]);
                    }

                    /* set ENTRYST_PDTC_STRD because EEP storage is verified */
                    DFES_SET_ENTRYST_PDTC_STRD(idxDfes);

                    /* avoid immediate healing of [unexpected] PDTC
                     * [if the legally feasible PDTC healing during driving (single shot diagnose)
                     *  is used it must be ensured that the EEP block is written after healing!
                     *  otherwise the entry might stuck in PDTC state ...]
                     *  DFES_CYC_DRVFAILD_MSK prevents adding ok cycle during this init
                     */
                    DFES_chkSt[idxDfes] &= (uint16) ~DFES_CYC_DRVPASSD_MSK;
                    DFES_ctPDTC++;
                }
            }
        }
        else
        {
            /* remove temporary marker (optional - would be overwritten at next EEP storing ...) */
            DFES_RdBuf.pdtcNum_au16[numPdtc] &= (uint16)~DFES_PDTC_TEMPOR_MARKED_MSK;
        }
    }

    /* not more than  numPdtcLim  PDTC entries can exist (restored from EEP)
     * DFES_ctPDTC is initialized - same number as in EEP buffer!
     */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * Executes the DFES EEP block reading and stores global conditions for other DSM modules.
 *   DFES_stPrgEvt      Programming event (based on DSM EEP block)
 *   DFES_stECUExch     ECU switching/replacing in case of 2ECU system
 * The DFES mirror RAM block is initialized (new IDs are already stored).
 * Since called on power-on initialization only the result is immediately available!
 * (This immediate reaction is functionally used!)
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_BlkEepRead(void)
{
    /* reads EEP block
     * reading conditions/success stored in measurement point   DFES_ChkLstDltDemExCond_mp
     * global variables store result/potential reset requests:
     *
     *    DFES_stPrgEvt             DSM specific reprogramming event (resets DSM states!)
     *    DFES_stECUExch            in case of 2 ECU systems - slot derived ECU-Id slot changed!
     *    DFES_stRepClrAftPwrFail   cleared DSM state not stored in ENVRam - replay clearing
     *    DFES_stRepClrDtcOriginAftPwrFail  DSM state after Autosar DEM clear not stored in ENVRam
     *                                      replay clearing (for primary and secondary memory)
     *  */
    uint8  stLocal;
    uint8  stRetVal;

    /* Explicit initialization of global variable to is 0 not necessary;
     * This function is called as one of the first DSM processes in initialization,
     * such that DFES_stPrgEvt is valid before any other DSM usage.
     * */
    DFES_stPrgEvt = FALSE;
#if (DSM2SG_EXCH_SC > 0)
    DFES_stECUExch = FALSE;
#endif

    stLocal = DFES_READBLKST_INIT;
    stRetVal = Eep_Read(EEP_DFES_CLEAR, &DFES_RdBuf, &DFES_stLocEEPReadOrder);
    if (stRetVal == EEP_READ_I_ACCEPTED)
    {
        /* a simple If case is okay, because function call is done during init ->
         Order queue is executed immediately... */
        /* access to EEPROM successful, check if order is processed */
        if (DFES_stLocEEPReadOrder == EEP_ORDSTAT_I_SUCCEEDED)
        {
            uint64 eepChkSum;
            uint64 chkSum;
        #if (DSM2SG_EXCH_SC > 0)
            uint8  eepEcuId;
            uint8  ecuId;
        #endif


            /* DFES block shadow RAM is valid now */
            DSM_stProtdRamVld = TRUE;
            stLocal = DFES_READBLKST_SUCCESS;

            /* Check for programming event: */
            eepChkSum = DFES_RdBuf.ChkSumPrgEvt_u64;
            chkSum = DSM_GetPrgVersId();
            if (eepChkSum != chkSum)
            {
                DFES_stPrgEvt = TRUE;
                stLocal |= DFES_READBLKST_PRGCHG;
            }

#if (DSM2SG_EXCH_SC > 0)
            eepEcuId = DFES_RdBuf.EcuId_u8;
            ecuId = (uint8) DFC_GetECUId();
            if (eepEcuId != ecuId)
            {
                DFES_stECUExch = TRUE;
                stLocal |= DFES_READBLKST_2ECUCHG;
            }
#endif

            /* Copy delete counter from eeprom to global count variable: */
            DFES_EEPROMDltCnt = (DFES_RdBuf.LstClrOrdEEPDltCnt_u8 & DFES_EEP_WR_CNT_MSK);

            if(   (DFES_stPrgEvt == FALSE)  /* no reprogramming */
    #if (DSM2SG_EXCH_SC > 0)
               && (DFES_stECUExch == FALSE) /* no ECU exchange */
    #endif
              )
            {
                /* Check for canceled clear due to powerfail: */
                if (DFES_ENVRAMDltCnt != DFES_EEPROMDltCnt)
                {
                    /* we will repeat DFES_CLEAR_ALL, DFES_CLEAR_ALL_INIT if it had been
                     * the last clear request
                     */
                    if( ((DFES_RdBuf.LstClrOrdEEPDltCnt_u8 & DFES_CLR_ALL_BIT_MSK) == DFES_CLR_ALL_BIT_MSK)
                      ||((DFES_RdBuf.LstClrOrdEEPDltCnt_u8 & DFES_CLR_ALLINI_BIT_MSK)== DFES_CLR_ALLINI_BIT_MSK))
                    {
                        DFES_stRepClrAftPwrFail = TRUE;
                        stLocal |= DFES_READBLKST_RECLEAR;
                    }
                    else
                    {
                        stLocal |= DFES_READBLKST_NOCLEAR;
                    }

                    /* we will always repeat Dem_ClearDTC(primary/secondary), if they had been
                     * corrupted by a powerfail (the last clear request could be another one)
                     */
                    if (DFES_RdBuf.stClearDTCOriginMskOrder_u8 > 0x00)
                    {
                        /* there are Dem_ClearDTC(primary/secondary) requests
                         * in addition to evaluation of DFES_RdBuf.stLstClearOrder_u16
                         */
                        stLocal |= DFES_READBLKST_DEMCLEAR;
                    }

                    /* set the flag that any interrupted clear has been detected */
                    DFES_chkClrSeq = TRUE;
                }
                else
                {
                    /* Reset EEP stored primary/secondary clear requests.
                     * There is a unconditional EEP storage trigger at start of postdrive */
                    DFES_RdBuf.stClearDTCOriginMskOrder_u8 = 0x00;
                }
                DFES_stRepClrDtcOriginAftPwrFail = DFES_RdBuf.stClearDTCOriginMskOrder_u8;

            }
        }
        else
        {
            /* Eep_Read() was not successful:
             * Either EEP has read replacement/history values
             * or there was another unexpected issue.
             * Anyway we will not use use the values in mirror due to DSM_stProtdRamVld = FALSE
             *
             * prevent Clear Request in next cycle due to uninitialized DFES_Clear-mirror
             * (if no Clear executed the initial data with DFES_RdBuf.EEP_DltCnt_u8 == 0 will be stored):
             * initialize the of erase counter based on current ENVRam counter value */
            stLocal = DFES_READBLKST_NOREAD;
            DFES_MON(DFES_EEPRD_NOSUCSS, 0u, DFES_stLocEEPReadOrder);
            DFES_EEPROMDltCnt = DFES_ENVRAMDltCnt;
            DFES_RdBuf.LstClrOrdEEPDltCnt_u8 = (DFES_EEPROMDltCnt & DFES_EEP_WR_CNT_MSK);
            
            /* The other variables related to Clear Request are also cleared to prevent the
             * access of the same in case of replacement\history values or             
             * junk values(in case of EEP_ORDSTAT_E_ABORTED) being read.
             */
            DFES_RdBuf.LstVisibleClsMsk_u16 = 0u;
            DFES_RdBuf.LstVisibleStMsk_u16  = 0u;
            DFES_RdBuf.stClearDTCOriginMskOrder_u8 = 0u;
        }
    }
    else
    {
        /* EEP rejected our Eep_Read() during init --> assume a programming event
         * reason:
         * configuration/scheduling error assumed
         *   visible consequences will ensure correction
         *   executed clear request will update all DFES_Clear data */
        DFES_stPrgEvt = TRUE;
        stLocal = DFES_READBLKST_NOACCES;
        DFES_MON(DFES_EEPRD_FAIL, 0u, stRetVal);
    }




    /* publish EEP reading condition for documentation/testing  */
    DFES_ChkLstDltDemExCond_mp = (uint8) stLocal;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#if(DFES_PDTC_SY == 1)
/**
 ***************************************************************************************************
 * For the passed DFES index "idxEntry" the index of an associated PDTC entry in the EEP block
 * is (buffer limited by "maxPDTCBuf") is returned.
 * If no associated EEP buffer index was found IDX_NOT_VALID is returned.
 *
 * \param            idxEntry     DFES-index of handled entry
 * \param            maxPDTCBuf   max. index of searched EEP buffer
 * \return           EEP buffer index of associated PDTC entry (or IDX_NOT_VALID if not found)
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static uint8 DFES_GetPdtcIdxInEep(uint8 idxEntry, uint8 maxPDTCBuf)
{
    /* Returns EEP buffer index of DFC associated to IdxDFES entry
     * If not listed in EEP PDTC buffer 0xFF (IDX_NOT_VALID) is returned
     *
     * */
    uint16 numDfc;
    uint8  idxPdtcBuf;
    uint8  idxPdtcFound;

    /* The more stable / already processed DFES_numDFC[] is looked up;
     * DFES_numDFCImdt[] might be already allocated by other DFC.
     */
    numDfc = DFES_numDFC[idxEntry];
    idxPdtcFound = IDX_NOT_VALID;
    for (idxPdtcBuf = 0; idxPdtcBuf < maxPDTCBuf; idxPdtcBuf++)
    {
        /* compare DFC-id of  EEP block shadow against selected DFES entry DFC */
        if ((DFES_RdBuf.pdtcNum_au16[idxPdtcBuf] & DFES_PDTC_DFC_INDEX_MSK) == numDfc)
        {
            idxPdtcFound = idxPdtcBuf;
            /* break used for speedup and stack (only one idxPdtc* variable) */
            break;
        }
    }

    return (idxPdtcFound);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * Query the status of the clear task/ order buffer.
 *
 * Returns if an order is currently under process or available for new orders.
 *
 * \return      1 = clear task busy = no further orders accepted at the moment, 0 = available
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetStClr(void)
{
    uint retVal; /* return value    */

    retVal = 0u; /* initialize with positive result */

    /* If there is an active clear request */
    if ((DFES_stClearOrder != DFES_CLEAR_IDLE) ||
    /* or "Clear stored PDTC entries" not executed */
    (DFES_stLstClearOrder_u16 != DFES_CLEAR_IDLE) ||
    /* or "EEP write block" order status still pending */
    (DFES_stLocEEPWrOrder == EEP_ORDSTAT_I_PENDING) ||
    /* or "EEP Order could not be placed" until now */
    (DFES_stEepWrReq > 0u))
    {
        retVal = 1u;
    }

    return (retVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#if(DFES_PDTC_SY > 0)
/**
 ***************************************************************************************************
 * Allocates PDTC entry for passed DFC "numDfc" is requested via order buffer.
 * The line, where the entry was created is returned.
 *
 * \param            numDFC     DFC-Id for which a PDTC entry gets created
 * \return           entry index where the new entry was created/allocated
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static uint8 DFES_CreatPdtcEntry(uint16 numDfc)
{
    /* create PDTC entry for passed numDfc
     *
     * in case of overflow even with LDF == 1 the entry might be missing
     * therefore the case LDF == 1 must be considered.
     *
     * The data part of this entry can not be valid (new data requested...)
     * */
    uint8  pdtcPrio;
    uint8  idxDFES;
    uint16 locOrd;

    pdtcPrio = DFES_GetPrioDfcEntrySt(numDfc, (uint8)DFES_ENTRYST_PE_NON);

    idxDFES = DFES_CreatOrdEntry(numDfc, pdtcPrio);
    /* the order handling is done within DFES_CreatOrdEntry()
     * [setting memFlag, DFC, priority ...] */
    if (idxDFES != IDX_NOT_VALID)
    {
        /* Order is not access under lock due to initialization
         * DFES_entrySt[] is used to transfer/store the acquired PDTC quality states
         * and accessed outside of DFES_ScanOrder()
         * - only feasible since executed in initialization (no parallelism!) */

        DFES_InitNewEntry(idxDFES, numDfc);
        DFES_entrySt[idxDFES] = DFES_ENTRYST_PE_NON;
        /* store PDTC create as order (for ROE still necessary)
         * [ROE called by dfes_scan_order() but within initialization - not from 20ms task] */
        locOrd = DFES_ORD_INIT_MSK | DFES_ORD_RST_PDTC_MSK;
        if ((DFC_st[numDfc] & DSM_ST_CHECK_INT_LDF_MSK) != 0u)
        {
            /* in the unexpected case of a preemptied entry with LDF == 1 */
            locOrd |= DFES_ORD_INTL_LDF_MSK;
            DFES_entrySt[idxDFES] = DFES_ENTRYST_PP_NON;
            /* special handling of dataSt; we request a FRZ and ENV data capture */
            DFES_stDataImdt[idxDFES] = DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK;
        }
        else
        {
            /* special handling of dataSt; we request a FRZ and ENV data capture
             * to reset ctFreq[] and to have at least some environment data.
             * The dataSt is ERASED so any diagnosis input will capture new FRZ and ENV data. */
            DFES_stDataImdt[idxDFES] = DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV;
        }
        DFES_stOrdImdt[idxDFES] |= locOrd;

        DFES_numDFC[idxDFES] = numDfc;
    }
    return(idxDFES);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

