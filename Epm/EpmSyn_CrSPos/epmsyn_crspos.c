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
#include "epmsyn_crspos_inf.h"

/*
 ***************************************************************************************************
 * check all defines and (system-)constants for validity and implementation
 ***************************************************************************************************
 */
#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#endif

#ifndef TDC_ADAP_SY
    #error >>>> 'TDC_ADAP_SY' not defined!
#endif

#ifndef CRS_BACKUP_SY
  #error >>>> 'CRS_BACKUP_SY' not defined !
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

// No longer valid if asymmetric gap distances used
#define EPMSYN_PHIDELTA ((PHI(360) / EPMHCRS_NUMGAP) / 2)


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
uint16 EpmSyn_stCrSPosErr;
sint16 EpmSyn_phiOffs;
sint16 EpmSyn_phiOffsCor;       /* corrected value of EpmSyn_phiOffs */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

static bool   EpmSyn_ChkOffsPlaus( sint32 phiOffs, sint32 phiOffsRef, sint32* phiDiffRet);
static sint32 EpmSyn_CalcPhiOffs(sint16 ctIncGap);
static bool   EpmSyn_TestGapPos(sint32 phiOffsPos, sint32* phiOffsGap, sint32* phiDiff,
                                                                       sint16* ctGapShft);





__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * Check the plausibility of two offset values.
 *
 * The function compares the two offsets phiOffs and phiOffsRef, whether they are plausible together
 * in the limit EPMSYN_PHIDELTA.
 *
 * \param    sint32 phiOffs offset
 * \param    sint32 phiOffsRef offset reference
 * \return   0: The offsets are not plausible
 *           1: The offsets are plausible together
 *
 ***************************************************************************************************
 */

static bool EpmSyn_ChkOffsPlaus( sint32 phiOffs, sint32 phiOffsRef, sint32* phiDiffRet)
{
    sint32 phiDiff;

    phiDiff = phiOffs - phiOffsRef;

    if( phiDiff < (- (EPM_PHIMAX) / 2) )
    {
        phiDiff += EPM_PHIMAX;
    }
    else
    {
        if( phiDiff > ((EPM_PHIMAX) / 2) )
        {
            phiDiff -= EPM_PHIMAX;
        }
    }
    *phiDiffRet = phiDiff;
    return ((bool)((phiDiff>=(-((sint32)EPMSYN_PHIDELTA))) && (phiDiff<=(sint32)EPMSYN_PHIDELTA)));
}
__PRAGMA_USE__CODE__epm__HighSpeed__END




/*
 ***************************************************************************************************
 * Calculation of synchronisation offset.
 *
 * The function calculates a possible synchronisation offset according to received gap position
 * (if ctIncGap is the position of gap 0 the result is absolute synchronisation
 * offset (EpmSyn_phiOffs)
 *
 * \param    ctIncGap: value of EpmHCrS_ctInc at gap
 * \return   possible synchronisation offset
 *
 ***************************************************************************************************
 */

static sint32 EpmSyn_CalcPhiOffs(sint16 ctIncGap)
{
    return ((EpmSrv_CnvInc2Ag(ctIncGap) + Epm_phiGap2Zero_C) & EPM_PHIMAXMSK);
}




__PRAGMA_USE__CODE__epm__HighSpeed__START
/*
 ***************************************************************************************************
 * Test the plausibility of possible gap positions.
 *
 * The function checks which gap is gap zero and hence provides the correct synchronisation offset.
 * For this aim all gaps are assumed to be gap 0 and the correspondent synchronisation offset is
 * compared with an synchronisation offset phiOffsPos known from absolute position information
 * (i.e. camshaft position or start position). The synchronisation offset from gap with best
 * coincidence is selected (in general the synchronisation offset from an absolute position may
 * have a variance).
 *
 * \param    phiOffsPos:  synchronisation offset from absolute position information
 * \param    *phiOffsGap: returned synchronisation offset with improved accuracy
 * \param    phiDiff:     returned difference between phiOffsPos and *phiOffsGap
 * \param    ctGapShft:   returned gap position with correct absolute reference
 * \return   FALSE:       all offsets (gaps) are not plausible
 *           TRUE:        plausible offset (gap) detected
 *
 ***************************************************************************************************
 */


