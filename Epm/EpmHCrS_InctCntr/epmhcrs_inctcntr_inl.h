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
  *    Administrative Information (automatically filled in by [N]estor)   *
  *************************************************************************
  *
  * $Filename__:$
  *
  * $Author____:$
  *
  * $Function__:$
  *
  *************************************************************************
  * $Repository:$
  * $User______:$
  * $Date______:$
  * $Class_____:$
  * $Name______:$
  * $Variant___:$
  * $Revision__:$
  * $Type______:$
  * $State_____:$
  *************************************************************************
  *
  * $FDEF______:$
  *
  *************************************************************************
  * Points to be taken into consideration when/if the C-module is modified:
  *
  * $LinkTo____:$
  *
  *************************************************************************
  * List Of Changes
  *
  * $History$
  *
  *************************************************************************
 </RBHead>*/


#ifndef  _EPMHCRS_INCTCNTR_INL_H
#define  _EPMHCRS_INCTCNTR_INL_H                    /* module identifier */



 /* Include Headerfiles                                                  */
 /* ===================                                                  */

#include "common.h"


 /************************************************************************/
 /*                 Module Internal Definitions                          */
 /************************************************************************/


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define EPMHCRS_GAPPOS_MSK 0xF000
#define EPMHCRS_ENGPOS_MSK 0x0FFF
#define EPMHCRS_GAPPOS_POS 12

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

 /* Inline Functions                                                                              */
 /* ====================================                                                          */

LOCAL_INLINE void   EpmHCrS_RstCntrPos (void);
LOCAL_INLINE void   EpmHCrS_RstCntrInc (void);
LOCAL_INLINE void   EpmHCrS_UpdateCntr (void);
LOCAL_INLINE void   EpmHCrS_CalcCntrInjStrtDly (void);
LOCAL_INLINE void   EpmHCrS_SetAbsCntr(void);
LOCAL_INLINE void   EpmHCrS_SetCntrAPT(void);
LOCAL_INLINE void   EpmHCrS_SetCntrPos(void);
LOCAL_INLINE void   EpmHCrS_SetCntrRef(void);
LOCAL_INLINE void   EpmHCrS_SetCntrInc(void);
LOCAL_INLINE void   EpmHCrS_UpdCntrGapShft(void);
LOCAL_INLINE void   EpmHCrS_IncGapPos(sint16 ctIncStrt);


