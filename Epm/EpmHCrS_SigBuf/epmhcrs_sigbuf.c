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
#include "epmhcrs_sigbuf_inf.h"




// Modes:

// EpmHCrS_GetBufSeg            ( IPO_MSK | TAA_MSK | 0       | 0       )
// EpmHCrS_GetBufSegHi          ( IPO_MSK | TAA_MSK | 0       | 0       )
// EpmHCrS_GetBufSegFBC         ( IPO_MSK | 0       | 0       | 0       )
// EpmHCrS_GetBufSegRaw         ( 0       | 0       | 0       | 0       )
// EpmHCrS_GetBufSegOBD         ( 0       | 0       | 0       | 0       )
// EpmHCrS_GetBufPerRaw         ( 0       | 0       | 0       | 0       )
// EpmHCrS_GetBufPerTAA         ( 0       | TAA_MSK | 0       | 0       )
// EpmHCrS_GetBufNumPer         ( 0       | 0       | 0       | LIS_MSK )
// EpmHCrS_GetBufNumPerRaw      ( 0       | 0       | GAP_MSK | LIS_MSK )
// EpmHCrS_GetBufSegLenMIAP     ( IPO_MSK | TAA_MSK | 0       | 0       )


// EpmHCrS_GetBufSeg            (GAP,     mode not possible)
// EpmHCrS_GetBufSegHi          (GAP      mode not possible)
// EpmHCrS_GetBufSegFBC         (GAP      mode not possible)
// EpmHCrS_GetBufSegRaw         (GAP      mode not possible)
// EpmHCrS_GetBufSegOBD         (IPO, GAP mode not possible)
// EpmHCrS_GetBufPerRaw         (IPO      mode not possible)
// EpmHCrS_GetBufPerTAA         (IPO      mode not possible)
// EpmHCrS_GetBufNumPer         (IPO      mode not possible)
// EpmHCrS_GetBufNumPerRaw      (IPO      mode not possible)
// EpmHCrS_GetBufSegLenMIAP     (GAP      mode not possible)

// Time resolution:

// EpmHCrS_GetBufSeg            (resMicro)
// EpmHCrS_GetBufSegHi          (resNano)
// EpmHCrS_GetBufSegFBC         (resNano)
// EpmHCrS_GetBufSegRaw         (resRaw)
// EpmHCrS_GetBufSegOBD         (resMicro)
// EpmHCrS_GetBufPerRaw         (resNano)
// EpmHCrS_GetBufPerTAA         (resNano)
// EpmHCrS_GetBufNumPer         (resMicro)
// EpmHCrS_GetBufNumPerRaw      (resMicro)


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/* Crankshaft data buffer                                                                         */
EpmHCrS_SigBuf_t    EpmHCrS_SigBuf_s;


/*
 ***************************************************************************************************
 * Function declaration
 ***************************************************************************************************
 */

LOCAL_INLINE void   EpmHCrS_GetLockGap(bool* stLock);
LOCAL_INLINE void   EpmHCrS_RelsLockGap(const bool* stLock);
LOCAL_INLINE void   EpmHCrS_DecIdx(void);
LOCAL_INLINE void   EpmHCrS_GetBufIdx(sint16 numOld, sint16 numNew, sint16* idxOld, sint16* idxNew,
                                    sint16 rdIdx);
LOCAL_INLINE void   EpmHCrS_CalcBufTiDiff(sint16 idxOld, sint16 idxNew, sint16 numDiff, uint8 stMode,
                                    sint32* tiDiff);
LOCAL_INLINE uint8  EpmHCrS_GetGapInfo(sint16 idxOld, sint16 idxNew);
LOCAL_INLINE uint8  EpmHCrS_CalcBufSeg(sint16 phiAbs, sint16 phiLen, sint16 phiThd, sint32 *tiSeg,
                                 uint8  stMode);

static sint32       EpmHCrS_CnvModuleClockTicks(sint32 tiSeg, resMode_t resMode);


/*
 ***************************************************************************************************
* EpmHCrS_GetLockGap
*
* This function requests a lock for the signal buffer, if the variable EpmHCrS_stLockGap
* indicates the position after gap, where gap correction of signal buffer is active.
* The lock is indicated by setting stLock = TRUE
*
* \param           reference to variable stLock
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_GetLockGap(bool* stLock)
{
    if (EpmHCrS_stLockGap)
    {
        rba_BswSrv_GetLockCommon();
        *stLock = TRUE;
    }
}


/*
 ***************************************************************************************************
* EpmHCrS_RelsLockGap
*
* This function releases a lock for the signal buffer, if the variable stLock indicates
* the lock request function by EpmHCrS_GetLockGap
*
* \param           reference to variable stLock
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_RelsLockGap(const bool* stLock)
{
    if (*stLock)
    {
        rba_BswSrv_ReleaseLockCommon();
    }
}



/*
 ***************************************************************************************************
* EpmHCrS_IniSigBuf
*
* This function initializes the crankshaft data buffer
* \param           none
* \return          none
 ***************************************************************************************************
*/
void EpmHCrS_IniSigBuf(void)
{
    uint8 idx;
    /* Initialize the data buffer index and clear the buffer                                      */
    CT_TOUT           = 0;
    // workaround HW-Bug "TISI instead of first TASI" (first call of EpmHCrS_UpdWrIdx_Proc is miss.)
    IDXLVL.ctBufRdIdx = 0;
    IDXLVL.ctBufWrIdx = IDXLVL.ctBufRdIdx;
    IDXLVL.ctIncLvl   = -1;
    for (idx = 0; idx < EPMHCRS_SIGBUF_MAX; idx++)
    {
        /* reset entries of signal buffer                                                         */
        EDGEINF[idx].tiActv   = 0;
        EDGEINF[idx].agActv   = 0;
        EDGEINF[idx].tiInactv = 0;
        EDGEINF[idx].ctInc    = 0;
        EDGEINF[idx].ctIncPos = EPMHCRS_POS_UNDEF;
        EDGEINF[idx].stInactv = 0;
        EDGEINF[idx].stDrv    = 0;
        EDGEINF[idx].sigErr   = 0;
        EDGEINF[idx].gapNum   = 0;
        EDGEINF[idx].stRot    = 0;
        EDGEINF[idx].stDir    = 0;
        EDGEINF[idx].ctTout   = 0;
    }
}



/*
 ***************************************************************************************************
* EpmHCrS_ResetFillLevel
*
* This function sets the number of valid entries of the buffer to 0
*
* \param           none
* \return          none
 ***************************************************************************************************
*/
void EpmHCrS_ResetFillLevel (void)
{
    IDXLVL.ctIncLvl   = -1;
    EpmHCrS_stLockGap = FALSE;
}


/*
 ***************************************************************************************************
* EpmHCrS_GetRdIdx
*
* This function returns the actual value of the buffer read index.
* \param           none
* \return          none
 ***************************************************************************************************
*/
sint16 EpmHCrS_GetRdIdx(void)
{
    return(RD_IDX);
}

/*
 ***************************************************************************************************
* EpmHCrS_GetWrIdx
*
* This function returns the actual value of the buffer read index.
* \param           none
* \return          none
 ***************************************************************************************************
*/
sint16 EpmHCrS_GetWrIdx(void)
{
    return(WR_IDX);
}


