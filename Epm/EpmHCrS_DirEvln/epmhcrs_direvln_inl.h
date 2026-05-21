/*<RBHead>
 ***************************************************************************************************
 *                                                                                                 *
 *                      ROBERT BOSCH GMBH                                                          *
 *                          STUTTGART                                                              *
 *                                                                                                 *
 *          Alle Rechte vorbehalten - All rights reserved                                          *
 *                                                                                                 *
 ***************************************************************************************************
 </RBHead>*/

#ifndef  _EPMHCRS_DIREVLN_INL_H
#define  _EPMHCRS_DIREVLN_INL_H                                              /* module identifier */


 /* Include Headerfiles                                                                           */
 /* ===================                                                                           */

#include "common.h"


/*
 ***************************************************************************************************
 * Check of system constants
 ***************************************************************************************************
 */

#ifndef EPM_DGIDYNCHG_SC
    #error >>>> 'EPM_DGIDYNCHG_SC' not defined!
#endif
#ifndef EPM_DGIDIRFRCD_SC
    #error >>>> 'EPM_DGIDIRFRCD_SC' not defined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define EPMHCRS_DIRNOTFRCD          0
#define EPMHCRS_FWD_MSK             0x0F
#define EPMHCRS_RVS_MSK             0xF0
#define EPMHCRS_DIRFRCDSTRT         1
#define EPMHCRS_LIS_MSK             8
// temporary defines for error handler
#define EPMERR_NUMPOSAMB            0
#define EPMERR_NUMDIRCHG            1

#define EDGE_INIT                   0
#define EDGE_THIRD                  2


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#if (EPMHCRS_DGIDIREVLN)

static  EpmHCrS_DirEvlnErrCnt_t  EpmHCrS_DirEvlnErrCntTmp;  // Plaus. error counters (temp.)

#endif

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


 /* Inline Functions                                                                              */
 /* ====================================                                                          */


LOCAL_INLINE bool EpmHCrS_DirEvlnDGI (EpmSeq_EveId_t*  EventId);
LOCAL_INLINE void EpmHCrS_DirEvlnDG(void);


LOCAL_INLINE uint8 EpmHCrS_DGIPlsEvln(uint32 tiActv2PasEdge, uint8* stDirEvln, bool* stDirChg);
#if (EPMHCRS_DGIDIREVLN)
LOCAL_INLINE bool  EpmHCrS_stIncPos(uint8 stMsk, bool swtRotDir);
LOCAL_INLINE void  EpmHCrS_IncErrCnt(uint8 idxErr, bool swtRotDir);
#endif
#if (EPM_DGIDIRFRCD_SC)
LOCAL_INLINE uint8 EpmHCrS_DirFrcd(uint8 stRotDir, uint8* stDirFrcd);
#endif
#if (EPM_DGIDYNCHG_SC)
LOCAL_INLINE uint8 EpmHCrS_DynDirPlaus(const bool* stDirChg, uint8 stRotDir,
                                                             EpmSeq_EveId_t*  EventId);
#endif

LOCAL_INLINE uint8 EpmHCrS_DirTreat(uint8  stRotDir,  uint8 stDirEvln, uint8 stDirFrcd,
                                    bool* swtPlsAcpt, bool* stDirChg, EpmSeq_EveId_t*  EventId);
LOCAL_INLINE void  EpmHCrS_DirEvlnErr(uint32 numErrDirEvln, EpmSeq_EveId_t*  EventId);



/*
****************************************************************************************************
* EpmHCrS_DirEvlnDGI
*
* This function is evaluating the rotation direction from increment duration/DGI pulse duration
* and check this information for plausibility
*
* \return       EpmHCrS_stRotDir:  rotation direction information
* \return       EpmHCrS_stDirEvln: rotation direction evaluation state
* \return                          control switch for accepting/ignoring DGI pulse
****************************************************************************************************
*/

