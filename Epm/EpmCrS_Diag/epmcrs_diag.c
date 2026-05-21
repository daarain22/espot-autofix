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
#include "epmcrs_diag_inf.h"


/*
 ***************************************************************************************************
 * Check of system constants
 ***************************************************************************************************
 */
#ifndef EPMRRS_SY
    #error >>>> 'EPMRRS_SY' not defined!
#endif

#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#elif (CRSSENSTYP_SY < 0)
    #error >>>> 'CRSSENSTYP_SY' less than 0 not supported
#elif (CRSSENSTYP_SY > 1)
    #error >>>> 'CRSSENSTYP_SY' greater than 1 not supported
#endif

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef CMBTYP_DS
    #error >>>> 'CMBTYP_DS' not defined!
#endif

#ifndef CMBTYP_GS
    #error >>>> 'CMBTYP_GS' not defined!
#endif

#ifndef EPM_SYNCSLV_SY
    #error >>>> 'EPM_SYNCSLV_SY' not defined!
#endif

#ifndef CRS_DIAG_DETAIL_SY
    #error >>>> 'CRS_DIAG_DETAIL_SY' not defined!
#endif

#ifndef EPM_DIAGSPC_SY
    #error >>>> 'EPM_DIAGSPC_SY' not defined!
#endif

#ifndef EPM_KEEPDGISYNC_SC
    #error >>>> 'EPM_KEEPDGISYNC_SC' not defined!
#endif

#ifndef EPM_TIMING_SY
    #error >>>> 'EPM_TIMING_SY' not defined!
#endif

#ifndef EPM_VAR_SY
    #error >>>> 'EPM_VAR_SY' not defined!
#endif

#ifndef EPMCRS_DIAGDETAILEXTD_SC
    #error >>>> 'EPMCRS_DIAGDETAILEXTD_SC' not defined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define LOWSPD 0
#define HIGHSPD 1
#define GLITCH 2
#define DYNTIMEOUT 3
#define NOGAP 4
#define LOSTGAP 5
#define MAXLOOP 6
#define MAXDIFFREV 30   /* max number of CrS revs per 100ms at high speed 18000 rpm*/

#define EPMCRS_DIAG_OFF     0
#define EPMCRS_DIAG_ON      1
#if (EPM_VAR_SY == 1)
#define EPMCRS_DIAG_FRZ     2
#define EPMCRS_DIAG_INIT    3
#endif

#define SPC_DIAG_OFF        0
#define SPC_DIAG_RUNNING    1
#define SPC_DIAG_WAIT       2


/** Bit position for EpmCrS_swtEnableDiag_C  */
#define EPMCRS_DIAG_CRSCAS_POS      0
#define EPMCRS_DIAG_DISTURB_POS     1
#define EPMCRS_DIAG_GLITCH_POS      2
#define EPMCRS_DIAG_GLDGI_POS       3
#define EPMCRS_DIAG_DGI_POS         4
#define EPMCRS_DIAG_RRNOTPLAUS_POS  5
#define EPMCRS_DIAG_LOWSPD_POS      6

/** methods for detection of a cranskshaft signal loss  */
#define EPMCRS_DIAG_NOSIGSTD        0
#define EPMCRS_DIAG_NOSIGCAN        1

#define DIRDYN              1
#define DIRCHG              2
#define PLSRNG              4
#define DIRFRC              8

#define EPM_CTERRMAX       (1<<16)

/** Bit position for EpmCrS_swtRstDiag_C  */
#define EPMCRSDGI              0
#define EPMCRSERRSIG           1
#define EPMCRSNOSIG            2

/** States of EpmCrS_stChgDGIInd  */
#define DGIDFC_UNCHG        0
#define DGIDFC_SET          1
#define DGIDFC_HEAL         2


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#if (CRSSENSTYP_SY == 1)
/*number of not plausible DGI reverse impulses over the lifetime */
MEMLAY_USE_ENVRAM(sint32, EpmCrS_ctSumRRNotPlaus);

#if (EPMCRS_DGIDIREVLN)
static const DSM_DFCType* EpmCrS_DFCCrSDGIInd[EPMCRS_NUMDIREVLNERR];
#endif
#endif

#if (EPM_VAR_SY == 1)
static sint32 tiHldDiagFrzDly;
#endif

#if (EPM_VAR_SY == 11)
static sint32 dnEngHiRes;
#endif

/*
 ***************************************************************************************************
 * Inline Functions
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
LOCAL_INLINE void EpmCrS_CountSignalErrors(void);
__PRAGMA_USE__CODE__epm__HighSpeed__END

__PRAGMA_USE__CODE__epm__NormalSpeed__START
LOCAL_INLINE void EpmCrS_Handshake(void);
LOCAL_INLINE void EpmCrS_setStateErrSig(sint8 ctRev100ms);
LOCAL_INLINE void EpmCrS_ErrSigReset (void);
LOCAL_INLINE bool EpmCrS_calcStopCond(void);
LOCAL_INLINE bool EpmCrS_calcStartCond(void);
#if (EPM_VAR_SY == 1)
LOCAL_INLINE bool EpmCrS_calcFrzCond(void);
LOCAL_INLINE bool EpmCrS_calcFrz2InitCond(void);
LOCAL_INLINE bool EpmCrS_calcInit2StartCond(void);
#endif
LOCAL_INLINE void EpmCrS_DSMNoSig(void);
LOCAL_INLINE void EpmCrS_DSMErrSig(void);
LOCAL_INLINE void EpmCrS_DiagReset(void);

#if(EPMCRS_DIAGDETAILEXTD_SC == 1)
LOCAL_INLINE void EpmCrS_RstCptrErr (bool bDSMClr);
LOCAL_INLINE void EpmCrS_DiagCptrErr_SyncIni(void);
#endif


#if (CRS_DIAG_DETAIL_SY >= 1)
LOCAL_INLINE void EpmCrS_IndividualStates(sint8 ctRev100ms);
LOCAL_INLINE void EpmCrS_incArray (uint8 Pos);
LOCAL_INLINE void EpmCrS_DSMIndividual(void);
#endif

#if (CRS_DIAG_DETAIL_SY >= 2)
LOCAL_INLINE void EpmCrS_CountGlitchErrors(sint8 ctRev100ms);
LOCAL_INLINE void EpmCrS_HealGlitch(sint8 ctRev100ms);
#endif

#if (CRSSENSTYP_SY == 1)
LOCAL_INLINE void EpmCrS_DSMDGI(void);
#if (EPMCRS_DGIDIREVLN)
LOCAL_INLINE void EpmCrS_IncErrCnt (uint8 idxDFC,
                                    const EpmHCrS_DirEvlnErrCnt_t* DirEvlnErrCnt,
                                    const EpmHCrS_DirEvlnErrCnt_t* DirEvlnErrCntOld);
LOCAL_INLINE void EpmCrS_DebErrDGI(uint8 idxDFC, sint8 ctRev100ms);
LOCAL_INLINE void EpmCrS_EvlnDGIErrCnt(sint8 ctRev100ms);
#endif
#endif

#if ((CRSSENSTYP_SY == 1) && (CRS_DIAG_DETAIL_SY >= 1))
LOCAL_INLINE void EpmCrS_DSMIndividualDGI(void);
#endif

#if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
LOCAL_INLINE uint8 Epm_RxUserMsg(uint16 msgHandle, uint8 *buffer);
LOCAL_INLINE sint16 EpmCrS_DebNoSigCan(void);
#endif

#if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
LOCAL_INLINE void EpmCrS_SPCInit(void);
LOCAL_INLINE void EpmCrS_DSMSPC(void);
#endif
__PRAGMA_USE__CODE__epm__NormalSpeed__END


#if ((EPMRRS_SY == EPMRRS_RDEALE) && (CRSSENSTYP_SY  == 1))
/**
 ***************************************************************************************************
 * Check synchronisation by ALE with the DGI sensor
 *
 * Type: service function
 *
 * When stALEDiag is TRUE, then the function checks, if the angle value phidiff lies between a given range
 * what leads to an error entry.
 * When stALEDiag is FALSE, then the debouncing of the error healing is done, if the angle value lies between
 * a given range
 *
 * /param bool      stALEDiag
 * /param sint16    phidiff
 *
 ***************************************************************************************************
 */
void EpmCrS_Diag_ChkDGIErr(bool stALEDiag, sint16 phidiff)
{
    sint32 tmpSum;
    if(EpmCrS_bEnablePosDGI)
    {
        if ( EpmSrv_IntervClsd( EpmCrS_phiDiffDGI_C, SrvB_Abs16(phidiff), ( (sint16) PHI(360) - EpmCrS_phiDiffDGI_C) ) && (stALEDiag) )
        {

            tmpSum = EpmCrS_ctPosDGI + EpmCrS_numPosDGIInc_C;
            EpmCrS_ctPosDGI = (sint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numPosDGIMax_C);
            if(EpmCrS_ctPosDGI == EpmCrS_numPosDGIMax_C)
            {
                EpmCrS_stDiagPosDGI = EPMCRS_DIAG_SET;
            }
            else
            {
                if((EpmCrS_ctPosDGI >= EpmCrS_numPosDGIInc_C))
                {
                    EpmCrS_stDiagPosDGI = EPMCRS_DIAG_DEBSET;
                }
            }
        }
        else
        {
            tmpSum = EpmCrS_ctPosDGI - 1;
            EpmCrS_ctPosDGI = (sint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numPosDGIMax_C);
            EpmCrS_stDiagPosDGI = EPMCRS_DIAG_DEBHEAL;
        }
    }
    else
    {
        EpmCrS_ctPosDGI = 0;
    }


    if(EpmCrS_ctPosDGI == 0)
    {
        EpmCrS_stDiagPosDGI = EPMCRS_DIAG_HEAL;
    }
}
#endif  /* ((EPMRRS_SY == EPMRRS_RDEALE) && (CRSSENSTYP_SY  == 1))   */


/**
 ***************************************************************************************************
 * init crankshaft diagnostic system
 *
 * Type: Ini-Process
 *
 * The process initializes the crankshaft diagnostic system in case of system init and powerloss
 *
 ***************************************************************************************************
 */
