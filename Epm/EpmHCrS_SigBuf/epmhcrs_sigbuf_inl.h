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


#ifndef TWCOR_HIRES_SC
  #error >>>> 'TWCOR_HIRES_SC' not defined !
#endif

#ifndef CRS_TAA_SY
  #error >>>> 'CRS_TAA_SY' not defined !
#endif

#ifndef CRS_MIAP_SY
  #error >>>> 'CRS_MIAP_SY' not defined !
#endif



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define IDXLVL          EpmHCrS_SigBuf_s.EpmHCrS_IdxLvl_s
#define WR_IDX          EpmHCrS_SigBuf_s.EpmHCrS_IdxLvl_s.ctBufWrIdx
#define RD_IDX          EpmHCrS_SigBuf_s.EpmHCrS_IdxLvl_s.ctBufRdIdx
#define EDGEINF         EpmHCrS_SigBuf_s.EpmHCrS_EdgeInf_s
#define CT_TOUT         EpmHCrS_SigBuf_s.EpmHCrS_IdxLvl_s.ctTout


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
 * Function declaration
 ***************************************************************************************************
 */

LOCAL_INLINE void   EpmHCrS_UpdWrIdx(void);
LOCAL_INLINE void   EpmHCrS_CpyActvEdge2SigBuf(void);
LOCAL_INLINE void   EpmHCrS_CpyInActvEdge2SigBuf(void);
LOCAL_INLINE void   EpmHCrS_CpyTiActv2SigBuf(uint32 ti);
LOCAL_INLINE void   EpmHCrS_Cpy2SigBufGap(sint32 tiIncPer, uint8 gapNum, bool stFrstGapCor);
LOCAL_INLINE void   EpmHCrS_CpyTiInactv2SigBuf(uint32 ti);
LOCAL_INLINE void   EpmHCrS_CpyAg2SigBuf(uint32 phi);
LOCAL_INLINE void   EpmHCrS_CpyDir2SigBuf(uint8 stRot, uint8 stDir);
LOCAL_INLINE void   EpmHCrS_CpyGapNum2SigBuf(uint8 gapNum);
LOCAL_INLINE void   EpmHCrS_ClrGapNum(void);
LOCAL_INLINE void   EpmHCrS_CpyInc2SigBuf(sint16 ctInc);
LOCAL_INLINE void   EpmHCrS_CpyIncPos2SigBuf(sint16 ctIncPos);
LOCAL_INLINE void   EpmHCrS_CpySt2SigBuf(uint16 stDrv);
LOCAL_INLINE void   EpmHCrS_CpyErr2SigBuf(uint16 sigErr);
LOCAL_INLINE void   EpmHCrS_CpyToutCnt(uint8 ctTout);
LOCAL_INLINE void   EpmHCrS_UpdRdIdx(void);
LOCAL_INLINE void   EpmHCrS_UpdRdIdx4Gap(void);


/*
 ***************************************************************************************************
* EpmHCrS_UpdWrIdx
*
* This function increments the write index ctBufWrIdx to store new data, however the read index
* ctBufRdIdx will be incremented first after all data are written to the buffer.
* \param           none
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_UpdWrIdx(void)
{
    /* Increment the write index to store the new data of the current edge                        */
    IDXLVL.ctBufWrIdx++;
    if (IDXLVL.ctBufWrIdx >= EPMHCRS_SIGBUF_MAX)
    {
        IDXLVL.ctBufWrIdx = 0;
    }
}