/*
 ***************************************************************************************************
* EpmHCrS_DecIdx
*
* This function decrements all crankshaft data buffer indices and also the fill level when first
  gap is detected
* \param           none
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_DecIdx(void)
{
    sint16 ctBufRdIdx = IDXLVL.ctBufRdIdx - 1;
    sint16 ctBufWrIdx = IDXLVL.ctBufWrIdx - 1;
    sint16 ctIncLvl   = IDXLVL.ctIncLvl - 1;

    // check underflow
    if (ctBufRdIdx < 0)
    {
        ctBufRdIdx += (sint16)EPMHCRS_SIGBUF_MAX;
    }
    // check underflow
    if (ctBufWrIdx < 0)
    {
        ctBufWrIdx += (sint16)EPMHCRS_SIGBUF_MAX;
    }
    // check underflow
    if (ctIncLvl < 0)
    {
        ctIncLvl = 0;
    }
    // fill level has to be decreased before read index:
    IDXLVL.ctIncLvl   = ctIncLvl;
    IDXLVL.ctBufRdIdx = ctBufRdIdx;
    IDXLVL.ctBufWrIdx = ctBufWrIdx;
}


/*
 ***************************************************************************************************
* EpmHCrS_UpdToutCnt
*
* This function updates the timeout counter in case of a timeout
* \param           none
* \return          none
 ***************************************************************************************************
*/

void EpmHCrS_UpdToutCnt(void)
{
    /* Increment the timeout counter                                                              */
    CT_TOUT++;
}



/*
 ***************************************************************************************************
* EpmHCrS_FrstGapCorSigBuf
*
* This function corrects the data buffer by filling the missing teeth in the first physical gap
* \param           gapNum       0: Gap number not determined
*                               1: First Gap
*                               2: Second Gap
* \return          none
 ***************************************************************************************************
*/