LOCAL_INLINE bool EpmHCrS_DirEvlnDGI (EpmSeq_EveId_t*  EventId)
{
    uint8  stRotDir;                         // rotation direction information
    uint8  stDirFrcd  = 0;                   // status: rotation direction forced
    uint8  stDirEvln  = EPMHCRS_PLAUS_OK;    // rotation direction evaluation state
    bool   swtPlsAcpt = TRUE;                // control switch for accepting/ignoring DGI pulse
    bool   stDirChg;
    // evaluation of DGI pulse duration
    stRotDir  = EpmHCrS_DGIPlsEvln(EpmHCrS_tiActv2PasEdge, &stDirEvln, &stDirChg);

    #if (EPM_DGIDIRFRCD_SC)
    {
        // check direction force condition
        stDirEvln |= EpmHCrS_DirFrcd(stRotDir, &stDirFrcd);
    }
    #endif
    #if (EPM_DGIDYNCHG_SC)
    {
        // check dynamical plausibilisation (stDirChg : change of uncorr. rotation direction
        stDirEvln |= EpmHCrS_DynDirPlaus(&stDirChg, stRotDir, EventId);
    }
    #endif
    // adaptation of rotation direction according to plausibility state
    EpmHCrS_stRotDir    = EpmHCrS_DirTreat(stRotDir,    stDirEvln, stDirFrcd,
                                           &swtPlsAcpt, &stDirChg, EventId);
    // rotation direction before correction
    EpmHCrS_stRotDirRaw = stRotDir;
    // direction evaluation state
    EpmHCrS_stDirEvln = stDirEvln;
    // rotation direction change
    EpmHCrS_stDirChg = stDirChg;
    return (swtPlsAcpt);
}



/*
****************************************************************************************************
* EpmHCrS_DirEvlnDG
* This process is returning forward direction for DG signal
****************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_DirEvlnDG (void)
{
    // set rotation direction always to forward
    EpmHCrS_stRotDir    = EPMHCRS_ROT_FWD;
    EpmHCrS_stRotDirRaw = EPMHCRS_ROT_FWD;
    // set direction evaluation state always to OK
    EpmHCrS_stDirEvln = EPMHCRS_PLAUS_OK;
}


/*
****************************************************************************************************
* EpmHCrS_DGIPlsEvln:   This function provides the engine rotation information
*
*
* \param                tiActv2PasEdge: time duration between active and passive edge
* \return               stDirEvln:      rotation direction evaluation state
* \return               stRotDir:       rotation direction information
****************************************************************************************************
*/


LOCAL_INLINE uint8 EpmHCrS_DGIPlsEvln(uint32 tiActv2PasEdge, uint8* stDirEvln, bool* stDirChg)
{
    uint8 stRotDir;
    // Check direction
    if (Efx_IntervalClosed_u32_u8(EpmHCrS_TiDGIPlsLim.tiMinPF, tiActv2PasEdge,
                                                               EpmHCrS_TiDGIPlsLim.tiMaxPF))
    {
        // forward pulse
        stRotDir   = EPMHCRS_ROT_FWD;
        *stDirChg  = (bool)(EpmHCrS_stRotDirRaw == EPMHCRS_ROT_RVS);
    }
    else if (Efx_IntervalClosed_u32_u8(EpmHCrS_TiDGIPlsLim.tiMinPR, tiActv2PasEdge,
                                                                    EpmHCrS_TiDGIPlsLim.tiMaxPR))
    {
        // reverse pulse
        stRotDir  = EPMHCRS_ROT_RVS;
        *stDirChg = (bool)(EpmHCrS_stRotDirRaw == EPMHCRS_ROT_FWD);
    }
    else
    {   // undefined pulse
        stRotDir  = EPMHCRS_ROT_AMB;
        *stDirChg = FALSE;

        // classification of pulse duration
        if (tiActv2PasEdge < EpmHCrS_TiDGIPlsLim.tiMinPF)
        {
            // duration lower than minimum in case of forward rotation
            *stDirEvln = EPMHCRS_PLAUS_MINPF;
        }
        else if (tiActv2PasEdge > EpmHCrS_TiDGIPlsLim.tiMaxPR)
        {
            // duration higher than maximum in case of reverse rotation
            *stDirEvln = EPMHCRS_PLAUS_MAXPR;
        }
        else
        {
            // duration higher than maximum forward pulse and lower than minimum reverse pulse
            *stDirEvln = EPMHCRS_PLAUS_NOPFPR;
        }
        #if (EPM_DGIPLSRNG_SC)
        // increase plausibility error counter
        (EpmHCrS_DirEvlnErrCntTmp.ctErr[EPMHCRS_PLSRNG])++;
        #else
        PARAM_UNUSED(stDirEvln);
        #endif
    }
    return (stRotDir);
}


#if (EPMHCRS_DGIDIREVLN)