/*
 ***************************************************************************************************
 * EpmHCrS_CpyActvEdge2SigBuf
 *
 * This function writes the information of active edge to signal buffer
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_CpyActvEdge2SigBuf(void)
{
    // Write rotation direction to signal buffer
    EpmHCrS_CpyDir2SigBuf(EpmHCrS_stRotDir, EpmHCrS_stDirEvln);
    // Write driver state to signal buffer
    EpmHCrS_CpySt2SigBuf(EpmHCrS_stSigMode);
    // Write error state to signal buffer
    EpmHCrS_CpyErr2SigBuf(EpmHCrS_stSigErr);
    // Write the angle stamp to signal buffer
    EpmHCrS_CpyAg2SigBuf (EpmHCrS_agActvEdge);
    // Copy the timeout counter to signal buffer
    EpmHCrS_CpyToutCnt(CT_TOUT);
    // Lock gap access to signal buffer during gap correction
    if (EpmHCrS_stGapSubState == ONEAFTGAP)
    {
        // activate gap lock
        EpmHCrS_stLockGap = TRUE;
    }
    // Unlock gap access to signal buffer if gap position not verified
    if (EpmHCrS_stGapSubState == GAP_NOTVERIFIED)
    {
        // deactivate gap lock
        EpmHCrS_stLockGap = FALSE;
    }

    if ((EpmHCrS_stOneAftGap) && (EpmHCrS_stSigMode == GAPFOUND))
    {
        // Fill the signal buffer at gap increments
        EpmHCrS_Cpy2SigBufGap(EpmHAgClk_tiIncPerBas, (uint8)(EpmHCrS_ctGapPos%EpmHCrS_numGap_Var), FALSE);
    }
    else
    {
        // Write increment counter with start reference to signal buffer
        EpmHCrS_CpyInc2SigBuf(EpmHCrS_ctIncStrt);
        // Write increment counter with position reference to signal buffer
        EpmHCrS_CpyIncPos2SigBuf(EpmHCrS_ctIncPos);
        // Write the time stamp of active edge to signal buffer
        EpmHCrS_CpyTiActv2SigBuf (EpmHCrS_tiActvEdge);
        // Clear the gap number from the signal buffer
        EpmHCrS_ClrGapNum();
    }
}


/*
 ***************************************************************************************************
 * EpmHCrS_CpyInActvEdge2SigBuf
 *
 * This function writes the information of inactive edge to signal buffer
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_CpyInActvEdge2SigBuf(void)
{
    // Write the time stamp of inactive edge to signal buffer
    EpmHCrS_CpyTiInactv2SigBuf (EpmHCrS_tiPasEdge);
}



/*
 ***************************************************************************************************
* EpmHCrS_CpyTiActv2SigBuf
*
* This function writes the timestamps of active edges to the crankshaft data buffer
* \param           ti           Timestamp
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_CpyTiActv2SigBuf(uint32 ti)
{
    /* Write the timestamp                                                                        */
    EDGEINF[WR_IDX].tiActv = ti & EPMHCRS_SIGBUF_TIMAX;
    /* Rising edge doesn't contain direction information (Non DGI)                                */
    if (Epm_SensTypCrS)
    {
        /* Mark the stamp of the rising edge as is invalid                                        */
        EDGEINF[WR_IDX].stInactv = BUFINFO_NOTUPDT;
    }
}

/*
 ***************************************************************************************************
* EpmHCrS_Cpy2SigBufGap
*
* This function writes the timestamps of the physical gap including the missing trigger to the
* crankshaft data buffer. This Function has to be called only at active edges.
* \param           ti           Time duration for the physical gap
* \param           gapNum       0: Gap number not determined (AMBI)
*                               1: First Gap
*                               2: Second Gap
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_Cpy2SigBufGap(sint32 tiIncPer, uint8 gapNum, bool stFrstGapCor)
{
    uint32 tiInc    = EDGEINF[RD_IDX].tiActv;           // time stamp of active edge
    sint16 ctInc    = EDGEINF[RD_IDX].ctInc;            // increment counter with start reference
    sint16 ctIncPos = EDGEINF[RD_IDX].ctIncPos;         // increment counter with abs. reference
    uint32 agActv   = EDGEINF[WR_IDX].agActv;           // Angle stamp before gap
    uint32 tiInActv = EDGEINF[WR_IDX].tiInactv;         // time stamp of inactive edge
    uint16 stDrv    = EDGEINF[WR_IDX].stDrv;            // Crankshaft driver state after gap
    uint16 sigErr   = 0;                                // Driver error state (can only be 0)
    uint8  stRot    = EDGEINF[WR_IDX].stRot;            // Rotation direction after gap
    uint8  stDir    = EDGEINF[WR_IDX].stDir;            // Rotation direction state after gap
    uint8  ctTout   = EDGEINF[WR_IDX].ctTout;           // Timeout counter after gap
    uint8  idx;

    for (idx = 0; idx < EpmHCrS_numIncGap_Var; idx++)
    {
        /* Calculate the virtual timestamps                                                       */
        tiInc = (tiInc + (uint32)tiIncPer) & EPMHCRS_SIGBUF_TIMAX;
        EpmHCrS_CpyTiActv2SigBuf(tiInc);
        /* Calculate the increment counter for the virtual increments                             */
        ctInc++;
        if (ctInc >= EpmHCrS_numIncWcy)
        {
            ctInc -= (sint16)EpmHCrS_numIncWcy;
        }
        /* Write the increment counter to the crankshaft buffer                                   */
        EpmHCrS_CpyInc2SigBuf(ctInc);
        /* Write the increment counter to the crankshaft buffer                                   */
        if (ctIncPos != EPMHCRS_POS_UNDEF)
        {
            ctIncPos++;
        }
        EpmHCrS_CpyIncPos2SigBuf(ctIncPos);
        /* Copy the crankshaft driver state for the virtual increments                            */
        EpmHCrS_CpySt2SigBuf(stDrv);
        /* Copy rotation direction and evaluation state                                           */
        EpmHCrS_CpyDir2SigBuf(stRot, stDir);
        /* Copy the CrS driver error state                                                        */
        EpmHCrS_CpyErr2SigBuf(sigErr);
        /* Copy the timeout counter                                                               */
        EpmHCrS_CpyToutCnt(ctTout);
        if (idx < (EpmHCrS_numIncGap_Var-1))
        {
            /* Write the gap number                                                               */
            EpmHCrS_CpyGapNum2SigBuf(gapNum);
            /* Clear angle stamp at active edge for gap increments                                */
            EpmHCrS_CpyAg2SigBuf (0);
            /* Clear time stamps at inactive edge for gap increments                              */
            EpmHCrS_CpyTiInactv2SigBuf(0);
            /* Increment the write index for the next virtual increment                           */
            EpmHCrS_UpdWrIdx();
        }
        else
        {
            /* Copy angle stamp at active edge to signal buffer                                   */
            EpmHCrS_CpyAg2SigBuf (agActv);
            /* Necessary for DG, if function called directly at tooth after gap                   */
            if (stFrstGapCor)
            {
                /* time stamp at inactive edge to signal buffer                                   */
                EpmHCrS_CpyTiInactv2SigBuf(tiInActv);
            }
            /* Clear the gap number from the signal buffer                                        */
            EpmHCrS_ClrGapNum();
        }
    }
    EpmHCrS_UpdRdIdx4Gap();
}