void EpmHCrS_FrstGapCorSigBuf(uint8 gapNum)
{
    uint32 tiGapPer;
    /* Prevent interruption                                                                       */
    rba_BswSrv_GetLockCommon();
    /* Decrease buffer access indices                                                             */
    EpmHCrS_DecIdx();
    /* Calculate the time duration for the physical gap                                           */
    tiGapPer = (EDGEINF[WR_IDX].tiActv
              - EDGEINF[RD_IDX].tiActv) & EPMHCRS_SIGBUF_TIMAX;
    /* Copy the timestamps of missing teeth in the physical gap                                   */
    EpmHCrS_Cpy2SigBufGap((sint32)(tiGapPer/EpmHCrS_numIncGap_Var), gapNum, TRUE);
    /* Update the data buffer read index to access data of the physical gap                       */
    EpmHCrS_UpdRdIdx();
    /* Allow interruption                                                                         */
    rba_BswSrv_ReleaseLockCommon();
    EpmHCrS_stLockGap = FALSE;
    /* Increment the write index to point to the reference mark (RM)                              */
    EpmHCrS_UpdWrIdx();
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufIdx
 *
 * This function converts the indizes of buffer start (numOld) and end (numNew) location
 * to indizes in relation to actual actual buffer read index
 * \param           numOld      Location for the start timestamp with reference to actual positon
 * \param           numNew      Location for the end timestamp with reference to actual positon
 *                              0: The latest value in data buffer
 *                              1: The next older value in data buffer
 * \param           idxOld      Buffer read/write index for the start timestamp
 * \param           idxNew      Buffer read/write index for the end timestamp
 * \param           rdIdx       Actual crankshaft data buffer read index
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_GetBufIdx(sint16 numOld, sint16 numNew, sint16* idxOld, sint16* idxNew,
                              sint16 rdIdx)
{
    /* Calculate the end index in the crankshaft data buffer                                      */
    sint16 idxNewTmp = rdIdx - numNew;
    sint16 idxOldTmp = rdIdx - numOld;
    /* avoid overflow                                                                             */
    if (idxNewTmp < 0)
    {
        idxNewTmp += (sint16)SIZE(EDGEINF);
    }
    /* avoid overflow                                                                             */
    if (idxOldTmp < 0)
    {
        idxOldTmp += (sint16)SIZE(EDGEINF);
    }
    *idxNew = idxNewTmp;
    *idxOld = idxOldTmp;
}


/*
 ***************************************************************************************************
 * EpmHCrS_CalcBufTiDiff
 *
 * This function calculates the timestamp difference of falling edges between two defined storage
 * locations (idxNew and idxOld) in the crankshaft data buffer
 * \param           idxOld      Buffer read/write index for the start timestamp
 * \param           idxNew      Buffer read/write index for the end timestamp
 * \param           numDiff     Number of crankshaft increments between start and end timestamp
 * \param           stMode      State for operation mode
 * \param           tiDiff      Value of timestamp difference
 * \retval          void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmHCrS_CalcBufTiDiff(sint16 idxOld, sint16 idxNew, sint16 numDiff, uint8 stMode,
                                  sint32* tiDiff)
{
    /* Read the timestamp from buffer                                                             */
    uint32  tiOld = EDGEINF[idxOld].tiActv;
    uint32  tiNew = EDGEINF[idxNew].tiActv;
    /* Calculate the uncorrected timestamp difference                                             */
    sint32  tiTmp = (sint32)((tiNew - tiOld) & EPMHCRS_SIGBUF_TIMAX);

    #if (CRS_TAA_SY > 0)
    {
        if ((stMode & TAA_MSK) != 0)
        {
            // Get CrS position counter values
            sint16 ctIncOld = EDGEINF[idxOld].ctInc;
            sint16 ctIncNew = EDGEINF[idxNew].ctInc;
            /* calculate time difference with TAA correction                                      */
            tiTmp = EpmHAgClk_Gen_GetSegTAA(tiTmp, numDiff, ctIncOld, ctIncNew);
        }
    }
    #else
    PARAM_UNUSED(numDiff);
    PARAM_UNUSED(stMode);
    #endif
    *tiDiff = tiTmp;
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetGapInfo
 *
 * This function exports the gap information for two neighbouring increments
 * \param           idxOld      Buffer read/write index for the start timestamp
 * \param           idxNew      Buffer read/write index for the end timestamp
 * \retval          gapInfo     exported gap info
 ***************************************************************************************************
 */

LOCAL_INLINE uint8  EpmHCrS_GetGapInfo(sint16 idxOld,  sint16 idxNew)
{
    uint8   gapInfo  = (EDGEINF[idxNew].gapNum) | (EDGEINF[idxOld].gapNum);
    return (gapInfo);
}



/*
 ***************************************************************************************************
 * EpmHCrS_GetIncTrans
 *
 * This function returns the actual increment transition
 * \param           *tiEdge   Address of the storage location for the timestamp
 * \return          none
 ***************************************************************************************************
 */
void EpmHCrS_GetIncTrans(sint32 *tiEdge)
{
    // Consider TIMERMODE in the future
    sint32 tiActv = (sint32)(EDGEINF[RD_IDX].tiActv & EXTD_MAXTICKS);
    *tiEdge = EpmHCrS_CnvModuleClockTicks(tiActv, resMicro);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetIncTransRaw
 *
 * This function returns the actual increment transition
 * \param           *tiEdge   Address of the storage location for the timestamp
 * \return          none
 ***************************************************************************************************
 */
void EpmHCrS_GetIncTransRaw(sint32 *tiEdge)
{
    // Consider TIMERMODE in the future
    *tiEdge = (sint32)(EDGEINF[RD_IDX].tiActv & EXTD_MAXTICKS);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufTiActv
 *
 * This function returns the time stamp of active edge at buffer index idxRd
 * \param           idxRd  buffer read index
 * \return          time stamp of active edge
 ***************************************************************************************************
 */

uint32 EpmHCrS_GetBufTiActv(sint16 idxRd)
{
    return (EDGEINF[idxRd].tiActv);
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufTiPas
 *
 * This function returns the time stamp of passive edge at buffer index idxRd
 * \param           idxRd  buffer read index
 * \return          time stamp of passive edge
 ***************************************************************************************************
 */

uint32 EpmHCrS_GetBufTiPas(sint16 idxRd)
{
    return (EDGEINF[idxRd].tiInactv);
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufAgActv
 *
 * This function returns the angle stamp of active edge at buffer index idxRd
 * \param           idxRd  buffer read index
 * \return          angle stamp of active edge
 ***************************************************************************************************
 */

uint32 EpmHCrS_GetBufAgActv(sint16 idxRd)
{
    return (EDGEINF[idxRd].agActv);
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetTiDiff
 *
 * This function reads the timestamp difference of active edges between two defined storage
 * locations (current buffer storage location and numOld) in the crankshaft data buffer
 * If the buffer doesn't contain enough elements the number of available elements will be used
 * \param           numDiff   Number of crankshaft increment between start and end timestamp
 * \param           *tiDiff   Address of the storage location for the timestamp difference
 * \param           resMode   Desired segment time resolution
 * \retval               0:   no valid elements can be read
 *                 numDiff:   required amount of values are available
 *                numValid:   less than required values can be read
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetTiDiff(sint16 numDiff, sint32* tiDiff, resMode_t resMode)
{
    uint32  tiNew;
    uint32  tiOld;
    sint32  tiTmp;
    sint16  idxOld;
    sint16  incLevel;
    sint16  ctBufRdIdxCpy;
    sint16  retval = 0; /* set return value to default/error */

    /* Do a parameter check                                                                              */
    if (numDiff > 0)
    {
        bool stLock = FALSE;
        // prevent interruption
        EpmHCrS_GetLockGap(&stLock);
        /* Copy the Inc Level first,                                                                  */
        incLevel = IDXLVL.ctIncLvl;

        /* Then copy of the buffer read index                                                         */
        ctBufRdIdxCpy = RD_IDX;

        /* Limit the number of requested increments if necessary                                      */
        if (numDiff >= incLevel)
        {
            numDiff = incLevel;
        }

        if (numDiff > 0)
        {
            /* requested number of values reasonable & "> 0"                                           */
            /* set return value to the number of used elements                                          */
            retval = numDiff;

        /* Calculate the start index in the crankshaft data buffer for timestamp difference       */
        idxOld = ctBufRdIdxCpy - numDiff;
        if (idxOld < 0)
        {
            idxOld += (sint16)SIZE(EDGEINF);
        }

        /* Read the timestamp from buffer                                                         */
        tiNew = EDGEINF[ctBufRdIdxCpy].tiActv;
        tiOld = EDGEINF[idxOld].tiActv;

            /* Calculate the timestamp difference                                                     */
            tiTmp = (sint32)((tiNew - tiOld) & EPMHCRS_SIGBUF_TIMAX);
            *tiDiff = EpmHCrS_CnvModuleClockTicks(tiTmp, resMode);
        }
        else
        {
            /* Buffer is empty, this function was called at a wrong point in time                       */

            *tiDiff = 0;
        }
        // allow interruption
        EpmHCrS_RelsLockGap(&stLock);
    }
    else
    {
        /* Wrong parameter numDiff passed to this function                                              */
        /* requested number of values not reasonable                                                   */
        *tiDiff = 0;

        /* calling error tracer */
        (void)EpmErr_TraceErrRprt(EPMHCRS_SIGBUF_ID,
                                  EPMERR_RPRT_E,
                                  EPMHCRS_ERR_WRONG_PARAM,
                                  NULL);
    }

    /* return amount of considered values */
    return (retval);
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufTiDiff
 *
 * This function calculates the timestamp difference of falling edges between two defined storage
 * locations (numNew and numOld) in the crankshaft data buffer
 * \param       numNew          Location for the end timestamp with reference to actual position
 * \param       numDiff         Number of crankshaft increments between start and end timestamp
 * \param       tiDiff          Value of timestamp difference
 * \param       stMode          State for operation mode
 * \param       rdIdx           Crankshaft data buffer read index
 * \retval      EPMHCRS_ERROR   time difference could not be calculated
 * \retval      0               entry ranges are valid and time difference is calculated
 ***************************************************************************************************
 */

// should be used for segment time calculation for engine speed
uint8 EpmHCrS_GetBufTiDiff(sint16 numNew, sint16 numDiff, sint32* tiDiff,
                           uint8  stMode, sint16 rdIdx)
{
    sint16  numOld;
    uint8   retval = 0;

    /* Build the number of the old storage location for the start timestamp                       */
    numOld = numNew + numDiff;
    if ((numOld <= IDXLVL.ctIncLvl) || ((stMode & LIS_MSK) != 0))
    {
        sint16 idxOld;
        sint16 idxNew;
        /* Get buffer read indizes                                                                */
        EpmHCrS_GetBufIdx(numOld, numNew, &idxOld, &idxNew, rdIdx);
        /* Get the increment duration                                                             */
        EpmHCrS_CalcBufTiDiff(idxOld,  idxNew, numDiff, stMode, tiDiff);
    }
    else
    {
        *tiDiff = 0L;
        retval  = EPMHCRS_ERROR;
    }
    return (retval);
}

/*
 ***************************************************************************************************
 * EpmHCrS_CalcBufIncPer
 *
 * This function calculates the current tooth time from the crankshaft data buffer
 * \param           none
 * \retval          sint32, calculated tooth time for the current increment.
 ***************************************************************************************************
 */
sint32 EpmHCrS_CalcBufIncPer(void)
{
    return((sint32)((EDGEINF[WR_IDX].tiActv - EDGEINF[RD_IDX].tiActv) & TBU0_MAXTICKS));
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetCurrInc
 *
 * This function returns the current increment number that is available in the buffer
 *
 * \retval          tooth increment of the latest buffer element
 *
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetCurrInc(void)
{
    return(EDGEINF[RD_IDX].ctInc);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufInc
 *
 * This function returns the increment number at buffer index idxRd
 *
 * idxRd: buffer read index
 * return: increment number at idxRd
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetBufInc(sint16 idxRd)
{
    return(EDGEINF[idxRd].ctInc);
}


/*
 ***************************************************************************************************
 * EpmHCrS_CalcBufSeg
 *
 * This function calculates the time duration of a desired segment length from the data buffer
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           phiLen   The segment length for the time calculation
 *                           The segment length starts at phiAbs - phiLen and ends at phiAbs
 * \param           phiThd   angle offset (starting at last ctInc) where phiAbs is interpreted as
 *                           future position
 * \param           *tiSeg   Address of the storage location for timestamp difference (segment time)
 * \param           stMode   State for operation mode
 * \retval          0 segment time could be computed
 * \retval          1 segment time is not valid because segment boundaries are outside of the
 *                    valid buffers entries
 ***************************************************************************************************
 */
LOCAL_INLINE uint8 EpmHCrS_CalcBufSeg(sint16 phiAbs, sint16 phiLen, sint16 phiThd, sint32 *tiSeg,
                                uint8  stMode)
{
    sint32  phiOffsAbs;       // angle offset between last edge (ctInc) and phiAbs
    sint32  phiOffsLen;       // angle offset between last edge (ctInc) and phiAbs - phiLen
    sint32  tiOffsInc;        // time  offset between increment positions numNew and numOld
    sint32  tiOffsFrc  = 0;   // time  offset of fractional increments
    sint32  tiIncOld   = 0;   // increment time at old increment position numOld
    sint32  tiIncNew   = 0;   // increment time at new increment position numNew

    sint16  phiOffsNew = 0;   // offset angle at segment end for separate conversion
    sint16  phiOffsOld = 0;   // offset angle at segment start for separate conversion
    sint16  numNew = 0;
    sint16  numOld;
    sint16  ctBufRdIdxCpy;
    uint8   retval = 0;
    bool    stLock = FALSE;
    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);
    /* Copy of the buffer read index                                                              */
    ctBufRdIdxCpy = RD_IDX;

    /* Offset between current crankshaft position and absolute position of the segment end        */
    phiOffsAbs = (EpmSrv_CnvInc2AgAbs((sint32)(EDGEINF[ctBufRdIdxCpy].ctInc))
                 -phiAbs) & EPM_PHIMAXMSK;

    /* Prevent overflow                                                                           */
    if (phiOffsAbs >= (EPM_PHIMAXMSK - EPMSRV_CNVINC2AG(1)))
    {
        phiOffsAbs = 0;
    }

    /* angle offset between last edge (ctInc) and phiAbs - phiLen                                 */
    phiOffsLen = phiLen + phiOffsAbs;

    if ((stMode & IPO_MSK) != 0)            // calculation with fractional parts
    {
        if (phiOffsAbs > 0)
        {
            EpmSrv_CnvAg2IncHi(phiOffsAbs, &numNew, &phiOffsNew);
        }
        else
        {
            phiOffsNew = (sint16)phiOffsAbs;
        }
        EpmSrv_CnvAg2IncHi(phiOffsLen, &numOld, &phiOffsOld);
        /* calculate the offset time at the segment end                                           */
        if (phiOffsNew != 0)
        {
            retval  = EpmHCrS_GetBufIncPer(numNew, &tiIncNew, stMode, ctBufRdIdxCpy);
        }
        /* Calculate the offset time at the segment start                                         */
        if (phiOffsOld != 0)
        {
            retval |=  EpmHCrS_GetBufIncPer(numOld, &tiIncOld, stMode, ctBufRdIdxCpy);
        }
        tiOffsFrc   = ((tiIncOld*phiOffsOld) - (tiIncNew*phiOffsNew)) / EPMSRV_CNVINC2AG(1L);
    }
    else                                    // calculation without fractional parts
    {
        if (phiOffsAbs > 0)
        {
            numNew = EpmSrv_CnvAg2Inc((sint16)phiOffsAbs);
        }
        numOld = EpmSrv_CnvAg2Inc((sint16)phiOffsLen);
    }
    /* calculate segment duration of integer incremenent part                                     */
    retval |= EpmHCrS_GetBufTiDiff(numNew, numOld - numNew, &tiOffsInc, stMode, ctBufRdIdxCpy);
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);
    /* Add up integer and fractional parts of segment duration                                    */
    *tiSeg = tiOffsInc + tiOffsFrc;
    PARAM_UNUSED(phiThd);
    return(retval);
}


/*
 ***************************************************************************************************
 * EpmHCrS_CnvModuleClockTicks
 *
 * This function converts the resolution of time duration of a data buffer segment length
 *
 * \param           tiSeg       Timestamp difference (segment time)
 * \param           resMode     Desired segment time resolution
 * \retval                      Converted segment duration
 ***************************************************************************************************
 */
static sint32 EpmHCrS_CnvModuleClockTicks(sint32 tiSeg, resMode_t resMode)
{
    switch(resMode)
    {
        case resRaw:
            return(tiSeg);
        case resRawLow:
            return(tiSeg >> 3);
        case resMicro:
            return(EpmHwe_CnvModuleClockTicks2US((uint32)tiSeg));
        case resNano:
            return(EpmHwe_CnvModuleClockTicks2NS((uint32)tiSeg));
        default:
            return(tiSeg);
    }
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetTiSeg
 *
 * This function calculates the time duration of a desired segment length from the data buffer
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           phiLen   The segment length for the time calculation
 *                           The segment length starts at phiAbs + phiLen and ends at phiAbs
 * \param           *tiSeg   Address of the storage location for timestamp difference (segment time)
 * \param           stMode   State for operation mode
 * \param           resMode  Desired segment time resolution
 * \retval          0 segment time could be computed
 * \retval          1 segment time is not valid because segment boundaries are outside of the
 *                    valid buffers entries
 ***************************************************************************************************
 */

uint8 EpmHCrS_GetTiSeg(sint16 phiAbs, sint16 phiLen, sint16 phiThd, sint32* tiSeg,
                       uint8 stMode, resMode_t resMode)
{
    sint32  tiTmp;
    uint8   retval;

    retval = EpmHCrS_CalcBufSeg(phiAbs, phiLen, phiThd, &tiTmp, stMode);
    *tiSeg = EpmHCrS_CnvModuleClockTicks(tiTmp, resMode);
    return (retval);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSegOBD
 *
 * This function reads the timestamp difference of falling edges between two defined storage
 * locations (numOld and newest element) in the crankshaft data buffer
 *
 * \param           numOld    Storage location for the start timestamp
 * \param           *tiDiff   Address of the storage location for the timestamp difference
 * \param           *tiNew    Increment timestamp of the segment end (last buffer element).
 * \retval                    0 segment duration could be computed
 * \retval                    1 segment duration is not valid because not enough elements inside the
 *                              crankshaft buffer are available
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufSegOBD(sint16 numOld, sint32 *tiDiff, uint32 *tiNew)
{
    sint32  tiTmp;
    sint16  ctBufRdIdxCpy;
    uint8   retval = 0;
    bool    stLock = FALSE;
    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);
    /* Copy of the crankshaft buffer read index                                                   */
    ctBufRdIdxCpy = RD_IDX;
    retval  = EpmHCrS_GetBufTiDiff(0, numOld, &tiTmp, 0, ctBufRdIdxCpy);
    *tiDiff = EpmHCrS_CnvModuleClockTicks(tiTmp, resMicro);
    if (!retval)
    {
        /* Read the timestamp from the last buffer element                                        */
        *tiNew = EDGEINF[ctBufRdIdxCpy].tiActv;
    }
    else
    {
        *tiNew = 0UL;
    }
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);
    return(retval);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufPer
 *
 * This function returns the raw period from the crankshaft data buffer relative to the last
 * crankshaft increment
 *
 * \param           numDiff  Number of crankshaft increment between synchro and the desired storage
 *                           location
 * \param           *tiPer   Address of the  desired storage location for the tooth time
 * \retval                   0 tooth time could be computed
 * \retval                   1 tooth time is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */

uint8 EpmHCrS_GetBufPer(sint16 numDiff, sint32* tiPer, uint8 stMode, resMode_t resMode)
{
    sint32  tiTmp;
    sint16  phiOffs;
    sint16  bufPos;
    /* Copy of the buffer read index                                                              */
    sint16  ctBufRdIdxCpy;
    uint8   retval;
    bool    stLock = FALSE;
    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);
    /* Copy of the buffer read index                                                              */
    ctBufRdIdxCpy = RD_IDX;
    /* Offset between current crankshaft position and the last synchro interrupt                  */
    phiOffs = EpmSrv_CnvInc2AgAbs((sint32)(EDGEINF[ctBufRdIdxCpy].ctInc))
            - EpmSyn_phiInt;
    /* Convert negative angle to positive value                                                   */
    phiOffs &= (sint16)EPM_PHIMAXMSK;
    /* Calculate the storage location for the synchro position                                    */
    bufPos = EpmSrv_CnvAg2Inc(phiOffs);
    /* Calculate the storage location of the desired position                                     */
    bufPos += numDiff;
    /* Calculate the tooth time of the desired position                                           */
    retval = EpmHCrS_GetBufIncPer(bufPos, &tiTmp, stMode, ctBufRdIdxCpy);
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);
    /* Convert time output resolution                                                             */
    *tiPer = EpmHCrS_CnvModuleClockTicks(tiTmp, resMode);
    return(retval);
}




/*
 ***************************************************************************************************
 * EpmHCrS_GetBufAry
 *
 * This function returns the number of tooth times from the crankshaft data buffer
 * The read access starts with the latest data buffer element and can access increments before
 * last driver reset
 *
 * \param           numPer   Number of periods from the crankshaft data buffer
 * \param           tiPer[]  Array for the number of the desired tooth times
 * \param           *idxWr   Pointer to the data buffer write index when tiPer[]is written
 * \param           *ctInc   Pointer to the increment counter when tiPer[]is written
 * \param           stMode   State for operation mode
 * \param           resMode  resolution of increment periods for operation mode
 * \retval                   0 tooth time could be computed
 * \retval                   1 tooth time is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufAry(sint16 numPer, sint32* tiPer, sint16 *idxWr, sint16 *ctInc,
                        uint8 stMode, resMode_t resMode)
{
    uint8  retval = 0;

    /* Check if the crankshaft data buffer contains enough elements                               */
    if (numPer <= (sint16)LAST(EDGEINF))
    {
        uint32 gapInfo;
        sint32 tiTmp;
        /* Copy of the buffer read index                                                          */
        sint16 ctBufRdIdxCpy;
        sint16 ctIncLvl;
        sint16 idx    = 0;
        bool   stLock = FALSE;
        // prevent interruption
        EpmHCrS_GetLockGap(&stLock);
        ctBufRdIdxCpy = RD_IDX;
        ctIncLvl      = IDXLVL.ctIncLvl;
        /* Get required number of tooth times from the crankshaft data buffer                     */
        while ((idx < numPer) && (EPMHCRS_ERROR != retval))
        {
            if ((idx < ctIncLvl) || ((stMode & LIS_MSK) != 0))
            {
                sint16 idxOld;
                sint16 idxNew;
                // Get buffer read indizes
                EpmHCrS_GetBufIdx(idx+1, idx, &idxOld, &idxNew, ctBufRdIdxCpy);
                // Get the increment duration
                EpmHCrS_CalcBufTiDiff(idxOld,  idxNew, 1, stMode, &tiTmp);
                /* Convert time output resolution                                                 */
                tiTmp = EpmHCrS_CnvModuleClockTicks(tiTmp, resMode);
                if ((stMode & GAP_MSK) != 0)
                {
                    gapInfo = EpmHCrS_GetGapInfo(idxOld, idxNew);
                    /* Gap number is coded into the upper 4 bits                                  */
                    tiTmp |= (sint32)(gapInfo << 28);
                }
            }
            else
            {
                tiTmp  = 0L;
                retval = EPMHCRS_ERROR;
            }
            tiPer[idx] = tiTmp;
            idx++;
        }
        if (EPMHCRS_ERROR != retval)
        {
            /* Return ctInc and the data buffer read index when this function is called           */
            *idxWr = ctBufRdIdxCpy;
            /* Check the subinc generation                                                        */
            if (AGCLK_RUNNING == EpmHAgClk_Gen_GetAgClkState())
            {
                *ctInc = EDGEINF[ctBufRdIdxCpy].ctInc;
            }
            else
            {
                /* Increment counter is not running                                               */
                *ctInc = BUFINFO_NOTOK;
            }
        }
        // allow interruption
        EpmHCrS_RelsLockGap(&stLock);
    }
    else
    {
        retval = EPMHCRS_ERROR;
    }
    return(retval);
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufAcs
 *
 * This function returns the number of tooth times from the crankshaft data buffer
 * The read access starts with the passed reference read index buffer element and can access increments before
 * last driver reset
 *
 * \param           numPer   Number of periods from the crankshaft data buffer
 * \param           idxBufRdStrt   the start index for reading the buffer
 * \param           tiPer[]  Array for the number of the desired tooth times
 * \param           stMode   State for operation mode
 * \param           resMode  resolution of increment periods for operation mode
 * \retval                   Buffer Filled level
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetBufAcs(sint16 numPer,sint16 idxBufRdStrt, sint32* tiPer, uint8 stMode, resMode_t resMode)
{
    uint32 gapInfo;
    sint32 tiTmp;
    /* Copy of the buffer read index                                                              */
    sint16 idx;
    /* status of read Access Buffer                                                               */
    uint8  stRd = 0;
    bool   stLock = FALSE;
    /* Counter for copied buffer element information to the requested Buffer                      */
    sint16 ctIncBuf = 0;
    /* Local copy to store the difference between Reference read index position and Current read index position */
    sint16 difFillLvl;
    sint16 idxBufFillLvl;
    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);
    /* Copy the current Index Buffer Level information                                            */
    idxBufFillLvl = IDXLVL.ctIncLvl;
    /* Check the current buffer fill level is filled completly
        Not completly Filled ==> using reference Buffer Read Index and Current Buffer Read index
                                 Change the Buffer  fill level value
        Completly Filled     ==> Dont do anything                                                 */
    if (( idxBufFillLvl <  (sint16)LAST(EDGEINF) ) && (idxBufRdStrt != NULL))
    {
        /*Difference between the Current read index and Reference read Index*/
        difFillLvl = RD_IDX - idxBufRdStrt ;
        difFillLvl = (difFillLvl + (sint16)LAST(EDGEINF)) % ((sint16)LAST(EDGEINF)) ;
        /*Decrement the Index Buffer level */
        idxBufFillLvl -= difFillLvl;
    }
    /* Check if the crankshaft data buffer contains enough elements                               */
    if (numPer <= (sint16)LAST(EDGEINF))
    {
        /* Get required number of tooth times from the crankshaft data buffer                     */
        idx = 0;
        ctIncBuf = 0;
        while ((idx < numPer) && (EPMHCRS_ERROR != stRd))
        {
            if ((idx < idxBufFillLvl ) || ((stMode & LIS_MSK) != 0))
            {
                sint16 idxOld;
                sint16 idxNew;
                // Get buffer read indizes
                EpmHCrS_GetBufIdx(idx+1, idx, &idxOld, &idxNew, idxBufRdStrt);
                // Get the increment duration
                EpmHCrS_CalcBufTiDiff(idxOld,  idxNew, 1, stMode, &tiTmp);
                /* Convert time output resolution                                                 */
                tiTmp = EpmHCrS_CnvModuleClockTicks(tiTmp, resMode);
                if ((stMode & GAP_MSK) != 0)
                {
                    gapInfo = EpmHCrS_GetGapInfo(idxOld, idxNew);
                    /* Gap number is coded into the upper 4 bits                                  */
                    tiTmp |= (sint32)(gapInfo << 28);
                }
                /*Increment the counter value                                                     */
                ctIncBuf++ ;
            }
            else
            {
                tiTmp  = 0L;
                stRd = EPMHCRS_ERROR;
            }
            /*copy the converted time output to the buffer                                         */
            tiPer[idx] = tiTmp;
            idx++;
        }
    }
    else
    {
        ctIncBuf = 0;
    }
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);
    /* return the ctIncBuf value ==> how many filled buffer elements                              */
    return(ctIncBuf);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetAgBufLen
 *
 * This function returns the length of the current available signal buffer elements as angle
 *
 * \param           phiAbs   The absolute angle at which the buffer length ends. the buffer
 *                           length starts at the first data buffer element
 * \return          phiLen   Currently available segment length in the data buffer
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetAgBufLen(sint16 phiAbs)
{
    sint16  phiOffs;
    sint16  phiLen;
    sint16  ctIncLvl;
    bool    stLock = FALSE;
    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);
    /* Read the current data buffer fill level                                                    */
    ctIncLvl = IDXLVL.ctIncLvl;
    /* Calculate offset between the current crankshaft position and the absolute position         */
    phiOffs = EpmSrv_CnvInc2AgAbs((sint32)(EDGEINF[RD_IDX].ctInc))
            - phiAbs;
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);
    /* Convert negative angle to positive value                                                   */
    phiOffs &= (sint16)EPM_PHIMAXMSK;
    /* Prevent overflow                                                                           */
    if (phiOffs >= (EPM_PHIMAXMSK - EPMSRV_CNVINC2AG(1)))
    {
        phiOffs = 0;
    }

    if(ctIncLvl > 0)
    {
        /* Limit the data buffer fill level to 720 degrees                                        */
        if (ctIncLvl > EpmHCrS_numIncWcy)
        {
            ctIncLvl = (sint16)EpmHCrS_numIncWcy;
        }
        /* Calculate the data buffer length till the desired absolute position                    */
        phiLen = EpmSrv_CnvInc2Ag(ctIncLvl) - phiOffs;
        if (phiLen < 0)
        {
            phiLen = 0;
        }
    }
    else
    {
        phiLen = 0;
    }
    return(phiLen);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetCurrBufCont
 *
 * This function returns the buffer contents at current read position regarding
 * time stamp of active edge, tooth index, values of previous time stamp and index
 * and rotation direction
 *           -> function should be divided to single access functions !!!
 *
 * \retval   TRUE if contents valid
 ***************************************************************************************************
 */

bool EpmHCrS_GetCurrBufCont(uint32 *tiActv, uint32 *tiActvPrev, sint16 *ctIncPos, sint16 *ctIncPosPrev, uint8 * stRot)
{
    sint16  idx;
    bool    stRetVal;
    bool    stLock = FALSE;
    uint8   ctTout;

    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);

    idx = RD_IDX;
    *tiActv        = EDGEINF[idx].tiActv;
    *ctIncPos      = EDGEINF[idx].ctIncPos;
    *stRot         = EDGEINF[idx].stRot;
    ctTout         = EDGEINF[idx].ctTout;

    if (idx > 0)
    {
        idx--;
    }
    else
    {
        idx = (EPMHCRS_SIGBUF_MAX-1);
    }

    *tiActvPrev    = EDGEINF[idx].tiActv;
    *ctIncPosPrev  = EDGEINF[idx].ctIncPos;


    stRetVal = (bool)(EDGEINF[idx].ctTout == ctTout);
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);

    return (stRetVal);
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetNumValidTooth
 *
 * This function returns the number of valid teeth inside the crankshaft buffer
 * \param           none
 * \return          number of teeth inside the crankshaft data buffer
 ***************************************************************************************************
 */

sint16 EpmHCrS_GetNumValidTooth(void)
{
    return(IDXLVL.ctIncLvl);
}


#if (CRS_MIAP_SY == 1)
/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSegLen
 *
 * This function calculates the angle segment length above desired segment duration from the raw or
 * corrected crankshaft signal buffer
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           tiSeg    The segment length (in µs) for the angle segment length calculation
 *                           The segment length ends at phiAbs and points to the past for tiSeg >= 0
 *                           The segment length starts at phiAbs and points to the future for
 *                           tiSeg < 0.
 * \param           *phiLen  Address of the storage location for angle segment length
 * \param           stMode   State for operation mode
 * \param           rdIdx    Crankshaft data buffer read index
 * \retval                   0 segment length could be computed
 * \retval                   1 segment length is not valid because segment boundaries are outside
 *                             of the valid buffers entries
 ***************************************************************************************************
 */
static uint8 EpmHCrS_GetBufSegLen(sint16 phiAbs, sint32 tiSeg, sint16 *phiLen, uint8 stMode,
                                  sint16 rdIdx)
{
    sint32  tiPer;
    sint16  phiOffs;
    sint16  numNew;
    sint16  phiOffsNew;
    uint8   retval = 0;

    /* Offset between current crankshaft position and absolute position of the segment boundary   */
    phiOffs = EpmSrv_CnvInc2AgAbs((sint32)(EDGEINF[rdIdx].ctInc))
            - phiAbs;
    /* Convert negative angle to positive value                                                   */
    phiOffs &= (sint16)EPM_PHIMAXMSK;
    /* Calculate the storage location for the desired segment boundary                            */


    if ((stMode & IPO_MSK) != 0)
    {
        EpmSrv_CnvAg2IncHi(phiOffs, &numNew, &phiOffsNew);
    }
    else
    {
        numNew = EpmSrv_CnvAg2Inc(phiOffs);
        phiOffsNew = 0;
    }
    /* Do not calculate the angle segment length if the access to the buffer is not possible      */
    *phiLen = 0;
    /* Get the tooth time                                                                         */
    retval = EpmHCrS_GetBufIncPer(numNew, &tiPer, stMode, rdIdx);
    if (retval != EPMHCRS_ERROR)
    {
        if (tiSeg >= 0L)
        {
            /* Calculate the fractional angle segment length                                      */
            *phiLen = (sint16)(EPMSRV_CNVINC2AG(1L) - phiOffsNew);
            tiSeg   -= ((EPMSRV_CNVINC2AG(1L) - phiOffsNew) * tiPer) / EPMSRV_CNVINC2AG(1L);
            while ((tiSeg > 0L) && (retval != EPMHCRS_ERROR))
            {
                if (numNew < (sint16)LAST(EDGEINF))
                {
                    numNew++;

                    /* Get the tooth time                                                         */
                    retval = EpmHCrS_GetBufIncPer(numNew, &tiPer, stMode, rdIdx);
                    if (retval != EPMHCRS_ERROR)
                    {
                        *phiLen += (sint16)(EPMSRV_CNVINC2AG(1L));
                        tiSeg   -= tiPer;
                    }
                }
                else
                {
                    numNew = 0;
                    retval = EPMHCRS_ERROR;
                }
            }
            *phiLen += (sint16)((EPMSRV_CNVINC2AG(1L) * tiSeg) / tiPer);
        }
        else // Prediction
        {
            /* Calculate the fractional angle segment length                                      */
            *phiLen -=  phiOffsNew;
            tiSeg   += (phiOffsNew * tiPer) / EPMSRV_CNVINC2AG(1L);
            while ( (tiSeg < 0L) && (retval != EPMHCRS_ERROR) )
            {
                if (numNew > 0)
                {
                    numNew--;

                    /* Get the tooth time                                                         */
                    retval = EpmHCrS_GetBufIncPer(numNew, &tiPer, stMode, rdIdx);
                    if (retval != EPMHCRS_ERROR)
                    {
                        *phiLen -= (sint16)(EPMSRV_CNVINC2AG(1L));
                        tiSeg   += tiPer;
                    }
                }
                else
                {
                    numNew = (sint16)LAST(EDGEINF);
                    retval = EPMHCRS_ERROR;
                }
            }
            *phiLen += (sint16)((EPMSRV_CNVINC2AG(1L) * tiSeg) / tiPer);
        }
    }
    return(retval);
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSegLenMIAP
 *
 * This function calculates the angle segment length above desired segment duration from the raw or
 * corrected crankshaft signal buffer
 *
 * \param       phiAbs      The absolute angle
 * \param       tiSeg       The segment length (in µs) for the angle segment length calculation
 *                          The segment length ends at phiAbs and points to the past for tiSeg >= 0
 *                          The segment length starts at phiAbs and points to the future for tiSeg <
 * \param       *phiLen     Address of the storage location for angle segment length
 * \param       numTDCMIAP  Number of TDC for Multi Point Increment Prediction
 *                          The angle prediction basis is given by set the number of TDC's backwards.
 *                          0 - Prediction deactivated
 *                          1 - Prediction with one TDC backwards
 *                          2 - Prediction with two TDC backwards
 *                               ...
 * \retval                  0 segment length could be computed
 * \retval                  1 segment length is not valid because segment boundaries are outside
 *                          of the valid buffers entries
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufSegLenMIAP(sint16 phiAbs, sint32 tiSeg, sint16* phiLen, uint8 numTDCMIAP)
{
    sint32  period_Tn;
    sint32  period_Tn_120;
    uint32  ticks;
    sint16  numInc;
    sint16  ctBufRdIdxCpy;
    uint8   retval = 0;
    uint8   stMode = IPO_MSK | TAA_MSK;
    bool    stLock = FALSE;
    // prevent interruption
    EpmHCrS_GetLockGap(&stLock);
    /* Copy of the buffer read index                                                              */
    ctBufRdIdxCpy = RD_IDX;

    if (numTDCMIAP)
    {
        numInc = numTDCMIAP * EpmSrv_CnvAg2Inc(EpmCrS_phiSeg);
        retval = EpmHCrS_GetBufIncPer(numInc, &period_Tn_120, stMode, ctBufRdIdxCpy);
        if (retval != EPMHCRS_ERROR)
        {
            /* Calculate the tooth time for the current increment                                 */
            retval = EpmHCrS_GetBufIncPer(0, &period_Tn, stMode, ctBufRdIdxCpy);
            if (retval != EPMHCRS_ERROR)
            {
                /* Calculate the scaled segment time                                              */
                tiSeg = SrvB_MulDiv16(tiSeg, period_Tn_120, period_Tn);
                /* Convert angle from future to the past                                          */
                phiAbs = (phiAbs - (numTDCMIAP * EpmCrS_phiSeg)) & (sint16)EPM_PHIMAXMSK;
            }
        }
    }
    if (retval != EPMHCRS_ERROR)
    {
        if (tiSeg >= 0)
        {
            ticks  = EpmHwe_CnvModuleClockUS2Ticks(tiSeg);
            retval = EpmHCrS_GetBufSegLen(phiAbs,(sint32)ticks, phiLen, stMode, ctBufRdIdxCpy);
        }
        else
        {
            ticks = EpmHwe_CnvModuleClockUS2Ticks (-tiSeg);
            retval = EpmHCrS_GetBufSegLen(phiAbs,-(sint32)ticks, phiLen, stMode, ctBufRdIdxCpy);
        }
    }
    // allow interruption
    EpmHCrS_RelsLockGap(&stLock);
    return(retval);
}
#endif

/*
 ***************************************************************************************************
 * EpmHCrS_GetPlsWidthMeasBufAry
 *
 * This function returns the minimum, maximum and average forward and reverse pulse width over
 * the last segment
 *
 * \param        ctBufRdIdx  Read index for the data buffer
 * \param        numPer      Number of periods from the crankshaft data buffer
 * \param        plsWidth[]  Array for minimum, maximum and average forward and reverse pulse width
 * \retval                   0 pulse width could be computed
 * \retval                   1 pulse width is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetPlsWidthMeasBufAry(sint16 ctBufRdIdx, sint16 numPer, uint32* plsWidth)
{
    __PRAGMA_USE__epm__nsync__InitRAM__x32__START
    static uint32   tiDgiPlsFwdMax = 0;
    static uint32   tiDgiPlsFwdMin = 0;
    static uint32   tiDgiPlsRvsMax = 0;
    static uint32   tiDgiPlsRvsMin = 0;
    __PRAGMA_USE__epm__nsync__InitRAM__x32__END
    uint32   tiDgiPlsFwdAvrg = 0;
    uint32   tiDgiPlsRvsAvrg = 0;
    uint32   tiDgiPlsFwdSum = 0;
    uint32   tiDgiPlsRvsSum = 0;
    uint32   tiActv2PasEdge;
    /* Copy of the buffer read index                                                              */
    sint16   idx;
    sint16   idxOld;
    sint16   idxNew;
    uint8    retval = 0;
    uint8    ctDgiPlsFwd = 0;
    uint8    ctDgiPlsRvs = 0;

    /* Check if the Number of periods from the crankshaft data buffer is less than data buffer size                               */
    if (numPer <= (sint16)LAST(EDGEINF))
    {
        /* Get required number of tooth widths from the crankshaft data buffer                     */
        idx = 0;
        while ((idx < numPer))
        {
           // Get buffer read indizes
           EpmHCrS_GetBufIdx(idx+1, idx, &idxOld, &idxNew, ctBufRdIdx);

           /* Ingnore timestamps at gap for computation of pulse width */
           if(EDGEINF[idxNew].gapNum == 0)
           {
               /* calculate pulse width */
               tiActv2PasEdge = (EDGEINF[idxNew].tiInactv - EDGEINF[idxNew].tiActv) & 0xFFFFFF;

               /* Check the direction of the current pulse in the buffer */
               if(EDGEINF[idxNew].stRot == EPMHCRS_ROT_RVS)
               {
                   /* update the min pusle width only if the current pulse is less than the previously
                    * calculated pulse width*/
                   if((tiActv2PasEdge < tiDgiPlsRvsMin)||(tiDgiPlsRvsMin == 0))
                   {
                       tiDgiPlsRvsMin = tiActv2PasEdge;
                   }
                   /* update the max pusle width only if the current pulse is greater than the previously
                    * calculated pulse width*/
                   if(tiActv2PasEdge > tiDgiPlsRvsMax)
                   {
                       tiDgiPlsRvsMax = tiActv2PasEdge;
                   }
                   /* Compute sum for calculation of average */
                   tiDgiPlsRvsSum += tiActv2PasEdge;
                   /* number of reverse pulses in the current segment */
                   ctDgiPlsRvs++;
               }
               /* */
               else
               {
                   /* update the min pusle width only if the current pulse is less than the previously
                    * calculated pulse width*/
                   if((tiActv2PasEdge < tiDgiPlsFwdMin)||(tiDgiPlsFwdMin == 0))
                   {
                       tiDgiPlsFwdMin = tiActv2PasEdge;
                   }
                   /* update the max pusle width only if the current pulse is greater than the previously
                      * calculated pulse width*/
                   if(tiActv2PasEdge > tiDgiPlsFwdMax)
                   {
                       tiDgiPlsFwdMax = tiActv2PasEdge;
                   }
                   /* Compute sum for calculation of average */
                   tiDgiPlsFwdSum += tiActv2PasEdge;
                   /* number of reverse pulses in the current segment */
                   ctDgiPlsFwd++;
               }
           }
           idx++;
        }

        /* calculate forward average pulse width if there was atleast one forward pulse */
        if(ctDgiPlsFwd > 0)
        {
            tiDgiPlsFwdAvrg = tiDgiPlsFwdSum/ctDgiPlsFwd;
        }

        /* calculate reverse average pulse width if there was atleast one reverse pulse */
        if(ctDgiPlsRvs > 0)
        {
            tiDgiPlsRvsAvrg = tiDgiPlsRvsSum/ctDgiPlsRvs;
        }
        plsWidth[0]=tiDgiPlsFwdMin;
        plsWidth[1]=tiDgiPlsFwdMax;
        plsWidth[2]=tiDgiPlsFwdAvrg;
        plsWidth[3]=tiDgiPlsRvsMin;
        plsWidth[4]=tiDgiPlsRvsMax;
        plsWidth[5]=tiDgiPlsRvsAvrg;
    }
    else
    {
        retval = EPMHCRS_ERROR;
    }
    return retval;
}

#if (EPM_VAR_SY == 22)
/*
 ***************************************************************************************************
 * EpmHCrS_GetEdgeInfAry
 *
 * This function returns the array of buffer elements of requested number of teeth from
 * crankshaft signal buffer
 *
 * \param        idxRd       Current RD_IDX at the point of calling the function
 * \param        numEdge     number of edges for which info is expected from crankshaft signal buffer.
 *                           FORD software shall make sure that number of edges shall not be greater than
 *                           CUSTOMERARRAYSIZEMAX
 * \param        edgeInfPtr  pointer to array of structure
 * \retval                   0 Buffer elements could be computed (anything other than 0 is TRUE)
 * \retval                   1 Buffer elements could not be computed
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetEdgeInfAry (sint16 idxRd, uint8 numEdge, EpmHCrS_EdgeInf_t *edgeInfPtr)
{
    uint8 idx;
    uint8 retval = 0;
    /* Check if the Number of periods from the crankshaft data buffer is less than data buffer size*/
    if(numEdge <= (uint8)LAST(EDGEINF))
    {
        for (idx = 0; idx < numEdge; idx++)
        {
            edgeInfPtr[idx] = (EDGEINF[idxRd]);
            idxRd--;
            if (idxRd < 0)
            {
                idxRd += (sint16)SIZE(EDGEINF);
            }
        }
    }
    else
    {
        retval = EPMHCRS_ERROR;
    }
    return retval;
}
#endif

/**
 ***************************************************************************************************
 *
 * Parameter:   tiSeg       Return Value. Reference to the segment time period in 50ns resolution
 *              diffInc          segment length based on number of teeth
 *              startIncAbs    start increment based on zero position related to the start of the angle clock
 *
 *  return      TRUE    segment time is valid
 *              FALSE   segment time is invalid
 *
 ***************************************************************************************************
 */
bool EpmHCrS_GetBufPerDAbs(sint32* tiSeg, uint16 diffInc, uint16 startIncAbs)
{

    sint16  idxRd;
    sint16  ctIncAbs;
    sint16  deltaInc;
    sint16  ctIncLvl;
    sint16  startIdx;
    sint16  endIdx;
    bool    retval = FALSE;

    if( //check if the parameters fit into the buffer
        (diffInc <= EPMHCRS_SIGBUF_MAX) &&
        (startIncAbs <= ((EPMHCRS_NUMINC * EPM_NUMCRSREVWCY)- 1))
      )
    {
        bool   stLock = FALSE;
        // prevent interruption
        EpmHCrS_GetLockGap(&stLock);
        // Get number of valid tooth times
        ctIncLvl = IDXLVL.ctIncLvl;
        // Get the actual index and increment counter related to the start of the angle clock
        idxRd = IDXLVL.ctBufRdIdx;//current index
        ctIncAbs =(sint16) EDGEINF[idxRd].ctInc ;// current increment counter
        deltaInc = ctIncAbs - (sint16)startIncAbs;// difference between the current position and the start point of the calculation
        if (deltaInc < 0)
        {
            deltaInc += (sint16)(EPMHCRS_NUMINC * EPM_NUMCRSREVWCY);
        }

        if ((deltaInc+(sint16)diffInc) < ctIncLvl)//check if the needed amount of teeth beginning from the start teeth are still in buffer
        {
            //calculate time between start index and end index in buffer
            startIdx = idxRd - deltaInc;
            if (startIdx < 0)
            {
                startIdx += (sint16)EPMHCRS_SIGBUF_MAX;
            }

            endIdx = startIdx - (sint16)diffInc;
            if (endIdx < 0)
            {
                endIdx += (sint16)EPMHCRS_SIGBUF_MAX;
            }

            *tiSeg = (sint32)((EDGEINF[startIdx].tiActv - EDGEINF[endIdx].tiActv) & EPMHCRS_SIGBUF_TIMAX);

            retval = TRUE;
        }
        // allow interruption
        EpmHCrS_RelsLockGap(&stLock);
    }
    return (retval);
}
