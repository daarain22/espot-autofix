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


#ifndef     _EPMHCRS_STMAC_INL_H
#define     _EPMHCRS_STMAC_INL_H                    /* module identifier */



 /* Include Headerfiles                                                  */
 /* ===================                                                  */

#include "common.h"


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


LOCAL_INLINE void EpmHCrS_RstStMac (void);
LOCAL_INLINE void EpmHCrS_GetIncPerHist (void);
LOCAL_INLINE bool EpmHCrS_CheckPosOneAftGap (void);
LOCAL_INLINE bool EpmHCrS_CheckPosTwoAftGap (void);
LOCAL_INLINE void EpmHCrS_GapSubState (void);
LOCAL_INLINE bool EpmHCrS_MonitorGAP (void);
LOCAL_INLINE void EpmHCrS_stMacMainFct (EpmSeq_EveId_t*  EventId);



/*
****************************************************************************************************
* EpmHCrS_RstStMac
*
* This function resets all static variables of driver state machine
*
* \param           none
* \return          none
****************************************************************************************************
*/

LOCAL_INLINE void EpmHCrS_RstStMac (void)
{
    // initialize increment periods
    EpmHCrS_tiPerTnACC     = 0;
    EpmHCrS_tiPerTn        = 0;
    EpmHCrS_tiPerTn_1      = 0;
    EpmHCrS_tiPerTn_2      = 0;
    // initialize state variables
    EpmHCrS_stKeepDGISync  = FALSE;
    EpmHCrS_stDisblNewSync = FALSE;
    // reset CrS driver state machine
    EpmHCrS_stSigMode      = WAITSIG;
    EpmHCrS_stGapSubState  = GAPSEARCH;
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetIncPerHist
 *
 * This function provides history of increment periods
 *
 *
 * \param           none
 * \retval          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_GetIncPerHist (void)
{
    EpmHCrS_tiPerTn_2 = EpmHCrS_tiPerTn_1;
    EpmHCrS_tiPerTn_1 = EpmHCrS_tiPerTn;
    EpmHCrS_tiPerTn   = (sint32)(EpmHCrS_tiActv2ActvEdge & 0xFFFFFF);
}



/*
 ***************************************************************************************************
 * EpmHCrS_CheckPosOneAftGap
 *
 * This function calculates gap criterion 1. At restart gap criterion 1 can be replaced by tooth
 * position after gap indicated by EpmHCrS_stOneAftGap
 *
 * \param           none
 * \retval          TRUE  actual position is first edge after gap
 *                  FALSE actual position is not first edge after gap
 ***************************************************************************************************
 */

LOCAL_INLINE bool EpmHCrS_CheckPosOneAftGap (void)
{
    sint32  tiGapCrit1 = (EpmHCrS_tiPerTn_1 * EpmHCrS_facGapCrit1) >> EPMCRS_FACPLAUSRES;
    bool    stGapCrit1 = (bool)(EpmHCrS_tiPerTn > tiGapCrit1);

    return (stGapCrit1 || EpmHCrS_stOneAftGap);
}


/*
 ***************************************************************************************************
 * EpmHCrS_CheckPosTwoAftGap
 *
 * This function calculates gap criterion 2. At restart gap criterion 2 cannot be replaced by tooth
 * position after gap indicated by EpmHCrS_stTwoAftGap
 *
 * \param           none
 * \retval          TRUE  actual position is second edge after gap
 * \retval          FALSE actual position is not second edge after gap
 ***************************************************************************************************
 */

LOCAL_INLINE bool EpmHCrS_CheckPosTwoAftGap (void)
{
    sint32  tiGapCrit2 = (EpmHCrS_tiPerTn + EpmHCrS_tiPerTn_2);
            tiGapCrit2 = (tiGapCrit2 * EpmHCrS_facGapCrit2) >> EPMCRS_FACPLAUSRES;
    return ((bool)(EpmHCrS_tiPerTn_1 > tiGapCrit2));
}


/*
 ***************************************************************************************************
 * EpmHCrS_GapSubState
 *
 * This function controls the gap search. The different stages of gap detection are indicated
 * by substate EpmHCrS_stGapSubState. The gap search starts at EpmHCrS_stGapSubState == GAPSEARCH.
 * In this state continuously is checked for first gap criterion (EpmHCrS_CheckPosOneAftGap)
 * at first tooth after gap. If acknowledged (EpmHCrS_stGapSubState = ONEAFTGAP) the gap correction
 * of angle clock is prepared and the second gap criterion is checked at second tooth after gap.
 * If second gap criterion confirms first gap criterion the substate EpmHCrS_stGapSubState is set
 * to TWOAFTGAP. If not the first gap criterion is checked continuously again.
 * If first gap criterion fullfilled (state ONEAFTGAP_AGAIN) there is no further preparation
 * of angle clock necessary. If not, EpmHCrS_stGapSubState is set to GAP_NOTVERIFIED (preparation
 * of angle clock has to be undone).
 * The corresponding gap correction of angle clock is done at function EpmHAgClk_Gen_AgClkCorrn,
 * which is coupled directly to substate EpmHCrS_stGapSubState
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_GapSubState (void)
{
    // first gap criterion complied (assumed position one tooth after gap)
    if ((EpmHCrS_stGapSubState == ONEAFTGAP) || (EpmHCrS_stGapSubState == ONEAFTGAP_AGAIN))
    {
        // check second gap criterion
        if (EpmHCrS_CheckPosTwoAftGap())
        {
            // position at second tooth after gap is verified
            EpmHCrS_stGapSubState = TWOAFTGAP;
        }
        else
        {
            // check again first gap criterion
            if (EpmHCrS_CheckPosOneAftGap())
            {
                // position one tooth after gap is indicated again
                EpmHCrS_stGapSubState = ONEAFTGAP_AGAIN;
            }
            else
            {
                // gap position could not be verified
                EpmHCrS_stGapSubState = GAP_NOTVERIFIED;
            }
        }
    }
    else
    {
        // check first gap criterion resp. known position of absolute counter
        if (EpmHCrS_CheckPosOneAftGap())
        {
            // position is assumed to be first tooth after gap
            EpmHCrS_stGapSubState = ONEAFTGAP;
        }
        else
        {
            // at all other teeth EpmHCrS_stGapSubState is GAPSEARCH
            EpmHCrS_stGapSubState = GAPSEARCH;
        }
    }
    // position relative to gap from gap criteria
    EpmHCrS_stOneAftGap = (bool)(EpmHCrS_stGapSubState == ONEAFTGAP);
    EpmHCrS_stTwoAftGap = (bool)(EpmHCrS_stGapSubState == TWOAFTGAP);
}

/*
 ***************************************************************************************************
 * EpmHCrS_MonitorGAP
 *
 * This function checks for the gap position and controls the adaptation of dynamical timeout
 * factor at gap
 *
 * \param           EventId
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE bool EpmHCrS_MonitorGAP (void)
{
    bool stGapNotVerified = FALSE;
    // execution only between EPMHCRS_TWOBEFGAP and highest value of EpmHCrS_ctGapRef
    if (EpmHCrS_ctGapRef >= EPMHCRS_TWOBEFGAP)
    {
        // get history of increment durations (preparation for gapcrit2 evaluation)
        EpmHCrS_GetIncPerHist();
        if (EpmHCrS_ctGapRef == EPMHCRS_TWOBEFGAP)
        {
            // change timeout factor to gap value
            EpmHCrS_SetToutGap ();
        }
        else if (EpmHCrS_ctGapRef == EPMHCRS_ONEBEFGAP)
        {
            // change timeout factor back to normal increment value
            EpmHCrS_SetToutInc ();
        }
        else if (EpmHCrS_stTwoAftGap)
        {
            // if gap criterion 2 complied
            if (EpmHCrS_CheckPosTwoAftGap ())
            {
                // store increment counter EpmHCrS_ctIncStrt at gap
                EpmHCrS_IncGapPos(EpmHCrS_ctIncStrt);
            }
            else
            {
                // gap not found at the expected position
                stGapNotVerified = TRUE;
            }
        }
        else
        {
            // to avoid misra warning
        }
    }
    return (stGapNotVerified);
}



/*
 **************************************************************************************************
 * EpmHCrS_stMacMainFct
 *
 * This is the main function of driver state machine. Here all actiones immediately coupled with
 * different driver states are executed. The driver state varible EpmHCrS_stSigMode communicates
 * the state of crankshaft synchronisation to the application SW
 *
 *
 * \param           EventId: Id of possible events occurred
 * \return          none
 **************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_stMacMainFct (EpmSeq_EveId_t*  EventId)
{
    // position relative to gap
    EpmHCrS_stOneAftGap = (bool)(EpmHCrS_ctGapRef == EPMHCRS_ONEAFTGAP);
    EpmHCrS_stTwoAftGap = (bool)(EpmHCrS_ctGapRef == EPMHCRS_TWOAFTGAP);

    switch (EpmHCrS_stSigMode)
    {
        case HALT:
            // wait until state change to WAITSIG
            break;

        // wait until next edge after EpmHCrS_tiSigWait_C
        case WAITSIG:

            // set static timeout interrupt for engine stop detection
            EpmHCrS_SetStatToutIntrpt();
            // if transition to DISBLNEWSYNC requested
            if (EpmHCrS_stDisblNewSync)
            {
                // state transition to DISBLNEWSYNC:
                EpmHCrS_stSigMode = DISBLNEWSYNC;
            }
            else
            {
                if (EpmHCrS_tiIgnSig != 0)
                {
                    // state transition to IGNTIME:
                    *EventId          = CRS_IGNTIME;
                    EpmHCrS_stSigMode = IGNTIME;
                }
                else
                {
                    // state transition to DEBEDGE:
                    *EventId          = CRS_DEBEDGE;
                    EpmHCrS_stSigMode = DEBEDGE;
                }
            }
            break;

        // ignore CrS edges until time EpmHCrS_tiIgnSig is over
        case IGNTIME:

            // get history of increment durations
            EpmHCrS_GetIncPerHist();
            // measure time duration at this state (accumulate increment periods)
            EpmHCrS_tiPerTnACC += EpmHCrS_tiPerTn;
            // if threshold exceeded leave this state
            if (EpmHCrS_tiPerTnACC >= EpmHCrS_tiIgnSig)
            {
                // state transition to DEBEDGE:
                *EventId          = CRS_DEBEDGE;
                EpmHCrS_stSigMode = DEBEDGE;
            }
            break;

        // ignore EpmHCrS_numDebInc CrS edges
        case DEBEDGE:

            // get history of increment durations (preparation for gapcrit2 evaluation)
            EpmHCrS_GetIncPerHist();

            if (EpmHCrS_ctDebEdge == 0)
            {
                // enable dynamic timeout interrupt
                EpmHCrS_EnaPlausHiIntrpt();
                // indicate running DPLL
                EpmHAgClk_Gen_SetAgClkState(TRUE);
                // assign APT-HW-pointer
                EpmHAgClk_Gen_SetProfPtr(EpmHCrS_ctAPTPos);
                // start EpmHCrS_ctIncStrt with next active edge
                EpmHCrS_OffsCntrInc();
            }
            // measure number of edges at this state
            EpmHCrS_ctDebEdge++;
            // if threshold exceeded leave this state
            if (EpmHCrS_ctDebEdge >= EpmHCrS_numDebInc)
            {
                #if (EPM_KEEPDGISYNC_SC == 1)
                // if transition to DISBLNEWSYNC requested and absolute position known
                if ((EpmHCrS_stKeepDGISync) && (EpmHCrS_ctGapRef != EPMHCRS_POS_UNDEF))
                {
                    // Do not enable dynamical interrupt
                    EpmHCrS_DiPlausHiIntrpt();
                    // Only ATOM based timeout must be enabled with max timeout period
                    EpmHCrS_SetTiTout(EpmHCrS_tiToutKeepDGISync_C);
                    // state transition to KEEPDGISYNC:
                    *EventId          = CRS_KEEPDGI;
                    EpmHCrS_stSigMode = KEEPDGISYNC;
                }
                else
                #endif
                {
                    // state transition to WAITGAP:
                    *EventId          = CRS_WAITGAP;
                    EpmHCrS_stSigMode = WAITGAP;
                }
            }

            break;

        // wait for first gap at CrS wheel (gap position assumed as unknown)
        case WAITGAP:
        // verify expected gap position at CrS wheel (gap position assumed as known)
        case VERIFYGAP:

            // check maximum number of increments possible without gap occurred
            if (EpmHCrS_ctGapDetn <= EpmHCrS_numIncGap2GapMax)
            {
                // measure number of edges at this state
                EpmHCrS_ctGapDetn++;
                // get history of increment durations (preparation for gapcrit2 evaluation)
                EpmHCrS_GetIncPerHist();
                // determine substates of gap localization
                EpmHCrS_GapSubState();
                // control angle clock correction dependent on substates
                EpmHAgClk_Gen_AgClkCorrn(1);
                // if second tooth after gap detected
                if (EpmHCrS_stGapSubState == TWOAFTGAP)
                {
                    // add missing gap increments at EpmHCrS_ctIncStrt if gap detected first time
                    EpmHCrS_CntrIncGapCorrn();
                    // in case of symmetrical gap distribution
                    if (EpmHCrS_stSymGap)
                    {
                        // adjust all counters at preliminary reference mark (later shift possible)
                        EpmHCrS_AdjCntrGap();
                        // fill missing gap entries at signal buffer
                        EpmHCrS_FrstGapCorSigBuf((uint8)(EpmHCrS_ctGapPos%EpmHCrS_numGap_Var));
                        // set dynamical timeout factor for normal increment
                        EpmHCrS_SetToutInc ();
                        // state transition to GAPFOUND:
                        *EventId          = CRS_GAPFOUND;
                        EpmHCrS_stSigMode = GAPFOUND;
                    }
                    else
                    {
                        // store increment counter EpmHCrS_ctIncStrt at gap
                        EpmHCrS_IncGapPos(EpmHCrS_ctIncStrt);
                        // reset increment counter for gap detection
                        EpmHCrS_ctGapDetn = 0;
                        // state transition to AMBIGAP:
                        *EventId          = CRS_WAITGAP;
                        EpmHCrS_stSigMode = AMBIGAP;
                    }
                }
                else
                {
                    // Set actual and old SYN_T value in NUTC register of DPLL to one
                    // to avoid dynamical timeout at gap if start position shifted
                    EpmHAgClk_Gen_RstSynT();
                }
            }
            else
            {
                // reset CrS driver with new setup of interrupt system
                EpmHCrS_RstDrvSigErr(EPMHCRS_NOGAP_POS, TRUE);
                // set event ID of crankshaft signal error
                *EventId = CRS_SIGERR;
            }
            break;

        // asymmetrically distributed gaps, first gap found
        case AMBIGAP:

            // check maximum number of increments possible without gap occurred
            if (EpmHCrS_ctGapDetn <= EpmHCrS_numIncGap2GapMax)
            {
                // measure number of edges at this state
                EpmHCrS_ctGapDetn++;
                // get history of increment durations (preparation for gapcrit2 evaluation)
                EpmHCrS_GetIncPerHist();
                // determine substates of gap localization
                EpmHCrS_GapSubState();
                // control angle clock correction dependent on substates
                EpmHAgClk_Gen_AgClkCorrn(2);
                // if second tooth after gap detected (preliminary reference mark)
                if (EpmHCrS_stGapSubState == TWOAFTGAP)
                {
                    // add missing gap increments at EpmHCrS_ctIncStrt if gap detected first time
                    EpmHCrS_CntrIncGapCorrn();
                    // determine gap position EpmHCrS_ctGapPos from distance to first gap
                    if (EpmHCrS_GetGapPos())
                    {   // if valid gap position found
                        // adjust all counters at preliminary reference mark (later shift possible)
                        EpmHCrS_AdjCntrGap();
                        // fill missing gap entries at signal buffer
                        EpmHCrS_FrstGapCorSigBuf((uint8)(EpmHCrS_ctGapPos%EpmHCrS_numGap_Var));
                        // set dynamical timeout factor for normal increment
                        EpmHCrS_SetToutInc ();
                        // state transition to GAPFOUND:
                        *EventId          = CRS_GAPFOUND;
                        EpmHCrS_stSigMode = GAPFOUND;
                    }
                    else
                    {
                        // reset CrS driver with new setup of interrupt system
                        EpmHCrS_RstDrvSigErr(EPMHCRS_AMBIGAPS_POS, TRUE);
                        // set event ID of crankshaft signal error
                        *EventId = CRS_SIGERR;
                    }
                }
                else
                {
                    // Set actual and old SYN_T value in NUTC register of DPLL to one
                    // to avoid dynamical timeout at gap if start position shifted
                    EpmHAgClk_Gen_RstSynT();
                }
            }
            else
            {
                // reset CrS driver with new setup of interrupt system
                EpmHCrS_RstDrvSigErr(EPMHCRS_NOGAP_POS, TRUE);
                // set event ID of crankshaft signal error
                *EventId = CRS_SIGERR;
            }
            break;

        // CrS position known and verified (all necessary gaps found),
        // gap position verified continously
        case GAPFOUND:

            // do necessary actions near gap
            if (EpmHCrS_MonitorGAP())
            {
                // if gap not verified reset CrS driver with new setup of interrupt system
                EpmHCrS_RstDrvSigErr(EPMHCRS_GAPCRIT2_POS, TRUE);
                // set event ID to CrS signal error
                *EventId = CRS_SIGERR;
            }

            #if (CRS_TAA_SY > 0)
            // update of ADT_T profile (DPLL RAM2) with TAA correction
            EpmHAgClk_Gen_WrTAACorADT(EpmHCrS_ctIncStrt, EpmHCrS_ctAPTPos);
            #endif

            break;

        #if (EPM_KEEPDGISYNC_SC == 1)
        // state with known position but gap verification not active at start up of engine
        case KEEPDGISYNC:

            // get history of increment durations (preparation for gapcrit2 evaluation)
            EpmHCrS_GetIncPerHist();

            // at second tooth after gap
            if (EpmHCrS_stTwoAftGap)
            {
                // store increment counter EpmHCrS_ctIncStrt at gap
                EpmHCrS_IncGapPos(EpmHCrS_ctIncStrt);
            }
            // if leaving of state KEEPDGISYNC requested
            if (!(EpmHCrS_stKeepDGISync))
            {
                // enable dynamic timeout interrupt
                EpmHCrS_EnaPlausHiIntrpt();
                // reset timeout duration to normal operation value
                EpmHCrS_SetTiTout(EpmHCrS_tiToutEngStop_C);
                // state transition to VERIFYGAP:
                *EventId          = CRS_VERIFYGAP;
                EpmHCrS_stSigMode = VERIFYGAP;
            }

            break;
        #endif

        // state after synchronisation loss to avoid temporary resynchronisation at engine stalling
        case DISBLNEWSYNC:

            // if leaving of state DISBLNEWSYNC requested
            if (!(EpmHCrS_stDisblNewSync))
            {
                if (EpmHCrS_tiIgnSig != 0)
                {
                    // state transition to IGNTIME:
                    *EventId          = CRS_IGNTIME;
                    EpmHCrS_stSigMode = IGNTIME;
                }
                else
                {
                    // state transition to DEBEDGE:
                    *EventId          = CRS_DEBEDGE;
                    EpmHCrS_stSigMode = DEBEDGE;
                }
            }

            break;

        default:

            break;
    }
    // in case of reverse DGI pulse
    if (EpmHCrS_stRotDir == EPMHCRS_ROT_RVS)
    {
        // reset CrS driver without new setup of interrupt system
        EpmHCrS_RstDrvSigErr(EPMHCRS_REVINC_POS, FALSE);
        // set event ID of crankshaft signal error
        *EventId = CRS_DIRECTION;
    }
}

#endif   // _EPMHCRS_STMAC_INL_H