void EpmCrS_Diag_Proc_IniEnd(void)
{
    EpmHCaS_stBufCtr_t stBufCtr;
    uint8 swtEnableDiag, swtRstDiag;/* local copy of EpmCrS_swtEnableDiag_C */


    /* initialize diagnosis state messages   */
    EpmCrS_stDiagNoSig  = EPMCRS_DIAG_PENDING;     /*pre state of NoSig error*/
    EpmCrS_stDiagErrSig = EPMCRS_DIAG_PENDING;     /*pre state of ErrSig error*/

    EpmCrS_ctErrSig        = 0;                     /*debounce counter for DFC_EpmErrSig*/
    EpmCrS_ctErrSigSyncIni = 0;

    if( EpmHCaS_PrepBuf((enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &stBufCtr))
    {
        EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr); /*debounce counter for DFC_EpmNoSig*/
    }

    EpmCrS_stSigDiagSrc = 0;
    EpmCrS_StrtRevCnt( &EpmCrS_ctRev );          /*revolution counter for DFC_EpmErrSig debouncing*/
    /* initialize debounce counters  */
    EpmCrS_ctRevWaitDiag  = EpmCrS_numErrSigMinOK_C; /*min healing counter for DFC_EpmErrSig*/
    EpmCrS_ctRevWaitDiagSyncIni = EpmCrS_numErrSigMinOK_C;
#if ((EPMRRS_SY == EPMRRS_RDEALE) && (CRSSENSTYP_SY  == 1))
    /*reset DGI Pos error*/
    EpmCrS_stDiagPosDGI       = EPMCRS_DIAG_PENDING;     /*pre state of DGI error */
    EpmCrS_ctPosDGI           = 0;
#endif
#if (CRSSENSTYP_SY == 1)
    /*reset DGI Pulse error */
    EpmCrS_stDiagPulseDGI     = EPMCRS_DIAG_PENDING;
    EpmCrS_ctPulseDGI         = 0;
    /*reset DGI non plaus reverse pulse error*/
    EpmCrS_stDiagRRDGI        = EPMCRS_DIAG_PENDING;
    EpmCrS_stDiagDGI          = EPMCRS_DIAG_PENDING;
    EpmCrS_ctRRNotPlaus       = 0;
    EpmCrS_ctRRNotPlausSyncIni= 0;
    EpmCrS_bRRNPlErrSyncIni   = FALSE;
    EpmCrS_bRRNPlErr          = FALSE;
    EpmCrS_nRRNotPlaus        = EpmCrS_nMaxDGIPlaus_C;
#endif
    #if (CRSSENSTYP_SY == 1)
    {
        #if (EPMCRS_DGIDIREVLN)
        uint8 idxDFC;
        for (idxDFC = 0; idxDFC < EPMCRS_NUMDIREVLNERR; idxDFC++)
        {
            EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_PENDING;
            EpmCrS_stChgDGIInd [idxDFC] = DGIDFC_UNCHG;
            EpmCrS_ctErrDGIInd [idxDFC] = 0;
        }
        #endif
        #if (EPM_DGIDYNCHG_SC)
        EpmCrS_DFCCrSDGIInd   [EPMCRS_DIRDYN] = &DFC_EpmCrSDGIDirDyn;
        EpmCrS_swtDGI2ErrSig  [EPMCRS_DIRDYN] = (bool)((EpmCrS_swtDGI2ErrSig_C    & DIRDYN) != 0);
        EpmCrS_bEnaDGIInd     [EPMCRS_DIRDYN] = (bool)((EpmCrS_swtEnaDGIDirDiag_C & DIRDYN) != 0);
        EpmCrS_swtRstDGIInd   [EPMCRS_DIRDYN] = (bool)((EpmCrS_swtRstDGIInd_C     & DIRDYN) != 0);
        EpmCrS_numErrDGIIndInc[EPMCRS_DIRDYN] = EpmCrS_numErrDirDynInc_C;
        EpmCrS_numErrDGIIndMax[EPMCRS_DIRDYN] = EpmCrS_numErrDirDynMax_C;
        EpmCrS_DFCCrSDGIInd   [EPMCRS_DIRCHG] = &DFC_EpmCrSDGIDirChg;
        EpmCrS_swtDGI2ErrSig  [EPMCRS_DIRCHG] = (bool)((EpmCrS_swtDGI2ErrSig_C    & DIRCHG) != 0);
        EpmCrS_bEnaDGIInd     [EPMCRS_DIRCHG] = (bool)((EpmCrS_swtEnaDGIDirDiag_C & DIRCHG) != 0);
        EpmCrS_swtRstDGIInd   [EPMCRS_DIRCHG] = (bool)((EpmCrS_swtRstDGIInd_C     & DIRCHG) != 0);
        EpmCrS_numErrDGIIndInc[EPMCRS_DIRCHG] = EpmCrS_numErrDirChgInc_C;
        EpmCrS_numErrDGIIndMax[EPMCRS_DIRCHG] = EpmCrS_numErrDirChgMax_C;
        #endif
        #if (EPM_DGIPLSRNG_SC)
        EpmCrS_DFCCrSDGIInd   [EPMCRS_PLSRNG] = &DFC_EpmCrSDGIPlsRng;
        EpmCrS_swtDGI2ErrSig  [EPMCRS_PLSRNG] = (bool)((EpmCrS_swtDGI2ErrSig_C    & PLSRNG) != 0);
        EpmCrS_bEnaDGIInd     [EPMCRS_PLSRNG] = (bool)((EpmCrS_swtEnaDGIDirDiag_C & PLSRNG) != 0);
        EpmCrS_swtRstDGIInd   [EPMCRS_PLSRNG] = (bool)((EpmCrS_swtRstDGIInd_C     & PLSRNG) != 0);
        EpmCrS_numErrDGIIndInc[EPMCRS_PLSRNG] = EpmCrS_numErrPlsRngInc_C;
        EpmCrS_numErrDGIIndMax[EPMCRS_PLSRNG] = EpmCrS_numErrPlsRngMax_C;
        #endif
        #if (EPM_DGIDIRFRCD_SC)
        EpmCrS_DFCCrSDGIInd   [EPMCRS_DIRFRC] = &DFC_EpmCrSDGIDirFrcd;
        EpmCrS_swtDGI2ErrSig  [EPMCRS_DIRFRC] = (bool)((EpmCrS_swtDGI2ErrSig_C    & DIRFRC) != 0);
        EpmCrS_bEnaDGIInd     [EPMCRS_DIRFRC] = (bool)((EpmCrS_swtEnaDGIDirDiag_C & DIRFRC) != 0);
        EpmCrS_swtRstDGIInd   [EPMCRS_DIRFRC] = (bool)((EpmCrS_swtRstDGIInd_C     & DIRFRC) != 0);
        EpmCrS_numErrDGIIndInc[EPMCRS_DIRFRC] = EpmCrS_numErrDirFrcInc_C;
        EpmCrS_numErrDGIIndMax[EPMCRS_DIRFRC] = EpmCrS_numErrDirFrcMax_C;
        #endif
    }
    #endif

    /* Switch to stop the healing of respective crankshaft errors for the current driving cycle after DFC set */
    swtRstDiag = EpmCrS_swtRstDiag_C;
    #if (CRSSENSTYP_SY == 1)
    EpmCrS_swtRstDGI = (bool)SrvB_GetBit(swtRstDiag, EPMCRSDGI);
    #endif
    EpmCrS_swtRstErrSig = (bool)SrvB_GetBit(swtRstDiag, EPMCRSERRSIG);
    EpmCrS_swtRstNoSig = (bool)SrvB_GetBit(swtRstDiag, EPMCRSNOSIG);

#if (CRS_DIAG_DETAIL_SY >= 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_stIndErrSig, 0, sizeof(EpmCrS_stIndErrSig));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_ctIndErrSigSyncIni, 0, sizeof(EpmCrS_ctIndErrSigSyncIni));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_ctIndErrSig, 0, sizeof(EpmCrS_ctIndErrSig));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_bErrSyncIni, 0, sizeof(EpmCrS_bErrSyncIni));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_bErr, 0, sizeof(EpmCrS_bErr));
#endif


    /*get activated diagnosis parts*/
    swtEnableDiag = EpmCrS_swtEnableDiag_C;
    EpmCrS_bEnableCrSCaS = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_CRSCAS_POS);
    EpmCrS_bEnableDisturb = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_DISTURB_POS);
    #if (CRS_DIAG_DETAIL_SY >= 2)
    EpmCrS_bEnableGlitch = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_GLITCH_POS);
    #endif
    #if (CRSSENSTYP_SY == 1)
    EpmCrS_bEnablePulseDGI = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_GLDGI_POS);
    #if (EPMRRS_SY == EPMRRS_RDEALE)
    EpmCrS_bEnablePosDGI = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_DGI_POS);
    #endif
    EpmCrS_bEnableRRDGI = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_RRNOTPLAUS_POS);
    #endif
    EpmCrS_bEnableLowSpd = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_LOWSPD_POS);
    #if (CRS_DIAG_DETAIL_SY >= 1)
    EpmCrS_bSumErrSig = EpmCrS_swtSumErrSig_C;
    #endif

    #if (EPMCRS_DIAGDETAILEXTD_SC == 1)
    EpmCrS_RstCptrErr(TRUE); /* reset of environment data */
    #endif
}


/**
 ***************************************************************************************************
 * init crankshaft diagnostic system after syncro-lost
 *
 * Type: Ini-Process
 *
 * The process initializes the crankshaft diagnostic system in case of lost syncronisation
 *
 ***************************************************************************************************
 */
void EpmCrS_Diag_Proc_SyncIni(void)
{
    EpmHCaS_stBufCtr_t stBufCtr;
    uint8 swtEnableDiag; /* local copy of EpmCrS_swtEnableDiag_C */
  #if (CRSSENSTYP_SY == 1)
  sint16 nEngTemp;     /* local variable for engine speed      */
  #endif

    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        /*get activated diagnosis parts from calibration*/
        swtEnableDiag = EpmCrS_swtEnableDiag_C;
        EpmCrS_bEnableCrSCaS = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_CRSCAS_POS);
        EpmCrS_bEnableDisturb = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_DISTURB_POS);
        #if (CRS_DIAG_DETAIL_SY >= 2)
        EpmCrS_bEnableGlitch = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_GLITCH_POS);
        #endif
        #if (CRSSENSTYP_SY == 1)
        EpmCrS_bEnablePulseDGI = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_GLDGI_POS);
        #if (EPMRRS_SY == EPMRRS_RDEALE)
        EpmCrS_bEnablePosDGI = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_DGI_POS);
        #endif
        EpmCrS_bEnableRRDGI = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_RRNOTPLAUS_POS);
        #endif
        EpmCrS_bEnableLowSpd = SrvB_GetBit(swtEnableDiag, EPMCRS_DIAG_LOWSPD_POS);
        #if (CRS_DIAG_DETAIL_SY >= 1)
        EpmCrS_bSumErrSig = EpmCrS_swtSumErrSig_C;
        #endif

        /*------------------------------------------------------------------------------------------------*/
        /* start of camshaft edge counter for debouncing of error "no crankshaft signal"  DFC_EpmCrSNoSig */
        /*------------------------------------------------------------------------------------------------*/
        /* read current value of camshaft edge counter, if a buffer access is possible*/
        /* for debouncing only the first camshaft is used*/
        if(EpmHCaS_PrepBuf((enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &stBufCtr))
        {
            EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr);
        }

        /*------------------------------------------------------------------------------------------------*/
        /* prepare debouncing of error "wrong crankshaft signal"  DFC_EpmCrSErrSig                        */
        /*------------------------------------------------------------------------------------------------*/

        /* restart the revolution after each crankshaft error to count in EpmCrS_Diag_100ms_Proc */
        /* the valid crankshaft revolutions for heal debouncing */
        EpmCrS_StrtRevCnt( &EpmCrS_ctRev );

        /* reload the healing counter */
        EpmCrS_ctRevWaitDiagSyncIni = EpmCrS_numErrSigMinOK_C;

        /* NMN3KOR : Possiblity of overwriting will happen in multicore scenorio  */
        Epm_GetNoNestLock();

        /* save error reason to store it as environment conditions for the DFC_EpmErrSig */
        EpmCrS_stSigDiagSrc = EpmHCrS_stSigErr;

        #if (EPM_VAR_SY != 11)
        EpmCrS_dnEngFltSyncIni = Epm_dnEngFlt;
        #elif (EPM_VAR_SY == 11)
        dnEngHiRes = Epm_dnEngHiRes;
        #endif
        
        SrvB_ClrBitMask(EpmHCrS_stSigErr, (STDSIGERRMSK + (1<< EPMHCRS_FIRSTEDGETIMEOUT_POS)));

        if(EpmCrS_stDiag == EPMCRS_DIAG_ON)
        {
            EpmCrS_CountSignalErrors();
        }

        #if (CRSSENSTYP_SY == 1)
        if(EpmCrS_bEnableRRDGI)
        {
            if(EpmCrS_stDiagRRDGI != EPMCRS_DIAG_HEAL)
      {
        nEngTemp = EpmCaS_nEng;
      }
      else
      {
        nEngTemp = Epm_nEngTooth10ms;
      }
      if(nEngTemp > EpmCrS_nMaxDGIPlaus_C)
            {
                if(SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_REVINC_POS))
                {
                    EpmCrS_ctSumRRNotPlaus = SrvB_Add32(EpmCrS_ctSumRRNotPlaus, 1);
                    EpmCrS_ctRRNotPlausSyncIni =
                            SrvB_RangeLimiter_S32((EpmCrS_ctRRNotPlausSyncIni + EpmCrS_numRRNotPlausInc_C),
                                                                   0, EpmCrS_numRRNotPlausMax_C);
                    EpmCrS_nRRNotPlaus = SrvB_Max_S16(EpmCaS_nEng, EpmCrS_nRRNotPlaus);
                    EpmCrS_bRRNPlErrSyncIni = TRUE;
                }
            }
        }

        /* for reverse running engine, bit is evaluated in EpmRRS_AgDetect_SyncIni_Proc*/
        SrvB_ClrBit(EpmHCrS_stSigErr, (uint8)EPMHCRS_REVINC_POS);

        #endif
        Epm_ReleaseNoNestLock();
        #if (EPMCRS_DIAGDETAILEXTD_SC == 1)
        {
            EpmCrS_DiagCptrErr_SyncIni();
        }
        #endif
    }

    #if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
    EpmCrS_SPCInit();
    #endif
}


/***************************************************************************************************
 * reset diagnostic system
 *
 * Type: Ini-Process
 *
 * The process initializes the crankshaft diagnostic system in case of fault code memory clearance
 ***************************************************************************************************
 */
void EpmCrS_Diag_fcmclr(void)
{
    #if (CRSSENSTYP_SY == 1)
    bool bCrSDiagflgClrDGI = FALSE;
    #if (EPMCRS_DGIDIREVLN)
    uint8 idxDFC = 0;
    do
    {
        bCrSDiagflgClrDGI = (bool)(DFES_DFCClrRequest(*(EpmCrS_DFCCrSDGIInd[idxDFC])) ||
                                   bCrSDiagflgClrDGI);
        idxDFC++;
    }
    while ((!bCrSDiagflgClrDGI) && (idxDFC < EPMCRS_NUMDIREVLNERR));
    #endif
    #endif
    if (DFES_DFCClrRequest(DFC_EpmCrSNoSig) || DFES_DFCClrRequest(DFC_EpmCrSErrSig)
        #if (CRS_DIAG_DETAIL_SY >=1)
        || DFES_DFCClrRequest(DFC_EpmCrSLowSpd) || DFES_DFCClrRequest(DFC_EpmCrSHiSpd)
        || DFES_DFCClrRequest(DFC_EpmCrSLowDyn) || DFES_DFCClrRequest(DFC_EpmCrSNoGap)
        || DFES_DFCClrRequest(DFC_EpmCrSLostGap)
        #endif
        #if (CRS_DIAG_DETAIL_SY >= 2)
        || DFES_DFCClrRequest(DFC_EpmCrSGlitch)
        #endif
        #if (CRSSENSTYP_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCrSDGI)
        || bCrSDiagflgClrDGI
        #endif
        #if ((CRS_DIAG_DETAIL_SY >=1) && (CRSSENSTYP_SY == 1))
        || DFES_DFCClrRequest(DFC_EpmCrSDGIPulse) || DFES_DFCClrRequest(DFC_EpmCrSDGIRRNotPlaus)
        #endif
        #if ((CRS_DIAG_DETAIL_SY >=1) && (CRSSENSTYP_SY == 1) && (EPMRRS_SY == EPMRRS_RDEALE))
        || DFES_DFCClrRequest(DFC_EpmCrSDGIPos)
        #endif
        #if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
        || DFES_DFCClrRequest(DFC_EpmCrSSPC)
        #endif
       )  /* clear request for DFC_EpmCrSxx is present */
    {
        EpmCrS_bCrSDiagflgClr = TRUE;    /* internal states must be reset */
    }
}

#if (CRSSENSTYP_SY == 1)


#if (EPMCRS_DGIDIREVLN)

/*
**************************************************************************************************
* EpmCrS_IncErrCnt
*
* This function increments the error counter of DFC referenced by idxDFC. Dependend on switch
* EpmCrS_swtDGI2ErrSig[idxDFC] occurrence of these error events are considered at general
* CrS disturbance error counter (DFC_EpmCrSErrSig)
*
* \param        idxDFC            : index of referenced DFC
* \param        DirEvlnErrCnt     : actual set of error counters from direction evaluation
* \param        DirEvlnErrCntOld  : set of error counters DirEvlnErrCnt from last call
* \return       none
**************************************************************************************************
*/