/*
****************************************************************************************************
* EpmHCrS_stIncPos:     This function extracts position dependent boolean information from mask.
*                       Position information is coded relative to gap.
*                       Boolean state is TRUE if
*                       Bit 5:  refers to all increments without the two increments before and after
*                               gap and the gap increment
*                       Bit 4:  refers to increment last but one before gap
*                       Bit 3:  refers to increment last before gap
*                       Bit 2:  refers to gap increment
*                       Bit 1:  refers to increment first after gap
*                       Bit 0:  refers to increment second after gap
*                       ("before" and "after" gap depends on the rotation direction before actual
*                       DGI pulse)
*                       The actual position is extracted from EpmHCrS_ctGapRef.
*                       Example:
*                       Bit 4 is correlated to EpmHCrS_ctGapRef == -6 at forward rotation
*                       Bit 4 is correlated to EpmHCrS_ctGapRef ==  0 at reverse rotation
*                       Bit 6:  output value if position unknown
*
* \param                stMsk       :  mask with position dependent boolean information
* \param                swtRotDir   :  actual rotation direction
*                                      TRUE  - forward rotation
*                                      FALSE - reverse rotation
* \return               bit value of mask at referred position
****************************************************************************************************
*/

LOCAL_INLINE bool EpmHCrS_stIncPos(uint8 stMsk, bool swtRotDir)
{
    uint8  numRefPos;
    if (EpmHCrS_ctGapRef != EPMHCRS_POS_UNDEF)
    {
        if ((EpmHCrS_ctGapRef >= EPMHCRS_THREEBEFGAP) && (EpmHCrS_ctGapRef <= EPMHCRS_TWOAFTGAP))
        {
            numRefPos = (uint8)((swtRotDir) ? ( EpmHCrS_ctGapRef - EPMHCRS_THREEBEFGAP) :
                                              (-EpmHCrS_ctGapRef));
        }
        else
        {
            numRefPos = EPMHCRS_NORMALTOOTH_POS;
        }
    }
    else
    {
        numRefPos = EPMHCRS_DEFAULT_POS;
    }
    return((bool)(((1<<numRefPos) & stMsk) != 0));
}


/*
****************************************************************************************************
* EpmHCrS_IncErrCnt:    This function increases the error counter (type index referenced by idxErr)
*                       dependend on actual position (bit according to EpmHCrS_ctGapRef set in
*                       mask EpmHCrS_stErrCntMsk[idxErr]).
*
*
* \param                tiActv2PasEdge: time duration between active and passive edge
* \return               stDirEvln:      rotation direction evaluation state
* \return               stRotDir:       rotation direction information
****************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_IncErrCnt(uint8 idxErr, bool swtRotDir)
{
    // check actual position
    if (EpmHCrS_stIncPos(EpmHCrS_stErrCntMsk[idxErr], swtRotDir))
    {
        // increase error counter to error number idxErr
        (EpmHCrS_DirEvlnErrCntTmp.ctErr[idxErr])++;
    }
}


#endif


#if (EPM_DGIDIRFRCD_SC)

/*
****************************************************************************************************
* EpmHCrS_DirFrcd:      This function checks, if direction force condition is occurred (visible at
*                       EpmHCrS_stDirFrcd). If the forced rotation direction is unequal to the
*                       actual direction and the direction force is enabled for the actual increment
*                       (calibrated at EpmHCrS_stDirFrcdMsk_C) the bit EPMHCRS_PLAUS_DIRFRC is
*                       set at direction evaluation state (stDirEvln) and returned.
*                       The decision if DGI pulse is ignored or the direction is corrected is done
*                       at function EpmHCrS_DirTreat.
*
* \param                swtRotDir   :  rotation direction
*                                      TRUE  - Forward rotation
*                                      FALSE - Reverse rotation
* \return               bit value of mask at referred position
****************************************************************************************************
*/