static bool EpmSyn_TestGapPos(sint32 phiOffsPos, sint32* phiOffsGap, sint32* phiDiff,
                                                                     sint16* ctGapShft)
{
    sint16 ctIncTmp = EpmHCrS_ctSynInc;
    sint16 ctGapTmp = 0;
    sint16 ctGapMax = EpmHCrS_numGapWcy-1;
    // check if actual gap (from EpmHCrS_ctSynInc) is gap 0 (reference mark)
    // phiOffsTmp calculated from EpmHCrS_ctSynInc should fit to phiOffsPos calculated from
    // absolute position
    sint32 phiOffsTmp  = EpmSyn_CalcPhiOffs(EpmHCrS_ctSynInc);
    bool   stOffsPlaus = EpmSyn_ChkOffsPlaus(phiOffsTmp, phiOffsPos, phiDiff);

    // calculate phiOffs with assumption EpmHCrS_ctSynInc belongs to absolute gap 1, 2, and so on
    // in this case the ctInc value of gap 0 is obtained by subtraction of gap2gap distance [0-1],
    // [2-1], and so on
    while ((!stOffsPlaus) && (ctGapTmp < ctGapMax))
    {
        ctGapTmp++;
        ctIncTmp   -= EpmHCrS_numIncGap2Gap_Var[ctGapTmp % EpmHCrS_numGap_Var];
        if (ctIncTmp < 0)
        {
             ctIncTmp += EpmHCrS_numIncWcy;
        }
        phiOffsTmp  = EpmSyn_CalcPhiOffs(ctIncTmp);
        stOffsPlaus = EpmSyn_ChkOffsPlaus(phiOffsTmp, phiOffsPos, phiDiff);
    }
    *phiOffsGap = phiOffsTmp;
    if (stOffsPlaus)
    {
        EpmHCrS_SetGapShft(ctGapTmp, ctGapShft);
    }
    return (stOffsPlaus);
}
__PRAGMA_USE__CODE__epm__HighSpeed__END




/**
 ***************************************************************************************************
 * Initialization of crankshaft position detection.
 *
 * This function must call at each new synchronization and at ECU-Ini
 *
 ***************************************************************************************************
 */
void EpmSyn_CrSPos_Proc_SyncIni( void )
{
    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        EpmSyn_stCrSPos    = EPMSYN_NO_SYNC;

        EpmSyn_stCrSPosErr = 0;

        EpmSyn_phiOffs     = 0;

        EpmSyn_phiOffsCor  = 0;

        EpmSyn_phiIncCor_mp = 0;

        EpmSyn_phiInt      = 0;

        EpmSyn_phiDiff     = 0;
    }
}


/**
 ***************************************************************************************************
 * Process to handle the offset value.
 *
 * The process calculate the offset value of cranksahft system.
 *
 ***************************************************************************************************
 */