/*  Exported Counters:
 ***************************
 *
 *  Counter Name               |   depend on               |   by
 *  ------------------------------------------------------------------------------------------
 *  EpmHCrS_ctAPTPos           |   EpmHCrS_ctRel           |   EpmHCrS_ctOffsRel2APT
 *                             |                           |
 *  EpmHCrS_ctIncPos           |   EpmHCrS_ctAPTPos        |   EpmHCrS_ctPosAry[], Bits  0-11
 *                             |                           |
 *  EpmHCrS_ctGapPos           |   EpmHCrS_ctAPTPos        |   EpmHCrS_ctPosAry[], Bits 12-15
 *                             |                           |
 *  EpmHCrS_ctGapRef           |   EpmHCrS_ctIncPos        |   EpmHCrS_ctIncGapDly[]
 *                             |   EpmHCrS_ctGapPos        |
 *                             |                           |
 *  EpmHCrS_ctIncStrt          |   EpmHCrS_ctIncPos        |   EpmHCrS_ctOffsPos2Strt
 *                             |   EpmHCrS_ctRel           |   EpmHCrS_ctOffsRel2Strt
 *                             |                           |
 *  EpmHCrS_cntrStrt2FirstInj  |                           |   
 *
 *
 *  Description of Counters:
 ***************************
 *
 * EpmHCrS_cntrStrt2FirstInj: Counter that counts the number of crank teeth travelled     
 *                            once the system starts to crank. It increments/decrements at   
 *                            every valid crank edge once the system starts to crank by  
 *                            one (virtual teeth correction for gap only in forward direction  
 *                            is considered).Counter would reset to ZERO when CoEng_st == COENG_RUNNING.  
 *  EpmHCrS_ctRel:          Free running counter, which is incremented/decremented at every edge 
 *                          by one (independent on possibly missing teeth at gaps)
 *                          Counter is updated also at reverse rotation.
 *  EpmHCrS_ctAPTPos:       HW counter with absolute position reference, which is
 *                          incremented/decremented at every edge by one but with absolute 
 *                          position reference.
 *                          EpmHCrS_ctAPTPos == 0 is always at same tooth (reference mark).
 *                          Counter is updated also at reverse rotation.
 *  EpmHCrS_ctIncPos:       Increment counter with absolute position reference, which is
 *                          incremented/decremented at every edge by number of virtual edges in
 *                          between.
 *                          EpmHCrS_ctIncPos == 0 is always at same tooth (reference mark).
 *                          Counter is updated also at reverse rotation.
 *  EpmHCrS_ctGapPos:       Gap counter with absolute position reference, which is incremented at
 *                          every new gap at tooth EPMHCRS_GAPDLY+1 after logical gap position by
 *                          one.
 *                          Example EPMHCRS_GAPDLY = 2: EpmHCrS_ctGapPos is changed from 0 to one
 *                          at tooth EpmHCrS_ctIncPos = 3. EpmHCrS_ctGapPos = 0 is the
 *                          number of the reference gap.
 *                          Counter is updated also at reverse rotation.
 *  EpmHCrS_ctGapRef:       Increment counter with relative position reference to actual gap.
 *                          At first tooth after gap EpmHCrS_ctGapRef has always the value -1,
 *                          at second tooth the value 0 and so on. The highest value of
 *                          EpmHCrS_ctGapRef is EPMHCRS_GAPDLY. The variation range
 *                          around gap is the range with constant value EpmHCrS_ctGapPos.
 *                          Counter is updated also at reverse rotation.
 *
 *  Example EPMHCRS_GAPDLY = 2, 60-2 crankshaft wheel:
 *  EpmHCrS_ctIncPos   :    0,  1,  2,  3, ...  , 59, 60, 61, 62,  63, ... ,115,116,119,  0
 *  EpmHCrS_ctGapRef   :    0,  1,  2,-55, ...  , -1,  0,  1,  2, -55, ... , -3, -2, -1,  0
 *  EpmHCrS_ctGapPos   :    0,  0,  0,  1, ...  ,  1,  1,  1,  1,   0, ... ,  0,  0,  0,  0
 *
 *
 *  EpmHCrS_ctIncStrt:      Increment counter with start reference, which is incremented
 *                          at every edge by number of virtual edges in between.
 *                          EpmHCrS_ctIncStrt == 0 is always at next edge after transition to
 *                          IGNEDGE. At synchronisation loss (e.g. reverse rotation) counter is
 *                          reinitialized to EPMHCRS_CTINCINIT.
 *
 *  First start:            State bef. Edge:     WAIT       IGNEDGE     IGNEDGE     IGNEDGE
 *                                                 V           V           V           V
 *                                                 |           |           |           |
 *                                                 V           V           V           V
 *                          State aft. Edge:    IGNEDGE     IGNEDGE     IGNEDGE     WAITGAP
 *                          EpmHCrS_ctIncStrt:     0           0           1           2
 *
 *  Restart:                State bef. Edge:     WAIT       IGNEDGE     WAITGAP     WAITGAP
 *                                                 V           V           V           V
 *                                                 |           |           |           |
 *                                                 V           V           V           V
 *                          State aft. Edge:    IGNEDGE     WAITGAP     WAITGAP     WAITGAP
 *                          EpmHCrS_ctIncStrt:     0           0           1           2
 *
 */