LOCAL_INLINE uint8 EpmHCrS_DirFrcd(uint8 stRotDir, uint8* stDirFrcd)
{
    uint8  stDirEvln = EPMHCRS_PLAUS_OK;
    // no further checks necessary if EpmHCrS_stDirFrcd == 0
    if (EpmHCrS_stDirFrcd != EPMHCRS_DIRNOTFRCD)
    {
        if (((EpmHCrS_stDirFrcd & EPMHCRS_FWD_MSK) != 0) && (stRotDir == EPMHCRS_ROT_RVS))
        {
            stDirEvln   = EPMHCRS_PLAUS_DIRFRC;
            *stDirFrcd  = EPMHCRS_FWD_MSK;
            // increase plausibility error counter
            EpmHCrS_IncErrCnt(EPMHCRS_DIRFRC, FALSE);
        }
        else
        {
            if (((EpmHCrS_stDirFrcd & EPMHCRS_RVS_MSK) != 0) && (stRotDir == EPMHCRS_ROT_FWD))
            {
                stDirEvln   = EPMHCRS_PLAUS_DIRFRC;
                *stDirFrcd  = EPMHCRS_RVS_MSK;
                // increase plausibility error counter
                EpmHCrS_IncErrCnt(EPMHCRS_DIRFRC, TRUE);
            }
        }
    }
    return (stDirEvln);
}

#endif



#if (EPM_DGIDYNCHG_SC)

/*
****************************************************************************************************
* EpmHCrS_DynDirPlaus:   This function checks the plausibility of rotation direction of DGI pulse.
*                        The decision if in case of implausible direction DGI pulse is ignored or
*                        the direction is corrected is done at function EpmHCrS_DirTreat.
*
*
* \param                stDirChg:       status: rotation direction changed
* \param                stRotDir:       rotation direction information
* \return               stDirEvln:      rotation direction evaluation state
****************************************************************************************************
*/