LOCAL_INLINE void EpmCrS_IncErrCnt (uint8 idxDFC,
                                    const EpmHCrS_DirEvlnErrCnt_t* DirEvlnErrCnt,
                                    const EpmHCrS_DirEvlnErrCnt_t* DirEvlnErrCntOld)
{
    if (!EpmCrS_stDGIIndDiagStop[idxDFC])
    {
        if (EpmCrS_bEnaDGIInd[idxDFC])
        {
            sint32 ctErrDiff = ((DirEvlnErrCnt->ctErr)[idxDFC] -  (DirEvlnErrCntOld->ctErr)[idxDFC]);
            if (ctErrDiff != 0)
            {
                sint32 ctErrTmp;
                if (ctErrDiff < 0)
                {
                    ctErrDiff += EPM_CTERRMAX;
                }
                ctErrTmp = EpmCrS_ctErrDGIInd[idxDFC] + (EpmCrS_numErrDGIIndInc[idxDFC] * ctErrDiff);
                if (ctErrTmp > EpmCrS_numErrDGIIndMax[idxDFC])
                {
                    ctErrTmp = EpmCrS_numErrDGIIndMax[idxDFC];
                }
                EpmCrS_ctErrDGIInd[idxDFC] = (sint16)ctErrTmp;
                EpmCrS_bErrDGIInd [idxDFC] = TRUE;
                // add at EpmCrS_ctErrSig to consider influence on DFC_EpmCrSErrSig
                if ((EpmCrS_stDiag == EPMCRS_DIAG_ON) && EpmCrS_swtDGI2ErrSig[idxDFC])
                {
                    ctErrTmp = EpmCrS_ctErrSig + (EpmCrS_numErrSigIncDef_C * ctErrDiff);
                    if (ctErrTmp > EpmCrS_numErrSigMaxDef_C)
                    {
                        ctErrTmp = EpmCrS_numErrSigMaxDef_C;
                    }
                    EpmCrS_ctErrSig = (sint16)ctErrTmp;
                    EpmCrS_bDisturb = TRUE;
                }
                // write to measurement points
                EpmCrS_ctDirEvlnErr_mp   [idxDFC] = DirEvlnErrCnt   ->ctErr[idxDFC];
                EpmCrS_ctDirEvlnErrOld_mp[idxDFC] = DirEvlnErrCntOld->ctErr[idxDFC];
            }
        }
    }
}

/*
**************************************************************************************************
* EpmCrS_DebErrDGI
*
* This function debounces the error states of direction plausibilisation (DGI)
*
* \param        idxDFC     : index of referenced DFC
* \param        ctIncDiff  : difference of increments compared to last call of function
* \return       none
**************************************************************************************************
*/


LOCAL_INLINE void EpmCrS_DebErrDGI(uint8 idxDFC, sint8 ctRev100ms)
{
    if (!EpmCrS_stDGIIndDiagStop[idxDFC])
    {
        if(EpmCrS_bEnaDGIInd[idxDFC] && EpmCrS_bErrDGIInd[idxDFC])
        {
            if(EpmCrS_ctErrDGIInd[idxDFC] == EpmCrS_numErrDGIIndMax[idxDFC])
            {
                if (EpmCrS_stDiagDGIInd[idxDFC] != EPMCRS_DIAG_SET)
                {
                    EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_SET;
                    EpmCrS_stChgDGIInd[idxDFC]  = DGIDFC_SET;
                    #if (EPM_DGIDIRCORRN_SC)
                    // Set substitution functionality
                    EpmHCrS_SetDirSubFct(idxDFC);
                    #endif
                }
            }
            else
            {
                if (EpmCrS_ctErrDGIInd[idxDFC] >= EpmCrS_numErrDGIIndInc[idxDFC])
                {
                    EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_DEBSET;
                }
            }
        }
        else
        {
            if (EpmCrS_stDiagDGIInd[idxDFC] != EPMCRS_DIAG_HEAL)
            {
                EpmCrS_ctErrDGIInd[idxDFC] -= ctRev100ms;
                if (EpmCrS_ctErrDGIInd[idxDFC] > 0)
                {
                    EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_DEBHEAL;
                }
                else
                {
                    EpmCrS_ctErrDGIInd[idxDFC]  = 0;
                    EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_HEAL;
                    EpmCrS_stChgDGIInd[idxDFC]  = DGIDFC_HEAL;
                    #if (EPM_DGIDIRCORRN_SC)
                    // Reset substitution functionality
                    EpmHCrS_RstDirSubFct(idxDFC);
                    #endif
                }
            }
        }
        if (EpmCrS_stChgDGIInd[idxDFC] != DGIDFC_UNCHG)
        {
            uint stFault;
            uint stTest;
            DSM_SFCType stCheck;
            if (EpmCrS_stChgDGIInd[idxDFC] == DGIDFC_SET)
            {
                DSM_RepCheck( *(EpmCrS_DFCCrSDGIInd[idxDFC]),
                                DSM_FAULT_PERCENT_100,
                                DSM_TST_READY,
                                DSM_DEBOUNCE_PERCENT_100,
                                0                           );
                stCheck = DSM_GetCheckStatus(*(EpmCrS_DFCCrSDGIInd[idxDFC]));
                stFault = DSM_GetSFCErr(stCheck);
                if (stFault == DSM_FAULT_PERCENT_100)
                {
                    if (EpmCrS_swtRstDGIInd[idxDFC])
                    {
                        EpmCrS_stDGIIndDiagStop[idxDFC] = TRUE;
                    }
                    EpmCrS_stChgDGIInd[idxDFC] = DGIDFC_UNCHG;
                }
            }
            else
            {
                DSM_RepCheck( *(EpmCrS_DFCCrSDGIInd[idxDFC]),
                                DSM_FAULT_PERCENT_00,
                                DSM_TST_READY,
                                DSM_DEBOUNCE_PERCENT_00,
                                0                           );
                stCheck = DSM_GetCheckStatus(*(EpmCrS_DFCCrSDGIInd[idxDFC]));
                stFault = DSM_GetSFCErr(stCheck);
                stTest  = DSM_GetSFCTst(stCheck);
                if ((stFault == DSM_FAULT_PERCENT_00) && (stTest == DSM_TST_READY))
                {
                    EpmCrS_stChgDGIInd[idxDFC] = DGIDFC_UNCHG;
                }
            }
        }
    }
}



/*
**************************************************************************************************
* EpmCrS_EvlnDGIErrCnt
*
* This function evaluates the plausibilisation error counters of direction information (DGI)
*
* \param           none
* \return          none
**************************************************************************************************
*/


LOCAL_INLINE void EpmCrS_EvlnDGIErrCnt(sint8 ctRev100ms)
{
    static EpmHCrS_DirEvlnErrCnt_t EpmCrS_DirEvlnErrCntOld;
           EpmHCrS_DirEvlnErrCnt_t EpmCrS_DirEvlnErrCnt;
    static bool                    stT15Tmp;
           uint8                   idxDFC;

    bool stErr;
    bool stRstDGIInd = (bool)(T15_st && (!stT15Tmp));
    stT15Tmp = T15_st;

    Epm_GetNoNestLock();
    EpmCrS_DirEvlnErrCnt = EpmHCrS_DirEvlnErrCnt;
    Epm_ReleaseNoNestLock();

    stErr = (bool)(EpmCrS_DirEvlnErrCnt.ctErrSum != EpmCrS_DirEvlnErrCntOld.ctErrSum);

    // loop over all direction evaluation DFCs
    for (idxDFC = 0; idxDFC < EPMCRS_NUMDIREVLNERR; idxDFC++)
    {
        // reset individual DGI error state
        EpmCrS_bErrDGIInd [idxDFC] = FALSE;
        if (stRstDGIInd && (EpmCrS_swtRstDGIInd[idxDFC]))
        {
            EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_PENDING;
            EpmCrS_stChgDGIInd [idxDFC] = DGIDFC_UNCHG;
            EpmCrS_ctErrDGIInd [idxDFC] = 0;
        }
        else
        {
            if (stErr)
            {
                // Counting plausibility faults since last 100 ms raster step
                EpmCrS_IncErrCnt(idxDFC, &EpmCrS_DirEvlnErrCnt, &EpmCrS_DirEvlnErrCntOld);
            }
        }

        // Debouncing of error states
        EpmCrS_DebErrDGI(idxDFC, ctRev100ms);
    }

    // store set of old counter values
    EpmCrS_DirEvlnErrCntOld = EpmCrS_DirEvlnErrCnt;
}
#endif

#endif

#if (CMBTYP_SY == 1)
/**
 ***************************************************************************************************
 * Reinitialize Stop crankshaft diagnosis system
 *
 * Type: ReIni_Process
 *
 * The process Reinitialize the crankshaft diagnosis system in aborted post drive
 ***************************************************************************************************
 */
void EpmCrS_Diag_Proc_ReIni(void)
{
    #if (EPMCRS_DGIDIREVLN)
    uint8 idxDFC = 0;
    do
    {
        /* clear request for DFC_EpmCrS */
        EpmCrS_bCrSDiagflgClr = EpmCrS_swtRstDGIInd [idxDFC];
        idxDFC++;
    } while (!EpmCrS_bCrSDiagflgClr && (idxDFC < EPMCRS_NUMDIREVLNERR));
    #endif
    EpmCrS_bCrSDiagflgClr = EpmCrS_bCrSDiagflgClr
                            #if (CRSSENSTYP_SY == 1)
                            || EpmCrS_swtRstDGI
                            #endif
                            || EpmCrS_swtRstErrSig || EpmCrS_swtRstNoSig;


    /* start the respective crankshaft diagnosis */
    #if (CRSSENSTYP_SY == 1)
    EpmCrS_stDGIDiagStop = FALSE;
    #if (EPMCRS_DGIDIREVLN)
    for (idxDFC = 0; idxDFC < EPMCRS_NUMDIREVLNERR; idxDFC++)
    {
        EpmCrS_stDGIIndDiagStop[idxDFC] = FALSE;
    }
    #endif
    #endif
    EpmCrS_stErrSigDiagStop = FALSE;
    EpmCrS_stNoSigDiagStop = FALSE;
}
#endif

/**
 ***************************************************************************************************
 * 100ms-process for crankshaft diagnostic system
 *
 * Type: Process
 *
 * Description: This process checks if an error must be set in the DSM or not. It also checks if
 * an error could be heald. At the end of the function the DSM-Function is called to set or heal
 * an error.
 *
 * The process is called in the 100ms-Task of OS.
 *
 ***************************************************************************************************
 */
