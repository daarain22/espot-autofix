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
#include "epmsyn_caspos_inf.h"


/*
 ***************************************************************************************************
 * Check extern declared defines
 ***************************************************************************************************
 */

#ifndef CASTYP_SY
    #error >>>> 'CASTYP_SY' not defined!
#endif
#ifndef CAS_ADAP_SY
    #error >>>> 'CAS_ADAP_SY' not defined!
#endif
#ifndef CAS_I1_SY
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_O1_SY
    #error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_I2_SY
    #error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O2_SY
    #error >>>> 'CAS_O2_SY' not defined!
#endif
#ifndef CAMSFT_VARIINTK_SC
    #error >>>> 'CAMSFT_VARIINTK_SC' not defined!
#endif
#ifndef CAMSFT_VARIOUTL_SC
    #error >>>> 'CAMSFT_VARIOUTL_SC' not defined!
#endif
#ifndef EPM_INDCAMSFTCFG_SC
    #error >>>> 'EPM_INDCAMSFTCFG_SC' not defined!
#endif
#if (CAS_I1_SY == 0)&&(CAS_O1_SY == 0)&&(CAS_I2_SY == 0)&&(CAS_O2_SY == 0)
    #error >>>> module sensless, at least one camshaft sould be used!
#endif
#ifndef SY_DNWVPSE
    #error >>>> 'SY_DNWVPSE' not defined!
#endif
#ifndef SY_DNWVPSA
    #error >>>> 'SY_DNWVPSA' not defined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

 /* states EpmSyn_stCaSEval */
#define NO_CASPOS            0
#define SEARCH_CASPOS        1
#define VERIFY_CASPOS        2
#define SWTOFF_CASPOS        3
#define EVAL_CASPOS          4

#define SIGTAB_EMPTY   -1

#if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
/* detected edge failures when tolerant pattern matching is active */
#define EPMSYN_EDGE_OK      0
#define EPMSYN_EDGE_EARLY   1
#define EPMSYN_EDGE_LATE    2
#endif /* (CASTYP_SY == 5) || (CASTYP_SY == 0) */


#if (CASTYP_SY == 2)
/* Begin PRINCE-specific CaS-pattern matching */
 /* 3tooth-flywheel: signal-level of camshaft signal */
 /* CaS-Level LOW */
 #define LOW 0
 /* CaS-Level HIGH */
 #define HIGH 1
/* End PRINCE-specific CaS-pattern matching */
#endif /* CASTYP_SY == 2 */


/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */
static void EpmSyn_InitSigTab(enum EpmHCaS_numCaS_t ctCaS,
                              sint16 phiCurrPos,
                              sint16 ctLstEdge,
                              bool stClrComplete);

static uint8 EpmSyn_ChkGapPos(sint32 phiEvent1,
                              sint32 phiEvent2,
                              sint32 phiNxtGap);

#if ((CAS_ADAP_SY > 0) && (CASTYP_SY != 4))
LOCAL_INLINE void EpmSyn_CorrPhiCaSPos(enum EpmHCaS_numCaS_t ctCaS,
                                       const EpmHCaS_stBufCtr_t *CaSBuf,
                                       const sint32*  numSegSerLst,
                                       sint32 numMatchPos );
#endif

#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0))&&((CASTYP_SY == 5) || (CASTYP_SY == 0))
LOCAL_INLINE void EpmSyn_TolerantSearch(uint8 dCaSSegMsk,
                                        const uint8 *dSegSeries,
                                        const sint16 *phiSegLenLocal,
                                        const sint16 *phiSegLenTolLocal,
                                        sint32 *phiSegLen,
                                        sint16 *phiLstEdge,
                                        uint32 *stRes,
                                        uint8 *stLev,
                                        sint32 *numNewEdges,
                                        enum EpmHCaS_numCaS_t ctCaS);
#endif

#if ((SY_DNWVPSE > 0) || (SY_DNWVPSA > 0))
LOCAL_INLINE  void EpmSyn_UpdMPSuppRvsRot(enum EpmHCaS_numCaS_t ctCaS, bool stSupp);

LOCAL_INLINE bool EpmSyn_isCamsftLockPosn(enum EpmHCaS_numCaS_t ctCaS);
#endif /*if ((SY_DNWVPSE > 0) || (SY_DNWVPSA > 0))*/

/***************************************************************************************************
 * Variables
 **************************************************************************************************/
__PRAGMA_USE__epm__nsync__RAM__arr8__START
uint8  EpmSyn_ctEdgeMapEqui[NUMCASMAX][EPMCAS_NUMSEG_SC];
__PRAGMA_USE__epm__nsync__RAM__arr8__END

#if (CASTYP_SY != 4)
static EpmSyn_CaSData_t EpmSyn_CaSData[NUMCASMAX];
#endif

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if ((SY_DNWVPSE > 0) || (SY_DNWVPSA > 0))
__PRAGMA_USE__CODE__epm__HighSpeed__START
LOCAL_INLINE bool EpmSyn_isCamsftLockPosn(enum EpmHCaS_numCaS_t ctCaS)
{
    bool stRefPos_b = FALSE;
	switch(ctCaS)
    {
        #if (CAS_I1_SY == 1)
            case CAS_I1:
            {
				stRefPos_b = DSM_GetDscPermission(FId_EpmTmpSuppRvsRotCASI1);
				break;
            }
        #endif
        #if (CAS_O1_SY == 1)
            case CAS_O1:
            {
				stRefPos_b = DSM_GetDscPermission(FId_EpmTmpSuppRvsRotCASO1);
                break;
            }
        #endif
        #if (CAS_I2_SY==1)
            case CAS_I2:
            {
				stRefPos_b = DSM_GetDscPermission(FId_EpmTmpSuppRvsRotCASI2);
                break;
            }
        #endif
        #if (CAS_O2_SY == 1)
            case CAS_O2:
            {
				stRefPos_b = DSM_GetDscPermission(FId_EpmTmpSuppRvsRotCASO2);
                break;
            }
        #endif
            default:
            {
                /*nothing to do*/
                break;
            }
    }
     return (stRefPos_b);
}

/*
 ***************************************************************************************************
 * EpmSyn_UpdMPSuppRvsRot
 *
 * This functions checks the position of the corresponding camshaft, if it is in reference position.
 *
 * \param  ctCaS   : low limit
 * \param  stSupp  : Status suppress reverse rotation
 *						TRUE : suppression active
 *						FALSE: suppression not active
 ****************************************************************************************************
 */
LOCAL_INLINE  void EpmSyn_UpdMPSuppRvsRot(enum EpmHCaS_numCaS_t ctCaS, bool stSupp)
{
	switch(ctCaS)
    {
        #if (CAS_I1_SY == 1)
            case CAS_I1:
            {
               EpmSyn_stSuppRvsRotCASI1_MP = ( stSupp ? 1 : 0 );
               break;
            }
        #endif
        #if (CAS_O1_SY == 1)
            case CAS_O1:
            {
               EpmSyn_stSuppRvsRotCASO1_MP = ( stSupp ? 1 : 0 );
               break;
            }
        #endif
        #if (CAS_I2_SY==1)
            case CAS_I2:
            {
               EpmSyn_stSuppRvsRotCASI2_MP = ( stSupp ? 1 : 0 );
               break;
            }
        #endif
        #if (CAS_O2_SY == 1)
            case CAS_O2:
            {
               EpmSyn_stSuppRvsRotCASO2_MP = ( stSupp ? 1 : 0 );
               break;
            }
        #endif
            default:
            {
                /*nothing to do*/
                break;
            }
    }
}
__PRAGMA_USE__CODE__epm__HighSpeed__END
#endif /*if ((SY_DNWVPSE > 0) || (SY_DNWVPSA > 0))*/

#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0))&&((CASTYP_SY == 5) || (CASTYP_SY == 0))
__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * Tolerant pattern matching
 *
 * This function allows synchronisation with a disturbed camshaft-signal (e.g. missing or extra
 * tooth).
 * The function is implemented as always-inline function - so the number of parameters doesn't
 * matter. It is called only once.
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmSyn_TolerantSearch(uint8 dCaSSegMsk,
                                        const uint8 *dSegSeries,
                                        const sint16 *phiSegLenLocal,
                                        const sint16 *phiSegLenTolLocal,
                                        sint32 *phiSegLen,
                                        sint16 *phiLstEdge,
                                        uint32 *stRes,
                                        uint8  *stLev,
                                        sint32 *numNewEdges,
                                        enum EpmHCaS_numCaS_t ctCaS)
{
    uint32  numSegLen1;
    /* The correction of edge tolerance is only active when:                      */
    /*    - number of additional/missing edges is one or more,                    */
    /*    - the segment length is active in EpmSyn_dCaSSegMsk_C.                  */
    if( (EpmCaS_numEdgeTol_C != 0) && ( SrvB_GetBitField( dCaSSegMsk, 0, SEG_ID_SEG_LEN ) != 0) )
    {
        /* check phiSegLen for erroneous edges and make correct the length as long  as the  */
        /* tolerance level is not exceeded.                                                 */
        /* EpmSyn_numMatchPos[ctCaS] points to the expected segment in dSegSeries.          */

        /* if a plausible CaS signal is detected make tolerant correction of edges*/
        if( ( EpmSyn_stCaSPos[ctCaS] == EPMSYN_CASPOS_VALID )   ||
            ( ( EpmSyn_stCaSPosValid[ctCaS] != FALSE )             &&
              ( EpmSyn_stCaSPos[ctCaS] == EPMSYN_SIGTAB_NOUPDATE )    ) )
        {
            /* EpmSyn_stCaSPosValid triggers with the first change of  EpmSyn_stCaSPos to   */
            /* EPMSYN_CASPOS_VALID.                                                         */
            EpmSyn_stCaSPosValid[ctCaS] = TRUE;

            switch( EpmSyn_EdgeFailType[ctCaS] )
            {
                case EPMSYN_EDGE_OK:
                {
                    EpmSyn_phiSegLenUncorr[ctCaS]  = *phiSegLen;
                    break;
                }
                case EPMSYN_EDGE_EARLY:
                {
                    EpmSyn_phiSegLenUncorr[ctCaS]  += *phiSegLen;
                    *phiSegLen = EpmSyn_phiSegLenUncorr[ctCaS];
                    break;
                }
                case EPMSYN_EDGE_LATE:
                {
                    /* In case of a previous late edge the segment level was not from the buffer, */
                    /* so update it to the expected level        */
                    *stLev = SrvB_GetBit( dSegSeries[ EpmSyn_numMatchPos[ctCaS]], SEG_ID_LEV_POS );
                    break;
                }
                default:
                {
                    break;
                }
            }

            /* EpmSyn_numMatchPos[ctCaS] contains an index to EpmCaS_dSegSeries_CA for the next   */
            /* expected segment. Read the index to the segment length array EpmCaS_phiSegLen_CA[] */
            /* from it.                               */
            numSegLen1  = SrvB_GetBitField( dSegSeries[ EpmSyn_numMatchPos[ctCaS] ],
                                                            0,
                                                            SEG_ID_SEG_LEN );
            /**********************************************************************/
            /* check for edge coming too early                                    */
            /**********************************************************************/
            if( EpmSyn_phiSegLenUncorr[ctCaS] <
                                 (phiSegLenLocal[numSegLen1] - (phiSegLenTolLocal[numSegLen1]/2) ) )
            {
                EpmSyn_EdgeFailType[ctCaS] = EPMSYN_EDGE_EARLY;

                /* check edge failure counter against calibrated tolerance level  */
                if( EpmSyn_ctEdgeEarly[ctCaS] < EpmCaS_numEdgeTol_C )
                {
                    EpmSyn_ctEdgeEarly[ctCaS]++;
                }
                else
                {
                    *stRes = EPMSYN_EXCEED_TOLC;
                }
            }

            /**********************************************************************/
            /* check for edge coming too late                                     */
            /**********************************************************************/
            else if( EpmSyn_phiSegLenUncorr[ctCaS] >
                                (phiSegLenLocal[numSegLen1] + (phiSegLenTolLocal[numSegLen1]/2) ) )
            {
                EpmSyn_EdgeFailType[ctCaS] = EPMSYN_EDGE_LATE;

                /* check edge failure counter against calibrated tolerance level */
                if( EpmSyn_ctEdgeLate[ctCaS] < EpmCaS_numEdgeTol_C )
                {
                    EpmSyn_ctEdgeLate[ctCaS]++;

                    /* segment length too long - subtract reference length from it*/
                    EpmSyn_phiSegLenUncorr[ctCaS] -= phiSegLenLocal[numSegLen1];

                    /* simulate a 'good' segment by using the reference seg.length*/
                    *phiSegLen = phiSegLenLocal[numSegLen1];

                    /* Generate a virtual edge for the segment after the last edge*/
                    EpmSyn_phiVirtualEdge[ctCaS] = (sint16)
                                                      (*phiLstEdge - EpmSyn_phiSegLenUncorr[ctCaS]);

                    EpmSyn_stVirtualLev[ctCaS] = SrvB_GetBit( dSegSeries[EpmSyn_numMatchPos[ctCaS]],
                                                              SEG_ID_LEV_POS );

                    // change position of phiLstEdge to Virtual-Edge - this is necessary for the
                    // function of building the SigTab
                    *phiLstEdge = EpmSyn_phiVirtualEdge[ctCaS];
                    // VirtualEdge is detected, increment number of new edges
                    (*numNewEdges)++;
                }
                else
                {
                    *stRes = EPMSYN_EXCEED_TOLC;
                }
            }

            /**********************************************************************/
            /* phiSegLen is correct                                               */
            /**********************************************************************/
            else
            {
                EpmSyn_EdgeFailType[ctCaS] = EPMSYN_EDGE_OK;
                *phiSegLen                  = EpmSyn_phiSegLenUncorr[ctCaS];

                /* Remember this edge for use in detection of the segment ID after the last edge. */
                /* In case the next edge comes early this is the last correct edge.               */
                EpmSyn_phiVirtualEdge[ctCaS] = *phiLstEdge;
                *stLev = SrvB_GetBit( dSegSeries[ EpmSyn_numMatchPos[ctCaS] ],
                                     SEG_ID_LEV_POS );
                EpmSyn_stVirtualLev[ctCaS]   = *stLev;
            }
        }
    }
}
__PRAGMA_USE__CODE__epm__HighSpeed__END
#endif /* ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0))&&((CASTYP_SY == 5) || (CASTYP_SY == 0)) */