void EpmSyn_CrSPos_Proc( void )
{
    sint32 phiOffsGap;
    sint32 phiDiff;
    sint16 phiIncCor;

    EpmSyn_numIntTyp = EpmHInt_GetIntTyp();

    switch( EpmSyn_stCrSPos )
    {
        /*
        *-------------------------------------------------------------------------------------------
        * State: no synchronization
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_NO_SYNC:
        {
            if ((EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode()) && (EpmHCrS_ctSynInc != EPMHCRS_POS_UNDEF))
            {
                /* MISRA RULE 12.7 VIOLATION:overflow is avoided by system constant EPM_PHIMAXMSK */
                EpmSyn_phiOffs = (sint16)EpmSyn_CalcPhiOffs(EpmHCrS_ctSynInc);

                EpmSyn_stCrSPos = EPMSYN_CRS_SYNC;
            }
            break;
        }
        /*
        *-------------------------------------------------------------------------------------------
        * State: crankshaft synchronized
        *        The gap was detected. But no phase synchronization. Wait for phase-information
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_CRS_SYNC:
        {
            break;
        }
        /*
        *-------------------------------------------------------------------------------------------
        * State: camshaft synchronized
        *        No gap was detected. But the evaluation of camshaft signal has found a absoulte
        *        engine position.
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_CAS_SYNC:
        {
            if ((EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode()) && (EpmHCrS_ctSynInc != EPMHCRS_POS_UNDEF))
            {
                sint16 ctGapShft;
                /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
                if (EpmSyn_TestGapPos(EpmSyn_phiOffs, &phiOffsGap, &phiDiff, &ctGapShft))
                {
                    /* camshaft- and crankshaftoffset are plausible - system is synchronous */
                    EpmSyn_stCrSPos = EPMSYN_FULL_SYNC;
                }
                else
                {
                    /* offset of camshaft and crankshaft are not plausible */
                    EpmSyn_stCrSPos = EPMSYN_CRS_SYNC;
                }
                EpmSyn_phiOffs = (sint16)phiOffsGap;
                EpmSyn_phiDiff = (sint16)phiDiff;
            }
            break;
        }
        /*
        *-------------------------------------------------------------------------------------------
        * State: synchronization
        *        The Gap was found and the evaluation of camshaft signal has found the phase of the
        *        engine. The camshaft angle ist plausible to the gap position.
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_FULL_SYNC:
        {
            break;
        }
        default:
        {
            break;
        }
    }
    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 10.1 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    EpmSyn_GetAngleCnt_mp  = EpmHCrS_GetAngleCnt & EPM_PHIMAXMSK;
    /* calculate EpmSyn_phiInt based on crankshaft-increments */
    /* calculate EpmSyn_phiOffsCor dependent on engine-speed  */
    if(EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {
        EpmSyn_phiInt = EpmSrv_CnvInc2AgAbs((sint32) EpmCrS_ctInc);
        phiIncCor     = SrvX_IpoCurveS16(Epm_nEng, EpmSyn_phiIncCor_CUR);
        EpmSyn_phiIncCor_mp = phiIncCor;
        /* MISRA RULE 12.7 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        EpmSyn_phiOffsCor = (EpmSyn_phiOffs + phiIncCor ) & (sint16) EPM_PHIMAXMSK;
    }
    #if (CRS_BACKUP_SY > 0)
    else
    {
        EpmSyn_phiInt     = (sint16)((EpmSeq_EveAngle - EpmSyn_phiOffs) & EPM_PHIMAXMSK);
        EpmSyn_phiOffsCor = EpmSyn_phiOffs;
    }
    #endif
    EpmSyn_phiAgClk_mp  = EpmHCrS_GetCurrPos();
    #if (TDC_ADAP_SY == 1)
    /* subtract TDC-correction angle from EpmSyn_phiOffsCor */
    /* overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
    EpmSyn_phiOffsCor = (EpmSyn_phiOffsCor - EpmTDC_dPhiCor) & (sint16)EPM_PHIMAXMSK;
    #elif (TDC_ADAP_SY == 2)
    /* subtract TDC-correction angle from CPP */
    /* overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
    EpmSyn_phiOffsCor = (EpmSyn_phiOffsCor + Cpp_agTdc) & (sint16)EPM_PHIMAXMSK;
    #endif
}
/**
 ***************************************************************************************************
 * Function to set the offset of the crankshaft system.
 *
 * With the function the offset can set if there was no gap until now, but the phase signal
 * evaluation has detected a absolute position. The offset can also shift of one distance
 * between two gaps.
 *
 * \param     phiCaSPos current engine position based on camshaft signal
 ***************************************************************************************************
 */
void EpmSyn_SetPos( sint16 phiCaSPos )
{
    sint32 phiOffsPos;
    sint32 phiOffsGap;
    sint32 phiDiff = 0;
    sint16 phiIncCor = 0;
    sint16 ctGapShft;

    EpmSyn_stCrSPosErr = 0;

    SrvB_SetBitField( EpmSyn_stCrSPosErr, EPMSYN_UPDPOS_ST, EPMSYN_UPDPOS_ST_L, EpmSyn_stCrSPos);

    if(EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {

        /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        /* calculation of estimation value for EpmSyn_phiOffs:                           */
        phiOffsPos = (EpmSrv_CnvInc2Ag((sint16) EpmCrS_ctInc) - phiCaSPos ) & EPM_PHIMAXMSK;
    }
    #if (CRS_BACKUP_SY > 0)
    else
    {
        /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        phiOffsPos = (EpmSeq_EveAngle - phiCaSPos) & EPM_PHIMAXMSK;
    }
    #endif

    switch( EpmSyn_stCrSPos )
    {
        /*
        *-------------------------------------------------------------------------------------------
        * State: no synchronization
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_NO_SYNC:
        {
            EpmSyn_phiOffs = (sint16) phiOffsPos;
            EpmSyn_stCrSPos = EPMSYN_CAS_SYNC;
            break;
        }

        /*
        *-------------------------------------------------------------------------------------------
        * State: crankshaft synchronized
        *        The gap was detected. But no phase synchronization. The angle base starts at every
        *        new gap with zero.
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_CRS_SYNC:
        {
            if (EpmSyn_TestGapPos(phiOffsPos, &phiOffsGap, &phiDiff, &ctGapShft))
            {
                EpmSyn_phiOffs  = (sint16)phiOffsGap;
                EpmSyn_stCrSPos = EPMSYN_FULL_SYNC;
            }
            else
            {
                // if there was no plausibility found, keep the gap offset
                SrvB_SetBit( EpmSyn_stCrSPosErr, EPMSYN_SETPOS_PLAUS);
                EpmSyn_stCrSPos = EPMSYN_CRS_SYNC;
            }
            EpmSyn_phiDiff = (sint16)phiDiff;
            break;
        }
        /*
        *-------------------------------------------------------------------------------------------
        * State: camshaft synchronized
        *        No gap was detected. But the evaluation of camshaft signal has found a absoulte
        *        engine position.
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_CAS_SYNC:
        {
            EpmSyn_phiOffs = (sint16) phiOffsPos;
            break;
        }
        /*
        *-------------------------------------------------------------------------------------------
        * State: synchronization
        *        The Gap was found and the evaluation of camshaft signal has found the phase of the
        *        engine. The camshaft angle ist plausible to the gap position.
        *-------------------------------------------------------------------------------------------
        */
        case EPMSYN_FULL_SYNC:
        {
            if (EpmSyn_TestGapPos(phiOffsPos, &phiOffsGap, &phiDiff, &ctGapShft))
            {
                EpmSyn_phiOffs = (sint16)phiOffsGap;
                SrvB_SetBitField( EpmSyn_stCrSPosErr,
                                  EPMSYN_SETPOS_SHIFT,
                                  EPMSYN_SETPOS_SHIFT_L,
                                  ctGapShft);
            }
            else
            {
                SrvB_SetBit( EpmSyn_stCrSPosErr, EPMSYN_SETPOS_PLAUS);
            }

            EpmSyn_phiDiff = (sint16)phiDiff;
            break;
        }
        default:
        {
            break;
        }
    }

    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 10.1 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    EpmSyn_GetAngleCnt_mp  = EpmHCrS_GetAngleCnt & EPM_PHIMAXMSK;
    /* calculate EpmSyn_phiInt based on crankshaft-increments */
    /* calculate EpmSyn_phiOffsCor dependent on engine-speed  */
    if(EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {
        EpmSyn_phiInt = EpmSrv_CnvInc2AgAbs((sint32) EpmCrS_ctInc);
        phiIncCor     = SrvX_IpoCurveS16(Epm_nEng, EpmSyn_phiIncCor_CUR);
        EpmSyn_phiIncCor_mp = phiIncCor;
        /* MISRA RULE 12.7 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
        EpmSyn_phiOffsCor = (EpmSyn_phiOffs + phiIncCor ) & (sint16) EPM_PHIMAXMSK;
    }
    #if (CRS_BACKUP_SY > 0)
    else
    {
        EpmSyn_phiInt     = (sint16)((EpmSeq_EveAngle - EpmSyn_phiOffs) & EPM_PHIMAXMSK);
        EpmSyn_phiOffsCor = EpmSyn_phiOffs;
    }
    #endif
    EpmSyn_phiAgClk_mp  = EpmHCrS_GetCurrPos();
    #if (TDC_ADAP_SY == 1)
    /* subtract TDC-correction angle from EpmSyn_phiOffsCor */
    /* overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
    EpmSyn_phiOffsCor = (EpmSyn_phiOffsCor - EpmTDC_dPhiCor) & (sint16)EPM_PHIMAXMSK;
    #elif (TDC_ADAP_SY == 2)
    /* subtract TDC-correction angle from CPP */
    /* overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 12.7 VIOLATION: signed bit (MSB/Bit15) won't be evaluated */
    EpmSyn_phiOffsCor = (EpmSyn_phiOffsCor + Cpp_agTdc) & (sint16)EPM_PHIMAXMSK;
    #endif
}


#if (CRSSENSTYP_SY == 1)
/**
 ***************************************************************************************************
 * Copy EpmHCrS_ctIncEngPos to EpmSyn_ctIncEngPos_10ms.
 *
 * This process runs in every 10ms.
 *
 ***************************************************************************************************
 */
void EpmSyn_CrSPos_10ms_Proc (void)
{
    EpmSyn_ctIncEngPos_10ms = EpmHCrS_ctIncEngPos;
}
#endif