void EpmCrS_Diag_100ms_Proc(void)
{
    bool stEpmCrSStartCond;
    bool stEpmCrSStopCond;
    #if (EPM_VAR_SY == 1)
    bool stEpmCrSFrzCond;
    bool stEpmCrSFrz2InitCond;
    bool stEpmCrSInit2StartCond;
    #endif
    #if (EPMCRS_DGIDIREVLN)
    uint8 idxDFC = 0;
    #endif

  if (EpmCrS_bCrSDiagflgClr)/* clear request for DFC_EpmCrS */
  {
    EpmCrS_DiagReset(); /* reset of internal states */

    #if (EPMCRS_DIAGDETAILEXTD_SC == 1)
    EpmCrS_RstCptrErr(TRUE); /* reset of environment data */
    #endif

    EpmCrS_bCrSDiagflgClr = FALSE; /* -> new clear request could be detected */

    /* start the respective crankshaft diagnosis */
    #if (CRSSENSTYP_SY == 1)
    EpmCrS_stDGIDiagStop = FALSE;
    #if (EPMCRS_DGIDIREVLN)
    for (idxDFC = 0; idxDFC < EPMCRS_NUMDIREVLNERR; idxDFC++)
    {
        EpmCrS_stDGIIndDiagStop[idxDFC] = FALSE;
    }
    #endif
    #endif
    EpmCrS_stErrSigDiagStop = FALSE;
    EpmCrS_stNoSigDiagStop = FALSE;
  }
  else /* diagnose won't be done if fcmclr-bit set */
  {
    #if (CRSSENSTYP_SY == 1)
    sint32 tmpSum;
    bool bDGIErr;
    #endif

    uint16 ctRevTmp;                    /* temporary revolution counter  */
    sint16 numDiffCaSEdges;             /* CaS edge counter w/o any CrS signal present */
    sint8 ctRev100ms;                   /* CrS rev per 100ms counter   */
    uint8 stSigMode;                    /* copy of EpmHCrS_stSigMode to be compared */
    uint8 stDiagNoSigMethod = EPMCRS_DIAG_NOSIGSTD;     /* NoSig detection method */
    EpmHCaS_stBufCtr_t stBufCtr;        /* pointer for CaS buffer access  */

    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
    uint8   stRxCan;
    Epm_HE_CanMsg_t   buffer;
    #endif

    /* get number of revolutions since last activation of process (or start of revcounter)
     if there is not at least one complete revolution, do not start the counter again */
    ctRevTmp = EpmCrS_ctRev;
    ctRev100ms = (sint8) EpmCrS_GetDiffRevCnt( &ctRevTmp );
    /* limit the rev counter difference because switch to TIMERMODE gets a jump as result */
    ctRev100ms = SrvB_RangeLimiter_S8(ctRev100ms, 0, (sint8)MAXDIFFREV);  /* limit to 0...30 */
    if( ctRev100ms > 0 )
    {
        EpmCrS_ctRev = ctRevTmp;
    }

    EpmCrS_ctRev100msLim_mp = ctRev100ms; /* write number of revs during 100ms to measurepoint    */

    #if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIDIREVLN))
    EpmCrS_EvlnDGIErrCnt(ctRev100ms);
    #endif


    /*--------------------------------------------------------------------------------------------*/
    /* handshake with EpmCrS_Diag_Proc_SyncIni                                                    */
    /*--------------------------------------------------------------------------------------------*/
    EpmCrS_Handshake();

    /*StateDiagDGI_____________________________________________________________*/
    #if (CRSSENSTYP_SY == 1)
    /*DGI_PulseWidth____________________________________________________*/
    bDGIErr = (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_MINPF_POS)) ||
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_MAXPR_POS))  ||
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_NOPFPR_POS));

    if(EpmCrS_bEnablePulseDGI && bDGIErr)
    {
        tmpSum = EpmCrS_ctPulseDGI + EpmCrS_numPulseDGIInc_C;
        EpmCrS_ctPulseDGI = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numPulseDGIMax_C);
        if (EpmCrS_ctPulseDGI >= EpmCrS_numPulseDGIMax_C)
        {
            EpmCrS_stDiagPulseDGI = EPMCRS_DIAG_SET;
        }
        else
        {
            if(EpmCrS_ctPulseDGI >= EpmCrS_numPulseDGIInc_C)
            {
                EpmCrS_stDiagPulseDGI = EPMCRS_DIAG_DEBSET;
            }
        }
    }
    else
    {
        tmpSum = EpmCrS_ctPulseDGI - ctRev100ms;
        EpmCrS_ctPulseDGI = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numPulseDGIMax_C);
        EpmCrS_stDiagPulseDGI = EPMCRS_DIAG_DEBHEAL;
    }
    if(EpmCrS_ctPulseDGI == 0)
    {
        EpmCrS_stDiagPulseDGI = EPMCRS_DIAG_HEAL;
    }


   /*DGI_RRNotPlaus_________________________________________________*/

    if(EpmCrS_bEnableRRDGI)
    {
        if(EpmCrS_ctRRNotPlaus >= EpmCrS_numRRNotPlausMax_C)
        {
            EpmCrS_stDiagRRDGI = EPMCRS_DIAG_SET;
        }
        else
        {
            if((EpmCrS_ctRRNotPlaus >= EpmCrS_numRRNotPlausInc_C)&& EpmCrS_bRRNPlErr)
            {
                EpmCrS_stDiagRRDGI = EPMCRS_DIAG_DEBSET;
            }
        }
    }

    if( (( (EpmCaS_nEng >= EpmCrS_nRRNotPlaus) && (EpmCrS_stSigMode == GAPFOUND)) && (!EpmCrS_bRRNPlErr))
         || (!EpmCrS_bEnableRRDGI))
    {
        if(EpmCrS_stDiagRRDGI != EPMCRS_DIAG_HEAL)
        {
            EpmCrS_stDiagRRDGI = EPMCRS_DIAG_DEBHEAL;
        }

        EpmCrS_ctRRNotPlaus -= (sint32)ctRev100ms;

        if( EpmCrS_ctRRNotPlaus <= 0 )
        {
            EpmCrS_ctRRNotPlaus = 0;
        }

        if( EpmCrS_ctRRNotPlaus == 0 )
        {
            EpmCrS_stDiagRRDGI = EPMCRS_DIAG_HEAL;
        }
    }

    EpmCrS_bRRNPlErr = FALSE;

    #endif

    /**********************************************************************************************************************************************/
    /* Activate Diag state machine for switching diagnosis between the various states based on transition conditions , visible in EpmCrS_stDiag   */
    /* conditions and transitions: */
    /**********************************************************************************************/
    stEpmCrSStartCond    = EpmCrS_calcStartCond();
    stEpmCrSStopCond     = EpmCrS_calcStopCond();
    #if (EPM_VAR_SY == 1)
    stEpmCrSFrzCond         = EpmCrS_calcFrzCond();
    stEpmCrSFrz2InitCond    = EpmCrS_calcFrz2InitCond();
    stEpmCrSInit2StartCond  = EpmCrS_calcInit2StartCond();
    #endif

    switch (EpmCrS_stDiag)
    {
        case EPMCRS_DIAG_OFF:
        {
            if(stEpmCrSStopCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_OFF;
            }
            else if(stEpmCrSStartCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_ON;
            }
            else
            {
                /* to avoid CChecker warning */
            }
            break;
        }
        case EPMCRS_DIAG_ON:
        {
            if(stEpmCrSStopCond)
            {
                 EpmCrS_stDiag = EPMCRS_DIAG_OFF;
            }
            #if (EPM_VAR_SY == 1)
            else if(stEpmCrSFrzCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_FRZ;
            }
            else
            {
                /* to avoid CChecker warning */
            }
            #endif
            break;
        }
        #if (EPM_VAR_SY == 1)
        case EPMCRS_DIAG_FRZ:
        {
            if(stEpmCrSFrz2InitCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_INIT;
            }
            else if(stEpmCrSStopCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_OFF;
            }
            else if(stEpmCrSStartCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_ON;
            }
            else
            {
                /* to avoid CChecker warning */
            }
            break;
        }
        case EPMCRS_DIAG_INIT:
        {
            if(stEpmCrSStopCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_OFF;
            }
            else if(stEpmCrSInit2StartCond)
            {
                EpmCrS_stDiag = EPMCRS_DIAG_ON;
            }
            else
            {
                /* to avoid CChecker warning */
            }
            break;
        }
        #endif
        default:
        {
            EpmCrS_stDiag = EPMCRS_DIAG_OFF;
            break;
        }
    }

    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
    /* Select the method for crankshaft signal loss detection for slave ECUs */
    if ((Epm_stMSid == CPU_SLAVE_ECU) && (Epm_swtSyncSlv_C == 1))
    {
        stDiagNoSigMethod   = EPMCRS_DIAG_NOSIGCAN;
    }
    #endif

    /**********************************************************************************************/
    /* Activate Diag state machine for switching between different states of diagnosis */
    /* actions during state: */
    /**********************************************************************************************/
    if (stDiagNoSigMethod == EPMCRS_DIAG_NOSIGSTD)
    {
        /******************************************************************************************/
        /* Standard method for crankshaft signal loss detection uses camshaft signal information  */
        /* for reference.                                                                         */
        /******************************************************************************************/


        switch (EpmCrS_stDiag)
        {
            case EPMCRS_DIAG_OFF:
            {
                #if (EPM_VAR_SY == 1)
                /* reset the timer count */
                tiHldDiagFrzDly        = MAXSINT32;
                EpmCrS_bHaltDiagONTran = FALSE;
                #endif
                /* reset NoSig diagnosis in case OFF: */
                EpmCrS_stDiagNoSig = EPMCRS_DIAG_PENDING;  /* reset state */
                if(EpmHCaS_PrepBuf((enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &stBufCtr))  /* reset CaS edge counter */
                {
                    EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr);
                }
                EpmCrS_ctCaSRev_mp = 0;
                /* reset ErrSig error in case OFF: */
                EpmCrS_ErrSigReset ();
                break;
            }
            case EPMCRS_DIAG_ON:
            {

                /*StateDiagErrSig__________________________________________________*/
                #if (CRS_DIAG_DETAIL_SY >= 2)
                /*CountGlitchErrors / 30/__________________________________________*/
                EpmCrS_CountGlitchErrors(ctRev100ms);
                #endif
                /*SetStateErrSig / 31/_____________________________________________*/
                EpmCrS_setStateErrSig(ctRev100ms);


                /*StateDiagNoSig / 32/_____________________________________________*/
                if( (EpmHCaS_PrepBuf((enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &stBufCtr)) &&  EpmCrS_bEnableCrSCaS)
                {
                    if(EpmCrS_stDiagErrSig == EPMCRS_DIAG_SET)
                    {
                        EpmCrS_stDiagNoSig = EPMCRS_DIAG_PENDING;
                        EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr);
                        EpmCrS_ctCaSRev_mp = 0;
                    }
                    else
                    {
                        /* if there is no crankshaft signal  */
                        /*DISBLNEWSYNC cannot be seen in EpmCrS_stSigMode, use EpmHCrS_stSigMode instead*/
                        stSigMode = EpmHCrS_stSigMode;
                        if( (stSigMode != WAITGAP) &&
                            (stSigMode != GAPFOUND) &&
                            (stSigMode != DISBLNEWSYNC)
                        #if (EPM_KEEPDGISYNC_SC == 1)
                            && (stSigMode != KEEPDGISYNC) && (stSigMode != VERIFYGAP)
                        #endif
                          )
                        {
                            /* do defect debouncing only, if diagnosis is in pending or heal state and    */
                            /* the plausibility of the camshaft was done */
                            if(   (EpmCrS_stDiagNoSig != EPMCRS_DIAG_SET)
                               && (SrvB_GetBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS) == 1) )
                            {
                                /* if there is not any plausibile camshaft signal errors, do debouncing */
                                if( (!SrvB_TstBitInMask(EpmCaS_stNEng, EPMCAS_STNENGERR_MSK)) )
                                {
                                    /* read current value of camshaft signal edge counter and subtract  */
                                    /* start value */
                                    /* MISRA RULE 37 VIOLATION: avoid overflow */
                                    numDiffCaSEdges = (EpmHCaS_GetCtEdge(&stBufCtr) - EpmCrS_ctCaSEdgeStart)
                                                       & EPMHCAS_EDGECNT_MAX;

                                    numDiffCaSEdges = numDiffCaSEdges / (sint16)(EpmCaS_numSegSerLst[EpmCaS_numPriCamShft] + 1);

                                    /* set the state of debouncing first after one camshaft revolution */
                                    if( numDiffCaSEdges >= 1 )
                                    {
                                        /* Set state to defect debounce */
                                        EpmCrS_stDiagNoSig = EPMCRS_DIAG_DEBSET;
                                    }

                                    /* if the number of camshaft edges is equal or greather than the      */
                                    /* debounce threshold, limit the debounce counter and request an DFC  */
                                    /* report to DSM */
                                    if( numDiffCaSEdges >= EpmCrS_numNoSigDef_C)
                                    {
                                        numDiffCaSEdges = EpmCrS_numNoSigDef_C;
                                        EpmCrS_stDiagNoSig = EPMCRS_DIAG_SET;
                                        if (EpmCrS_swtRstNoSig)
                                        {
                                            EpmCrS_stNoSigDiagStop = TRUE;
                                        }
                                    }
                                }
                                else
                                {
                                    /* in case of a wrong camshaft signal reset the debounce counter */
                                    EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr);
                                    numDiffCaSEdges = 0;
                                }
                                EpmCrS_ctCaSRev_mp = numDiffCaSEdges;
                            }
                        }
                        else
                        {
                            EpmCrS_stDiagNoSig = EPMCRS_DIAG_HEAL;
                            EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr);
                            EpmCrS_ctCaSRev_mp = 0;
                        }

                    }
                }
                break;
            }
            #if (EPM_VAR_SY == 1)
            case EPMCRS_DIAG_FRZ:
            {
                /* Freeze the counters */
                break;
            }
            case EPMCRS_DIAG_INIT:
            {
                /* reset the timer count */
                tiHldDiagFrzDly        = MAXSINT32;
                EpmCrS_bHaltDiagONTran = FALSE;
                /* reset NoSig diagnosis in case INIT: */
                EpmCrS_stDiagNoSig = EPMCRS_DIAG_PENDING;  /* reset state */
                if(EpmHCaS_PrepBuf((enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &stBufCtr))  /* reset CaS edge counter */
                {
                    EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr);
                }
                EpmCrS_ctCaSRev_mp = 0;
                /* reset ErrSig error in case INIT: */
                EpmCrS_ErrSigReset ();
                break;
            }
            #endif
            default:
            {
                break;
            }
        }
    }
    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
    else
    {
        /******************************************************************************************/
        /* CAN based method for crankshaft signal loss detection, only for SLAVE ECUs withoution  */
        /* connected camshaft signal.                                                             */
        /******************************************************************************************/
        switch (EpmCrS_stDiag)
        {
            case EPMCRS_DIAG_OFF:
            {
                #if (EPM_VAR_SY == 1)
                /* reset the timer count */
                tiHldDiagFrzDly        = MAXSINT32;
                EpmCrS_bHaltDiagONTran = FALSE;
                #endif
                /* reset NoSig diagnosis in case OFF: */
                EpmCrS_stDiagNoSig = EPMCRS_DIAG_PENDING;  /* reset state */
                EpmCrS_ctCaSRev_mp = 0;
                /* reset ErrSig error in case OFF: */
                EpmCrS_ErrSigReset ();
                break;
            }
            case EPMCRS_DIAG_ON:
            {

                /*StateDiagErrSig__________________________________________________*/
                #if (CRS_DIAG_DETAIL_SY >= 2)
                /*CountGlitchErrors / 30/__________________________________________*/
                EpmCrS_CountGlitchErrors(ctRev100ms);
                #endif
                /*SetStateErrSig / 31/_____________________________________________*/
                EpmCrS_setStateErrSig(ctRev100ms);

                /*StateStdDiagNoSig / 34/_____________________________________________*/
                if(EpmCrS_stDiagErrSig == EPMCRS_DIAG_SET)
                {
                    EpmCrS_stDiagNoSig      = EPMCRS_DIAG_PENDING;
                    EpmCrS_stDiagNoSigCan   = EPMCRS_DIAG_NOSIGCAN_RESET;
                    EpmCrS_ctCaSRev_mp = 0;
                }
                else
                {
                    /* if there is no crankshaft signal  */
                    /*DISBLNEWSYNC cannot be seen in EpmCrS_stSigMode, use EpmHCrS_stSigMode instead*/
                    stSigMode = EpmHCrS_stSigMode;
                    if( (stSigMode != WAITGAP) &&
                        (stSigMode != GAPFOUND) &&
                        (stSigMode != DISBLNEWSYNC)
                    #if (EPM_KEEPDGISYNC_SC == 1)
                        && (stSigMode != KEEPDGISYNC) && (stSigMode != VERIFYGAP)
                    #endif
                      )
                    {
                        /* do defect debouncing only, if diagnosis is in pending or heal state and    */
                        /* the plausibility of the camshaft was done */
                        if(EpmCrS_stDiagNoSig != EPMCRS_DIAG_SET)
                        {
                            /* receive sync information from the master */
                            /* MISRA RULE 45 VIOLATION: struct is transmitted as a byte array */
                            stRxCan  = Epm_RxUserMsg ((uint16) EPM_MS_Sync, (uint8 *) &buffer);

                            /* Return value of Can_ReceiveMsg indicates success by bit 0 */
                            if (SrvB_GetBit(stRxCan, 0))
                            {
                                // copy CAN frame data on a successful receiption
                                EpmCrS_ctRevCntExt  = buffer.ctRevCnt;
                                EpmSyn_phiIntExt    = buffer.phiInt;
                                Epm_stOpModeExt     = buffer.stOpMode;
                                EpmCrS_ctIncExt     = buffer.ctInc;

                                // Check if the master is synchronized
                                if ( (Epm_stOpModeExt == EPM_MODE_VERIFY)   ||
                                     (Epm_stOpModeExt == EPM_MODE_OK)       ||
                                     (Epm_stOpModeExt == EPM_MODE_BACKUP_CRS)
                                   )
                                {
                                    // Master is synchronized and sends sync data
                                    // Debounce the crankshaft signal loss failure
                                    numDiffCaSEdges = EpmCrS_DebNoSigCan ();
                  EpmCrS_ctCaSRev_mp = numDiffCaSEdges;
                                }
                                else
                                {
                                    // Master has no sync, reset debouncing
                                    EpmCrS_stDiagNoSigCan   = EPMCRS_DIAG_NOSIGCAN_RESET;
                                }
                            }

                        }
                    }
                    else
                    {
                        EpmCrS_stDiagNoSig = EPMCRS_DIAG_HEAL;
                        EpmCrS_ctCaSRev_mp = 0;
                    }

                }
                break;
            }
            #if (EPM_VAR_SY == 1)
            case EPMCRS_DIAG_FRZ:
            {
            /* Freeze the counters */
                break;
            }
            case EPMCRS_DIAG_INIT:
            {
                /* reset the timer count */
                tiHldDiagFrzDly        = MAXSINT32;
                EpmCrS_bHaltDiagONTran = FALSE;
                /* reset NoSig diagnosis in case INIT: */
                EpmCrS_stDiagNoSig = EPMCRS_DIAG_PENDING;  /* reset state */
                EpmCrS_ctCaSRev_mp = 0;
                /* reset ErrSig error in case INIT: */
                EpmCrS_ErrSigReset ();
                break;
            }
            #endif
            default:
            {
                break;
            }
        }
    }
    #endif

    /**********************************************************************************************/
    /* Sensor Polarity Check */
    /**********************************************************************************************/
    #if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
    EpmCrS_SPC();
    EpmCrS_DSMSPC();
    #endif
    /**********************************************************************************************/
    /*make DSM entries or healing */
    /**********************************************************************************************/
    EpmCrS_DSMNoSig();                   /* DFC_EpmCrSNoSig 40, 41  */
    #if (CRS_DIAG_DETAIL_SY >= 1)
    if( !EpmCrS_bSumErrSig)
    #endif
    {
        EpmCrS_DSMErrSig();              /* DFC_EpmCrSErrSIg  42 */
    }
    #if (CRS_DIAG_DETAIL_SY >= 1)
    EpmCrS_DSMIndividual();              /* DFC_EpmCrSxxx   43  */
    #endif
    #if (CRSSENSTYP_SY == 1)
    EpmCrS_DSMDGI();                     /* DFC_EpmCrSDGI  44 calc_DGI  */
    #if (CRS_DIAG_DETAIL_SY >= 1)
    EpmCrS_DSMIndividualDGI();           /* DFC_EpmCrSDGIxxx  44 calc_DGI */
    #endif
    #endif
  } /* whole part of diagnose */
    #if (EPMCRS_DIAGDETAILEXTD_SC == 1)
    EpmCrS_RstCptrErr(FALSE); /* reset of environment data */
    #endif
} /* 100ms */

