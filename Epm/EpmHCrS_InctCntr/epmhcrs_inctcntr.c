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


 /* Include Headerfiles                                                  */
 /* ===================                                                  */

#include "common.h"
#include "epmhcrs_inctcntr_inf.h"


 /************************************************************************/
 /*                 Module Internal Definitions                          */
 /************************************************************************/



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


#if (EPMRRS_SY > 0)
// engine stop position
MEMLAY_USE_ENVRAM(sint16, EpmHCrS_ctAPTStopEnvRam);
#endif


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

 /* Inline Functions                                                                              */
 /* ====================================                                                          */


LOCAL_INLINE void EpmHCrS_FirstGapPos(sint16 ctSynInc);


/*  Exported Counters:
 ***************************
 *
 *  Counter Name               |   depend on               |   by
 *  ---------------------------------------------------------------------------------------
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
 *  Description of Counters:
 ***************************
 *
 * EpmHCrS_cntrStrt2FirstInj: Counter that counts the number of crank teeth travelled     
 *                            once the system starts to crank. It increments/decrements at   
 *                            every valid crank edge once the system starts to crank by  
 *                            one (virtual teeth correction for gap only in forward direction  *                            is considered).Counter would reset to ZERO when CoEng_st == COENG_RUNNING.  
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
 *  EpmHCrS_InctCntrInin
 *
 *  This function initializes the static variables for crankshaft increment counter
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_InctCntrInin (void)
{
    // reset relative free running counter
    EpmHCrS_ctRel = 0;
    // update increment and gap numbers of trigger wheel
    EpmHCrS_NumIncGap_Inin();
    // calculates counter set up information
    EpmHCrS_SetCntAry();
    // set absolute position counter values to undefined
    EpmHCrS_RstCntrPos();
    // set increment counter values to undefined
    EpmHCrS_RstCntrInc();
}


/*
 ***************************************************************************************************
 *  EpmHCrS_NumIncGap_Inin:
 *
 *  This Function updates increment and gap numbers of trigger wheel
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_NumIncGap_Inin(void)
{
    // number of gaps per working cycle
    EpmHCrS_numGapWcy         = (sint16)(EpmHCrS_numGap_Var * EPM_NUMCRSREVWCY);
    // number of increments per working cycle
    EpmHCrS_numIncWcy         = (sint16)(EpmHCrS_numInc_Var * EPM_NUMCRSREVWCY);
    // number of missing increments in gap
    EpmHCrS_numIncGapMiss     = (sint16)(EpmHCrS_numIncGap_Var - 1);
    // number of real increments per revolution
    EpmHCrS_numIncReal        = EpmHCrS_numInc_Var - (EpmHCrS_numGap_Var * EpmHCrS_numIncGapMiss);
    // number of real increments per working cycle
    EpmHCrS_numIncRealWcy     = (sint16)(EpmHCrS_numIncReal * EPM_NUMCRSREVWCY);
    // last value of real increment range per working cycle
    EpmHCrS_numIncRealWcyLast = EpmHCrS_numIncRealWcy - 1;
}



/*
 ***************************************************************************************************
 *  EpmHCrS_SetCntAry
 *
 *  This function calculates counter set up information (executed in initialization):
 *
 *  EpmHCrS_ctIncGapDly[ctGapPos]:  EpmHCrS_ctAPTPos[ctGapPos] - EPMHCRS_GAPDLY - 1
 *                                  Note: EpmHCrS_ctAPTPos[0] :  EpmHCrS_numIncRealWcy instead of
 *                                        zero used.
 *                                  Used for calculation of EpmHCrS_ctGapRef.
 *
 *  EpmHCrS_ctRealGapPos[ctGapPos]: EpmHCrS_ctAPTPos[ctGapPos]
 *
 *  EpmHCrS_stSymGap:               symmetry state of crankshaft wheel
 *                                  TRUE  - symmetrically distributed gaps
 *                                  FALSE - asymmetrically distributed gaps
 *
 *  EpmHCrS_numIncGap2GapMax        Maximum distance between two neighbouring gaps
 *
 *  EpmHCrS_ctPosAry[ctAPT]         Bit 0-11: EpmHCrS_ctIncPos[ctAPT]
 *                                  Transformation Array between hardware counter ctAPT and absolute
 *                                  increment counter EpmHCrS_ctIncPos. Both counters have
 *                                  value zero at reference mark (two teeth after gap 0)
 *
 *                                  Bit 12-15: EpmHCrS_ctGapPos[ctAPT]
 *                                  Transformation Array beween hardware counter ctAPT and gap
 *                                  position EpmHCrS_ctGapPos. EpmHCrS_ctGapPos has the number of
 *                                  the gap in a defined range around the gap: EpmHCrS_ctGapPos
 *                                  change to the next gap number at tooth EPMHCRS_GAPDLY + 2 after
 *                                  physical gap position.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_SetCntAry (void)
{
    // assign gap parameters of crankshaft
    {
        sint16  ctGapPos;
        sint16  ctRealGapPos  = 0;
        sint16  ctIncGapDly   = -(EPMHCRS_GAPDLY+1);

        for (ctGapPos = 1; ctGapPos <= EpmHCrS_numGap_Var; ctGapPos++)
        {
            sint16 ctGapMod          = ctGapPos % EpmHCrS_numGap_Var;
            sint16 numIncGap2Gap     = EpmHCrS_numIncGap2Gap_Var[ctGapMod];
            sint16 numIncRealGap2Gap = numIncGap2Gap - EpmHCrS_numIncGapMiss;

            ctIncGapDly      += numIncRealGap2Gap;
            ctRealGapPos     += numIncRealGap2Gap;
            // assign increment data arrays
            EpmHCrS_ctIncGapDly [ctGapPos] = ctIncGapDly;
            EpmHCrS_ctRealGapPos[ctGapPos] = ctRealGapPos;
            if (EPM_NUMCRSREVWCY == 2)
            {
                sint16  ctGapExt    = (ctGapPos + EpmHCrS_numGap_Var) % EpmHCrS_numGapWcy;
                // assign increment data arrays
                EpmHCrS_ctIncGapDly [ctGapExt] = ctIncGapDly  + EpmHCrS_numIncReal;
                EpmHCrS_ctRealGapPos[ctGapExt] = ctRealGapPos + EpmHCrS_numIncReal;
            }
            if (ctGapPos > 1)
            {
                sint16 ctGapModOld = (ctGapPos-1) % EpmHCrS_numGap_Var;
                // check for gap symmetry
                if (numIncGap2Gap != EpmHCrS_numIncGap2Gap_Var[ctGapModOld])
                {
                    EpmHCrS_stSymGap = FALSE;
                }
                // check for maximum increment distance beween gaps
                if (EpmHCrS_numIncGap2GapMax < numIncGap2Gap)
                {
                    EpmHCrS_numIncGap2GapMax = numIncGap2Gap;
                }
            }
            else
            {
                EpmHCrS_numIncGap2GapMax = numIncGap2Gap;
                EpmHCrS_stSymGap         = TRUE;
            }
        }
    }
    EpmHCrS_ctRealGapPos[0]   = 0;
    EpmHCrS_numIncGap2GapMax += 2;
    // assign values of transformation array EpmHCrS_ctPosAry
    {
        sint16  ctIncGapLast = EPMHCRS_GAPDLY;
        sint16  ctIncPos     = 0;
        uint16  ctGapEntry   = 0;
        sint16  ctIncReal;
        sint16  ctGapMod     = (sint16)(1 % EpmHCrS_numGap_Var);
        sint16  ctIncGapPos  = (sint16)(EpmHCrS_numIncGap2Gap_Var[ctGapMod] -
                                        EpmHCrS_numIncGap_Var - 1);
        for (ctIncReal = 0; ctIncReal < EpmHCrS_numIncRealWcy; ctIncReal++)
        {
            // build up array element from ctIncPos and ctGapEntry
            EpmHCrS_ctPosAry[ctIncReal] = (ctIncPos | (ctGapEntry << EPMHCRS_GAPPOS_POS));
            // ctIncGapLast is last value of ctIncPos for actual gap range
            if (ctIncPos == ctIncGapLast)
            {
                ctGapEntry    = (ctGapEntry + 1) % EpmHCrS_numGapWcy;
                // calculate ctIncGapLast for next gap range
                ctIncGapLast += EpmHCrS_numIncGap2Gap_Var[ctGapMod];
            }
            // ctIncGapPos is last value of ctIncPos before gap
            if (ctIncPos == ctIncGapPos)
            {
                ctGapMod     = (ctGapMod + 1) % EpmHCrS_numGap_Var;
                // calculate ctIncGapPos for next gap
                ctIncGapPos += EpmHCrS_numIncGap2Gap_Var[ctGapMod];
                // increase ctIncPos by number of gap teeth
                ctIncPos += EpmHCrS_numIncGap_Var;
            }
            else
            {
                ctIncPos++;
            }
        }
    }
}

#if (EPMRRS_SY > 0)

/*
 ***************************************************************************************************
 *  EpmHCrS_StoreStopPos:
 *
 *  This function stores the actual value of address pointer EpmHCrS_ctAPTPos to EnvRam
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */

void EpmHCrS_StoreStopPos(void)
{
    EpmHCrS_ctAPTStopEnvRam = EpmHCrS_ctAPTPos;
}

/*
 ***************************************************************************************************
 *  EpmHCrS_RestoreStopPos:
 *
 *  This function restores EnvRam value of EpmHCrS_ctAPTPos.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_RestoreStopPos(void)
{
    // reassign EnvRam value to HW counter EpmHCrS_ctAPTPos
    EpmHCrS_ctAPTPos = EpmHCrS_ctAPTStopEnvRam;
    // calculate offset EpmHCrS_ctAPTPos in relation to EpmHCrS_ctRel
    EpmHCrS_OffsCntrAPT();
    // calculate EpmHCrS_ctIncPos and EpmHCrS_ctGapPos and EpmHCrS_ctGapRef from EpmHCrS_ctAPTPos
    EpmHCrS_SetAbsCntr();
}

#endif


/***************************************************************************************************
 ***************************************************************************************************
 *
 *      Offset Calculation of Counter
 *
 ***************************************************************************************************
 ***************************************************************************************************
 */



 /*
 ***************************************************************************************************
 *  EpmHCrS_OffsCntrAPT:
 *
 *  The offset EpmHCrS_ctOffsRel2APT is calculated from initial value EpmHCrS_ctAPTPos and
 *  EpmHCrS_ctRel. EpmHCrS_ctOffsRel2APT is always positive and in counter range, hence overflow
 *  check at update of EpmHCrS_ctAPTPos can be realized more efficient.
 *
 * \param               : none
 * \return              : none
 ***************************************************************************************************
 */