#if ((CAS_ADAP_SY > 0) && (CASTYP_SY != 4))
__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * Synchronisation with adapted camshaft-values
 *
 * This function corrects EpmSyn_phiCaSPos if the camshaft-adaption has run successfully. The
 * calculated position before detecting the crankshaft-gap is improved
 * The function is implemented as always-inline function - so the number of parameters doesn't
 * matter. It is called only once.
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmSyn_CorrPhiCaSPos(enum EpmHCaS_numCaS_t ctCaS,
                                       const EpmHCaS_stBufCtr_t *CaSBuf,
                                       const sint32*  numSegSerLst,
                                       sint32 numMatchPos )
{
    uint32 numMatchPosTemp;
    sint16 phiLstEdge;
    sint16 phiLBOEdge;
    sint16 phiSegLenAdap;
    sint16 phiSegLenMeas;

    if (   (EpmCaS_stAdap[ctCaS] == EPMCAS_STFULLADAP)
            #if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
            && (EpmSyn_EdgeFailType[ctCaS] == EPMSYN_EDGE_OK )
            #endif  /* end of ( (CASTYP_SY == 5) || (CASTYP_SY == 0) ) */
       )
    {
        // numMatchPos is the index in dSegSeries, the index for the reference-positions is this
        // index incremtened by one
        numMatchPosTemp = (uint32) (numMatchPos + 1);
        if( (sint32)numMatchPosTemp > (*numSegSerLst) )
        {
            numMatchPosTemp = 0;
        }

        // EpmSyn_phiCaSPos was calculated based on calibrated values, if the adaptation has run
        // successfully use the position of the last adapted edge to calculate the current position
        EpmSyn_phiCaSPosCorrAdap[ctCaS] =
                                 EpmCaS_GetAgAdapRefPos(ctCaS, numMatchPosTemp) -
                                 EpmCaS_phiRefPos[ctCaS][numMatchPosTemp];

        /* MISRA RULE 33 VIOLATION: no side effects in this case */
        if( (EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, 0 ) != FALSE) &&
            (EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLBOEdge, 1 ) != FALSE)    )
        {
            // for sensor-learning: During start-up the measured positions of the camshaft-edges
            // differ from the adapted positions. The error is calculated and removed from
            // EpmSyn_phiCaSPos. The function can only be calculated if at least 2 edges are
            // detected and valid on the camshaft


            // calculate the adapted (expected) segment-length
            /* overflow is avoided by system constant EPM_PHIMAXMSK */
            /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
            phiSegLenAdap = (EpmCaS_GetAgAdapRefPos(ctCaS, numMatchPosTemp) -
                             EpmCaS_GetAgAdapRefPos(ctCaS, (uint32) numMatchPos)             ) &
                             (sint16)EPM_PHIMAXMSK;

            // calculate the measured segment-length
            /* overflow is avoided by system constant EPM_PHIMAXMSK */
            /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
            phiSegLenMeas = (phiLstEdge - phiLBOEdge) & (sint16)EPM_PHIMAXMSK;

            // add correction value to EpmSyn_phiCaSPosCorrAdap
            EpmSyn_phiCaSPosCorrAdap[ctCaS] -= ((phiSegLenAdap - phiSegLenMeas) / 2);


            EpmSyn_phiCaSPos[ctCaS] += EpmSyn_phiCaSPosCorrAdap[ctCaS];
            /* overflow is avoided by system constant EPM_PHIMAXMSK */
            /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
            EpmSyn_phiCaSPos[ctCaS] &= (sint16)EPM_PHIMAXMSK;
        }
    }
}
__PRAGMA_USE__CODE__epm__HighSpeed__END
#endif /* end of (CAS_ADAP_SY > 0) */

__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * Initialization function for the signal table
 *
 * This function initializes the signal table of the given camshaft.
 ***************************************************************************************************
 */
static void EpmSyn_InitSigTab(enum EpmHCaS_numCaS_t ctCaS,
                              sint16 phiCurrPos,
                              sint16 ctLstEdge,
                              bool stClrComplete)
{
    sint32 ctEdge;

    #if (CASTYP_SY != 4)
    // initialize signal table
    EpmSyn_CaSData[ ctCaS ].numSegInSigTab      = 0;
    EpmSyn_CaSData[ ctCaS ].ctSigTabLstEntr     = SIGTAB_EMPTY;
    EpmSyn_CaSData[ ctCaS ].ctWcycle            = 0;
    EpmSyn_CaSData[ ctCaS ].stPreSeg            = FALSE;
    EpmSyn_CaSData[ ctCaS ].ctLstEdge           = ctLstEdge;
    EpmSyn_CaSData[ ctCaS ].phiIniCaSPos        = (sint16) phiCurrPos;
    #else
    PARAM_UNUSED(ctLstEdge);
    PARAM_UNUSED(phiCurrPos);
    #endif /* CASTYP_SY != 4 */

	if(EpmCaS_stSnsrDeActvn[ctCaS]==TRUE)
	{
		EpmSyn_stCaSPos[ctCaS] = EPMSYN_CASPOS_SWTOFF;
	}
	else
	{
    	// the position of the initialized camshaft is not valid
    	EpmSyn_stCaSPos[ctCaS] = EPMSYN_CASPOS_NOTVALID;
	}

    #if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
    // initialize variables used for tolerant pattern matching
    EpmSyn_EdgeFailType[ctCaS]                  = EPMSYN_EDGE_OK;
    EpmSyn_phiSegLenUncorr[ctCaS]               = 0;
    EpmSyn_ctEdgeEarly[ctCaS]                   = 0;
    EpmSyn_ctEdgeLate[ctCaS]                    = 0;
    #endif /* ( (CASTYP_SY == 5) || (CASTYP_SY == 0) ) */

    // stClrComplete is != FALSE if no synchronisation is found.
    if (stClrComplete != FALSE)
    {
        // In case of no synchronisation a segment is one camshaft revolution long
        // The segment starts with the first edge each other edges are no segment edges
        EpmSyn_ctEdgeMapEqui[ctCaS][0] = 0;
        for (ctEdge = 1; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
        {
            EpmSyn_ctEdgeMapEqui[ctCaS][ctEdge] = EPMSYN_NOSEG_EDGE;
        }

        // clear EpmSyn_ctEdgeWcyOfs - this value is not valid any more and must be recalculated
        EpmSyn_ctEdgeWcyOfs [ctCaS] = 0;
		EpmSyn_stCaSPosValid[ctCaS] = FALSE;
		EpmHCaS_RstAbsEdgeCntr(ctCaS);
    }
}
__PRAGMA_USE__CODE__epm__HighSpeed__END

/**
 ***************************************************************************************************
 * Initialization of camshaft position detection and back rotation detection.
 *
 * This function must call during ECU initialization
 *
 ***************************************************************************************************
 */
void EpmSyn_CaSPos_Proc_IniEnd( void )
{
    /* same code as in EpmSyn_ResetBackRot() - used instead of function call to ensure MCOP functionality */
    enum EpmHCaS_numCaS_t ctCaS;

    #if (CASTYP_SY != 4)
    EpmSyn_ctBackwards = 0;
    #endif /* CASTYP_SY != 4 */
    for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
    {
        EpmSyn_stRR[ctCaS] = EPMSYN_FORWARDS;
    }
    /* enable the level information in the CrS GAP */
    EpmSyn_stGapPos = TRUE;
}

/**
 ***************************************************************************************************
 * Initialization of camshaft position detection.
 *
 * This function must call at each new synchronization
 *
 ***************************************************************************************************
 */
void EpmSyn_CaSPos_Proc_SyncIni( void )
{
    enum EpmHCaS_numCaS_t ctCaS;

    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        EpmSyn_stCaSEval = NO_CASPOS;

        for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
        {
            EpmSyn_stCaSPosReset [ctCaS] = 0;
            EpmSyn_InitSigTab( ctCaS,
                               0,
                               0,
                               TRUE            );

            EpmSyn_phiCaSPos[ctCaS]       = 0;
        }
    }
}

/**
 ***************************************************************************************************
 * Initialization back rotation detection.
 *
 * This function must be called only during ECU initialization, not in IniSync interrupt
 *
 ***************************************************************************************************
 */
void EpmSyn_ResetBackRot(void)
{
    enum EpmHCaS_numCaS_t ctCaS;

    #if (CASTYP_SY != 4)
    EpmSyn_ctBackwards = 0;
    #endif /* CASTYP_SY != 4 */
    for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
    {
        EpmSyn_stRR[ctCaS] = EPMSYN_FORWARDS;
    }
    /* enable the level information in the CrS GAP */
    EpmSyn_stGapPos = TRUE;
}

/**
 ***************************************************************************************************
 * Resets signal table.
 *
 * This function must be called only after an error was detected and counted by EpmCaS_Diag
 *
 ***************************************************************************************************
 */
void EpmSyn_ResetSigTab(enum EpmHCaS_numCaS_t numCaS)
{
	EpmHCaS_stBufCtr_t CaSBuf;
    uint8  stCaSPosOld;

    stCaSPosOld = EpmSyn_stCaSPos[numCaS];
    // save the current state of EpmSyn_stCaSPos. It contains an error state, which was already counted by EpmCaS_Diag. But this error state must stay
    // visible for EpmCaS_Seg and for measurement until beginning of the next calculation of EpmSyn_CaSPos_Proc

	if(EpmHCaS_PrepBuf(numCaS, &CaSBuf))
    {
		EpmSyn_InitSigTab(numCaS, EpmSrv_CnvInc2Ag((sint16)EpmCrS_ctInc), EpmHCaS_GetCtEdge(&CaSBuf), TRUE);
    }
    else
    {
		EpmSyn_InitSigTab(numCaS, 0, 0, TRUE);
	}

	EpmSyn_stCaSPos[numCaS] = stCaSPosOld; //keep the state of the stCaSPos visible until next synchro
	//set flag in order to fix the state of EpmSyn_stCaSPos at the beginning of next calculation of EpmSyn_CaSPos_Proc.
	// the state will be set to EPMSYN_CASPOS_NOTVALID. This state is expected after initialisation of signal table.
	EpmSyn_stCaSPosReset[numCaS] = 1;
}