/**
 ***************************************************************************************************
 * function to increment necessary error counters if an error bit is set
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_CountSignalErrors(void)
{
    sint32 ctErrTmp;
    /* check for any signal disturbance: */
    if(
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_SHORTPER_POS)) ||
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_TIMEOUT_POS))  ||
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_EDGETYPE_POS)) ||
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_NOGAP_POS))    ||
               (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_GAPCRIT2_POS))
       )
    {
        EpmCrS_bDisturbSyncIni = TRUE;
    }
    else
    {
        EpmCrS_bDisturbSyncIni = FALSE;
    }
    /* Check if low speed is enabled as an error and has ocurred: */
    if ((EpmCrS_bEnableLowSpd) && (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_LONGPER_POS)))
    {
        EpmCrS_bDisturbSyncIni = TRUE;
    }
    /* count singal errors if signal disturbance ocurred and was activated: */
    if (
        EpmCrS_bEnableDisturb &&
        (!(SrvB_GetBit(EpmCrS_stSigDiagSrc,EPMHCRS_FIRSTEDGETIMEOUT_POS)))&& EpmCrS_bDisturbSyncIni)
    {
        ctErrTmp = EpmCrS_ctErrSigSyncIni + EpmCrS_numErrSigIncDef_C;
        EpmCrS_ctErrSigSyncIni = (sint16)SrvB_RangeLimiter_S32(ctErrTmp, 0, EpmCrS_numErrSigMaxDef_C);
    }

    /* count individual signal errors */
    #if (CRS_DIAG_DETAIL_SY >= 1)
    if (EpmCrS_bEnableLowSpd && (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_LONGPER_POS)))
    {
        EpmCrS_incArray(LOWSPD);
    }
    if (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_SHORTPER_POS))
    {
        EpmCrS_incArray(HIGHSPD);
    }
    if (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_TIMEOUT_POS))
    {
        EpmCrS_incArray(DYNTIMEOUT);
    }
    if (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_NOGAP_POS))
    {
        EpmCrS_incArray(NOGAP);
    }
    if (SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_GAPCRIT2_POS))
    {
        EpmCrS_incArray(LOSTGAP);
    }
    #endif
}

#if (CRS_DIAG_DETAIL_SY >= 1)
/**
 ***************************************************************************************************
 * function to increment with saturation to the calibrated maximal value the detailed SyncIni error counter
 * in the counter array by the calibrated increment
 *
 * \param Pos index of the counter in the array
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_incArray (uint8 Pos)
{
    sint32 ctErrSigTmp;
    ctErrSigTmp = EpmCrS_ctIndErrSigSyncIni[Pos] + EpmCrS_numIndInc_CA[Pos];
    EpmCrS_ctIndErrSigSyncIni[Pos] = (uint16)SrvB_RangeLimiter_S32(ctErrSigTmp, 0, EpmCrS_numIndMax_CA[Pos]);
    EpmCrS_bErrSyncIni[Pos] = TRUE;
}
#endif

/**
 ***************************************************************************************************
 * function to do handshake between HCrS and diagnosis
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_Handshake(void)
{
    #if (CRS_DIAG_DETAIL_SY >= 1)
    sint32 tmpSum;
    #endif

    Epm_GetNoNestLock();
    EpmCrS_stSigDiagSrc = EpmHCrS_stSigErr;
    SrvB_ClrBit (EpmHCrS_stSigErr, (uint8)EPMHCRS_GLITCHFILT_POS);
    SrvB_ClrBit (EpmHCrS_stSigErr, (uint8)EPMHCRS_GLITCHPLAUS_POS);
    SrvB_ClrBitMask(EpmHCrS_stSigErr, DGISIGERRMSK);
    EpmCrS_ctErrSig = SrvB_Add_S32S32_S16(EpmCrS_ctErrSig, EpmCrS_ctErrSigSyncIni);
    EpmCrS_bDisturb = EpmCrS_bDisturbSyncIni;
    EpmCrS_bDisturbSyncIni = 0;
    EpmCrS_ctErrSig = SrvB_RangeLimiter_S16(EpmCrS_ctErrSig, 0, EpmCrS_numErrSigMaxDef_C);
    EpmCrS_ctErrSigSyncIni = 0;

    if (EpmCrS_ctRevWaitDiagSyncIni != 0)
    {
        EpmCrS_ctRevWaitDiag = EpmCrS_ctRevWaitDiagSyncIni;
        EpmCrS_ctRevWaitDiagSyncIni = 0;
    }
    #if (CRS_DIAG_DETAIL_SY >= 1)
    tmpSum = EpmCrS_ctIndErrSigSyncIni[LOWSPD] + EpmCrS_ctIndErrSig[LOWSPD];
    EpmCrS_ctIndErrSig[LOWSPD] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[LOWSPD]);
    EpmCrS_bErr[LOWSPD] = EpmCrS_bErrSyncIni[LOWSPD];

    tmpSum = EpmCrS_ctIndErrSigSyncIni[HIGHSPD] + EpmCrS_ctIndErrSig[HIGHSPD];
    EpmCrS_ctIndErrSig[HIGHSPD] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[HIGHSPD]);
    EpmCrS_bErr[HIGHSPD] = EpmCrS_bErrSyncIni[HIGHSPD];

    tmpSum = EpmCrS_ctIndErrSigSyncIni[DYNTIMEOUT] + EpmCrS_ctIndErrSig[DYNTIMEOUT];
    EpmCrS_ctIndErrSig[DYNTIMEOUT] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[DYNTIMEOUT]);
    EpmCrS_bErr[DYNTIMEOUT] = EpmCrS_bErrSyncIni[DYNTIMEOUT];

    tmpSum = EpmCrS_ctIndErrSigSyncIni[NOGAP] + EpmCrS_ctIndErrSig[NOGAP];
    EpmCrS_ctIndErrSig[NOGAP] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[NOGAP]);
    EpmCrS_bErr[NOGAP] = EpmCrS_bErrSyncIni[NOGAP];

    tmpSum = EpmCrS_ctIndErrSigSyncIni[LOSTGAP] + EpmCrS_ctIndErrSig[LOSTGAP];
    EpmCrS_ctIndErrSig[LOSTGAP] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[LOSTGAP]);
    EpmCrS_bErr[LOSTGAP] = EpmCrS_bErrSyncIni[LOSTGAP];

    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_ctIndErrSigSyncIni, 0, sizeof(EpmCrS_ctIndErrSigSyncIni));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_bErrSyncIni, 0, sizeof(EpmCrS_bErrSyncIni));
    #endif

    #if (CRSSENSTYP_SY == 1)
    EpmCrS_ctRRNotPlaus = SrvB_RangeLimiter_S32((EpmCrS_ctRRNotPlaus + EpmCrS_ctRRNotPlausSyncIni), 0, EpmCrS_numRRNotPlausMax_C);
    EpmCrS_ctRRNotPlausSyncIni = 0;
    EpmCrS_bRRNPlErr = EpmCrS_bRRNPlErrSyncIni;
    EpmCrS_bRRNPlErrSyncIni   = FALSE;
    #endif

    #if (EPM_VAR_SY == 11)
    Epm_dnEngHiResSyncIni = dnEngHiRes;
    dnEngHiRes = 0;
    #endif
    
    Epm_ReleaseNoNestLock();
}

/**
 ***************************************************************************************************
 * function set status of ErrSig and individual ErrSigs
 *
 * \param sint8 ctRev100ms number of CrS revolutions since last 100ms task
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_setStateErrSig(sint8 ctRev100ms)
{
    /* reset ErrSig error in case DIAG_INIT or DIAG_OFF or NoSig is set: */
    if ((EpmCrS_stDiag == EPMCRS_DIAG_OFF) || (EpmCrS_stDiagNoSig == EPMCRS_DIAG_SET)
    #if (EPM_VAR_SY == 1)
    ||(EpmCrS_stDiag == EPMCRS_DIAG_INIT)
    #endif
    )
    {
        EpmCrS_ErrSigReset();
    }
    else
    {
        /* gap is available and no signal disturbance: either HEAL or DEBHEAL state*/
        if((EpmCrS_stSigMode == GAPFOUND) && (!EpmCrS_bDisturb))
        {
            if (EpmCrS_numErrSigIncOK_C > 0 )    /* if alternative decrement is selected: */
            {
                EpmCrS_ctErrSig -= EpmCrS_numErrSigIncOK_C;  /* decrement via this value */
            }
            else
            {
                EpmCrS_ctErrSig -= (sint16)ctRev100ms; /* standard: decrement by CrS rev per 100ms*/
            }
            EpmCrS_ctErrSig = SrvB_RangeLimiter_S16(EpmCrS_ctErrSig, 0, EpmCrS_numErrSigMaxDef_C);
            EpmCrS_ctRevWaitDiag -= (sint16)ctRev100ms;
            if( EpmCrS_ctRevWaitDiag <= 0 )
            {
                EpmCrS_ctRevWaitDiag = 0;
            }

            if(EpmCrS_stDiagErrSig != EPMCRS_DIAG_HEAL)
            {
                EpmCrS_stDiagErrSig = EPMCRS_DIAG_DEBHEAL;
            }
            if( (EpmCrS_ctErrSig == 0) && (EpmCrS_ctRevWaitDiag == 0) )
            {
                EpmCrS_stDiagErrSig = EPMCRS_DIAG_HEAL;
            }
        }
        /* no gap or any signal disturbance: either DEBSET or SET state */
        else
        {
            if((EpmCrS_ctErrSig >= EpmCrS_numErrSigMaxDef_C)  /* debouncing is finished */
            #if (CRS_BACKUP_SY >0)
                ||((EpmBCr_swtEnable_C == 2) && EpmBCr_stTmrModeStarted)/*quickswitch to limp home*/
            #endif
            )
            {
                EpmCrS_stDiagErrSig = EPMCRS_DIAG_SET;
                if (EpmCrS_swtRstErrSig)
                {
                    EpmCrS_stErrSigDiagStop = TRUE;
                }
            }
            else if (EpmCrS_ctErrSig >= EpmCrS_numErrSigIncDef_C)  /* debouncing is in progress*/
            {
                EpmCrS_stDiagErrSig = EPMCRS_DIAG_DEBSET;
            }
            else
            {
            }
        }
        EpmCrS_bDisturb = FALSE;
        #if (CRS_DIAG_DETAIL_SY >= 1)
        EpmCrS_IndividualStates(ctRev100ms);
        #endif
    }
}