LOCAL_INLINE uint8 EpmHCrS_DynDirPlaus(const bool* stDirChg, uint8 stRotDir,
                                                             EpmSeq_EveId_t*  EventId)
{
    uint8  stDirEvln   = EPMHCRS_PLAUS_OK;     // return value: rot. dir. evaluation state

    // calculate release of dynamical direction plausibilisation
    if (!EpmHCrS_swtEnaDirPlaus)
    {
        if (EpmHCrS_ctEdgeRls == EDGE_THIRD) // at third edge after disabling
        {
            // enable dynamical direction plausibility check
            EpmHCrS_swtEnaDirPlaus = TRUE;
            // reset edge counter for debouncing after next timeout
            EpmHCrS_ctEdgeRls = EDGE_INIT;
        }
        else
        {
            // increase edge counter
            EpmHCrS_ctEdgeRls++;
        }
        EpmHCrS_swtDirChgOld2 = TRUE;   // initialisation value prevents 1th order plausibilisation
    }
    // if rotaton direction change occurred and dynamical direction plausibility check enabled
    if (*stDirChg && EpmHCrS_swtEnaDirPlaus)
    {
        sint32 tiLst1         = (sint32)EpmHCrS_tiLst1;    // duration of last increment
        sint32 tiPlausMin     = EpmHCrS_tiPlausMinLo_C;
        sint16 idxRd          = EpmHCrS_GetRdIdx();
        bool   stDirChgPlaus0 = EPMHCRS_PLAUS_OK;     // BitVal0: 0th order plausibisation failed
        bool   stDirChgPlaus1 = EPMHCRS_PLAUS_OK;     // BitVal1: 1th order plausibilisation failed
        bool   stDirChgPlaus2 = EPMHCRS_PLAUS_OK;     // BitVal2: 2 direction changes in series
        bool   swtRotDirFwd   = (bool)(stRotDir == EPMHCRS_ROT_FWD);
        bool   swtRngOrd1     = FALSE;                // Usage of 1th order plausibilisation
                                                      // (only if CrS position known)
        if (EpmHCrS_ctGapRef != EPMHCRS_POS_UNDEF)
        {
            bool swtGapRng;            // state: last increment (equal to tiLst1) is gap
            bool swtRngPart1;
            bool swtRngPart2;
            if (swtRotDirFwd)
            {   // EpmHCrS_ctGapRef actualized at reverse rotation (-1 compared to forward)
                // 1st order plausibilisation not possible around gap
                swtRngPart1 = (bool)(EpmHCrS_ctGapRef < EPMHCRS_THREEBEFGAP);
                swtRngPart2 = (bool)(EpmHCrS_ctGapRef > EPMHCRS_ONEBEFGAP);
                // state: last increment (equal to tiLst1) is gap
                swtGapRng  = (bool)(EpmHCrS_ctGapRef == EPMHCRS_TWOBEFGAP);
            }
            else
            {   // EpmHCrS_ctGapRef actualized at forward rotation
                swtRngPart1 = (bool)(EpmHCrS_ctGapRef < EPMHCRS_ONEBEFGAP);
                swtRngPart2 = (bool)(EpmHCrS_ctGapRef > EPMHCRS_TWOAFTGAP);
                // state: last increment (equal to tiLst1) is gap
                swtGapRng  = (bool)(EpmHCrS_ctGapRef == EPMHCRS_ONEAFTGAP);
            }
            swtRngOrd1 = swtRngPart1 || swtRngPart2;
            // 0st order plausibilisation not based on increment before gap
            if (EpmHCrS_ctGapRef != EPMHCRS_ONEBEFGAP)
            {
                tiPlausMin = EpmHCrS_tiPlausMinHi_C;
            }
            // 0st order plausibilisation based on gap duration
            if (swtGapRng)
            {
                tiLst1 = tiLst1/EpmHCrS_numIncGap_Var;
            }
        }
        if (!EpmHCrS_swtDirChgOld)
        {
            // 0th order plausibilisation:
            if (tiLst1 > tiPlausMin)
            {
                // 1th order plausibilisation:
                if (swtRngOrd1 && !EpmHCrS_swtDirChgOld2)
                {
                    // only executed if:
                    //   - actually not around gap (swtRngOrd1),
                    //   - 0th order plausibilisation not failed and
                    //   - at least two increments with same direction (!EpmHCrS_swtDirChgOld2)
                    sint32 tiLst2   = 0;   // duration of increment before last
                    sint16 rPlaus;
                    (void)EpmHCrS_GetBufIncPer(1, &tiLst2, EPMHCRS_LIS_MSK, idxRd);
                    rPlaus   = Mfx_MulDiv_s32s32s32_s16(tiLst2, FACT_RES_REV, tiLst1);
                    if (rPlaus > EpmHCrS_rPlausMin_C)
                    {   // store reason of failed plausibilisation
                        stDirChgPlaus1 = EPMHCRS_PLAUS_ORD1;
                        // increase plausibility error counter
                        EpmHCrS_IncErrCnt(EPMHCRS_DIRDYN, swtRotDirFwd);
                    }
                }
            }
            else
            {   // store reason of failed plausibilisation
                stDirChgPlaus0 = EPMHCRS_PLAUS_ORD0;
                // increase plausibility error counter
                EpmHCrS_IncErrCnt(EPMHCRS_DIRDYN, swtRotDirFwd);
            }
        }
        else
        {
            // direction change only plausible, if no direction change at increment before
            stDirChgPlaus2 = EPMHCRS_PLAUS_DIRCHG;
            // increase plausibility error counter
            EpmHCrS_IncErrCnt(EPMHCRS_DIRCHG, swtRotDirFwd);
            if ((!EpmHCrS_swtDirCorr) && EpmHCrS_swtRstDGIDirChg_C)
            {
                EpmHCrS_DirEvlnErr(EPMERR_NUMDIRCHG, EventId);
            }
        }
        // update rotation direction evaluation state
        stDirEvln = stDirChgPlaus0 | stDirChgPlaus1 | stDirChgPlaus2;
    }
    // update history information
    EpmHCrS_swtDirChgOld2 = EpmHCrS_swtDirChgOld;
    EpmHCrS_swtDirChgOld  = *stDirChg;
    EpmHCrS_tiLst1        = EpmHCrS_tiActv2ActvEdge;

    return (stDirEvln);
}

#endif


/*
****************************************************************************************************
* EpmHCrS_DirTreat:     This function adapts the rotation direction on base of evaluation state
*                       evaluates the reliability of the result and triggers a new synchronisation
*                       if necessary
*
* \param                stRotDir:       rotation direction information
* \param                stDirEvln:      rotation direction evaluation state
* \param                stDirFrcd:      status: rotation direction forced
* \param                swtPlsAcpt:      control switch for accepting/ignoring DGI pulse
* \return                               corrected rotation direction information
****************************************************************************************************
*/