__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * EpmSyn_ChkGapPos
 *
 * The function gets the last gap position and checks if the position is between two limits.
 *
 * \param  phiEvent1_s32   : low limit
 * \param  phiEvent2_s32   : upper limit
 * \param  phiNextGap_s16  : to get the previous gap position
 * \return stGap_b    TRUE : gap is between the two edges FALSE: gap is outside the two edges
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
static uint8 EpmSyn_ChkGapPos( sint32 phiEvent1, sint32 phiEvent2, sint32 phiNxtGap )
{
    sint32 phiRange;
    sint32 phiGapPos;
    uint8  stGap = FALSE;

    /* if there is a valid gap position check if the position is between the limits */
    if( EpmHCrS_ctIncGap != EPMHCRS_POS_UNDEF )
    {
        /* calculate the range between the limits */
        /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        phiRange = (phiEvent2 - phiEvent1) & ((sint32) EPM_PHIMAXMSK);

        phiGapPos = EpmSrv_CnvInc2Ag(EpmHCrS_ctIncGap);

        /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        phiGapPos = (phiGapPos - phiNxtGap) & ((sint32) EPM_PHIMAXMSK);

        /* if the last gap is in the range return TRUE */
        /* the two checks are necessary to handle a inc counter overflow in the range */
        if(
            (SrvB_IntervalClosed_S32_B( phiEvent1, phiGapPos, phiEvent1 + phiRange )) ||
            (SrvB_IntervalClosed_S32_B( phiEvent2 - phiRange, phiGapPos, phiEvent2))
          )
        {
            stGap = TRUE;
        }
    }
    return( stGap );
}
__PRAGMA_USE__CODE__epm__HighSpeed__END

/**
 ***************************************************************************************************
 * Process to evaluate the camshaft signal.
 *
 * The process is only a simple version to synchronize with the camshaft signal level.
 *
 ***************************************************************************************************
 */
void EpmSyn_CaSPos_Proc( void )
{
    #if (CASTYP_SY != 4)
    EpmSyn_CaSData_t* CaSData_ps;
    sint32  numNewEdges;
    sint32  ctRefTabIdxStart;
    sint32  ctSigTabIdx;
    sint32  ctMaxSegIdForSearch;
    sint32  ctSegIdInRefTab;
    sint32  phiRange;
    sint32  phiSegLen;
    sint32  ctSigTabLstEntrOld;
    sint32  numNewSegInSigTab;
    sint32  ctSigTab;
    sint32  numMatchPos         = 0;
    sint32  ctStepIdx;
    sint32  ctStartIdx;
    sint32  ctEndIdx;
    sint32  phiSegOfsBack;
    uint32  stRes;
    uint32  stGapSearch;
    uint32  numSegLen1;
    uint32  ctFoundSegLen;
    uint32  ctGap;
    uint32  numMatches          = 0;
    #if ((CASTYP_SY != 3) && (CASTYP_SY !=5))
    uint32  numSegInSigTab;
    #endif
    #if ((CASTYP_SY == 0) || (CASTYP_SY == 5))
    sint32  ctIdx;
    uint32  numSegLen2;
    #endif /* CASTYP_SY == 0 || 5 */
    #endif /* CASTYP_SY != 4 */
    sint32  phiGapPos;
    sint32  ctRefTabIdx;
    sint32  phiCurrPos;
    sint32  phiCaSPos;
    sint32  ctEdge;
    #if ((CASTYP_SY != 3) && (CASTYP_SY !=5))
    sint32  phiTmp;
    sint32  numEdges;
    #endif
    sint32  numSegSerLst;
    uint32  stSearch;
    uint32  numSegId;
    EpmHCaS_stBufCtr_t CaSBuf[NUMCASMAX];

    #if (CASTYP_SY != 4)
    sint16  phiLBOEdge;
    sint16  ctCaSEdge;

    #if (CASTYP_SY == 2)
    /* Begin PRINCE-specific CaS-pattern matching */
    /*to avoid 'phiSegLenTolMax_p' might be used uninitialized in this function */
    const sint16* phiSegLenTolMax_p = &EpmCaS_phiSegMaxTolHigh_CA[0];
    const sint16* phiSegLenTolMin_p;
    /* End PRINCE-specific CaS-pattern matching */
    #else
    sint16  phiSegLenTolLocal[EPMCAS_NUMSEGLEN_SC];
    #endif /* CASTYP_SY == 2 */
    #if ((CASTYP_SY == 3) || (CASTYP_SY == 0))
    sint16  phiTrig;
    #endif
    #endif /* CASTYP_SY != 4 */
    sint16  phiLstEdge;
    sint16  phiSegLenLocal[EPMCAS_NUMSEGLEN_SC];

    #if (CASTYP_SY != 4)
    uint8   stLev;
    #endif /* CASTYP_SY != 4 */
    #if ((CASTYP_SY != 3) && (CASTYP_SY !=5))
    uint8   stPinInGap;
    uint8   stPosFound;
    #endif
    #if ((CASTYP_SY == 3) || (CASTYP_SY == 0))
    uint8   dTrigMsk;
    uint8   dTrigRslt;
    #endif
    uint8   stCasEval;
    uint8   dCaSSegMsk;
    uint8   dSegSeries[EPMCAS_NUMSEG_SC];

    #if ( (CASTYP_SY != 3) && (CASTYP_SY != 5) )
    bool stBreakCond;
    #endif
    bool stPrepBufFailed = FALSE;

    enum EpmHCaS_numCaS_t ctCaS;
	
	/* status if reverse rotation detection is suppressed, cause CAM is not in reference resp.
       locking position*/
	bool stSuppRvsRotCamsft = FALSE;

    /* prepare camshaft buffer access */
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        if(EpmSyn_stCaSPosReset[ctCaS]==1)
        {
            EpmSyn_stCaSPosReset[ctCaS] = 0;
            EpmSyn_stCaSPos[ctCaS] = EPMSYN_CASPOS_NOTVALID;
        }
        if( EpmHCaS_PrepBuf( ctCaS, &CaSBuf[ctCaS] ) == FALSE )
        {
            stPrepBufFailed  = TRUE;
        }
    }

    phiCurrPos = EpmSrv_CnvInc2Ag( (sint16) EpmCrS_ctInc );         /* get the current position   */


#if (EPM_KEEPDGISYNC_SC == 1)
	/* CrS-gap information is omitted for below CrS-driver modes. During this modes
	the usage of CrS-gap info in pattern matching will be misinterpreted
	as --no CrS-gap in CaS-segment--. This can lead to loss of synchronization. */
    if ((EpmHCrS_stSigMode == KEEPDGISYNC) || (EpmHCrS_stSigMode == VERIFYGAP))
    {
        EpmSyn_stGapPos = FALSE;
    }
#endif