/**
 ***************************************************************************************************
 * function resets the status of ErrSig
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_ErrSigReset (void)
{
    EpmCrS_stDiagErrSig = EPMCRS_DIAG_PENDING;
    EpmCrS_ctErrSig = 0;
    EpmCrS_stSigDiagSrc = 0;
    EpmCrS_ctRevWaitDiag = EpmCrS_numErrSigMinOK_C;
    #if (CRS_DIAG_DETAIL_SY >= 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_stIndErrSig, 0, sizeof(EpmCrS_stIndErrSig));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_ctIndErrSig, 0, sizeof(EpmCrS_ctIndErrSig));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_bErr, 0, sizeof(EpmCrS_bErr));
    #if (CRS_DIAG_DETAIL_SY >= 2)
    EpmCrS_ctGlitch = EpmHCrS_ctGlitch;
    EpmCrS_ctGlitchLast = EpmCrS_ctGlitch;
    EpmCrS_ctGlitchRev_mp = 0;
    #endif
    #endif
}


/**
 ***************************************************************************************************
 * function counts glitch errors
 *
 * \param sint8 ctRev100ms number of CrS revolutions since last 100ms task
 ***************************************************************************************************
 */
#if (CRS_DIAG_DETAIL_SY >= 2)
LOCAL_INLINE void EpmCrS_CountGlitchErrors(sint8 ctRev100ms)
{
    sint32 tmpSum;
    uint32 ctGlitchDiff;
    uint32 ctGlitchRev;

    if(EpmCrS_bEnableGlitch)
    {
        EpmCrS_ctGlitch = EpmHCrS_ctGlitch;
        ctGlitchDiff = EpmCrS_ctGlitch - EpmCrS_ctGlitchLast;
        EpmCrS_ctGlitchDiff_mp = ctGlitchDiff;
        EpmCrS_ctGlitchLast = EpmCrS_ctGlitch;
        if((!(SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_GLITCHFILT_POS) ||
            SrvB_GetBit(EpmCrS_stSigDiagSrc, EPMHCRS_GLITCHPLAUS_POS)))
            && (ctGlitchDiff == 0))
        {
            EpmCrS_HealGlitch(ctRev100ms);
        }
        else
        {
            if(ctRev100ms == 0)
            {
                ctGlitchRev = ctGlitchDiff;
            }
            else
            {
                ctGlitchRev =(uint32) SrvB_Div32((sint32)ctGlitchDiff, ctRev100ms);
                if (ctGlitchRev == 0)
                {
                    ctGlitchRev = 1;
                }
            }
            tmpSum = (sint32) (EpmCrS_ctIndErrSig[GLITCH] + ctGlitchRev);
            EpmCrS_ctIndErrSig[GLITCH] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[GLITCH]);
            EpmCrS_ctGlitchRev_mp = ctGlitchRev;

            if(EpmCrS_ctIndErrSig[GLITCH] >= EpmCrS_numIndMax_CA[GLITCH])
            {
                EpmCrS_stIndErrSig[GLITCH] = EPMCRS_DIAG_SET;
            }
            else if(EpmCrS_ctIndErrSig[GLITCH] >= EpmCrS_numIndInc_CA[GLITCH])
            {
                EpmCrS_stIndErrSig[GLITCH] = EPMCRS_DIAG_DEBSET;
            }
            else
            {
            }
        }
    }

}
#endif

/**
 ***************************************************************************************************
 * function for healing glitch errors
 *
 * \param sint8 ctRev100ms number of CrS revolutions since last 100ms task
 ***************************************************************************************************
 */
#if (CRS_DIAG_DETAIL_SY >= 2)
LOCAL_INLINE void EpmCrS_HealGlitch(sint8 ctRev100ms)
{
    sint32 tmpSum;
    if (EpmCrS_stIndErrSig[GLITCH] != EPMCRS_DIAG_HEAL)
    {
        EpmCrS_stIndErrSig[GLITCH] = EPMCRS_DIAG_DEBHEAL;
    }
    tmpSum = EpmCrS_ctIndErrSig[GLITCH] - ctRev100ms;
    EpmCrS_ctIndErrSig[GLITCH] = (uint16)SrvB_RangeLimiter_S32(tmpSum, 0, EpmCrS_numIndMax_CA[GLITCH]);
    if(EpmCrS_ctIndErrSig[GLITCH] == 0)
    {
        EpmCrS_stIndErrSig[GLITCH] = EPMCRS_DIAG_HEAL;
    }
    EpmCrS_ctGlitchRev_mp = 0;
}
#endif

/**
 ***************************************************************************************************
 * function calculates stop condition for the diagnosis
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmCrS_calcStopCond(void)
{
    bool bRetVal;
__PRAGMA_USE__epm__50ms_1s__InitRAM__x8__START
    static bool stT15Old  = FALSE;
__PRAGMA_USE__epm__50ms_1s__InitRAM__x8__END
    bRetVal = (bool) (( (!T15_st) && (stT15Old) )
                ||
                (!DSM_GetDscPermission(FId_EpmCrSDiag))
                ||
                (
                    (Epm_nEng10ms <= EpmCrS_nDiagOff_C) &&
                    (VehV_v >= EpmCrS_VehV_v_Min_C) && (VehV_v <= EpmCrS_VehV_v_Max_C) &&
                    (DSM_GetDscPermission(FId_EpmCrSDiagVeh)) && (
                    #if (PTACTVN_SC==0)
                    (Strt_stStaActv == 0)
                    #elif (PTACTVN_SC==1)
                    (Strt_stStaActvTyp == 0)
                    #endif
                    && (EpmCrS_stDiagT50Reset_C == 1))
                )
                ||
                (
                    (Epm_nEng10ms <= EpmCrS_nDiagOff_C) &&
                    (
                        (CoEng_st == COENG_RUNNING) ||
                        (
                        #if (PTACTVN_SC==0)
                        (Strt_stStaActv == 0)
                        #elif (PTACTVN_SC==1)
                        (Strt_stStaActvTyp == 0)
                        #endif
                        && (EpmCrS_stDiagT50Reset_C == 1))
                    )
                )
                ||
                #if (EPM_VAR_SY != 11)
                (EpmCrS_dnEngFltSyncIni < EpmCrS_dnEngMax_C)
                #elif (EPM_VAR_SY == 11)
                ((Epm_dnEngHiRes < EpmCrS_dnEngHiResMax_C) || (Epm_dnEngHiResSyncIni < EpmCrS_dnEngHiResMax_C))
                #endif
                );
    stT15Old = T15_st;
    return (bRetVal);
}

/**
 ***************************************************************************************************
 * function calculates start condition for the diagnosis
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmCrS_calcStartCond(void)
{
    bool bRetVal;

    bRetVal = (bool)  ((T15_st)
                &&
                DSM_GetDscPermission(FId_EpmCrSDiag)
                &&
                (
                    (Epm_nEng10ms > EpmCrS_nDiagOn_C) ||
                    (!((VehV_v >= EpmCrS_VehV_v_Min_C) && (VehV_v <= EpmCrS_VehV_v_Max_C)) &&
                    (DSM_GetDscPermission(FId_EpmCrSDiagVeh))) ||
                    (
                    #if (PTACTVN_SC==0)
                    ( Strt_stStaActv > 0 )
                    #elif (PTACTVN_SC==1)
                    ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
                    #endif
                    && (EpmCrS_stDiagT50Reset_C == 1))
                )
                &&
                (
                    ((Epm_nEng10ms > EpmCrS_nDiagOn_C) && (Epm_stOpMode == EPM_MODE_OK))
                    ||
                    ((CoEng_st == COENG_READY) && (Epm_nEng10ms == 0) && (EpmCrS_stDiagT50Reset_C == 0))
                    ||
                    (
                    #if (PTACTVN_SC==0)
                    ( Strt_stStaActv > 0 )
                    #elif (PTACTVN_SC==1)
                    ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
                    #endif
                    && (EpmCrS_stDiagT50Reset_C == 1))
                )
                #if (EPM_VAR_SY == 1)
                && !(EpmCrS_bHaltDiagONTran)
                #endif
                );

    return (bRetVal);
}
#if (EPM_VAR_SY == 1)
/**
 ***************************************************************************************************
 * function calculates freeze condition for the diagnosis
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmCrS_calcFrzCond(void)
{
    bool   bRetVal;
    bool   bdnEngHiRes;
    sint32 tiHldDiagFrzTran;

    /* Convert the delay time from ms to us*/
    tiHldDiagFrzTran = SrvB_Mul32((sint32)EpmCrS_tiHldDiagFrzTran_C,1000);
    bdnEngHiRes = (bool) (Epm_dnEngHiRes < EpmCrS_dnEngHiResMax_C);
    /* MISRA RULE 42 VIOLATION: comma operator can't be avoided with the use of library macro */
    EpmCrS_bHaltDiagONTran = (bool)SrvX_TrnOffDly(bdnEngHiRes,&tiHldDiagFrzDly,tiHldDiagFrzTran,DT);
    bRetVal = (bool) (
                      (!DSM_GetDscPermission(FId_EpmCrSDiagFrz))
                      ||
                      (
                        ((Epm_nEng10ms <= EpmCrS_nDiagFrz_C) && ((CoEng_st == COENG_RUNNING) ||
                        (
                         #if (PTACTVN_SC==0)
                         (Strt_stStaActv == 0)
                         #elif (PTACTVN_SC==1)
                         (Strt_stStaActvTyp == 0)
                         #endif
                        && (EpmCrS_stDiagT50Reset_C == 1))))
                      )
                      ||
                      (
                        ((VehV_v >= EpmCrS_VehV_v_Min_C) && (VehV_v <= EpmCrS_VehV_v_Max_C)) &&
                        (DSM_GetDscPermission(FId_EpmCrSDiagVeh)) && (Epm_nEng10ms <= EpmCrS_nDiagFrz_C)
                         && (
                         #if (PTACTVN_SC==0)
                         (Strt_stStaActv == 0)
                         #elif (PTACTVN_SC==1)
                         (Strt_stStaActvTyp == 0)
                         #endif
                         && (EpmCrS_stDiagT50Reset_C == 1))
                      )
                      ||
                      (EpmCrS_bHaltDiagONTran)
                     );
    return (bRetVal);
}