LOCAL_INLINE uint8 EpmHCrS_DirTreat(uint8  stRotDir,   uint8  stDirEvln,  uint8  stDirFrcd,
                                    bool*  swtPlsAcpt, bool*  stDirChg, EpmSeq_EveId_t*  EventId)
{
    #if (EPMHCRS_DGIDIRCORRN)
    if (EpmHCrS_swtDirCorr)
    {
        *stDirChg = (bool)((*stDirChg) != (EpmHCrS_stRotDirRaw != EPMHCRS_ROT_AMB));
        EpmHCrS_swtDirCorr = FALSE;
    }
    #endif
    // calculation only necessary if direction error occurred
    if (stDirEvln != EPMHCRS_PLAUS_OK)
    {
        #if (EPMHCRS_DGIDIRCORRN)
        {
            // standard correction measure is direction change
            uint8 stPlausMsk = EpmHCrS_stDirChgMsk;
            if (stRotDir != EPMHCRS_ROT_AMB)
            {
                bool  swtRotDirFwd = (bool)(stRotDir == EPMHCRS_ROT_FWD);
                // check direction correction activation for actual tooth position
                if (EpmHCrS_stIncPos(EpmHCrS_stDirCorrnActvMsk_C, swtRotDirFwd))
                {
                    // check correction strategy destined for actual tooth position
                    if (EpmHCrS_stIncPos(EpmHCrS_stDirCorrnStgyMsk_C, swtRotDirFwd))
                    {
                        // strategy is to ignore the DGI pulse
                        stPlausMsk  = EpmHCrS_stPlsIgnMsk;
                        *swtPlsAcpt = FALSE;
                    }
                }
                else
                {
                    // direction correction not activated for actual tooth position
                    stPlausMsk = EPMHCRS_PLAUS_OK;
                }
            }
            // check if any direction error occurred and
            // correction strategy enabled for this error
            if ((stDirEvln & stPlausMsk) != EPMHCRS_PLAUS_OK)
            {
                // in case of forced forward rotation
                if (stDirFrcd == EPMHCRS_FWD_MSK)
                {
                    // change rotation direction to forward
                    stRotDir   = (uint8)EPMHCRS_ROT_FWD;
                    // update state: direction changed
                    *stDirChg = (bool)(EpmHCrS_stRotDir == EPMHCRS_ROT_RVS);
                }
                // in case of forced reverse rotation
                else if (stDirFrcd == EPMHCRS_RVS_MSK)
                {
                    // change rotation direction to reverse
                    stRotDir   = (uint8)EPMHCRS_ROT_RVS;
                    // update state: direction changed
                    *stDirChg = (bool)(EpmHCrS_stRotDir == EPMHCRS_ROT_FWD);
                }
                else
                {
                    // in case of pulse range error or dynamical plausibility error
                    // change rotation direction to old value
                    stRotDir = (uint8)((EpmHCrS_stRotDir == EPMHCRS_ROT_RVS) ?
                                        EPMHCRS_ROT_RVS  :  EPMHCRS_ROT_FWD);
                    // update state: direction changed
                    *stDirChg = FALSE;
                }
                // indicate correction
                EpmHCrS_swtDirCorr = TRUE;
            }
            else
            {
                *swtPlsAcpt = TRUE;
            }
        }
        #else
        PARAM_UNUSED(stDirFrcd);
        PARAM_UNUSED(stDirChg);
        PARAM_UNUSED(swtPlsAcpt);
        #endif
        // if after correction rotation direction is still ambiguous
        if (stRotDir == EPMHCRS_ROT_AMB)
        {
            // call function for handling direction evaluation error
            EpmHCrS_DirEvlnErr(EPMERR_NUMPOSAMB, EventId);
        }
        #if (EPMHCRS_DGIDIREVLN)
        // increase overall plausibility error counter
        (EpmHCrS_DirEvlnErrCntTmp.ctErrSum)++;
        // copy to interface struct
        Epm_GetNoNestLock();
        EpmHCrS_DirEvlnErrCnt = EpmHCrS_DirEvlnErrCntTmp;
        Epm_ReleaseNoNestLock();
        #endif
    }
    return (stRotDir);
}

/*
****************************************************************************************************
* EpmHCrS_DirEvlnErr:   This function reports a non resolvable plausibility error of direction
*                       evaluation and resets driver state machine
*
* \param                numErrDirEvln:  error number for error handler
* \return               none
****************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_DirEvlnErr(uint32 numErrDirEvln, EpmSeq_EveId_t*  EventId)
{
    // call error handler
    (void)EpmErr_TraceErrRprt(EPMHCRS_DIREVLN_ID,
                         EPMERR_RPRT_E,
                         (uint8)numErrDirEvln,
                         NULL);
    // reset CrS driver with new setup of interrupt system
    EpmHCrS_RstDrvSigErr(EPMHCRS_POSDEV_POS, TRUE);
    // set event ID to CrS signal error
    *EventId = CRS_SIGERR;
}


#endif  // _EPMHCRS_DIREVLN_INL_H