/***************************************************************************************************
 ***************************************************************************************************
 *
 *      Initialization and Reset
 *
 ***************************************************************************************************
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 *  EpmHCrS_RstCntrPos:
 *
 *  This functions resets all counters with absolute position reference and correlated offset
 *  values
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_RstCntrPos (void)
{
    // reset to position undefined
    EpmHCrS_ctOffsRel2APT = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctAPTPos      = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctIncPos      = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctGapPos      = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctGapRef      = EPMHCRS_POS_UNDEF;
    EpmHCrS_IfCntIncEngPos(EpmHCrS_ctIncPos);
}


/*
 ***************************************************************************************************
 *  EpmHCrS_RstCntrInc:
 *
 *  This function resets the increment counter with start reference and correlated offset values
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_RstCntrInc (void)
{
    EpmHCrS_ctDebEdge      = 0;
    EpmHCrS_ctGapDetn      = 0;
    // reset to start value
    EpmHCrS_ctIncStrt      = EPMHCRS_CTINCINIT;
    EpmHCrS_ctIncStrtOld   = EPMHCRS_CTINCINIT;
    // reset to position undefined
    EpmHCrS_ctOffsPos2Strt = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctOffsRel2Strt = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctSynInc       = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctSynGapPos    = EPMHCRS_POS_UNDEF;
    EpmHCrS_ctIncGap       = EPMHCRS_POS_UNDEF;
    // no phase shift demanded
    EpmHCrS_swtGapShft     = FALSE;
    //reset the counter used to calculate injection start delay
    //when maximum timeout duration has been exceeded on CrS signal
    if(EpmSeq_eveId == CRS_TIMEOUT)
    {
        EpmHCrS_cntrStrt2FirstInj = 0;
    }
    else
    {
        //do nothing
    }
}




/***************************************************************************************************
 ***************************************************************************************************
 *
 *      Counter Update at Main Operation
 *
 ***************************************************************************************************
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 *  EpmHCrS_UpdateCntr:
 *
 *  The free running counter EpmHCrS_ctRel is incremented/decremented by one according to
 *  actual rotation direction EpmHCrS_stRotDir.
 *  All other counters (with absolute position reference as well as with start reference
 *  are referred to EpmHCrS_ctRel.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_UpdateCntr (void)
{
    if (EpmHCrS_stRotDir == EPMHCRS_ROT_FWD)
    {
        // increment free running counter EpmHCrS_ctRel
        if (EpmHCrS_ctRel == EpmHCrS_numIncRealWcyLast)
        {
            EpmHCrS_ctRel = 0;
        }
        else
        {
            EpmHCrS_ctRel++;
        }
    }
    else
    {
        // decrement free running counter
        if (EpmHCrS_ctRel == 0)
        {
            EpmHCrS_ctRel = EpmHCrS_numIncRealWcyLast;
        }
        else
        {
            EpmHCrS_ctRel--;
        }
    }

    // calculate all counters with absolute position reference
    EpmHCrS_SetAbsCntr();
    // calculate counter with start reference
    EpmHCrS_SetCntrInc();
    // if necessary do phase shift to other gap
    EpmHCrS_UpdCntrGapShft();
    // calculates the counter for injection start delay
    EpmHCrS_CalcCntrInjStrtDly();
}

/*
 ***************************************************************************************************
 *  EpmHCrS_CalcCntrInjStrtDly:
 *
 *  This function calculates the counter EpmHCrS_cntrStrt2FirstInj for injection start delay.
 *  EpmHCrS_cntrStrt2FirstInj counts the number of crank teeth travelled once the system starts 
 *  to crank. Counter would start incrementing from the start of valid crank tooth.It 
 *  increments in the forward direction for every tooth and decrements in the reverse rotation   
 *  for every tooth and would reset to ZERO when CoEng_st == COENG_RUNNING.
 *  Gap correction for the counter is considered only in the forward direction.
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_CalcCntrInjStrtDly(void)
{
    sint32 ctIncTmp;
    ctIncTmp = EpmHCrS_cntrStrt2FirstInj;
    // reset the counter when injection released
    if(CoEng_st == COENG_RUNNING)
    {
        if(ctIncTmp != 0)
        {
            ctIncTmp = 0;
        }
        else
        {
        //do nothing
        }
    }
    else // increment or decrement counter for crank tooth
    {
        //increment counter in forward direction
        if(EpmHCrS_stRotDir == EPMHCRS_ROT_FWD)
        {
            ctIncTmp++;
            //at gaptooth after 1st gap found - only if CrS position known
            if(EpmHCrS_ctGapRef == EPMHCRS_ONEAFTGAP)
            {
                //at gaptooth after 1st gap found - only if CrS position known
                ctIncTmp += (sint32)EpmHCrS_numIncGapMiss;
            }
            else
            {
                //do nothing
            }
        }
        //decrement counter in reverse direction
        else if(EpmHCrS_stRotDir == EPMHCRS_ROT_RVS)
        {
            ctIncTmp--;
        }
        else
        {
           // do nothing
        }
        //check overflow for EpmHCrS_cntrStrt2FirstInj
        ctIncTmp = ((ctIncTmp >= MAXSINT16) ? MAXSINT16 : ((ctIncTmp <= MINSINT16) ? MINSINT16 : ctIncTmp));
    }
    EpmHCrS_cntrStrt2FirstInj = (sint16)ctIncTmp;
}


/*
 ***************************************************************************************************
 *  EpmHCrS_SetAbsCntr:
 *
 *  This function updates all counters with absolute position reference:
 *  - EpmHCrS_ctAPTPos is updated from EpmHCrS_ctRel according to offset EpmHCrS_ctOffsRel2APT.
 *  - EpmHCrS_ctIncPos and EpmHCrS_ctGapPos are extracted from transformation array
 *    EpmHCrS_ctPosAry[EpmHCrS_ctAPTPos].
 *  - EpmHCrS_ctGapRef is calculated from EpmHCrS_ctAPTPos and EpmHCrS_ctGapPos.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetAbsCntr(void)
{
    if (EpmHCrS_ctOffsRel2APT != EPMHCRS_POS_UNDEF)
    {
        // calculate EpmHCrS_ctAPTPos from EpmHCrS_ctRel
        EpmHCrS_SetCntrAPT();
        // calculate EpmHCrS_ctIncPos and EpmHCrS_ctGapPos from EpmHCrS_ctAPTPos
        EpmHCrS_SetCntrPos();
        // calculate EpmHCrS_ctGapRef from EpmHCrS_ctAPTPos and EpmHCrS_ctGapPos
        EpmHCrS_SetCntrRef();
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_SetCntrAPT:
 *
 *  This function updates the HW counter EpmHCrS_ctAPTPos from EpmHCrS_ctRel and offset
 *  EpmHCrS_ctOffsRel2APT.
 *
 * \param               : none
 * \return              : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetCntrAPT(void)
{
    sint16  ctAPTTmp =  EpmHCrS_ctRel + EpmHCrS_ctOffsRel2APT;
    // prevent overflow of counter
    if (ctAPTTmp >= EpmHCrS_numIncRealWcy)
    {
        ctAPTTmp -= EpmHCrS_numIncRealWcy;
    }
    EpmHCrS_ctAPTPos = ctAPTTmp;
}


/*
 ***************************************************************************************************
 *  EpmHCrS_SetCntrPos:
 *
 *  The function calculates EpmHCrS_ctIncPos and EpmHCrS_ctGapPos from EpmHCrS_ctAPTPos by
 *  extracting this information from transformation array EpmHCrS_ctPosAry
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetCntrPos(void)
{
    uint16  ctPosAry = EpmHCrS_ctPosAry[EpmHCrS_ctAPTPos];
    EpmHCrS_ctGapPos = (sint16)((ctPosAry & EPMHCRS_GAPPOS_MSK) >> EPMHCRS_GAPPOS_POS);
    EpmHCrS_ctIncPos = (sint16) (ctPosAry & EPMHCRS_ENGPOS_MSK);
    EpmHCrS_IfCntIncEngPos(EpmHCrS_ctIncPos);
}


/*
 ***************************************************************************************************
 *  EpmHCrS_SetCntrRef:
 *
 *  The function calculates EpmHCrS_ctGapRef from EpmHCrS_ctAPTPos and EpmHCrS_ctGapPos
 *  with additional information stored at initialization
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetCntrRef(void)
{
    sint16  ctRefTmp = EpmHCrS_ctAPTPos + EpmHCrS_ctIncGapDly[0];
    if (ctRefTmp >= EpmHCrS_numIncRealWcy)
    {
        ctRefTmp -= EpmHCrS_numIncRealWcy;
    }
    EpmHCrS_ctGapRef = ctRefTmp - EpmHCrS_ctIncGapDly[EpmHCrS_ctGapPos];
}


/*
 ***************************************************************************************************
 *  EpmHCrS_SetCntrInc:
 *
 *  This function updates EpmHCrS_ctIncStrt from EpmHCrS_ctIncPos if position known or otherwise
 *  from EpmHCrS_ctRel (in this case only values of EpmHCrS_ctIncStrt lower than
 *  EPMHCRS_NUMINCREALWCY are allowed). The value EpmHCrS_ctIncStrt from previous increment is
 *  stored at EpmHCrS_ctIncStrtOld
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetCntrInc(void)
{
    sint16  ctIncTmp;
    EpmHCrS_ctIncStrtOld = EpmHCrS_ctIncStrt;
    if (EpmHCrS_ctOffsPos2Strt != EPMHCRS_POS_UNDEF)
    {
        // calculate EpmHCrS_ctIncStrt from EpmHCrS_ctIncPos
        ctIncTmp =  EpmHCrS_ctIncPos + EpmHCrS_ctOffsPos2Strt;
        // prevent counter overflow
        if (ctIncTmp >= EpmHCrS_numIncWcy)
        {
            ctIncTmp -= EpmHCrS_numIncWcy;
        }
    }
    else if (EpmHCrS_ctOffsRel2Strt != EPMHCRS_POS_UNDEF)
    {
        // calculate EpmHCrS_ctIncStrt directly from EpmHCrS_ctRel
        ctIncTmp =  EpmHCrS_ctRel + EpmHCrS_ctOffsRel2Strt;
        // prevent counter overflow
        if (ctIncTmp >= EpmHCrS_numIncRealWcy)
        {
            ctIncTmp -= EpmHCrS_numIncRealWcy;
        }
    }
    else
    {
        // hold existing (initialization) value
        ctIncTmp = EpmHCrS_ctIncStrt;
    }
    EpmHCrS_ctIncStrt = ctIncTmp;
}




/***************************************************************************************************
 ***************************************************************************************************
 *
 *      Adaptation at Gap Position
 *
 ***************************************************************************************************
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  EpmHCrS_UpdCntrGapShft:
 *
 *  This function calculates the new offset EpmHCrS_ctOffsRel2APT in case of demanded
 *  synchronisation shift and updates all absolute position counters based on this new offset.
 *  The updated HW counter value EpmHCrS_ctAPTPos is written to HW address pointer and offset
 *  of EpmHCrS_ctOffsPos2Strt is compensated to avoid discontinuity in comparison to angle clock.
 *  The update demand for synchronisation shift is reset.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_UpdCntrGapShft(void)
{
    if (EpmHCrS_swtGapShft)
    {
        sint16  ctAPTUnCor     = EpmHCrS_ctAPTPos;
        // add synchronisation offset EpmHCrS_ctAPTDiff to EpmHCrS_ctOffsRel2APT
        EpmHCrS_ctOffsRel2APT += EpmHCrS_ctAPTDiff;
        EpmHCrS_ctOffsRel2APT %= EpmHCrS_numIncRealWcy;
        // update all counters with absolute position reference
        EpmHCrS_SetAbsCntr();
        // compensate shift of EpmHCrS_ctIncStrt according to angle clock
        EpmHCrS_CmpCntrInc(EpmHCrS_ctAPTPos, ctAPTUnCor);
        // set HW address pointer according to EpmHCrS_ctAPTPos
        EpmHAgClk_Gen_SetProfPtr(EpmHCrS_ctAPTPos);
        // reset update demand for synchronisation shift
        EpmHCrS_swtGapShft = FALSE;
    }
}



/***************************************************************************************************
 ***************************************************************************************************
 *
 *      Storage of Gap Position
 *
 ***************************************************************************************************
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *   EpmHCrS_IncGapPos:
 *
 *   Functions stores the position EpmHCrS_ctIncStrt continuously at gap position in exported
 *   variable EpmHCrS_ctIncGap
 *
 *   \param             : ctIncStrt - value of EpmHCrS_ctIncStrt at actual gap
 *   \return            : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_IncGapPos(sint16 ctIncStrt)
{
    EpmHCrS_ctIncGap = ctIncStrt;
}

#endif  // _EPMHCRS_INCTCNTR_INL_H