/**
 ***************************************************************************************************
 * Coordinator of camshaft evaluation.
 *
 *
 *
 *
 ***************************************************************************************************
 */
    /* Exit condition for each state */
    /** -- 2 -- State transition number in documentation **/
    if(((EpmCrS_stSigMode != WAITGAP) && (EpmCrS_stSigMode != GAPFOUND))
        || !DSM_GetDscPermission (FId_EpmSynLockCaSSync))
    {
        /* disable all camshafts */
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            EpmSyn_stCaSPos[ctCaS] = EPMSYN_CASPOS_SWTOFF;
        }
        EpmSyn_stCaSEval = NO_CASPOS;
    }

    switch( EpmSyn_stCaSEval )
    {
      /*
      *---------------------------------------------------------------------------------------------
      * State: NO_CASPOS
      *
      * No calculation of camshaft position is possible, because no valid crankshaft angle is
      * available.
      *---------------------------------------------------------------------------------------------
      */
        case NO_CASPOS:
        {
            /** -- 1 -- State transition number in documentation **/
            if(((EpmCrS_stSigMode == WAITGAP) || (EpmCrS_stSigMode == GAPFOUND))
                && DSM_GetDscPermission (FId_EpmSynLockCaSSync))
            {
                for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
                {
                    /* initialize signal table if there are no edges in the buffer */
                    EpmSyn_InitSigTab( ctCaS,
                                       (sint16) phiCurrPos,
                                       EpmHCaS_GetCtEdge(&CaSBuf[ctCaS]),
                                       TRUE                                );
                }
                EpmSyn_stCaSEval    = SEARCH_CASPOS;
            }
            break;
        }
      /*
      *---------------------------------------------------------------------------------------------
      * State: SEARCH_CASPOS
      *
      * Each camshaft is active to find the current position. After one camshaft has found a
      * position, the verification will be done
      *---------------------------------------------------------------------------------------------
      */
        case SEARCH_CASPOS:
        {
            /** -- 4 -- State transition number in documentation **/
            if( EpmSyn_stCaSPos[EpmSyn_numCaSSync] == EPMSYN_CASPOS_VALID )
            {
                EpmSyn_stCaSEval = VERIFY_CASPOS;
            }
            else
            {
                for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
                {
                    /** -- 3 -- State transition number in documentation **/
                    /* any error on any camshaft signal */
                    if( ( (EpmSyn_stCaSPos[ctCaS]    != EPMSYN_SIGTAB_NOUPDATE ) &&
                          (EpmSyn_stCaSPos[ctCaS]    != EPMSYN_SIGTAB_AMBI )     &&
                          (EpmSyn_stCaSPos[ctCaS]    != EPMSYN_CASPOS_NOTVALID ) &&
                          (EpmSyn_stCaSPos[ctCaS]    != EPMSYN_CASPOS_SWTOFF ) ) ||
                        (EpmCaS_stDiagErr[ctCaS] == EPMCAS_DIAG_NOSIG)                    )
                    {
                        /* initialize signal table */
                        EpmSyn_InitSigTab( ctCaS,
                                           (sint16) phiCurrPos,
                                           EpmHCaS_GetCtEdge(&CaSBuf[ctCaS]),
                                           TRUE                               );
                        //* disable the level information in the CrS GAP. This evaluation feature
                        //* is turned on after a ECU initialisation.
                        EpmSyn_stGapPos = FALSE;

                    }
                }
            }
            break;
        }
      /*
      *---------------------------------------------------------------------------------------------
      * State: VERIFY_CASPOS
      *
      * The synchronisation camshaft will used for verification the synchronisation. If there is any
      * error on this camshaft signal the pattern matching will restarted.
      *---------------------------------------------------------------------------------------------
      */
        case VERIFY_CASPOS:
        {

            /** -- 7 -- State transition number in documentation **/
            if( (Epm_stOpMode == EPM_MODE_OK)
            #if (CAS_I1_SY==1)
                && (EpmCaS_stDiag[CAS_I1] != EPMCAS_DIAG_PATMAT)
            #endif
            #if (CAS_O1_SY==1)
                && (EpmCaS_stDiag[CAS_O1] != EPMCAS_DIAG_PATMAT)
            #endif
            #if (CAS_I2_SY==1)
                && (EpmCaS_stDiag[CAS_I2] != EPMCAS_DIAG_PATMAT)
            #endif
            #if (CAS_O2_SY==1)
                && (EpmCaS_stDiag[CAS_O2] != EPMCAS_DIAG_PATMAT)
            #endif
            )
            {
                /* disable all camshafts */
                for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
                {
                    EpmSyn_stCaSPos[ctCaS] = EPMSYN_CASPOS_SWTOFF;
                }

                EpmSyn_stCaSEval = SWTOFF_CASPOS;
            }
            else
            {
                /** -- 5 -- State transition number in documentation **/
                if( (  (EpmSyn_stCaSPos[EpmSyn_numCaSSync] != EPMSYN_SIGTAB_NOUPDATE) &&
                       (EpmSyn_stCaSPos[EpmSyn_numCaSSync] != EPMSYN_CASPOS_VALID)
                    )                                                                       ||
                    (  (Epm_stOpMode != EPM_MODE_BACKUP_CAS) &&
                        ((EpmSyn_stCrSPosErr & EPMSYN_SHIFT_PLAUS) != 0)
                    )                                                                       ||
                    ((EpmCaS_stDiagErr[EpmSyn_numCaSSync]) == EPMCAS_DIAG_NOSIG) )
                {
                    EpmSyn_InitSigTab((enum EpmHCaS_numCaS_t)EpmSyn_numCaSSync,
                                      (sint16) phiCurrPos,
                                      EpmHCaS_GetCtEdge(&CaSBuf[EpmSyn_numCaSSync]),
                                      TRUE);
                    //* disable the level information in the CrS GAP. This evaluation feature
                    //* is turned on after a ECU initialisation.
                    EpmSyn_stGapPos = FALSE;

                    EpmSyn_stCaSEval                        = SEARCH_CASPOS;
                }

                for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
                {
                    /** -- 6 -- State transition number in documentation **/
                    /* any error on any camshaft signal */
                    if( ((EpmSyn_stCaSPos[ctCaS] != EPMSYN_SIGTAB_NOUPDATE ) &&
                          (EpmSyn_stCaSPos[ctCaS] != EPMSYN_SIGTAB_AMBI ) &&
                          (EpmSyn_stCaSPos[ctCaS] != EPMSYN_CASPOS_VALID) &&
                          (EpmSyn_stCaSPos[ctCaS] != EPMSYN_CASPOS_NOTVALID ) &&
                          (EpmSyn_stCaSPos[ctCaS] != EPMSYN_CASPOS_SWTOFF )) ||
                          (EpmCaS_stDiagErr[ctCaS] == EPMCAS_DIAG_NOSIG) )
                    {
                        EpmSyn_InitSigTab( ctCaS,
                                           (sint16) phiCurrPos,
                                           EpmHCaS_GetCtEdge(&CaSBuf[ctCaS]),
                                           TRUE                              );
                        //* disable the level information in the CrS GAP. This evaluation feature
                        //* is turned on after a ECU initialisation.
                        EpmSyn_stGapPos = FALSE;
                    }
                }
            }
            break;
        }
      /*
      *---------------------------------------------------------------------------------------------
      * State: SWTOFF_CASPOS
      *
      * All camshafts are disabled. No pattern matching.
      *---------------------------------------------------------------------------------------------
      */
        case SWTOFF_CASPOS:
        {
            for( ctCaS = (enum EpmHCaS_numCaS_t)0; (ctCaS < NUMCASMAX) ; ctCaS++ )
            {
                /** -- 8 -- State transition number in documentation **/
                if( EpmCaS_stDiag[ctCaS] == EPMCAS_DIAG_PATMAT )
                {
                    /* initialize signal table */
                    EpmSyn_InitSigTab( ctCaS,
                                       (sint16) phiCurrPos,
                                       EpmHCaS_GetCtEdge(&CaSBuf[ctCaS]),
                                       FALSE);

                    //* disable the level information in the CrS GAP. This evaluation feature
                    //* is turned on after a ECU initialisation.
                    EpmSyn_stGapPos = FALSE;
                    EpmSyn_stCaSEval = EVAL_CASPOS;
                }
            }
            break;
        }
      /*
      *---------------------------------------------------------------------------------------------
      * State: EVAL_CASPOS
      *
      * Wait until diagnosis has finished debouncing of healing or the camshaft is already defect
      * again.
      *---------------------------------------------------------------------------------------------
      */
        case EVAL_CASPOS:
        {

            /** -- 9 -- State transition number in documentation **/

            /* Preset the temporary state for EpmSyn_stEpmCasEval */
            stCasEval = SWTOFF_CASPOS;

            for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
            {
                /* In the meantime another camshaft might have required pattern matching */
                if( ( EpmCaS_stDiag[ctCaS] == EPMCAS_DIAG_PATMAT )       &&
                    ( EpmSyn_stCaSPos[ctCaS] == EPMSYN_CASPOS_SWTOFF )
                  )
                {
                    /* initialize signal table */
                    EpmSyn_InitSigTab( ctCaS,
                                       (sint16) phiCurrPos,
                                       EpmHCaS_GetCtEdge(&CaSBuf[ctCaS]),
                                       FALSE                              );
                }

                /* Check if pattern matching is stopped for a camshaft */
                if(EpmCaS_stDiag[ctCaS] != EPMCAS_DIAG_PATMAT)
                {
                    EpmSyn_stCaSPos[ctCaS] = EPMSYN_CASPOS_SWTOFF;
                }
                else if( EpmCaS_stDiag[ctCaS] == EPMCAS_DIAG_PATMAT )
                {
                    /* At least one camshaft requires pattern matching; remain in the current     */
                    /* state                                                                      */
                    stCasEval = EVAL_CASPOS;
                }
                else
                {
                    /* in all other cases do nothing (MISRA requires else-clause)                 */
                }
            }
            EpmSyn_stCaSEval = stCasEval;
            break;
        }

        default :
        {
            break;
        }
    }

    #if (CASTYP_SY != 4)

	for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
    {
		if(EpmCaS_stSnsrDeActvn[ctCaS]==FALSE)
		{
			// copy application values to local variables - the access to application-values cost a lot of
			// runtime
			numSegSerLst = (sint32) EpmCaS_numSegSerLst[ctCaS];
	#if (EPM_INDCAMSFTCFG_SC > 0)
			dCaSSegMsk   = EpmSyn_dCaSSegMsk_CA[ctCaS];
	#else
			dCaSSegMsk   = EpmSyn_dCaSSegMsk_C;
	#endif

			 /* MISRA RULE 86 VIOLATION: retval not used */
			SrvB_MemCopy( &dSegSeries, EpmCaS_dSegSeries_p[ctCaS], sizeof(dSegSeries));
			(void)SrvB_MemCopy( &phiSegLenLocal, EpmCaS_phiSegLen_p[ctCaS], sizeof(phiSegLenLocal));
			#if ((CASTYP_SY != 4) && (CASTYP_SY != 2))
			(void)SrvB_MemCopy(  &phiSegLenTolLocal, EpmCaS_phiSegLenTol_p[ctCaS], sizeof(phiSegLenTolLocal));
			#endif

			#if ((CASTYP_SY == 3) || (CASTYP_SY == 0))
				#if ( EPM_INDCAMSFTCFG_SC > 0)
					phiTrig = EpmSyn_phiTrig_CA[ctCaS];
					dTrigRslt = EpmSyn_dTrigRslt_CA[ctCaS];
					dTrigMsk = EpmSyn_dTrigMsk_CA[ctCaS];
				#else
					phiTrig = EpmSyn_phiTrig_C;
					dTrigRslt = EpmSyn_dTrigRslt_C;
					dTrigMsk = EpmSyn_dTrigMsk_C;
				#endif
			#endif


	/**
	 ***************************************************************************************************
	 * Signal Table Builder
	 *
	 *
	 *
	 *
	 ***************************************************************************************************
	 */
			if(( EpmSyn_stCaSPos[ctCaS] != EPMSYN_CASPOS_SWTOFF ) && (stPrepBufFailed == FALSE) )
			{
				/**************************************************************************************/
				/* if the buffer contains valid angles of the camshaft edges and the camshaft signal  */
				/* is enabled for use of synchronization, the camshaft position is calculated.        */
				/**************************************************************************************/
				numMatchPos = 0;                                /* initialization for further loops   */
				numMatches  = 0;

				CaSData_ps          = &EpmSyn_CaSData[ctCaS];            /* pointer to first camshaft */

				stRes               = EPMSYN_SIGTAB_NOUPDATE;

				/* Save the old pointer value to the last entry in the SigTab before decrement it,    */
				/* in case of a PreSegment. In the section pattern matching the number of new elements*/
				/* is calc. between ctSigTabLstEntrOld and the new pointer value. In case of a PreSeg,*/
				/* the number of new elements will zero and no pattern matching will start. To start  */
				/* the pattern matching in that case, the number of new elements is incremented in the*/
				/* section pattern matching.*/
				ctSigTabLstEntrOld  = CaSData_ps->ctSigTabLstEntr;

				if( (CaSData_ps->stPreSeg) != FALSE )         /* if last seg-ID is only provisional */
				{
					/* decrement counter to overwrite the provisional seg-ID with final seg-ID        */
					if( CaSData_ps->ctSigTabLstEntr == 0 )
					{
						CaSData_ps->ctSigTabLstEntr =  (sint8) (EPMCAS_NUMSEG_SC - 1);
					}
					else
					{
						CaSData_ps->ctSigTabLstEntr --;
					}
				}

				/* get the number of new camshaft edges since last process call */
				ctCaSEdge = EpmHCaS_GetCtEdge(&CaSBuf[ctCaS]);
				/* MISRA RULE 37 VIOLATION: overflow is avoided by EPMHCAS_EDGECNT_MAX */
				numNewEdges = ( ctCaSEdge - CaSData_ps->ctLstEdge ) & EPMHCAS_EDGECNT_MAX;
				CaSData_ps->ctLstEdge = ctCaSEdge;

				EpmSyn_numNewEdges_mp   = (uint8) numNewEdges;

				if( numNewEdges > 0L )
				{

					/* reset the state of previous segment information, if there are new edges */
					CaSData_ps->stPreSeg = FALSE;

					/*--------------------------------------------------------------------------------*/
					/* check Seg-ID before first edge                                                 */
					/*                                                                                */
					/* A segment before the first edge is only checked, if the SigBuf doesn't contain */
					/* any segment.                                                                   */
					/*--------------------------------------------------------------------------------*/
					if( CaSData_ps->ctSigTabLstEntr == SIGTAB_EMPTY )
					{
						/* To use numNewEdges as index for the buffer access it is decremented by one */
						numNewEdges -= 1L;
					}

					/* get the position of the first edge if Sigtab was empty, otherwise get the last */
					/* edge, that was evaluate at last in last process call                           */
					/* MISRA RULE 86 VIOLATION: no buffer access problems possible (timing)*/
					EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLBOEdge, numNewEdges );
					(void)EpmHCaS_GetBufLev( &CaSBuf[ctCaS], &stLev, numNewEdges );

					numNewEdges                   -= 1L;

					if( CaSData_ps->ctSigTabLstEntr == SIGTAB_EMPTY )
					{
						numSegId = 0;                           /* initialize with longest segment    */

						/* add the signal level before the edge to the segment ID                     */
						SrvB_PutBit( numSegId, SEG_ID_LEV_POS, stLev );
						stSearch = WITH_PIN;                    /* State of search: valid level       */

						/* if the gap should be used for segment identification and the gap is before */
						/* the edge, add it to the segment ID. State of search: valid gap             */
						/* MISRA RULE 33 VIOLATION: if the first check is true, the second function   */
						/* call is not necessary */
						if( ( ( EpmSyn_ChkGapPos( CaSData_ps->phiIniCaSPos, phiLBOEdge, 0 ) > 0 )   ||
							  ( EpmSyn_ChkGapPos( CaSData_ps->phiIniCaSPos,
												  phiLBOEdge,
												  (EPM_PHIMAX / (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY))
												) > 0 )
							 ) && (( EpmSyn_stGapPos != FALSE ) || (!(SrvB_GetBitField(dCaSSegMsk, 0, SEG_ID_SEG_LEN))))
						  )
						{
							SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 1);
							stSearch    |= ((sint32) WITH_GAP);
						}

						CaSData_ps->ctSigTabLstEntr   = 0;    /* last valid segment is at index Zero*/

						CaSData_ps->SigTab[ 0 ]       = (uint8)numSegId;
						CaSData_ps->stSearch[ 0 ]     = (uint8)stSearch;

						stRes                         = SIGTAB_UPDATE;

					}

					/*--------------------------------------------------------------------------------*/
					/* check Seg-ID between edges                                                     */
					/*                                                                                */
					/* If there are new edges, the segment ID between this edges will add to SigTab.  */
					/* Take all new edges of the phase buffer to calculate the segment ID.             */
					/* If there is a wrong segment length, return a error and break the while loop     */
					/* Two Segment lengths with different signal level can overlap with their         */
					/* tolerances. In that case the signal level will used to select the right        */
					/* segment length and the right segment ID                                        */
					/*--------------------------------------------------------------------------------*/

					/* avoid MISRA warnings: possible use of uninitialized vars. This would happen,   */
					/* if the while-loop is entered with EpmSyn_EdgeFailType == EPMSYN_EDGE_LATE.     */
					/* This case is avoided, since the loop could never be left in that state.        */
					phiSegLen       = 0;
					phiLstEdge      = 0;

					while(
							  /* any new edges available AND no wrong segment detected AND            */
							  /* not too many edge failures                                           */
							  ( numNewEdges >= 0L )                         &&
							  ( stRes != (uint32) EPMSYN_WRONG_SEG_LEN )    &&
							  ( stRes != (uint32) EPMSYN_EXCEED_TOLC )
						  )
					{
						/* MISRA RULE 86 VIOLATION: no buffer access problems possible (timing)*/
						EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, numNewEdges );
						(void)EpmHCaS_GetBufLev( &CaSBuf[ctCaS], &stLev, numNewEdges );

						/* calculate the segment length */
						/* MISRA RULE 37 VIOLATION: overflow is avoided by constant EPM_PHIMAXMSK */
						phiSegLen = ((phiLstEdge - phiLBOEdge) & EPM_PHIMAXMSK);

						#if ((CASTYP_SY== 5) || (CASTYP_SY== 0))&&((CAMSFT_VARIINTK_SC==0)&&(CAMSFT_VARIOUTL_SC==0))
						EpmSyn_TolerantSearch( dCaSSegMsk,
											   dSegSeries,
											   phiSegLenLocal,
											   phiSegLenTolLocal,
											   &phiSegLen,
											   &phiLstEdge,
											   &stRes,
											   &stLev,
											   &numNewEdges,
											   ctCaS);


						#endif
						#if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
						/* Plausibility check of a new segment only if there is the tolerance level   */
						/* not already exceeded and in case of a tolerated early edge the segment is  */
						/* ignored. The next segment length will be added to this one.                */
						if(    ( stRes != ( (uint32) EPMSYN_EXCEED_TOLC) ) &&
							   ( EpmSyn_EdgeFailType[ctCaS] != EPMSYN_EDGE_EARLY ) )
						#endif
						{

							#if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
							if( EpmSyn_EdgeFailType[ctCaS] == EPMSYN_EDGE_LATE )
							{
								stLev      = EpmSyn_stVirtualLev[ctCaS];
							}

							/* set numMatchPos to the next element of the reference table. This is    */
							/* necessary because the pattern matching is not activated before all new */
							/* edges are processed. In the section pattern matching the variable      */
							/* EpmSyn_numMatchPos is updated according  to the matching result.       */
							// the evaluation of the segment length will return a matching segment-
							// length - EpmSyn_numMatchPos can be incremented already here
							EpmSyn_numMatchPos[ctCaS]++;
							if ( EpmSyn_numMatchPos[ctCaS] > numSegSerLst )
							{
								EpmSyn_numMatchPos[ctCaS]      = 0;
							}
							#endif

							/* set pointer of last entry in the SigTab to the next (free) element     */
							CaSData_ps->ctSigTabLstEntr++;
							if( CaSData_ps->ctSigTabLstEntr > (EPMCAS_NUMSEG_SC - 1) )
							{
								CaSData_ps->ctSigTabLstEntr = 0;
							}

							/* If the segment length is activated in EpmSyn_dCaSSegMsk_C check for    */
							/* the correct segment length. Otherwise just use the level and GAP.      */
							if (SrvB_GetBitField( dCaSSegMsk, 0, SEG_ID_SEG_LEN ) != 0)
							{
								ctFoundSegLen = 0;     // no segment-length found

								#if ( (CASTYP_SY == 0) || (CASTYP_SY == 5) )
								/**********************************************************************/
								/* Start of standard part "evaluation of camshaft segment-length"     */
								/**********************************************************************/
								numSegLen1    = EPMCAS_NUMSEGLEN_SC;
								numSegLen2    = 0;

								/* search in the array of the applied segments the measured segment   */
								/* length break the loop if the end of the array was reached or the   */
								/* number of found segment length is two or any segment length is     */
								/* equal to zero                                                      */
								while( (numSegLen2 < ( (uint32) EPMCAS_NUMSEGLEN_SC) ) &&
									   (ctFoundSegLen <= 1UL)                       &&
									   (phiSegLenLocal[numSegLen2] != 0) )
								{
									/* search if current seg. length is one of the applied seg. length*/
									if( SrvB_IntervalClosed_S32_B((sint32)( phiSegLenLocal[numSegLen2] -
																		  (phiSegLenTolLocal[numSegLen2] / 2)),
																   phiSegLen,
																  (sint32)( phiSegLenLocal[numSegLen2] +
																		  (phiSegLenTolLocal[numSegLen2] / 2)))
									  )
									{
										/* if a segment length was found save current index in        */
										/* numSegLen1 (numSegLen1 points to the first matching segment*/
										/* in EpmCaS_phiSegLen_CA if at least one segment matches,    */
										/* otherwise it contains EPMCAS_NUMSEGLEN_SC)                    */
										if( ctFoundSegLen == 0UL )
										{
											numSegLen1     = numSegLen2;
											numSegLen2++;
										}
										ctFoundSegLen++;
									}
									/* MISRA RULE 52 VIOLATION: Bug in MISRA Check! This statement necessary and reachable*/
									else
									{
										/* while segment length was not found increase search index */
										numSegLen2++;
									}
								}

								/* store temporary index in numSegId if only one segment was found */
								if( ctFoundSegLen <= 1UL )
								{
									numSegId = numSegLen1;
								}
								else
								{
									/* only if two segments were found, check the level of the        */
									/* segment length                                                 */
									ctIdx = -1;

									/* search in the applied segments the found segment length and    */
									/* get the level of the applied segment                           */
									do
									{
										ctIdx++;
									}
									while( ( ctIdx <= numSegSerLst)                   &&
										   ( numSegLen1 != (uint32) SrvB_GetBitField( dSegSeries[ctIdx],
																					  0,
																					  SEG_ID_SEG_LEN)));

									/* if the measured signal level is identical with the applied     */
									/* level, the segment ID is now clear                             */
									if( stLev == SrvB_GetBit(dSegSeries[ctIdx],SEG_ID_LEV_POS))
									{
										numSegId       = numSegLen1;
									}
									else
									{
										numSegId       = numSegLen2;
									}
								}

								#elif (CASTYP_SY == 2)
								/*************************************************************************/
								/* Start of PRINCE-specific part "evaluation of camshaft segment-length" */
								/*************************************************************************/

								/* Use segment tolerances depending on signal-level of current
								   segment */
								if (stLev == HIGH)
								{
									/* Use tolerances for segments with HIGH-level */
									phiSegLenTolMin_p = &EpmCaS_phiSegMinTolHigh_CA[0];
									phiSegLenTolMax_p = &EpmCaS_phiSegMaxTolHigh_CA[0];
								}
								else
								{
									/* Use tolerances for segments with LOW-level */
									phiSegLenTolMin_p = &EpmCaS_phiSegMinTolLow_CA[0];
									phiSegLenTolMax_p = &EpmCaS_phiSegMaxTolLow_CA[0];
								}

								numSegLen1 = 0;             /* Start with longest segment   */

								/* Compare measured and calibrated segments and use level selective
								   tolerances */
								while ( (numSegLen1 < EPMCAS_NUMSEGLEN_SC ) &&
										(ctFoundSegLen == 0) &&
										(phiSegLenLocal[numSegLen1] != 0)
									  )
								{
									/* Use only these calibrated segments and corresponding tolerances
									   that are available with the current signal-level. The tolerances
									   of segments that are not available with the current signal-level
									   has to be calibrated with zero (0). */
									if ( (phiSegLenTolMin_p[numSegLen1] != 0) &&
										 (phiSegLenTolMax_p[numSegLen1] != 0)
									   )
									{
										if ( SrvB_IntervalClosed_S32_B((sint32)(phiSegLenLocal[numSegLen1] +
																				phiSegLenTolMin_p[numSegLen1]),
																		phiSegLen,
																	   (sint32)(phiSegLenLocal[numSegLen1] +
																				phiSegLenTolMax_p[numSegLen1]) ) )
										{
											ctFoundSegLen ++;
										}
										else
										{
											numSegLen1 ++;
										}
									}
									else
									{
										numSegLen1 ++;
									}
								} /* end of while-loop */
								numSegId = numSegLen1;
								/* End of PRINCE-specific part "evaluation of camshaft segment-length" */
								/***********************************************************************/
								#else
								/**********************************************************************/
								/* Start of standard part "evaluation of camshaft segment-length"     */
								/**********************************************************************/
								numSegLen1    = 0;
								/* search in the array of the applied segments the measured segment   */
								/* length. Break the loop if the end of the array was reached or if   */
								/* the segment length was found or any segment length is equal to zero*/
								while( (numSegLen1 < ( (uint32) EPMCAS_NUMSEGLEN_SC) ) &&
									   (ctFoundSegLen == 0)                         &&
									   (phiSegLenLocal[numSegLen1] != 0) )
								{
									/* search if current seg. length is one of the applied seg. length*/
									if( SrvB_IntervalClosed_S32_B((sint32)( phiSegLenLocal[numSegLen1] -
																		  (phiSegLenTolLocal[numSegLen1] / 2)),
																  phiSegLen,
																  (sint32)( phiSegLenLocal[numSegLen1] +
																		  (phiSegLenTolLocal[numSegLen1] / 2)))  )
									{
										ctFoundSegLen++;
									}
									/* MISRA RULE 52 VIOLATION: Bug in MISRA Check! This statement necessary and reachable*/
									else
									{
										/* while segment length was not found increase search index */
										numSegLen1++;
									}
								}

								numSegId = numSegLen1;
								#endif

								/* the segment is only valid, if the segment-length exists */
								if( ctFoundSegLen != 0 )
								{
									/* set the search state to search with segment, level and gap */
									stSearch           = WITH_SEG | WITH_PIN;

									/* set the level of the segment */
									SrvB_PutBit( numSegId, SEG_ID_LEV_POS, stLev);

									if( EpmSyn_stGapPos != FALSE )
									{
										ctGap          = 0;
										phiGapPos      = 0;

										stSearch       |= ( (uint32) WITH_GAP );

										/* check if any gap is in the segment */
										while( ctGap <= ((uint32) EPMHCRS_NUMGAP) )
										{
											/* if the gap is between the two edges */
											if( EpmSyn_ChkGapPos( phiLBOEdge,
																  phiLstEdge, phiGapPos) != 0 )
											{
												/* add the gap information to the segment ID */
												SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 1);
											}

											/* MISRA RULE 37 VIOLATION: overflow is avoided by     */
											/* system constant EPM_PHIMAXMSK */
											phiGapPos = ( phiGapPos + (sint32) ( EPM_PHIMAX /
														  (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY) ) ) &
														EPM_PHIMAXMSK;

											ctGap++;
										}
									}

									CaSData_ps->SigTab[CaSData_ps->ctSigTabLstEntr]   = (uint8)numSegId;
									CaSData_ps->stSearch[CaSData_ps->ctSigTabLstEntr] = (uint8)stSearch;

									stRes      = SIGTAB_UPDATE;

								}
								else
								{
									stRes      = EPMSYN_WRONG_SEG_LEN;
								}
							}
							#if (CASTYP_SY != 5) // for tolerant pattern matching length-evaluation is necessary
							else //(SrvB_GetBitField( dCaSSegMsk, 0, SEG_ID_SEG_LEN ) == 0)
							{
								/***********************************************************************/
								/* Segment length evaluation is deactivated, use only level and GAP.   */
								/* Do not use the EpmSyn_stGapPos to switch of the gap information.    */
								/* Because, if already the segment length is switched off nothing is   */
								/* there to do the pattern matching                                    */
								/***********************************************************************/
								numSegId        = 0;

								/* set the search state to search with level and gap */
								stSearch           = WITH_PIN;

								/* set the level of the segment */
								SrvB_PutBit( numSegId, SEG_ID_LEV_POS, stLev);

								ctGap          = 0;
								phiGapPos      = 0;

								stSearch       |= ( (uint32) WITH_GAP );

								/* check if any gap is in the segment */
								while( ctGap <= ((uint32) EPMHCRS_NUMGAP) )
								{
									/* if the gap is between the two edges */
									if( EpmSyn_ChkGapPos( phiLBOEdge, phiLstEdge, phiGapPos) != 0 )
									{
										/* add the gap information to the segment ID */
										SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 1);
									}

									/* MISRA RULE 37 VIOLATION: overflow is avoided by     */
									/* system constant EPM_PHIMAXMSK */
									phiGapPos = ( phiGapPos + (sint32) ( EPM_PHIMAX /
												  (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY) ) ) &
												EPM_PHIMAXMSK;

									ctGap++;
								}

								CaSData_ps->SigTab[ CaSData_ps->ctSigTabLstEntr ]   = (uint8)numSegId;
								CaSData_ps->stSearch[ CaSData_ps->ctSigTabLstEntr ] = (uint8)stSearch;

								stRes      = SIGTAB_UPDATE;
							}
							#endif
						} /* stRes */

						phiLBOEdge         = phiLstEdge;
						numNewEdges       -= 1L;
					}   /* end while( numNewEdges >= 0 && stRes != EPMSYN_WRONG_SEG_LEN ) */
				}  /* end if( numNewEdges > 0 ) */

				/*------------------------------------------------------------------------------------*/
				/* check Seg-ID after last edge                                                       */
				/*                                                                                    */
				/* Add the information  as a provisional segment to the SigTab                        */
				/*------------------------------------------------------------------------------------*/
				if(  ((EpmHCaS_GetBufAngEntr(&CaSBuf[ctCaS])) > 0 ) && /* any edges in HW buffer AND    */
					 ( stRes != ((uint32) EPMSYN_WRONG_SEG_LEN) )   && /* no wrong segment detected AND */
					 ( stRes != ((uint32) EPMSYN_EXCEED_TOLC) )     && /* not too many edge failures AND*/
					 (  EpmSyn_stGapPos != FALSE )                  /* if gap (synchronisation) has, */
				  )                                                  /* not been lost.                */
				/* If the camshaft signal has been lost during synchronisation Epm_stOpMode=33, the   */
				/* last camshaft edge remains in the buffer as valid edge. Now, based on this edge in */
				/* the buffer, always a provisional segment can be filled in the SigTab. Although     */
				/* there is no camshaft signal any more, the synchronisation will be finished with    */
				/* Epm_stOpMode. */
				{
					#if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
					if( EpmSyn_EdgeFailType[ctCaS] == EPMSYN_EDGE_OK )
					{
						/* get the position of the latest real edge */
						/* MISRA RULE 86 VIOLATION: no buffer access problems possible (timing)*/
						EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, 0 );
						EpmHCaS_GetBufLev( &CaSBuf[ctCaS], &stLev, 0 );
					}
					else /* late or early edge */
					{
						/* get the position of the latest virtual edge */
						phiLstEdge  = EpmSyn_phiVirtualEdge[ctCaS];
						stLev       = EpmSyn_stVirtualLev[ctCaS];
					}
					#else
					/* get the position of the latest real edge */
					/* MISRA RULE 86 VIOLATION: no buffer access problems possible (timing)*/
					EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, 0 );
					(void)EpmHCaS_GetBufLev( &CaSBuf[ctCaS], &stLev, 0 );
					#endif /* ( (CASTYP_SY == 5) || (CASTYP_SY == 0) ) */


					numSegId = 0;                               /* initialize with longest segment    */
					ctSigTab = CaSData_ps->ctSigTabLstEntr;

					/* MISRA RULE 37 VIOLATION: stLev is unsigned */
					SrvB_PutBit( numSegId, SEG_ID_LEV_POS, SrvB_GetBit( ~stLev, 0) );
					stSearch = WITH_PIN;                        /* add signal level after the edge    */

					/* MISRA RULE 37 VIOLATION: overflow is avoided by constant EPM_PHIMAXMSK */
					phiRange = ((phiCurrPos - phiLstEdge) & EPM_PHIMAXMSK);

					/* The check for previous segment ID is only possible, if the last phase edge is   */
					/* before the current interrupt position (last increment edge). If the last phase */
					/* edge is between the last increment and the function call of EpmHCaS_PrepBuf,   */
					/* the phase edge is later than the current position. The different phiRange        */
					/* becomes to large. The maximum possible angle to check the previous segment ID  */
					/* is determined by:                                                              */
					/*   => max. latency time for this process, here assumed: 500 us                  */
					/*   => max. engine speed, for 10.000 rpm results:  60 deg.CrS / ms               */
					/* The max. possible angle deviation by latency is 30 deg.CrS.                    */
					if( phiRange <= PHI(690) )
					{
						/*----------------------------------------------------------------------------*/
						/*                  Base function for temporary segment detection             */
						/*                                                                            */
						/* - check if the distance between last edge and current position is longer   */
						/*   than the second longest segment length, then this could only the longest  */
						/*   segment length                                                           */
						/* - check if there was a gap since last edge and current position            */
						/*----------------------------------------------------------------------------*/

						#if (CASTYP_SY != 2)
						if( phiRange >= (phiSegLenLocal[1] + (phiSegLenTolLocal[1] / 2) ) )
						#else /* CASTYP_SY == 2 */
						if( phiRange >= (phiSegLenLocal[1] + phiSegLenTolMax_p[1] ) )
						#endif
						{
							stSearch    |= ((uint32) WITH_SEG); /* this is the longest segment length */
						}

						if( (EpmSyn_ChkGapPos( phiLstEdge, phiCurrPos, 0 ) != 0) )
						{
							SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 1);
							stSearch    |= ((uint32) WITH_GAP); /* there was a gap since last egde    */
						}

						#if ( (CASTYP_SY == 3) || (CASTYP_SY == 0) )
						/*----------------------------------------------------------------------------*/
						/*                Trigger function for temporary segment detection            */
						/*                                                                            */
						/* This trigger function adds a defined (by application) segment ID to the    */
						/* SigTab, if the last segment is a particular segment also defined by appl.  */
						/*----------------------------------------------------------------------------*/
						if( ( ctSigTab >= 0L )   &&
							(( CaSData_ps->SigTab[ ctSigTab ] & CaSData_ps->stSearch[ ctSigTab ]) ==
							 (dTrigMsk & CaSData_ps->stSearch[ ctSigTab ]))
						  )
						{
							if( phiRange >= phiTrig)
							{
								numSegId  = dTrigRslt;
								stSearch  = ((uint32) WITH_SEG);
								stSearch |= ((uint32) WITH_GAP);
								stSearch |= ((uint32) WITH_PIN);
							}
						}
						#endif /* CASTYP_SY == 3 || CASTYP_SY == 0 */
					}
					else
					/* if the range is bigger than 690 degCrS, the SigTab will not updated with the   */
					/* GAP and the SEG information. Keep the old values. The old values of the SigTab */
					/* may not be overwritten with the PIN state.  */
					{
						if( CaSData_ps->stPreSeg != FALSE)
						{
							numSegId = (uint32)CaSData_ps->SigTab[ ctSigTabLstEntrOld ];
							stSearch = (uint32)CaSData_ps->stSearch[ ctSigTabLstEntrOld ];
						}
					}

					/*--------------------------------------------------------------------------------*/
					/*                                                                                */
					/* Add the valid segment ID to SigTab. if there is no valid seg ID the            */
					/* counter ctSigTabLstEntr points to the last valid seg ID, because it was        */
					/* decrement above                                                                */
					/*--------------------------------------------------------------------------------*/
					ctSigTab++;
					if( ctSigTab > (EPMCAS_NUMSEG_SC - 1) )
					{
						ctSigTab = 0;
					}
					/* store back the index of the last valid segment */
					CaSData_ps->ctSigTabLstEntr = (sint8) ctSigTab;

					/* The SigTab will only updated, if there was not any pre segment in the table or */
					/* there is a pre segment in the SigTab but the new detected segment is different */
					/* to that in the SigTab. The new one contains more information. The search state */
					/* has been changed. */

					if( (CaSData_ps->stPreSeg == FALSE) ||
						 ( (CaSData_ps->stPreSeg != FALSE) &&
						   (CaSData_ps->stSearch[ctSigTab] != (uint8) stSearch) ) )
					{
						stRes = SIGTAB_UPDATE;
					}

					/* Add Seg-ID to the SigTab in each case. Also, if there was no new edge and no   */
					/* changes in the provisional entry (the if-condition above was not TRUE).        */
					/* The reason is, if there were new edges, the provisional ID has to fill in      */
					/* SigTab. The if-condition above reads a random value                            */
					CaSData_ps->SigTab[ ctSigTab ]   = (uint8)numSegId;
					CaSData_ps->stSearch[ ctSigTab ] = (uint8)stSearch;

					CaSData_ps->stPreSeg = TRUE;

				}
				else
				{
					CaSData_ps->stPreSeg = FALSE;
				}

				#if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
				/* The SigTab is written sequentially independent of the number of camshaft edges.*/
				/* Each time a working cycle starts, the entry position to the SigTab is stored   */
				/* at CaSData_ps->ctWcycle. If the difference from the actual entry pos. */
				/* is equal or greater than the number of edges a new working cycle is detected.  */

				CaSData_ps->ctWcycle += (sint8) (CaSData_ps->ctSigTabLstEntr - ctSigTabLstEntrOld);
				if ( (CaSData_ps->ctSigTabLstEntr - ctSigTabLstEntrOld) < 0)
				{
					CaSData_ps->ctWcycle += (sint8) (numSegSerLst + 1);
				}
				if (CaSData_ps->ctWcycle > numSegSerLst)
				{
					CaSData_ps->ctWcycle -= (sint8) (numSegSerLst + 1);
					/* Reset the error counter of the edge correction.                            */
					EpmSyn_ctEdgeEarly[ctCaS] = 0;
					EpmSyn_ctEdgeLate[ctCaS]  = 0;
					/* Store the entry count of a beginning new working cycle.                    */
				}
				#endif

	/**
	 ***************************************************************************************************
	 * Pattern Matching
	 *
	 *
	 *
	 *
	 ***************************************************************************************************
	 */
				/* The search with SigTab in RefTab will only be done, if the SigTab contains new     */
				/* segment IDs. If not any new segment was add to SigTab, EpmSyn_phiCaSPos keep its   */
				/* last value, but EpmSyn_stCaSPos change to NO UPDATE.                               */
				if( stRes == (uint32)SIGTAB_UPDATE )
				{
					numNewSegInSigTab       = CaSData_ps->ctSigTabLstEntr - ctSigTabLstEntrOld;
					if( numNewSegInSigTab < 0L )
					{
						numNewSegInSigTab   = numNewSegInSigTab + (sint32) EPMCAS_NUMSEG_SC;
					}

					CaSData_ps->numSegInSigTab    += ((uint8) numNewSegInSigTab);

					if( CaSData_ps->numSegInSigTab > EPMCAS_NUMSEG_SC )
					{
						CaSData_ps->numSegInSigTab    = EPMCAS_NUMSEG_SC;
					}

					/* increase the number of new elements to do the pattern matching with one more */
					/* older element. Each matching cycle overlaps with one segment. This is necessary*/
					/* to separate a forwards pattern from a backwards pattern, if each segment is */
					/* ambiguous itself */
					/* A second reason is, in case of a PreSegment the number of new segments is zero */
					numNewSegInSigTab = numNewSegInSigTab + 2L;

					/* check a whole camshaft-revolution. With some disturbances it might be, that an */
					/* error is only detected if a whole revolution is checked */
					if (numNewSegInSigTab < (numSegSerLst + 1) )
					{
						numNewSegInSigTab = numSegSerLst + 1L;
					}

					/* limit the new segments to the max. number of segments in the SigTab */
					if( numNewSegInSigTab > CaSData_ps->numSegInSigTab )
					{
						numNewSegInSigTab = (sint32)(CaSData_ps->numSegInSigTab);
					}


					/***********************************************************************************
					* Back rotation detection
					*
					* if there is any error with the forwards pattern matching, the pattern matching
					* will be done a second time but with backwards pattern.
					* The state EpmSyn_stRR is set to BACKWARDS.
					* If there is also an error in the backwards pattern matching, the state EpmSyn_stRR
					* is set back to FORWARDS and it is not possible to switch again to backwards
					* pattern while the engine is running.
					***********************************************************************************/
					do
					{
						/*******************************************************************************
						* Search SigTab information in RefTab
						*
						* start the search with all new elements in the SigTab, after there is no
						* unambiguous match take also the older elements for the search, repeat it until
						*  all elements of the SigTab are used for the search or an unambiguous position
						* was found
						*******************************************************************************/
						for( ctMaxSegIdForSearch = numNewSegInSigTab;
							 (ctMaxSegIdForSearch <= CaSData_ps->numSegInSigTab) && (numMatches != 1UL);
							 ctMaxSegIdForSearch++ )
						{
							numMatches = 0;


							/* separate between backwards and forwards search */
							if( EpmSyn_stRR[ctCaS] == EPMSYN_FORWARDS )
							{
								ctStartIdx  = numSegSerLst;
								ctEndIdx    = -1L;
								ctStepIdx   = -1L;
								stGapSearch = MAXUINT32; //Full search with all information
							}
							else // EpmSyn_stRR[ctCaS] == EPMSYN_BACKWARDS
							{
								ctStartIdx  = 0L;
								ctEndIdx    = numSegSerLst + 1;
								ctStepIdx   = 1L;
								stGapSearch = ~WITH_GAP; //search with out gap information
							}

							/* start with the last element in the RefTab until to the first element */
							for( ctRefTabIdxStart = ctStartIdx;
								 ctRefTabIdxStart != ctEndIdx;
								 ctRefTabIdxStart = ctRefTabIdxStart + ctStepIdx )
							{
								ctRefTabIdx     = ctRefTabIdxStart;
								ctSigTabIdx     = CaSData_ps->ctSigTabLstEntr;
								ctSegIdInRefTab = 0;

								stSearch = ( (CaSData_ps->stSearch[ctSigTabIdx]) & dCaSSegMsk )
										   & stGapSearch;

								/* the loop runs until the elements of the RefTab and SigTab are */
								/* different or until the first (the oldest one)element in the SigTab */
								/* is reached */
								while( ((EpmCaS_dSegSeriesInt[ctCaS][ctRefTabIdx] & stSearch)
										  == ((CaSData_ps->SigTab[ctSigTabIdx]) & stSearch))
										 && (ctSegIdInRefTab != ctMaxSegIdForSearch) )
								{

									/* seprate between backwards and forwards search */
									if( EpmSyn_stRR[ctCaS] == EPMSYN_FORWARDS )
									{
										ctRefTabIdx--;                  /* next element in the RefTab */

										/* if the search is at the beginning of the RefTab */
										if( ctRefTabIdx < 0L )
										{
											ctRefTabIdx = numSegSerLst;/* continue at the end*/
										}
									}
									else // EpmSyn_stRR[ctCaS] == EPMSYN_BACKWARDS
									{
										ctRefTabIdx++;                  /* next element in the RefTab */

										/* if the search is at the end of the RefTab */
										if( ctRefTabIdx > numSegSerLst )
										{
											ctRefTabIdx = 0;            /* continue at the beginning  */
										}

									}

									ctSigTabIdx--;                      /* next element in the SigTab */

									/* if the search is at the beginning of the SigTab */
									if( ctSigTabIdx < 0L )
									{
										/* continue at the end                       */
										ctSigTabIdx = (sint32)(EPMCAS_NUMSEG_SC - 1);
									}

									ctSegIdInRefTab++;

									stSearch = ( (CaSData_ps->stSearch[ctSigTabIdx])
											   & dCaSSegMsk)
											   & stGapSearch;
								}

								/* if the loop has finished with the first element in the SigTab, the */
								/* SigTab is identical with the RefTab at this position               */
								if( ctSegIdInRefTab == ctMaxSegIdForSearch )
								{
									numMatchPos = ctRefTabIdxStart; /* store the current position     */
									numMatches++;                   /* count how often the SigTab is  */
																	/* in the RefTab                  */
								}
							}
						}
	/**
	 ***************************************************************************************************
	 * Phase Position Calculation
	 *
	 *
	 *
	 *
	 ***************************************************************************************************
	 */
						EpmSyn_numMatches_mp = (uint8)numMatches;
						EpmSyn_numMatchPos_mp = (uint8)numMatchPos;

					#if ((SY_DNWVPSE > 0) || (SY_DNWVPSA > 0))
					/* check if suppressing of reverse rotation is requested */
                    /*  circumstantial structure to avoid misra warning:
                    C 4: The right hand operand of '&amp;&amp;' or '||' has side effects.  MISRA-C:2004 Rule 12.4
                    in case of one line code:
                    if ( (EpmSyn_stSwtSuppRvsRotCamsft_C > 0) && !(EpmSyn_isCamsftLockPosn(ctCaS)) )             */
					if (EpmSyn_stSwtSuppRvsRotCamsft_C > 0)
					{
                        if(EpmSyn_isCamsftLockPosn(ctCaS) == TRUE )
                        {
                            /* Camshaft is fixed, reverse rotation detection is possible hence no need to suppress it*/
                            stSuppRvsRotCamsft = FALSE;
                        }
                        else
                        {
                            /* Camshaft is dangling, reverse rotation detection is NOT useful, cause risk of misdetection
                               and must be suppressed*/
                            stSuppRvsRotCamsft = TRUE;

                        }
					}
					else
					{
						stSuppRvsRotCamsft = FALSE;
					}
                    /* update measurement points, wheater reverse rotation detection is active */
                    EpmSyn_UpdMPSuppRvsRot(ctCaS, stSuppRvsRotCamsft);
					#endif
					
						/* if there was an unambiguous position found, calculate the phase angle at   */
						/* the  current position                                                      */
						if( numMatches == 1UL )
						{
							/* separate between backwards and forwards search */
							if( EpmSyn_stRR[ctCaS] == EPMSYN_FORWARDS )
							{
								/* do not use the last segment length */
								if( CaSData_ps->stPreSeg != FALSE )
								{
									numMatchPos--;
									if (numMatchPos < 0)
									{
										numMatchPos = numSegSerLst;
									}
								}

								#if ( (CASTYP_SY == 5) || (CASTYP_SY == 0) )
								/* store latest matching position of the reference table              */
								/* (EpmCaS_dSegSeries_CA[]) for use at tolerant checking of segment   */
								/* length */
								EpmSyn_numMatchPos[ctCaS]    = (sint8)(numMatchPos + 1L);
								if( EpmSyn_numMatchPos[ctCaS] > numSegSerLst )
								{
									EpmSyn_numMatchPos[ctCaS]   = 0;
								}

								if( EpmSyn_EdgeFailType[ctCaS] == EPMSYN_EDGE_OK )
								{
									/* get the position of the latest real edge */
									/* MISRA RULE 86 VIOLATION: no buffer access problems possible */
									EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, 0 );
								}
								else
								{
									/* get the position of the latest virtual edge */
									phiLstEdge  = EpmSyn_phiVirtualEdge[ctCaS];
								}
								#else /* CASTYP_SY != 5 */
								/* get the position of the latest real edge */
								/* MISRA RULE 86 VIOLATION: no buffer access problems possible */
								EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, 0 );
								#endif

								/* EpmSyn_ctEdgeWcyOfs points to the segment in EpmCaS_dSegSeries_CA[]*/
								/* which is the first segment of the camshaft.                        */
								EpmSyn_ctEdgeWcyOfs[ctCaS] = (sint8)((numMatchPos + 1L) -
																  EpmHCaS_GetCtEdgeWcy(&CaSBuf[ctCaS]));
								if( EpmSyn_ctEdgeWcyOfs[ctCaS] < 0)
								{
									EpmSyn_ctEdgeWcyOfs[ctCaS] += (sint8)(numSegSerLst + 1);
								}

								phiCaSPos       = 0;
								ctEdge          = 0;

								for( ctRefTabIdx = 0; ctRefTabIdx <= numSegSerLst; ctRefTabIdx++ )
								{
									numSegId = dSegSeries[ctRefTabIdx];

									/* fill the array for mapping each edge to a segment edge */
									if( (SrvB_GetBit( numSegId, SEG_ID_SEGEDGE_POS )) != FALSE )
									{
										EpmSyn_ctEdgeMapEqui[ctCaS][ctRefTabIdx] = (uint8)ctEdge;
										ctEdge ++;
									}

									/* calculate the phase position at the found segment */
									if( (ctRefTabIdx <= numMatchPos) && (numMatchPos >= 0L) )
									{
										phiCaSPos += phiSegLenLocal
													 [SrvB_GetBitField( numSegId, 0, SEG_ID_SEG_LEN )];
									}
								}


								/* add the distance between last edge and current position */
								phiCaSPos               += phiCurrPos - phiLstEdge;

								/* add the offset of the camshaft signal */
								phiCaSPos               += EpmCaS_phiSegOfs_CA[ctCaS];
								/* MISRA RULE 37 VIOLATION: overflow is avoided by const EPM_PHIMAXMSK*/
								EpmSyn_phiCaSPos[ctCaS] = (sint16)(phiCaSPos & EPM_PHIMAXMSK);
								// correction of EpmSyn_phiCaSPos with camshaft-adaptation-values
								#if (CAS_ADAP_SY > 0)
								EpmSyn_CorrPhiCaSPos(ctCaS, &CaSBuf[0], &numSegSerLst, numMatchPos);
								#endif
							}
							else // EpmSyn_stRR[ctCaS] == EPMSYN_BACKWARDS
							{
								/* do not use the last segment length */
								if( (CaSData_ps->stPreSeg) != FALSE )
								{
									numMatchPos++;
								}

								phiCaSPos       = EPM_PHIMAXMSK;

								for( ctRefTabIdx = numSegSerLst; ctRefTabIdx >= 0L; ctRefTabIdx-- )
								{
									numSegId = dSegSeries[ctRefTabIdx];

									/* calculate the Ph-Pos at the found segment */
									if( (ctRefTabIdx >= numMatchPos) && (numMatchPos >= 0L) )
									{
										phiCaSPos -= phiSegLenLocal
													 [SrvB_GetBitField( numSegId, 0, SEG_ID_SEG_LEN )];
									}
								}

								/* MISRA RULE 86 VIOLATION: no buffer access problems possible */
								EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, 0 );

								/* add the distance between last edge and current position */
								phiCaSPos               += phiCurrPos - phiLstEdge;

								/* add the offset of the camshaft signal */
								phiCaSPos               += EpmCaS_phiSegOfs_CA[ctCaS];

								phiSegOfsBack  = (EPM_PHIMAX / 2) - EpmCaS_phiSegOfs_CA[ctCaS];
								phiSegOfsBack -= Epm_phiGap2Zero_C;
								phiSegOfsBack -= (EpmSrv_CnvInc2Ag( EPMHCRS_NUMINCGAP + 2 ) / 2);
								phiSegOfsBack  = phiSegOfsBack * 2L;

								phiCaSPos               += phiSegOfsBack;

								/* MISRA RULE 37 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
								EpmSyn_phiCaSPos[ctCaS] = (sint16)(phiCaSPos & EPM_PHIMAXMSK);
							}

							stRes = SIGTAB_FOUND;

							EpmSyn_stCaSPos[ctCaS]  = EPMSYN_CASPOS_VALID;
							EpmSyn_numCaSSync       = ctCaS;
						}
						else
						{
                            /* the signaltable is more than once in the referenctable or not in the */
                            /* least */
                            EpmSyn_phiCaSPos[ctCaS] = 0;

                            /* if all segments of the SigTab has been compared to the reftab and no   */
                            /* unambiguous position has been found the signaltable has to be rebuild  */
                            if( CaSData_ps->ctSigTabLstEntr >= numSegSerLst )
                            {
                                /* this is an error and the signaltable must build new */
                                EpmSyn_stCaSPos[ctCaS] = EPMSYN_SIGTAB_END;

                                if (stSuppRvsRotCamsft)
                                {
                                /* not in ref pos. do not check rotation direction resp. set forward */
                                    EpmSyn_stRR[ctCaS] = EPMSYN_FORWARDS;
                                }
							    else
                                {
					    			if((EpmSyn_stRR[ctCaS] == EPMSYN_FORWARDS)
						    		&& (EpmSyn_ctBackwards == 0)
							    	&& (EpmSyn_stGapPos    == FALSE)
								    && (EpmSyn_stCaSEval   != EVAL_CASPOS) )
    								{
	    								EpmSyn_stRR[ctCaS] = EPMSYN_BACKWARDS;
		    							EpmSyn_ctBackwards++;
			    					}
				    				else
					    			{
						    			EpmSyn_stRR[ctCaS] = EPMSYN_FORWARDS;
							    	}
                                }
                            }
                            else
                            {
                                /* if the signaltable is not in the referencetable */
                                if( numMatches == 0UL )
                                {
                                    /* the latest segment is not in the RefTab or it is out of the */
                                    /* sequence  */
                                    EpmSyn_stCaSPos[ctCaS] = EPMSYN_SIGTAB_SEQ;

                                    if (stSuppRvsRotCamsft)
								    {
									/* not in ref pos. do not check rotation direction resp. set forward */
									    EpmSyn_stRR[ctCaS] = EPMSYN_FORWARDS;
								    }
								    else
                                    {
                                        if((EpmSyn_stRR[ctCaS] == EPMSYN_FORWARDS)
										    && (EpmSyn_ctBackwards == 0)
    										&& (EpmSyn_stGapPos    == FALSE)
	    									&& (EpmSyn_stCaSEval   != EVAL_CASPOS) )
		    							{
			    							EpmSyn_stRR[ctCaS] = EPMSYN_BACKWARDS;
				    						EpmSyn_ctBackwards++;
					    				}
						    			else
							    		{
								    		EpmSyn_stRR[ctCaS] = EPMSYN_FORWARDS;
									    }
                                    }
                                }
                                else
                                {
                                    /* the signaltable is more than once in the referencetable        */
                                    /* the position is ambiguous, need more segments                  */
                                    EpmSyn_stCaSPos[ctCaS] = EPMSYN_SIGTAB_AMBI;
                                }
                            }
                        }
					}while(    (EpmSyn_stRR[ctCaS] == EPMSYN_BACKWARDS)
							&& (EpmSyn_ctBackwards < EPMSYN_CTBACKEXTERN)
							&& (EpmSyn_stCaSPos[ctCaS] != EPMSYN_CASPOS_VALID)
							&& (EpmSyn_stCaSPos[ctCaS] != EPMSYN_SIGTAB_AMBI) );

				}
				else
				{
					/* keep the state EPMSYN_CASPOS_NOTVALID if the SigTab has not been updated */
					if( !(  (EpmSyn_stCaSPos[ctCaS] == EPMSYN_CASPOS_NOTVALID)
						  &&(stRes == (uint32) EPMSYN_SIGTAB_NOUPDATE)))
					{
						EpmSyn_stCaSPos[ctCaS] = (uint8)stRes;
					}
				}
				/* if a plausible CaS signal is detected activate tolerant correction of edges.       */
				if(EpmSyn_stCaSPos[ctCaS] == EPMSYN_CASPOS_VALID)
				{
					/* EpmSyn_stCaSPosValid triggers with the first change of EpmSyn_stCaSPos to      */
					/* EPMSYN_CASPOS_VALID.                                                           */
					EpmSyn_stCaSPosValid[ctCaS] = TRUE;
				}
			}
        }       /* end of if condition, if the camshaft is switched off */
    }       /* end of for loop over all camshafts */

    /* end of CASTYP_SY != 4 */
    #endif

    #if ( (CASTYP_SY != 3) && (CASTYP_SY != 5) )

    /* This part is only calculated for camshafts with a defined camshaft-level in the crankshaft
       gap, for impulse flywheel and crankshaft-gaps with more as one gap it is not possible      */

    /* This part will calculated only for one camshaft, because it use only the gap of the        */
    /* crankshaft signal and the camshaft signal level to synchronize immediately at the gap.    */
    /* To do that, it is only one camshaft signal level necessary.                                */

    #if (CASTYP_SY != 4)
    /* if there are no camshaft edge from first camshaft system, do synchronization with the      */
    /* crankshaft gap and the camshaft signal level in the gap. But only if it's allowed and a    */
    /* crankshaft gap was detected */
    numSegInSigTab = 0;

    for( ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
    {
        numSegInSigTab += (uint32)EpmSyn_CaSData[ctCaS].numSegInSigTab;
    }
    #endif /* CASTYP_SY != 4 */

    stPosFound = FALSE;

	for( ctCaS = (enum EpmHCaS_numCaS_t)0; ((ctCaS < NUMCASMAX) && (stPosFound == FALSE)); ctCaS++ )
    {
		if(EpmCaS_stSnsrDeActvn[ctCaS]==FALSE)
		{
			// copy application values to local variables - the access to application-values cost a lot of runtime
			numSegSerLst = (sint32) EpmCaS_numSegSerLst[ctCaS];
	#if (EPM_INDCAMSFTCFG_SC > 0)
			dCaSSegMsk   = EpmSyn_dCaSSegMsk_CA[ctCaS];
	#else
			dCaSSegMsk   = EpmSyn_dCaSSegMsk_C;
	#endif

			/* MISRA RULE 86 VIOLATION: retval not used */
			SrvB_MemCopy( &dSegSeries, EpmCaS_dSegSeries_p[ctCaS], sizeof(dSegSeries));
			(void)SrvB_MemCopy( &phiSegLenLocal, EpmCaS_phiSegLen_p[ctCaS], sizeof(phiSegLenLocal));

			/* MISRA RULE 12.4 VIOLATION: no side effects because of changing variables during comparison */
			if( ((EpmSyn_stGapPos != FALSE) ||
				 (!(SrvB_GetBitField(dCaSSegMsk, 0, SEG_ID_SEG_LEN))))     /* gap is activated for search  or segment analysis disabled */
				&& (EpmHCrS_ctIncGap != EPMHCRS_POS_UNDEF)                 /* gap detected          */
				&& (SrvB_GetBit(dCaSSegMsk, SEG_ID_GAP_POS))               /* gap can be used       */
				&& (SrvB_GetBit(dCaSSegMsk, SEG_ID_LEV_POS))               /* CaS-Level can be used */
				&& (EpmSyn_stCaSPos[ctCaS] != EPMSYN_CASPOS_SWTOFF)
				#if (CASTYP_SY != 4)
				&& (numSegInSigTab == 0UL)                                 /* not any camshaft edge */
				#endif /* CASTYP_SY != 4 */
				)
			{
	/**
	 ***************************************************************************************************
	 * Pattern Matching only with gap
	 *
	 *
	 *
	 *
	 ***************************************************************************************************
	 */
				numSegId = 0;

				/* build signal table */
				SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 1);     /* add the gap information to the segm. ID */

				/* Get the level at the GAP for the first camshaft */
				stPinInGap = EpmHCaS_stCaSSig[ctCaS];

				SrvB_PutBit( numSegId, SEG_ID_LEV_POS, stPinInGap);

				/* set the search state to only search only with the gap */
				stSearch = WITH_GAP | WITH_PIN;

				ctRefTabIdx = 0;
				phiCaSPos   = 0;

				/* the loop runs until the element of the RefTab and SigTab are equal */
				/* or until the end of RefTab was reached */
				while(((dSegSeries[ctRefTabIdx] & (uint8)stSearch) != (uint8)(numSegId & stSearch))
						&& (ctRefTabIdx <= (numSegSerLst + 1)) )
				{
					phiCaSPos += phiSegLenLocal[SrvB_GetBitField(dSegSeries[ctRefTabIdx],0,SEG_ID_SEG_LEN)];
					ctRefTabIdx++;
				}

	/**
	 ***************************************************************************************************
	 * PhasePosition Calculation based on crankshaft gap
	 *
	 *
	 *
	 *
	 ***************************************************************************************************
	 */
				if( ctRefTabIdx <= numSegSerLst )
				{
					phiGapPos  = EpmSrv_CnvInc2Ag(EpmHCrS_ctIncGap);

					/* phiCaSPos is now the distance between gap and the end of camshaft segment */
					phiCaSPos += EpmCaS_phiSegOfs_CA[ctCaS] + Epm_phiGap2Zero_C;


					/* looking for the revolution of crankshaft wheel, where phiCaSPos is */
					/* phiTmp contains the number of revolutions in degrees */
					phiTmp = (EPM_PHIMAX / (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY));
					while( phiCaSPos > phiTmp )
					{
						phiTmp += (EPM_PHIMAX / (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY));
					}

					/* add distance between current position and last gap to the number of revolutions */
					/* in degrees */
					phiTmp += (phiCurrPos - phiGapPos);

					/* the current position has to shift by the offset between gap and zero */
					/* MISRA RULE 37 VIOLATION: overflow is avoided by const EPM_PHIMAXMSK*/
					EpmSyn_phiCaSPos[ctCaS] = (sint16)((phiTmp - Epm_phiGap2Zero_C) & EPM_PHIMAXMSK);

					EpmSyn_stCaSPos[ctCaS]  = EPMSYN_CASPOS_VALID;
					EpmSyn_numCaSSync   = ctCaS;

					/* Position found on at least one camshaft, stop the search */
					stPosFound = TRUE;

				/**************************************************************************************/
				/* Offset calculation of camshaft edge counter                                        */
				/**************************************************************************************/
				/* if there are valid angle edges in the buffer count the number of the edges since   */
				/* last gap                                                                           */
					numEdges = (sint32)EpmHCaS_GetBufAngEntr(&CaSBuf[ctCaS]);

					ctEdge = 0;

					stBreakCond = FALSE;
					while((ctEdge < numEdges) && (stBreakCond == FALSE))
					{
						/* MISRA RULE 86 VIOLATION: no buffer access problems possible (timing)*/
						EpmHCaS_GetBufAngRel( &CaSBuf[ctCaS], &phiLstEdge, ctEdge);

						if( EpmSyn_ChkGapPos( phiLstEdge, phiCurrPos, 0) != 0 )
						{
							stBreakCond = TRUE;
						}
						else
						{
							ctEdge++;
						}
					}

					/* ctEdges is the number of edges since last gap. But ctRefTabIdx refers to the gap.  */
					/* The edge counter EpmHCaS_GetCtEdgeWcy must correct by ctEdge. So it refers also to */
					/* the gap                                                                            */
					EpmSyn_ctEdgeWcyOfs[ctCaS] = (sint8)(ctRefTabIdx-(EpmHCaS_GetCtEdgeWcy(&CaSBuf[ctCaS])-ctEdge));
					if( EpmSyn_ctEdgeWcyOfs[ctCaS] < 0)
					{
						EpmSyn_ctEdgeWcyOfs[ctCaS] += (sint8)(numSegSerLst + 1);
					}

					ctEdge = 0;

					for( ctRefTabIdx = 0; ctRefTabIdx <= numSegSerLst; ctRefTabIdx++ )
					{
						numSegId    = dSegSeries[ctRefTabIdx];

						/* fill the array for mapping each edge to a segment edge */
						if( SrvB_GetBit( numSegId, SEG_ID_SEGEDGE_POS ) == 1)
						{
							EpmSyn_ctEdgeMapEqui[ctCaS][ctRefTabIdx] = (uint8)ctEdge;
							ctEdge ++;
						}
					}
				}
				else
				{
					EpmSyn_phiCaSPos[ctCaS] = 0;
					EpmSyn_stCaSPos[ctCaS]  = EPMSYN_CASPOS_NOTVALID;
				}
			}
		}
    }
    #endif /* #if ( (CASTYP_SY != 3) && (CASTYP_SY != 5) ) */

    #if (CASTYP_SY != 4)
    EpmSyn_numSegInSigTab_mp  = EpmSyn_CaSData[0].numSegInSigTab;
    EpmSyn_ctSigTabLstEntr_mp = EpmSyn_CaSData[0].ctSigTabLstEntr;
    EpmSyn_ctLstEdge_mp       = EpmSyn_CaSData[0].ctLstEdge;
    EpmSyn_stPreSeg_mp        = EpmSyn_CaSData[0].stPreSeg;
    #endif /* CASTYP_SY != 4 */
}