/*
 ***************************************************************************************************
* EpmHCrS_CpyTiInactv2SigBuf
*
* This function writes the timestamps of inactive edges to the crankshaft data buffer
* \param           ti           Timestamp
* \return          none
 ***************************************************************************************************
*/
LOCAL_INLINE void EpmHCrS_CpyTiInactv2SigBuf(uint32 ti)
{
    /* Write the timestamp                                                                        */
    EDGEINF[WR_IDX].tiInactv = ti & EPMHCRS_SIGBUF_TIMAX;
    /* Rising edge contains direction information  (DGI)                                          */
    if (Epm_SensTypCrS != DGI)
    {
        /* mark the stamp of the rising edge as valid                                             */
        EDGEINF[WR_IDX].stInactv = BUFINFO_OK;
    }
}

/*
 ***************************************************************************************************
* EpmHCrS_CpyAg2SigBuf
*
* This function writes the anglestamps of falling edges to the crankshaft data buffer
* \param           phi          Anglestamp
* \return          none
 ***************************************************************************************************
*/
LOCAL_INLINE void EpmHCrS_CpyAg2SigBuf(uint32 phi)
{
    /* Write the anglestamp                                                                       */
    EDGEINF[WR_IDX].agActv = phi;
}

/*
 ***************************************************************************************************
* EpmHCrS_CpyDir2SigBuf
*
* This function writes the status of the rotation direction and direction evaluation to the
* crankshaft data buffer
* \param           stRot        Status of the rotation direction
* \param           stDir        Status of the direction evaluation
* \return          none
 ***************************************************************************************************
*/
LOCAL_INLINE void EpmHCrS_CpyDir2SigBuf(uint8 stRot, uint8 stDir)
{
    /* Write the status of rotation direction                                                     */
    EDGEINF[WR_IDX].stRot = stRot;
    /* Write the status of direction evaluation                                                   */
    EDGEINF[WR_IDX].stDir = stDir;
}

/*
 ***************************************************************************************************
* EpmHCrS_CpyGapNum2SigBuf
*
* This function writes the gap number to the crankshaft data buffer
* \param           gapNum       0: Gap number not determined
*                               1: First Gap
*                               2: Second Gap
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_CpyGapNum2SigBuf(uint8 gapNum)
{
    /* Write the gap number                                                                       */
    EDGEINF[WR_IDX].gapNum = (uint8)(1 << gapNum);
}

/*
 ***************************************************************************************************
* EpmHCrS_ClrGapNum
*
* This function clears the gap number from the crankshaft data buffer
* \param           none
* \return          none
 ***************************************************************************************************
*/
LOCAL_INLINE void EpmHCrS_ClrGapNum(void)
{
    /* Clear the gap number                                                                       */
    EDGEINF[WR_IDX].gapNum = 0;
}