/**
 ***************************************************************************************************
 * function calculates freeze to init condition for the diagnosis
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmCrS_calcFrz2InitCond(void)
{
    bool bRetVal;
__PRAGMA_USE__epm__50ms_1s__InitRAM__x8__START
    static bool stStrtActvOld  = FALSE;
__PRAGMA_USE__epm__50ms_1s__InitRAM__x8__END
    bRetVal = (bool) (
            #if (PTACTVN_SC==0)
            (Strt_stStaActv)
            #elif (PTACTVN_SC==1)
            (Strt_stStaActvTyp)
            #endif
            && (!stStrtActvOld) );
    return (bRetVal);
}
/**
 ***************************************************************************************************
 * function calculates init 2 start condition for the diagnosis
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmCrS_calcInit2StartCond(void)
{
    return (TRUE);
}
#endif
/**
 ***************************************************************************************************
 * function does DSM entry for NoSig error
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_DSMNoSig(void)
{
    /*--------------------------------------------------------------------------------------------*/
    /* fault path handling of error "no crankshaft signal"  DFC_EpmCrSNoSig  / 40..41/            */
    /*--------------------------------------------------------------------------------------------*/
    if( EpmCrS_stDiagNoSig == EPMCRS_DIAG_SET )
    {
        /* write no-signal-error to DSM*/
        DSM_RepCheck(   DFC_EpmCrSNoSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }

    /* reset DFC_,  if its requeseted by the debouncing or the error DFC_EpmCrsNoSig has been set */
    if( (EpmCrS_stDiagNoSig == EPMCRS_DIAG_HEAL) || (EpmCrS_stDiagErrSig == EPMCRS_DIAG_SET) )
    {
        /* write no-signal-error to DSM */
        DSM_RepCheck(   DFC_EpmCrSNoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
}

/**
 ***************************************************************************************************
 * function does DSM entry for ErrSig error
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_DSMErrSig(void)
{
    DSM_SFCType stDFCEpmCrSErrSig;
    /*--------------------------------------------------------------------------------------------*/
    /* fault path handling of error "wrong crankshaft signal"  DFC_EpmCrSErrSig  / 42/            */
    /*--------------------------------------------------------------------------------------------*/
    if( EpmCrS_stDiagErrSig == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSErrSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }


    /* get the current state of the DFC_EpmCrSErrSig from DSM */
    stDFCEpmCrSErrSig = DSM_GetCheckStatus( DFC_EpmCrSErrSig );

    /* reset the error, if its requeseted by the debouincing, or the error has not been tested in */
    /* this cylce and the crankshaft signal is OK or the error DFC_EpmCrsNoSig has been set */
    if(   (EpmCrS_stDiagErrSig == EPMCRS_DIAG_HEAL)
       || (    (DSM_GetSFCZyf(stDFCEpmCrSErrSig) == DSM_TST_NOT_READY)
            && (EpmCrS_stSigMode == GAPFOUND))
       || ( EpmCrS_stDiagNoSig == EPMCRS_DIAG_SET ) )
    {
        DSM_RepCheck(   DFC_EpmCrSErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
}

#if (CRS_DIAG_DETAIL_SY >= 1)
/**
 ***************************************************************************************************
 * function does DSM entries for individual errors
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_DSMIndividual(void)
{
    if( EpmCrS_stIndErrSig[LOWSPD] == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSLowSpd,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stIndErrSig[LOWSPD] == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSLowSpd,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }

    if( EpmCrS_stIndErrSig[HIGHSPD] == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSHiSpd,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stIndErrSig[HIGHSPD] == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSHiSpd,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }

    #if (CRS_DIAG_DETAIL_SY >=2)
        if( EpmCrS_stIndErrSig[GLITCH] == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSGlitch,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stIndErrSig[GLITCH] == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSGlitch,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
    #endif

    if( EpmCrS_stIndErrSig[DYNTIMEOUT] == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSLowDyn,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stIndErrSig[DYNTIMEOUT] == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSLowDyn,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }

    if( EpmCrS_stIndErrSig[NOGAP] == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSNoGap,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stIndErrSig[NOGAP] == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSNoGap,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }

    if( EpmCrS_stIndErrSig[LOSTGAP] == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSLostGap,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stIndErrSig[LOSTGAP] == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSLostGap,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }

    if (!EpmCrS_stErrSigDiagStop)
    {
        if(EpmCrS_bSumErrSig)
        {
            if (EpmCrS_stDiagErrSig != EPMCRS_DIAG_SET)
            {
                bool  swtErrSigDiagSet = ((EpmCrS_stIndErrSig[LOWSPD]     == EPMCRS_DIAG_SET) ||
                                          (EpmCrS_stIndErrSig[HIGHSPD]    == EPMCRS_DIAG_SET) ||
                                      #if (CRS_DIAG_DETAIL_SY >=2)
                                          (EpmCrS_stIndErrSig[GLITCH]     == EPMCRS_DIAG_SET) ||
                                      #endif
                                          (EpmCrS_stIndErrSig[DYNTIMEOUT] == EPMCRS_DIAG_SET) ||
                                          (EpmCrS_stIndErrSig[NOGAP]      == EPMCRS_DIAG_SET) ||
                                          (EpmCrS_stIndErrSig[LOSTGAP]    == EPMCRS_DIAG_SET));
                #if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIDIREVLN))
                uint8 idxDFC = 0;
                do
                {
                    swtErrSigDiagSet = swtErrSigDiagSet ||
                                           ((EpmCrS_swtDGI2ErrSig[idxDFC] == TRUE) &&
                                            (EpmCrS_stDiagDGIInd [idxDFC] == EPMCRS_DIAG_SET));
                    idxDFC++;
                } while (!swtErrSigDiagSet && (idxDFC < EPMCRS_NUMDIREVLNERR));
                #endif
                if (swtErrSigDiagSet)
                {
                    uint stFault;
                    DSM_RepCheck(   DFC_EpmCrSErrSig,
                                    DSM_FAULT_PERCENT_100,
                                    DSM_TST_READY,
                                    DSM_DEBOUNCE_PERCENT_100,
                                    0                           );
                    stFault = DSM_GetSFCErr(DSM_GetCheckStatus(DFC_EpmCrSErrSig));
                    if (stFault == DSM_FAULT_PERCENT_100)
                    {
                        EpmCrS_stDiagErrSig = EPMCRS_DIAG_SET;
                        if (EpmCrS_swtRstErrSig)
                        {
                            EpmCrS_stErrSigDiagStop = TRUE;
                        }
                    }
                }
            }
            if (EpmCrS_stDiagErrSig != EPMCRS_DIAG_HEAL)
            {
                bool  swtErrSigDiagRst = (((EpmCrS_bEnableLowSpd           == FALSE) ||
                                           (EpmCrS_stIndErrSig[LOWSPD]     == EPMCRS_DIAG_HEAL)) &&
                                           (EpmCrS_stIndErrSig[HIGHSPD]    == EPMCRS_DIAG_HEAL)  &&
                                        #if (CRS_DIAG_DETAIL_SY >=2)
                                          ((EpmCrS_bEnableGlitch           == FALSE) ||
                                           (EpmCrS_stIndErrSig[GLITCH]     == EPMCRS_DIAG_HEAL)) &&
                                        #endif
                                           (EpmCrS_stIndErrSig[DYNTIMEOUT] == EPMCRS_DIAG_HEAL)  &&
                                           (EpmCrS_stIndErrSig[NOGAP]      == EPMCRS_DIAG_HEAL)  &&
                                           (EpmCrS_stIndErrSig[LOSTGAP]    == EPMCRS_DIAG_HEAL));
                #if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIDIREVLN))
                uint8 idxDFC = 0;
                do
                {
                    swtErrSigDiagRst = swtErrSigDiagRst &&
                                           ((EpmCrS_bEnaDGIInd[idxDFC]    == FALSE) ||
                                            (EpmCrS_swtDGI2ErrSig[idxDFC] == FALSE) ||
                                            (EpmCrS_stDiagDGIInd [idxDFC] == EPMCRS_DIAG_HEAL));
                    idxDFC++;
                } while (swtErrSigDiagRst && (idxDFC < EPMCRS_NUMDIREVLNERR));
                #endif
                if (swtErrSigDiagRst)
                {
                    uint stFault;
                    uint stTest;
                    DSM_SFCType stCheck;
                    DSM_RepCheck(   DFC_EpmCrSErrSig,
                                    DSM_FAULT_PERCENT_00,
                                    DSM_TST_READY,
                                    DSM_DEBOUNCE_PERCENT_00,
                                    0                           );
                    stCheck = DSM_GetCheckStatus(DFC_EpmCrSErrSig);
                    stFault = DSM_GetSFCErr(stCheck);
                    stTest  = DSM_GetSFCTst(stCheck);
                    if ((stFault == DSM_FAULT_PERCENT_00) && (stTest == DSM_TST_READY))
                    {
                        EpmCrS_stDiagErrSig = EPMCRS_DIAG_HEAL;
                    }
                }
            }
            EpmCrS_ctErrSig = 0;
        }
    }
}
#endif

#if (CRSSENSTYP_SY == 1)
/**
 ***************************************************************************************************
 * function does DSM entry for DGI error
 *
 * \param void
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmCrS_DSMDGI(void)
{
    if (!EpmCrS_stDGIDiagStop)
    {
        if (EpmCrS_stDiagDGI != EPMCRS_DIAG_SET)
        {
            #if (EPMRRS_SY == EPMRRS_RDEALE)
            bool  swtDGIDiagSet = (EpmCrS_stDiagPosDGI  == EPMCRS_DIAG_SET);
            #else
            bool  swtDGIDiagSet = FALSE;
            #endif
            #if (EPMCRS_DGIDIREVLN)
            uint8 idxDFC = 0;
            do
            {
                swtDGIDiagSet = swtDGIDiagSet || (EpmCrS_stDiagDGIInd[idxDFC] == EPMCRS_DIAG_SET);
                idxDFC++;
            } while (!swtDGIDiagSet && (idxDFC < EPMCRS_NUMDIREVLNERR));
            #endif
            swtDGIDiagSet = swtDGIDiagSet || (EpmCrS_stDiagPulseDGI  == EPMCRS_DIAG_SET) ||
                                             (EpmCrS_stDiagRRDGI     == EPMCRS_DIAG_SET);
            if (swtDGIDiagSet)
            {
                uint stFault;
                DSM_RepCheck(   DFC_EpmCrSDGI,
                                DSM_FAULT_PERCENT_100,
                                DSM_TST_READY,
                                DSM_DEBOUNCE_PERCENT_100,
                                0                           );
                stFault = DSM_GetSFCErr(DSM_GetCheckStatus(DFC_EpmCrSDGI));
                if (stFault == DSM_FAULT_PERCENT_100)
                {
                    EpmCrS_stDiagDGI = EPMCRS_DIAG_SET;
                    if (EpmCrS_swtRstDGI)
                    {
                        EpmCrS_stDGIDiagStop = TRUE;
                    }
                }
            }
        }
        if (EpmCrS_stDiagDGI != EPMCRS_DIAG_HEAL)
        {
            #if (EPMRRS_SY == EPMRRS_RDEALE)
            bool swtDGIDiagRst = ((EpmCrS_bEnablePosDGI == FALSE) ||
                                  (EpmCrS_stDiagPosDGI  == EPMCRS_DIAG_HEAL));
            #else
            bool swtDGIDiagRst = TRUE;
            #endif
            #if (EPMCRS_DGIDIREVLN)
            uint8 idxDFC = 0;
            do
            {
                swtDGIDiagRst = swtDGIDiagRst && ((EpmCrS_bEnaDGIInd  [idxDFC] == FALSE) ||
                                                  (EpmCrS_stDiagDGIInd[idxDFC] == EPMCRS_DIAG_HEAL));
                idxDFC++;
            } while (swtDGIDiagRst && (idxDFC < EPMCRS_NUMDIREVLNERR));
            #endif
            swtDGIDiagRst = swtDGIDiagRst && ((EpmCrS_bEnablePulseDGI == FALSE) ||
                                              (EpmCrS_stDiagPulseDGI  == EPMCRS_DIAG_HEAL)) &&
                                             ((EpmCrS_bEnableRRDGI    == FALSE) ||
                                              (EpmCrS_stDiagRRDGI     == EPMCRS_DIAG_HEAL));
            if (swtDGIDiagRst)
            {
                uint stFault;
                uint stTest;
                DSM_SFCType stCheck;
                DSM_RepCheck(   DFC_EpmCrSDGI,
                                DSM_FAULT_PERCENT_00,
                                DSM_TST_READY,
                                DSM_DEBOUNCE_PERCENT_00,
                                0                           );
                stCheck = DSM_GetCheckStatus(DFC_EpmCrSDGI);
                stFault = DSM_GetSFCErr(stCheck);
                stTest  = DSM_GetSFCTst(stCheck);
                if ((stFault == DSM_FAULT_PERCENT_00) && (stTest == DSM_TST_READY))
                {
                    EpmCrS_stDiagDGI = EPMCRS_DIAG_HEAL;
                }
            }
        }
    }
}
#endif

#if ((CRSSENSTYP_SY == 1) && (CRS_DIAG_DETAIL_SY >= 1))
/**
 ***************************************************************************************************
 * function does DSM entries for individual DGI errors
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_DSMIndividualDGI(void)
{
    if( (EpmCrS_stDiagPulseDGI == EPMCRS_DIAG_SET ) )
    {
        DSM_RepCheck(   DFC_EpmCrSDGIPulse,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( (EpmCrS_stDiagPulseDGI == EPMCRS_DIAG_HEAL ))
    {
        DSM_RepCheck(   DFC_EpmCrSDGIPulse,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
    #if (EPMRRS_SY == EPMRRS_RDEALE)
    if(
        (EpmCrS_stDiagPosDGI   == EPMCRS_DIAG_SET) )
    {
        DSM_RepCheck(   DFC_EpmCrSDGIPos,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if(
        (EpmCrS_stDiagPosDGI   == EPMCRS_DIAG_HEAL) )
    {
        DSM_RepCheck(   DFC_EpmCrSDGIPos,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
    #endif
    if(
        (EpmCrS_stDiagRRDGI    == EPMCRS_DIAG_SET))
    {
        DSM_RepCheck(   DFC_EpmCrSDGIRRNotPlaus,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if(
        (EpmCrS_stDiagRRDGI    == EPMCRS_DIAG_HEAL))
    {
        DSM_RepCheck(   DFC_EpmCrSDGIRRNotPlaus,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
}
#endif


#if (CRS_DIAG_DETAIL_SY >= 1)
/**
 ***************************************************************************************************
 * function calculates states of individual errors
 *
 * \param sint8 ctRev100ms number of CrS revolutions since last 100ms task
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_IndividualStates(sint8 ctRev100ms)
{
    sint32 tmpsum;
    uint8 ctLoop;

    for (ctLoop = 0; ctLoop < MAXLOOP; ctLoop++)
    {
        if (ctLoop != GLITCH)
        {
            if((EpmCrS_stSigMode == GAPFOUND) && (!EpmCrS_bErr[ctLoop]))
            {/*do healing of individual errors */
                tmpsum = EpmCrS_ctIndErrSig[ctLoop] - ctRev100ms;
                EpmCrS_ctIndErrSig[ctLoop] = (uint16)SrvB_RangeLimiter_S32(tmpsum, 0, EpmCrS_numIndMax_CA[ctLoop]);
                if (EpmCrS_stIndErrSig[ctLoop] != EPMCRS_DIAG_HEAL)
                {
                    EpmCrS_stIndErrSig[ctLoop] = EPMCRS_DIAG_DEBHEAL;
                }
                if((EpmCrS_ctIndErrSig[ctLoop] == 0) && (EpmCrS_ctRevWaitDiag == 0))
                {
                    EpmCrS_stIndErrSig[ctLoop] = EPMCRS_DIAG_HEAL;
                }
            }
            else
            {
                if(EpmCrS_ctIndErrSig[ctLoop] >= EpmCrS_numIndMax_CA[ctLoop])
                {
                    EpmCrS_stIndErrSig[ctLoop] = EPMCRS_DIAG_SET;
                }
                else if(EpmCrS_ctIndErrSig[ctLoop] >= EpmCrS_numIndInc_CA[ctLoop])
                {
                    EpmCrS_stIndErrSig[ctLoop] = EPMCRS_DIAG_DEBSET;
                }
                else
                {
                }
            }
        }
        EpmCrS_bErr[ctLoop] = FALSE;
    }
}
#endif

#if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
/**
 ***************************************************************************************************
 * debouncing of fault "crankshaft signal loss" for slave ECUs without camshaft signal
 *
 ***************************************************************************************************
 */