void EpmHCrS_OffsCntrAPT(void)
{
    if (EpmHCrS_ctAPTPos != EPMHCRS_POS_UNDEF)
    {
        sint16  ctOffsRel2APT = EpmHCrS_ctAPTPos - EpmHCrS_ctRel;
        // constraint offset to counter range
        EpmHCrS_ctOffsRel2APT = (ctOffsRel2APT + EpmHCrS_numIncRealWcy) % EpmHCrS_numIncRealWcy;
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_OffsCntrInc:
 *
 *  As long as absolute position unknown (EpmHCrS_ctIncPos == EPMHCRS_POS_UNDEF)
 *  EpmHCrS_ctIncStrt is referred to EpmHCrS_ctRel and hence EpmHCrS_ctOffsRel2Strt is calculated
 *  from initial value EpmHCrS_ctIncStrt and EpmHCrS_ctRel. After position found EpmHCrS_ctIncStrt
 *  is referred to EpmHCrS_ctOffsPos2Strt and hence EpmHCrS_ctOffsPos2Strt is calculated from
 *  initial value EpmHCrS_ctIncStrt and EpmHCrS_ctIncPos.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_OffsCntrInc(void)
{
    // If position known and at tooth before gap, the angle clock is incremented only by one
    // tooth instead of three because of ignoring profile in this case (HW bug).
    // Hence position of EpmHCrS_ctIncStrt is shifted accordingly for compensation.
    sint16 ctIncInit = (sint16)((EpmHCrS_ctGapRef  == EPMHCRS_ONEBEFGAP) ? (-EpmHCrS_numIncGapMiss)
                                                                         :  EPMHCRS_CTINCINIT);
    sint16 ctIncStrt = (sint16)((EpmHCrS_ctIncStrt == EPMHCRS_CTINCINIT) ? (ctIncInit)
                                                                         :  EpmHCrS_ctIncStrt);

    if (EpmHCrS_ctIncPos != EPMHCRS_POS_UNDEF)
    {
        // calculate offset EpmHCrS_ctOffsPos2Strt
        sint16  ctOffsPos2Strt =  ctIncStrt - EpmHCrS_ctIncPos;
        EpmHCrS_ctOffsPos2Strt = (ctOffsPos2Strt + EpmHCrS_numIncWcy) % EpmHCrS_numIncWcy;
    }
    else
    {
        // calculate offset EpmHCrS_ctOffsRel2Strt
        sint16  ctOffsRel2Strt = ctIncStrt - EpmHCrS_ctRel;
        EpmHCrS_ctOffsRel2Strt = ((ctOffsRel2Strt+ EpmHCrS_numIncRealWcy) % EpmHCrS_numIncRealWcy);
    }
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
 *  EpmHCrS_CntrIncGapCorrn:
 *
 *  As long as crankshaft position is unknown (EpmHCrS_ctOffsPos2Strt == EPMHCRS_POS_UNDEF),
 *  EpmHCrS_ctIncStrt is referred directly to EpmHCrS_ctRel. Hence after gap found, increment
 *  correction has to be done manually for EpmHCrS_ctIncStrt and EpmHCrS_cntrStrt2FirstInj.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_CntrIncGapCorrn(void)
{
    if (EpmHCrS_ctOffsPos2Strt == EPMHCRS_POS_UNDEF)
    {
        // add missing gap increments (counter overflow here not possible)
        EpmHCrS_ctIncStrt += EpmHCrS_numIncGapMiss;
        //adjust the counter EpmHCrS_cntrStrt2FirstInj around the 1st GAP 
        EpmHCrS_cntrStrt2FirstInj += EpmHCrS_numIncGapMiss;
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_AdjCntrGap:
 *
 *  After identification of gap position (at second tooth after gap) the actual position counter
 *  are adjusted. In case of unknown gap position all absolute position counters EpmHCrS_ctAPTPos,
 *  EpmHCrS_ctIncPos and EpmHCrS_ctGapPos are set to zero. In case of known gap position all
 *  position counters are snapped to nearest gap (second tooth after gap selected by actual value
 *  of EpmHCrS_ctGapPos). Because in case of known position EpmHCrS_ctIncStrt is referred already to
 *  EpmHCrS_ctIncPos here a jump of EpmHCrS_ctIncPos has to be compensated at
 *  EpmHCrS_ctOffsPos2Strt.
 *  At end of function new value of EpmHCrS_ctAPTPos is set to HW address pointer.
 *
 *  \param              : none
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_AdjCntrGap (void)
{
    sint16 ctSynInc = EpmHCrS_ctIncStrt;
    // only at first start after initialization and if no stop position used
    if (EpmHCrS_ctOffsRel2APT == EPMHCRS_POS_UNDEF)
    {
        // set address counter to zero
        EpmHCrS_ctAPTPos = 0;
        // set HW address pointer according to EpmHCrS_ctAPTPos
        EpmHAgClk_Gen_SetProfPtr(0);
        // calculate EpmHCrS_ctIncPos and EpmHCrS_ctGapPos from EpmHCrS_ctAPTPos
        EpmHCrS_SetCntrPos ();
        // change reference of EpmHCrS_ctIncStrt from EpmHCrS_ctRel to EpmHCrS_ctIncPos
        EpmHCrS_OffsCntrInc();
    }
    else // snap counter to nearest gap at all other cases
    {
        sint16  ctAPTOld = EpmHCrS_ctAPTPos;
        // set EpmHCrS_ctAPTPos to second tooth after actual gap
        EpmHCrS_ctAPTPos    = EpmHCrS_SetAPT2Gap(EpmHCrS_ctGapPos);
        // set HW address pointer according to EpmHCrS_ctAPTPos
        EpmHAgClk_Gen_SetProfPtr(EpmHCrS_ctAPTPos);
        // calculate EpmHCrS_ctIncPos from EpmHCrS_ctAPTPos
        EpmHCrS_SetCntrPos();
        // compensate shift of EpmHCrS_ctIncStrt according to angle clock
        EpmHCrS_CmpCntrInc(EpmHCrS_ctAPTPos, ctAPTOld);
        // calculate ctSynInc from EpmHCrS_ctIncPos
        ctSynInc =  (EpmHCrS_ctIncPos + EpmHCrS_ctOffsPos2Strt) % EpmHCrS_numIncWcy;
    }
    // store increment counter value ctSynInc at prel. reference mark
    EpmHCrS_FirstGapPos(ctSynInc);
    // calculate offset EpmHCrS_ctAPTPos in relation to EpmHCrS_ctRel
    EpmHCrS_OffsCntrAPT();
    // calculate EpmHCrS_ctGapRef from EpmHCrS_ctIncPos and EpmHCrS_ctGapPos
    EpmHCrS_SetCntrRef ();
}


/*
 ***************************************************************************************************
 *  EpmHCrS_SetAPT2Gap:
 *
 *  This function is called at second tooth after gap to snap increment position to
 *  nearest gap. EpmHCrS_ctRealGapPos[ctGapPos]: value of HW counter EpmHCrS_ctAPTPos at second
 *  tooth after gap with number ctGapPos.
 *
 *  \param              : ctGapPos - gap number of the actual gap
 *  \return             : value of EpmHCrS_ctAPTPos at second tooth after this gap
 ***************************************************************************************************
 */


sint16 EpmHCrS_SetAPT2Gap(sint16 ctGapPos)
{
    // return value of EpmHCrS_ctAPTPos at second tooth after this gap
    return (EpmHCrS_ctRealGapPos[ctGapPos]);
}



/*
 ***************************************************************************************************
 *  EpmHCrS_SetGapShft:
 *
 *  This function is called from application SW after phase synchronisation shift is known.
 *  The desired number of real increments to shift is calculated and stored at EpmHCrS_ctAPTDiff for
 *  update at next edge interrupt. The update demand is indicated by EpmHCrS_swtGapShft = TRUE.
 *
 *  \param              : ctGapPos  - absolute number of gap, which has triggered transition
 *                                    to GAPFOUND
 *  \param              : ctGapShft - number of gaps to shift from EpmHCrS_ctSynGapPos to ctGapPos
 *
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_SetGapShft(sint16 ctGapPos, sint16* ctGapShft)
{
    if (ctGapPos != EpmHCrS_ctSynGapPos)
    {
        // calculate synchronisation shift
        sint16  ctAPTDiff   = EpmHCrS_ctRealGapPos[ctGapPos] -
                              EpmHCrS_ctRealGapPos[EpmHCrS_ctSynGapPos];
        EpmHCrS_ctAPTDiff   = (ctAPTDiff + EpmHCrS_numIncRealWcy) % EpmHCrS_numIncRealWcy;
        // calculate number of gaps to shift
        *ctGapShft = ((ctGapPos - EpmHCrS_ctSynGapPos) + EpmHCrS_numGapWcy) % EpmHCrS_numGapWcy;
        // indicate update demand for synchronisation shift
        EpmHCrS_ctSynGapPos = ctGapPos;
        EpmHCrS_swtGapShft  = TRUE;
    }
    else
    {
        *ctGapShft = 0;
    }
}



/*
 ***************************************************************************************************
 *  EpmHCrS_CmpCntrInc:
 *
 *  This function compensates shift of EpmHCrS_ctIncStrt according to angle clock and expected
 *  jump of EpmHCrS_ctIncPos if absolute position is adapted (e.g. by phase adaptation
 *  after absolute position found or at snapping to first gap. This function is only executed
 *  if EpmHCrS_ctIncStrt is referred to EpmHCrS_ctIncPos and compensates the discontinuity of this
 *  counter at adaptation. This function takes into account that actual angle clock step size,
 *  that is not influenced by adaptation of HW address pointer determines the value of
 *  EpmHCrS_ctIncStrt at the next increment, whereas the following values of EpmHCrS_ctIncStrt are
 *  following the adapted position.
 *
 *  \param              : ctAPTNew - adapted value of EpmHCrS_ctAPTPos
 *  \param              : ctAPTOld - value of EpmHCrS_ctAPTPos before adaptation
 *  \return             : none
 ***************************************************************************************************
 */


void EpmHCrS_CmpCntrInc(sint16 ctAPTNew, sint16 ctAPTOld)
{
    if (ctAPTNew != ctAPTOld)
    {
        // adding 1 at ctAPTOld and ctAPTNew takes into account lag of angle clock adaptation
        sint16 ctPosOld = (sint16)(EpmHCrS_ctPosAry[(ctAPTOld+1)%EpmHCrS_numIncRealWcy]
                                                                              & EPMHCRS_ENGPOS_MSK);
        sint16 ctPosNew = (sint16)(EpmHCrS_ctPosAry[(ctAPTNew+1)%EpmHCrS_numIncRealWcy]
                                                                              & EPMHCRS_ENGPOS_MSK);
        // adaptation of EpmHCrS_ctOffsPos2Strt will take effect at next increment
        sint16  ctOffsPos2Strt = (EpmHCrS_ctOffsPos2Strt + ctPosOld)  - ctPosNew;
        EpmHCrS_ctOffsPos2Strt = (ctOffsPos2Strt + EpmHCrS_numIncWcy) % EpmHCrS_numIncWcy;
    }
}



/***************************************************************************************************
 ***************************************************************************************************
 *
 *      Finding and Storage of Gap Position
 *
 ***************************************************************************************************
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  EpmHCrS_GetGapPos:
 *
 *  This function is called for asymmetrically distributed gaps at second detected gap and
 *  compares the distance between first and second gap with all available gap distances.
 *  If compatible distance found the gap counter EpmHCrS_ctGapPos is set accordingly.
 *  The search starts with actual gap to reduce effort in case of restart and to avoid the
 *  loss of phase information.
 *  If no compatible distance found, the gap counter EpmHCrS_ctGapPos is set to EPMHCRS_POS_UNDEF.
 *
 *  \param              : none
 *  \return             : bool - gap counter search result
 *                               TRUE:  gap position from valid distance deduced
 *                               FALSE: no valid distance found
 ***************************************************************************************************
 */


bool EpmHCrS_GetGapPos(void)
{
    sint16 ctGapMod;
    sint16 ctGapPos;
    // initialize result of gap counter search to EPMHCRS_POS_UNDEF
    sint16 ctGapPosFound =  EPMHCRS_POS_UNDEF;
    // number of gap to start search
    sint16 ctGapStrt     = (sint16)((EpmHCrS_ctGapPos != EPMHCRS_POS_UNDEF) ? EpmHCrS_ctGapPos : 0);
    // measured gap to gap distance
    sint16 ctDiff        =  EpmHCrS_ctIncStrt - EpmHCrS_ctIncGap;
    // brouse all possible gap positions
    for (ctGapPos = ctGapStrt; ctGapPos < (ctGapStrt+EpmHCrS_numGap_Var); ctGapPos++)
    {
        ctGapMod = ctGapPos % EpmHCrS_numGap_Var;
        // compare measured gap to gap distance with configured/calibrated distance
        if (ctDiff == EpmHCrS_numIncGap2Gap_Var[ctGapMod])
        {
            // assign number of gap found after overflow prevention
            ctGapPosFound = (ctGapPos % EpmHCrS_numGapWcy);
            break;
        }
    }
    // reassign found gap position to EpmHCrS_ctGapPos;
    EpmHCrS_ctGapPos = ctGapPosFound;
    // if no gap position found ctGapPosFound remains at EPMHCRS_POS_UNDEF
    return ((bool)(ctGapPosFound != EPMHCRS_POS_UNDEF));
}


/*
 ***************************************************************************************************
 *  EpmHCrS_FirstGapPos:
 *
 *  Function stores the position EpmHCrS_ctIncStrt and gap counter EpmHCrS_ctGapPos at gap position
 *  (second tooth after gap), where the transition of driver state in GAPFOUND is initiated.
 *
 *  \param              : ctSynInc - value of EpmHCrS_ctIncStrt at synchronisation gap
 *  \return             : none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_FirstGapPos(sint16 ctSynInc)
{
    EpmHCrS_ctSynInc    = ctSynInc;
    EpmHCrS_ctSynGapPos = EpmHCrS_ctGapPos;
    EpmHCrS_IncGapPos(ctSynInc);
}