/*
 ***************************************************************************************************
* EpmHCrS_CpyInc2SigBuf
*
* This function writes the increment counter to the crankshaft data buffer
* \param           ctInc        Increment counter
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_CpyInc2SigBuf(sint16 ctInc)
{
    /* Write the increment counter to the data buffer                                             */
    EDGEINF[WR_IDX].ctInc = ctInc;
}


/*
 ***************************************************************************************************
* EpmHCrS_CpyIncEngPos2SigBuf
*
* This function writes the increment counter to the crankshaft data buffer
* \param           ctIncPos        Increment counter for DGI functionality
* \return          none
 ***************************************************************************************************
*/
LOCAL_INLINE void EpmHCrS_CpyIncPos2SigBuf(sint16 ctIncPos)
{
    /* Write the increment counter to the data buffer                                             */
    EDGEINF[WR_IDX].ctIncPos = ctIncPos;
}


/*
 ***************************************************************************************************
* EpmHCrS_CpySt2SigBuf
*
* This function writes the current crankshaft driver  state to the crankshaft data buffer
* \param           stDrv        current crankshaft driver  state
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_CpySt2SigBuf(uint16 stDrv)
{
    /* Write the increment counter to the data buffer                                             */
    EDGEINF[WR_IDX].stDrv = stDrv;
}

/*
 ***************************************************************************************************
* EpmHCrS_CpyErr2SigBuf
*
* This function writes the errors on the crankshaft signal to the crankshaft data buffer
* \param           stSigErr     CrS driver error state
* \return          none
 ***************************************************************************************************
*/
LOCAL_INLINE void EpmHCrS_CpyErr2SigBuf(uint16 sigErr)
{
    /* Write the CrS driver error state to the crankshaft data buffer                             */
    EDGEINF[WR_IDX].sigErr = sigErr;
}


/*
 ***************************************************************************************************
* EpmHCrS_CpyToutCnt
*
* This function writes the timeout counter to the crankshaft data buffer
* \param           ctTout       timeout counter
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_CpyToutCnt(uint8 ctTout)
{
    EDGEINF[WR_IDX].ctTout = ctTout;
}



/*
 ***************************************************************************************************
* EpmHCrS_UpdRdIdx
*
* This function updates in case of a normal increment the read index and the fill level of the
* crankshaft data buffer
* \param           none
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_UpdRdIdx(void)
{
    sint16 ctIncLvl;
    /* Update the read index of the crankshaft data buffer. Buffer is accessible now              */
    IDXLVL.ctBufRdIdx = IDXLVL.ctBufWrIdx;
    /* Increment the data buffer fill level (has to be done after increment of read index)        */
    if ((EpmHCrS_stSigMode == GAPFOUND)     ||
        (EpmHCrS_stSigMode == KEEPDGISYNC)  ||
        (EpmHCrS_stSigMode == WAITGAP)      ||
        (EpmHCrS_stSigMode == VERIFYGAP)    ||
        (EpmHCrS_stSigMode == AMBIGAP))
    {
        ctIncLvl = IDXLVL.ctIncLvl;
        if (ctIncLvl <= (sint16)(LAST(EDGEINF)))
        {
            ctIncLvl++;
            IDXLVL.ctIncLvl = ctIncLvl;
        }
    }
}

/*
 ***************************************************************************************************
* EpmHCrS_UpdRdIdx4Gap
*
* This function updates in case of a physical gap the read index and the fill level of the
* crankshaft data buffer
* \param           none
* \return          none
 ***************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_UpdRdIdx4Gap(void)
{
    /* Update the read index of the crankshaft data buffer. Buffer is accessible now              */
    sint16 ctBufRdIdx = IDXLVL.ctBufWrIdx - 1;
    sint16 ctIncLvl   = IDXLVL.ctIncLvl;
    if (ctBufRdIdx < 0)
    {
        ctBufRdIdx += (sint16)EPMHCRS_SIGBUF_MAX;
    }
    IDXLVL.ctBufRdIdx = ctBufRdIdx;
    /* Increment the data buffer fill level                                                       */
    if (ctIncLvl <= (sint16)LAST(EDGEINF))
    {
        /* Increment the data buffer fill level                                                   */
        ctIncLvl += EpmHCrS_numIncGapMiss;
        /* Check if data buffer fill level is exceeded                                            */
        if (ctIncLvl > (sint16)LAST(EDGEINF))
        {
            /* Set the max fill level of the data buffer                                          */
            ctIncLvl = SIZE(EDGEINF);
        }
        IDXLVL.ctIncLvl = ctIncLvl;
    }
}