LOCAL_INLINE sint16     EpmCrS_DebNoSigCan(void)
{
    uint16 numDiffCaSEdges = 0;

    if (EpmCrS_stDiagNoSigCan == EPMCRS_DIAG_NOSIGCAN_RESET)
    {
        /* First CAN message, initialize debouncing */
        EpmCrS_ctRevCntStrt     = EpmCrS_ctRevCntExt;
        EpmCrS_stDiagNoSigCan   = EPMCRS_DIAG_NOSIGCAN_DEB;
    }
    else
    {
        /* Next CAN message, debounce failure */
        /* calculate the difference of the masters revolution counter and the initial value */
        numDiffCaSEdges = EpmCrS_SubtrRevCnt (EpmCrS_ctRevCntExt, EpmCrS_ctRevCntStrt);

        /* calculate the number of camshaft revolutions */
        numDiffCaSEdges = SrvB_DivU16((sint32)numDiffCaSEdges, (sint32)EPM_NUMCRSREVWCY);

        /* If at least 1 camshaft revolution is passed in the master ECU, start debouncing */
        if (numDiffCaSEdges >= 1)
        {
            EpmCrS_stDiagNoSig  = EPMCRS_DIAG_DEBSET;
        }

        /* If the fault limit of camshaft revolutions have passed set the fault */
        if (numDiffCaSEdges >= EpmCrS_numNoSigDef_C)
        {
            EpmCrS_stDiagNoSig  = EPMCRS_DIAG_SET;
        }
    }

    return ((sint16)numDiffCaSEdges);
}
#endif

#if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function initializes the SPC functionality
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_SPCInit(void)
{
    EpmCrS_ctDiagSPC = 0;
    EpmCrS_tiWaitSPC = 0;
    EpmCrS_stDiagSPC = EPMCRS_DIAG_PENDING;
    EpmCrS_stSPC = SPC_DIAG_OFF;
}
#endif

#if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function does DSM entry for polarity error
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_DSMSPC(void)
{
    /*--------------------------------------------------------------------------------------------*/
    /* fault path handling of error "Sensor Polarity Check"  DFC_EpmCrSSPC  / /            */
    /*--------------------------------------------------------------------------------------------*/
    if( EpmCrS_stDiagSPC == EPMCRS_DIAG_SET )
    {
        DSM_RepCheck(   DFC_EpmCrSSPC,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if( EpmCrS_stDiagSPC == EPMCRS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCrSSPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
}
#endif

#if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function calculates the enable condition for sensor polarity check
 *
 ***************************************************************************************************
 */
bool EpmCrS_SPCEnableCond(void)
{
    bool retval = FALSE;

    if ((DSM_GetDscPermission(FId_EpmCrSDiag))                               &&   // CrS fault conditions
        ((Epm_nEng10ms > EpmCrS_nMinSPC_C) && (Epm_nEng10ms < EpmCrS_nMaxSPC_C))     &&   // nEng condition
        ((EngDa_tEng > EpmCrS_tMinSPC_C) && (EngDa_tEng < EpmCrS_tMaxSPC_C)))     // tEng condition
    {
        retval = TRUE;
    }

    return (retval);
}
#endif


#if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function does sensor polarity check
 *
 ***************************************************************************************************
 */
void EpmCrS_SPC(void)
{
    EpmHSPC_Check_Status_t   stSPC = EPMHSPC_CHECK_STATUS_IDLE_E;

    switch (EpmCrS_stSPC)
    {
        case SPC_DIAG_OFF:
        {
            if (EpmCrS_SPCEnableCond())
            {
                EpmHSPC_Check_Start(EPMHSPC_CRS);
                EpmCrS_stSPC = SPC_DIAG_RUNNING;
            }
        }
        break;

        case SPC_DIAG_RUNNING:
        {
            if (EpmCrS_SPCEnableCond())
            {
                stSPC = EpmHSPC_Check_GetStatus(EPMHSPC_CRS);

                switch (stSPC)
                {
                    case EPMHSPC_CHECK_STATUS_RUNNING_E:
                    break;

                    case EPMHSPC_CHECK_STATUS_POLARITY_OK_E:
                    {
                        if (EpmCrS_ctDiagSPC < EpmCrS_numHealSPC_C)
                        {
                            EpmCrS_ctDiagSPC = 0;
                            EpmCrS_stDiagSPC = EPMCRS_DIAG_HEAL;
                        }
                        else
                        {
                            EpmCrS_ctDiagSPC -= EpmCrS_numHealSPC_C;
                            EpmCrS_stDiagSPC = EPMCRS_DIAG_DEBHEAL;
                        }

                        EpmCrS_stSPC = SPC_DIAG_WAIT;
                    }
                    break;

                    case EPMHSPC_CHECK_STATUS_POLARITY_INVERTED_E:
                    {
                        if (EpmCrS_ctDiagSPC < EpmCrS_numMaxSPC_C)
                        {
                            EpmCrS_ctDiagSPC += EpmCrS_numSetSPC_C;

                            if (EpmCrS_ctDiagSPC >= EpmCrS_numMaxSPC_C)
                            {
                                EpmCrS_ctDiagSPC = EpmCrS_numMaxSPC_C;
                                EpmCrS_stDiagSPC = EPMCRS_DIAG_SET;
                            }
                            else
                            {
                                EpmCrS_stDiagSPC = EPMCRS_DIAG_DEBSET;
                            }
                        }
                        EpmCrS_stSPC = SPC_DIAG_WAIT;
                    }
                    break;

                    case EPMHSPC_CHECK_STATUS_IDLE_E:
                    case EPMHSPC_CHECK_STATUS_ABORTED_E:
                    default:
                    {
                        EpmCrS_SPCInit();
                    }
                    break;
                }
            }
            else
            {
                // Environmental conditions have changed, abort diagnosis
                EpmHSPC_Check_Abort(EPMHSPC_CRS);
                EpmCrS_stSPC = SPC_DIAG_WAIT;
            }
        }
        break;

        case SPC_DIAG_WAIT:
        {
            if (EpmCrS_tiWaitSPC < EpmCrS_tiWaitSPC_C)
            {
                EpmCrS_tiWaitSPC++;
            }
            else
            {
                EpmCrS_tiWaitSPC = 0;
                EpmCrS_stSPC = SPC_DIAG_OFF;
            }
        }
        break;

        default:
        {
            EpmCrS_SPCInit();
        }
        break;
    }

    EpmCrS_retValSPC_mp = stSPC;
}
#endif



#if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
LOCAL_INLINE uint8 Epm_RxUserMsg(uint16 msgHandle, uint8 *buffer)
{
    uint32 msgId;
    uint8 msgDlc;

    return (Can_ReceiveMsg (msgHandle,
                            &msgId,
                            &msgDlc,
                            buffer));
}
#endif

LOCAL_INLINE void EpmCrS_DiagReset (void)
{
    EpmHCaS_stBufCtr_t stBufCtr;

    /* initialize diagnosis state messages*/
    EpmCrS_stDiagNoSig        = EPMCRS_DIAG_PENDING;     /*pre state of NoSig error*/
    EpmCrS_stDiagErrSig       = EPMCRS_DIAG_PENDING;     /*pre state of ErrSig error*/

    EpmCrS_ctErrSig        = 0;                     /*debounce counter for DFC_EpmErrSig*/
    EpmCrS_ctErrSigSyncIni = 0;
    if(EpmHCaS_PrepBuf((enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &stBufCtr))
    {
        EpmCrS_ctCaSEdgeStart = EpmHCaS_GetCtEdge(&stBufCtr); /*debounce counter for DFC_EpmNoSig*/
    }
    EpmCrS_stSigDiagSrc       = 0;                       /*enviroment variable for error reason*/
    EpmCrS_StrtRevCnt( &EpmCrS_ctRev );            /*revolution counter for DFC_EpmErrSig debouncing*/

    /* initialize debounce counters */
    EpmCrS_ctRevWaitDiag  = EpmCrS_numErrSigMinOK_C; /*min healing counter for DFC_EpmErrSig*/
    EpmCrS_ctRevWaitDiagSyncIni = EpmCrS_numErrSigMinOK_C;
    #if ((EPMRRS_SY == EPMRRS_RDEALE) && (CRSSENSTYP_SY  == 1))
    EpmCrS_stDiagPosDGI       = EPMCRS_DIAG_PENDING;     /*pre state of DGI error*/
    EpmCrS_ctPosDGI = 0;
    #endif
    #if (CRSSENSTYP_SY == 1)
    /*reset DGI Pulse error  */
    EpmCrS_stDiagPulseDGI     = EPMCRS_DIAG_PENDING;
    EpmCrS_ctPulseDGI         = 0;
    /*reset DGI non plaus reverse pulse error  */
    EpmCrS_stDiagRRDGI        = EPMCRS_DIAG_PENDING;
    EpmCrS_stDiagDGI          = EPMCRS_DIAG_PENDING;
    EpmCrS_ctRRNotPlaus       = 0;
    EpmCrS_ctRRNotPlausSyncIni= 0;
    EpmCrS_bRRNPlErrSyncIni   = FALSE;
    EpmCrS_bRRNPlErr          = FALSE;
    EpmCrS_nRRNotPlaus        = EpmCrS_nMaxDGIPlaus_C;
    EpmCrS_ctSumRRNotPlaus    = 0;
    #endif
    #if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIDIREVLN))
    {
        uint8  idxDFC;
        for (idxDFC = 0; idxDFC < EPMCRS_NUMDIREVLNERR; idxDFC++)
        {
            EpmCrS_stDiagDGIInd[idxDFC] = EPMCRS_DIAG_PENDING;
            EpmCrS_stChgDGIInd [idxDFC] = DGIDFC_UNCHG;
            EpmCrS_ctErrDGIInd [idxDFC] = 0;
        }
    }
    #endif

    #if (CRS_DIAG_DETAIL_SY >= 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_stIndErrSig, 0, sizeof(EpmCrS_stIndErrSig));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_ctIndErrSigSyncIni, 0, sizeof(EpmCrS_ctIndErrSigSyncIni));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(EpmCrS_ctIndErrSig, 0, sizeof(EpmCrS_ctIndErrSig));
    #endif

    #if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
    EpmCrS_SPCInit();
    #endif
}

#if (EPMCRS_DIAGDETAILEXTD_SC == 1)
/**
 ***************************************************************************************************
 * function for capturing fault path
 *
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_DiagCptrErr_SyncIni(void)
{
    uint16 ctIncEngPos;

    #if (CRSSENSTYP_SY != 1)
        sint16 ctIncEngDiff;
    #endif

    #if (CRSSENSTYP_SY == 1)
        ctIncEngPos = EpmHCrS_ctIncEngPos;
    #else
        ctIncEngDiff = SrvB_Sub_U32U32_S16((uint32)EpmCrS_ctInc, (uint32)(EpmSrv_CnvAg2Inc(EpmSyn_phiOffs)));
        if (ctIncEngDiff < 0)
        {
            ctIncEngPos = (uint16)(ctIncEngDiff + (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY));
        }
        else
        {
            ctIncEngPos = (uint16)ctIncEngDiff;
        }
    #endif

    if((EpmSeq_numIntPrev == S_1)              ||
        (EpmSeq_numIntPrev == S_1_FIRST)        ||
        (EpmSeq_numIntPrev == S_1_FIRST_START)  ||
        (EpmSeq_numIntPrev == S_0)              ||
        (EpmSeq_numIntPrev == S_0_FIRST)        ||
        (EpmSeq_numIntPrev == S_0_FIRST_START))
    {
        ctIncEngPos = SrvB_Mod_U32U32_U16(ctIncEngPos, EPMHCRS_NUMINC);
    }
    else
    {
        /* Initialise the tooth position to unknown */
        ctIncEngPos = 0xFFFF;
    }

    if((EpmCrS_stDiag == EPMCRS_DIAG_ON) && (EpmCrS_stSigFirstErr == 0))
    {
        EpmCrS_ctEngPosFirstErr = ctIncEngPos;
        EpmCrS_stSigFirstErr = EpmCrS_stSigDiagSrc;
        EpmCrS_nEngFirstErr = Epm_nEng10ms;
    }

    if ((EpmCrS_stDiagErrSig != EPMCRS_DIAG_SET)     &&
        (EpmCrS_stDiagErrSig != EPMCRS_DIAG_PENDING) &&
        (EpmCrS_stDiagNoSig  != EPMCRS_DIAG_PENDING) &&
        (EpmCrS_stDiagNoSig  != EPMCRS_DIAG_SET)     &&
        (EpmCrS_stSigFirstErr != 0))
    {
        EpmCrS_ctEngPosLstErr = ctIncEngPos;
        EpmCrS_stSigLstErr = EpmCrS_stSigDiagSrc;
        EpmCrS_nEngLstErr = Epm_nEng10ms;
    }
}
#endif

#if(EPMCRS_DIAGDETAILEXTD_SC == 1)
/**
 ***************************************************************************************************
 * function for reset of Environment data
 *
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCrS_RstCptrErr (bool bDSMClr)
{
static uint8 EpmCrS_stDiagOld;
  if ( bDSMClr ||
        (((EpmCrS_stDiagErrSig == EPMCRS_DIAG_HEAL) &&
        (EpmCrS_stDiagNoSig == EPMCRS_DIAG_HEAL)) ||
        ((EpmCrS_stDiag == EPMCRS_DIAG_ON) &&
        ((EpmCrS_stDiagOld == EPMCRS_DIAG_OFF)
        #if (EPM_VAR_SY == 1)
        || (EpmCrS_stDiagOld == EPMCRS_DIAG_INIT)
        #endif
         ))))
  {
        EpmCrS_ctEngPosFirstErr = 0xFFFF;
        EpmCrS_stSigFirstErr = 0;
        EpmCrS_nEngFirstErr = 0;
        EpmCrS_ctEngPosLstErr = 0xFFFF;
        EpmCrS_stSigLstErr = 0;
        EpmCrS_nEngLstErr = 0;
  }
    EpmCrS_stDiagOld = EpmCrS_stDiag;
}
#endif
