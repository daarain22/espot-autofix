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
#include "epmcrs_seg_inf.h"

#ifndef CRSTYP_SY
    #error >>>> 'CRSTYP_SY' not defined!
#endif

#ifndef CRS_ANGLECOR_SY
    #error >>>> 'CRS_ANGLECOR_SY' not defined!
#endif

#ifndef CRS_BACKUP_SY
    #error >>>> 'CRS_BACKUP_SY' not defined!
#endif

#ifndef CRS_TAA_SY
    #error >>>> 'CRS_TAA_SY' not defined!
#endif

#ifndef EPM_KEEPDGISYNC_SC
    #error >>>> 'EPM_KEEPDGISYNC_SC' not defined!
#endif

#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#endif

#ifndef EPM_TDCDSTCLB_SC
    #error >>>> 'EPM_TDCDSTCLB_SC' not defined!
#endif

#ifndef EPM_TIMING_SY
    #error >>>> 'EPM_TIMING_SY' not defined!
#endif

#ifndef EPM_SPD_CALC_SY
    #error >>>> 'EPM_SPD_CALC_SY' not defined!
#endif

#ifndef EPMCRS_NUMINCOUT_SC
    #error >>>> 'EPMCRS_NUMINCOUT_SC' not defined!
#endif

#ifndef EPMCRS_TIINCOUT_SC
    #error >>>> 'EPMCRS_TIINCOUT_SC' not defined!
#elif (EPMCRS_TIINCOUT_SC > 0)
    #ifndef EPMCRS_TIINCOUTPVBL_SC
        #error >>>> 'EPMCRS_TIINCOUTPVBL_SC' not defined!
        #error >>>> 'EPMCRS_TIINCOUTPVBL_SC' should be set for the output of crs-tooth times!
    #endif
#endif

#ifndef HEM_SY
    #error >>>> 'HEM_SY' not defined!
#endif

#ifndef NUMCYLMAX_SY
    #error >>>> 'NUMCYLMAX_SY' not defined!
#endif

#ifndef EPM_HIRESLSEGLENCAL_SC
    #error >>>> 'EPM_HIRESLSEGLENCAL_SC' not defined!
#endif

#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 1)||(EPMCRS_TIINCOUTPVBL_SC == 3)) && (CRS_TAA_SY > 0))
#define EPMCRS_INC_RAW  0
#endif

#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 1)||(EPMCRS_TIINCOUTPVBL_SC == 3)))
#define TIOUTMAXRPM  620   /* 310rpm in 0.5rpm resolution */
#define TOOTHCKCOR   3     /* default value */
#endif

#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 2)||(EPMCRS_TIINCOUTPVBL_SC == 3)))
#define EPMCRS_TIINC_NS_2_US   1000
#endif

#if ((EPMCRS_TIINCOUT_SC > 0) || (EPM_MEASURE_SY >= 2))
#if (EPMCRS_NUMINCOUT_SC >= EPMHCRS_SIGBUF_MAX)
    #error >>>> 'EPMCRS_NUMINCOUT_SC' must be smaller than 'EPMHCRS_SIGBUF_MAX'!
    #error >>>> Too many teeth was required for measurement!
#endif
#endif

#if ((EPM_TIMING_SY == 1) && (EPM_TDCDSTCLB_SC == 1))
    #error >>>> 'EPM_TIMING_SY' and 'EPM_TDCDSTCLB_SC' active is not allowed, cause value EpmCrS_phiSeg is not correct!
#endif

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

#if (HEM_SY > 0)
static bool EpmCrS_bAverageOld_b;
#endif


/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 1)||(EPMCRS_TIINCOUTPVBL_SC == 3)))
static void EpmCrS_TTOutput_tiInc( void );
#endif
#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 2)||(EPMCRS_TIINCOUTPVBL_SC == 3)))
static void EpmCrS_TTOutput_tiIncLRes( void );
#endif

/* Calculate High Resolution Segment time */
static void EpmCrS_GetSegTime(uint8 numInt);

#if ((EPM_MEASURE_SY >= 1) && (CRSSENSTYP_SY == 1))
/* Calculation of minimum, maximum and average pulse width of the last segment */
static void EpmCrs_PlsWidthMeas(void);
#endif

/**
 ***************************************************************************************************
 * Function to initialize EpmCrS-System.
 ***************************************************************************************************
 */
void EpmCrS_Seg_Proc_SyncIni(void)
{
    /* Without RESYNCUPPERLEVEL do the initialization:  */
    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {

        EpmCrS_tiSeg          = MAXSINT32;
        EpmCrS_tiSegHiRes     = MAXSINT32;
        EpmCrS_tiSegCurr      = MAXSINT32;

        if (Epm_numCylInt > 1)
        {

        #if (EPM_TDCDSTCLB_SC == 0)
        /* Calculate cylinder segment length between TDCs or BDCs: */
            EpmCrS_phiSeg    = SrvB_Div16 ( ( ( SrvB_Div32( (EPM_PHIMAX * 10),
                                                            (sint32)Epm_numCylInt) ) + 5), 10);
        #else /* (EPM_TDCDSTCLB_SC == 1) */
        /* Calculate cylinder segment length between TDCs or BDCs: */
            EpmCrS_phiSeg    = SrvB_Div16 ( ( ( SrvB_Div32( (EPM_PHIMAX * 10),
                                                            (sint32)(Epm_numCylInt*2)) ) + 5), 10);
            /* for (EPM_TDCDSTCLB_SC == 1) it is actually impossible to deliver the correct value for EpmCrS_phiSeg in SyncIni, cause it depends
               on calibration of EpmSeq_phiS0H_C - at the moment it is 90 degree and SW is not proven for other values. But concept
               offers the possibility to real unsymmetric TDC distances.
               But calculation of distance leads to wrong results in start, cause there are S_EPM generated (with 18 or 90 degree difference
               so in the transition from S_EPM to S_x segmenttime becomes wrong. Concept will be reworked, this is a short therm solution !!!! */
        #endif

        }
        else
        {
            /* If only 1 cylinder is configured the segment length is fixed */
            EpmCrS_phiSeg = EPM_PHIMAX - 1;
        }
        EpmCrS_numSeg    = 0;
        EpmCrS_phiIntSeg = 0;

        /* Parameters for calculation of high resolution segment time */

        /* Defines the length of the segment for high resolution segment time */
        #if(EPM_HIRESLSEGLENCAL_SC == 1)
        if (EpmCrS_phiSegHiRes_C < (sint32)SrvB_Mul32(EpmCrS_phiSeg, 16))
        {
            EpmCrS_phiSegHiRes = EpmCrS_phiSegHiRes_C;
        }
        else
        #endif
        {
            EpmCrS_phiSegHiRes = (sint32)SrvB_Mul32(EpmCrS_phiSeg, 16);
        }

        #if (EPM_TIMING_SY == 0)
        if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_NOS1IR_POS) != FALSE)
        {
            EpmCrS_ctSegMax = (sint)Epm_numCylInt;
            EpmCrS_numSegPerTDC = 1;
        }
        else
        #endif
        {
            EpmCrS_ctSegMax = Epm_numCylInt * 2;
            EpmCrS_numSegPerTDC = 2;
        }

        /* calculate a segment offset > 0 if one segment is smaller than the distance between     */
        /* the S_0 position and the TDC.                                                          */
        EpmCrS_numSeg2TDC = (sint)SrvB_Div16(EpmSeq_phiInt_CA[0],
                                  SrvB_Div16(EpmCrS_phiSeg, EpmCrS_numSegPerTDC));

        /* EpmCrS_phiSeg        : segment length via CrS-angle                                  */
        /* EpmCrS_numIncPerSeg  : segment length via the number of teeth                        */
        /* => this additional variable EpmCrS_numIncPerSeg is necessary to get the segment time */
        /* thruogh the service EpmCrS_tiSegCalc() for calculation of Epm_nEng10ms (Epm_Spd.c)   */
        EpmCrS_numIncPerSeg = (uint16)EpmSrv_CnvAg2Inc(EpmCrS_phiSeg);
        /* calculate the offset between normal interrupts and start interrupts */
        /* segment position correction for S0 interrupt */
        EpmCrS_phiSegPosnCorrnS0 = ((EpmSeq_phiInt_CA[0] > EpmSeq_phiStrtInt_CA[0]) ?
                                    (EpmSeq_phiInt_CA[0] - EpmSeq_phiStrtInt_CA[0]) : MINUINT16);
        /* segment position correction for S1 interrupt */
        EpmCrS_phiSegPosnCorrnS1 = ((EpmSeq_phiInt_CA[1] > EpmSeq_phiStrtInt_CA[1]) ?
                                    (EpmSeq_phiInt_CA[1] - EpmSeq_phiStrtInt_CA[1]) : MINUINT16);
    }
}

/**
 ***************************************************************************************************
 * Function to copy PCP-variables at start of Pre-Task to global variables
 ***************************************************************************************************
 */
void EpmCrS_Seg_First_Proc(void)
{
    sint16 ctBufRdIdx;
    sint16 ctBufInc;
    sint16 phiAgClk;

    /* Wrap below assignments with Cpu_xxxInt() to ensure data consistency */
    EpmCrS_ctInc  = EpmHInt_GetCtInc();
    Epm_GetNoNestLock();
    EpmCrS_stSigMode = (uint8)EpmHCrS_stSigMode;
    Epm_ReleaseNoNestLock();

    // Calculate values to check the angle clock plausibility
    ctBufRdIdx = EpmHCrS_GetRdIdx();
    ctBufInc = EpmHCrS_GetBufInc(ctBufRdIdx);
    phiAgClk = (sint16)(EpmHCrS_GetBufAgActv(ctBufRdIdx) & (sint16)EPM_PHIMAXMSK);

    EpmCrS_phiInc = EpmSrv_CnvInc2Ag(ctBufInc); /* Angle based on CrS-tooh number */
    EpmCrS_phiAgClk = phiAgClk;  /* Angle clock */

#if (EPM_KEEPDGISYNC_SC == 1)
    /* For KEEPDGISYNC: mapping of special state cases in EpmHCrS_stSigMode into standard states: */
    if ((EpmCrS_stSigMode == KEEPDGISYNC) || (EpmCrS_stSigMode == VERIFYGAP))
    {
        EpmCrS_stSigMode = WAITGAP;    /* set to WAITGAP */
    }
#endif
}

/**
 ***************************************************************************************************
 * Process to calculate
 * Segment times: tiSeg and tiSegCurr
 * Segment counter: EpmCrS_numSeg
 * Tooth time measurement
 *
 * To times has to be calculated. The full segment time tiSeg and the current segment
 * time tiSegCurr which is the time of a half segment. If the return value from
 * EpmHCrS_GetBufSeg is not zero (means not enough entries in the time buffer) function
 * EpmHCrS_GetAgBufLen is called. That returns the actual valid angle so that we are able to call
 * EpmHCrS_GetBufSeg with a correct length.
 *
 * \return Global variable EpmCrS_tiSeg and EpmCrS_tiSegCurr
 * \used resources EpmCrS_tiSeg, EpmCrS_tiSegCurr, EpmSyn_phiInt
 ***************************************************************************************************
 */
void EpmCrS_Seg_Syn_Proc(void)
{
    sint32 tiSegTmp;
    #if (EPM_SPD_CALC_SY != 1) /* EPM_SPD_CALC_SY == 0 or 2 */
    sint32 tiPer;
    sint32 tiPerTmp;
    #endif
    sint   ctSeg;
    sint16 phiSegTmp;
    sint16 phiOfs;
    sint16 phiSeg_i16;
    #if (HEM_SY > 0)
    bool bAverage_b;
    #endif


    /*------------------------------------------------------------*/
    /* Calculation of phase offset for a segment                  */
    /*------------------------------------------------------------*/
    /* In standard system and in the second cycle in a HighEnd system the segment starts at the  */
    /* current interrupt position */
    #if (EPM_TIMING_SY == 0)
    phiOfs     = EpmSyn_phiInt;
    #else
    if( Epm_ctCycle == 0 )
    {
        phiOfs     = EpmSyn_phiInt;
    }
    else
    {
        /* In the first cycle of a HighEnd system, as first the last segment in the past must be */
        /* calculated */
        phiOfs = EpmSrv_ModuloAg( (EpmSyn_phiInt - (EpmCrS_phiSeg / 2)) );
    }
    #endif
    /* In case of start interrupts shift the position */
    if (EpmSeq_stCurrInt == ST_S_0_START)
    {
        phiOfs = (phiOfs - EpmCrS_phiSegPosnCorrnS0) & (sint16) EPM_PHIMAXMSK;
    }
    else if (EpmSeq_stCurrInt == ST_S_1_START)
    {
        phiOfs = (phiOfs - EpmCrS_phiSegPosnCorrnS1) & (sint16) EPM_PHIMAXMSK;
    }
    else
    {
        /* do nothing */
    }
    // EpmCrS_phiIntSeg represents always the end position of a segment
    EpmCrS_phiIntSeg = phiOfs;

    /*------------------------------------------------------------*/
    /* Calculation of EpmCrS_tiSeg                                */
    /*------------------------------------------------------------*/
    /* get segment time out of the increment buffer */
    /* if the buffer contains not enough time stamps to calculate the segment length */

    phiSeg_i16 = EpmCrS_phiSeg;

    #if (HEM_SY > 0)
    if ( EpmCrS_tSegFilterHem_C == 0 )  /* EpmCrS_tSegFilterHem_C == EPMCRS_TSEGFILTERHEM_ON */
    {
        bAverage_b = GET_IgnSys_bHEMIA;

        /* At half engine mode, segment time should be determined over double length.
           switching back to FEM (full engine mode), must be delayed by one segment,
           otherwise a negative Epm_nEng peak is created check if HEM (half engine mode)
           was active in last synchro. Negative peak is created by old values in tooth
           buffer, after switching to FEM */
        if ( bAverage_b || (EpmCrS_bAverageOld_b && !bAverage_b) )

        {
            /* Segment time should be averaged over double length. */
            phiSeg_i16 = SrvB_Mul16(phiSeg_i16, 2);

        }
        else

        {
            /* let sement angle be unchanged */

        }
    }
    else
    {
        /* EpmCrS_tSegFilterHem_C <> EPMCRS_TSEGFILTERHEM_ON, disable HEM */
        /* segment time should not be determined about the average value by 2 segments */
        bAverage_b = (bool)FALSE;

    }
    #endif  /* (HEM_SY > 0) */

    /* get the segment time with a reduced length out of the buffer  */
    if (EpmCrS_stSigMode == WAITGAP)
    {
        phiOfs -= (sint16)EpmHAgClk_numAgTicksPerInc;
    }

    if (EpmHCrS_GetBufSeg(phiOfs, phiSeg_i16, &tiSegTmp) == EPMHCRS_ERROR)
    {

        /* ask for the max. segment length in the buffer */
        phiSegTmp = EpmHCrS_GetAgBufLen( phiOfs);

        /* if the buffer contains any time stamps  */
        if (phiSegTmp != 0)
        {
            if (EpmHCrS_GetBufSeg(phiOfs, phiSegTmp, &tiSegTmp) == EPMHCRS_ERROR)
            {
                /* if the reduced segment length is also not in the buffer */
                /* initialize segment time with its max. value */
                /* there is a inconsistency in the buffer handling */
                EpmCrS_tiSeg     = MAXSINT32;
                EpmCrS_tiSegCurr = MAXSINT32;
            }
            else
            {
                /* calculate a full segment time, based on the reduced segment time and length */
                EpmCrS_tiSeg = SrvB_Div64((sint64)tiSegTmp * phiSeg_i16, phiSegTmp);
                /* for easier handling the current segment time is half */
                EpmCrS_tiSegCurr = EpmCrS_tiSeg / 2L;
            }

        }
        else
        {
            /* In the first interrupt in state WAITGAP the tooth time buffer is empty. */
            /* Calculate the segment time with one tooth time. */
            /* The tooth was stored during the state EpmHCrS_stSigMode == IGNEDGE. */
            /* To eliminate disturbance the longest and shortest period will be rejected. */
            if( EpmCrS_stSigMode == WAITGAP )
            {
            #if (EPM_SPD_CALC_SY == 1)
                EpmCrS_tiSeg     = MAXSINT32;
                EpmCrS_tiSegCurr = MAXSINT32;
            #else /* EPM_SPD_CALC_SY == 0 or 2 */
                /* read tooth time periods from PCP - RAM */
                /* no new tooth must be detected in this situation... */
                tiPer = EpmHCrS_tiPerTn;
                if (EpmHCrS_ctGapRef == EPMHCRS_POS_UNDEF)
                {
                    if ((EpmHCrS_tiPerTn > EpmHCrS_tiPerTn_1) && (EpmHCrS_tiPerTn_1 != 0))
                    {
                        tiPer = EpmHCrS_tiPerTn_1;
                    }
                }
                else
                {
                    if (EpmHCrS_ctGapRef == EPMHCRS_ONEAFTGAP)
                    {
                         tiPer /= EpmHCrS_numIncGap_Var;
                    }
                }
                tiPerTmp =  EpmHwe_CnvModuleClockTicks2US( (uint32)tiPer );
                EpmCrS_tiSeg = SrvB_MulDiv32(tiPerTmp, phiSeg_i16, EpmSrv_CnvInc2Ag(1));
                /* for easier handling the current segment time is the half */
                EpmCrS_tiSegCurr = EpmCrS_tiSeg / 2L;
            #endif
            }
            #if (CRS_BACKUP_SY != 0)

            else if (EMERGENCY_MODE == EpmHAgClk_Gen_GetAgClkMode())
            {
                // if the crankshaft-signal-evaluation is in TIMERMODE the segment-time is
                // calculated inside EpmBCr
                EpmCrS_tiSeg = EpmBCr_GetSegTime(phiSeg_i16);
                EpmCrS_tiSegCurr = EpmCrS_tiSeg / 2L;
            }
            #endif
            else
            {
                /* the buffer is empty and no crankshaft signal present, */
                /* hold last value of EpmCrS_tiSeg and EpmCrS_tiSegCurr */
            }
        }
    }
    else
    {
        /* the buffer contains enough time stamps, the segment time tiSegTmp is valid */
        #if (HEM_SY > 0)
        if ( EpmCrS_tSegFilterHem_C == 0 )  /* EpmCrS_tSegFilterHem_C == EPMCRS_TSEGFILTERHEM_ON */

        {
            /* Averaging requested. Segment time should is determined over double length. So the real
               segment time should be half of the got time.
               Switching back to FEM (full engine mode), must be delayed by one segment, otherwise a
               negative Epm_nEng peak is created so check if HEM (half engine mode) was active in last
               synchro (done by EpmCrS_bAverageOld_b). Negative peak is created by old values in tooth
               buffer, after switching to FEM*/
            if ( bAverage_b || (EpmCrS_bAverageOld_b && !bAverage_b))

            {
                /* tiSegTmp is determined through double segment length. Calc segment time of normal
                   segment length. */
                tiSegTmp = tiSegTmp >> 1;
                /* If we come to this code, EpmCrS_tiSegCurr is determined over one segment, instead of
                   a half segment. */

            }
            else

            {
                /* let segment time be unchanged */


            }
        }
        #endif  /* (HEM_SY > 0) */
        EpmCrS_tiSeg = tiSegTmp;

        /* if the buffer contains enough time stamps for the segment with the length EpmCrS_phiSeg*/
        /* it also contains enough time stamps for EpmCrS_phiSeg / 2 , if sync was not lost in between */
        if( EpmHCrS_GetBufSeg( phiOfs, (phiSeg_i16 / 2), &EpmCrS_tiSegCurr )
             == EPMHCRS_ERROR )
        {
            EpmCrS_tiSegCurr = MAXSINT32;
        }
    }


    if((EpmSeq_numInt < S_EPM)
    #if (EPM_TDCDSTCLB_SC == 1)
    || (EpmSeq_numInt == S_0_H)
    #endif
    )
    {
        /* High resolution Segment time for Engine speed calculation at S_0(_FIRST) or S_1(_FIRST) interrupt*/
        EpmCrS_GetSegTime(EpmSeq_numInt);
    }
    else
    {
        #if (CRS_BACKUP_SY > 0)
        /* use replacement value when interrupt type does not match */
        if (EpmCrS_tiSeg != MAXSINT32)
        {
        /*
           Convert EpmCrS_tiSeg to 50ns resolution and Convert EpmCrS_phiSegHiRes to 45.511111 /degCrS resolution

                               ( EpmCrS_tiSeg *(1ms/50ns)) * (EpmCrS_phiSegHiRes / 16)
           EpmCrS_tiSegHiRes = -----------------------------------------------------
                                                     EpmCrS_phiSeg

                               ( 5 * EpmCrS_tiSeg * EpmCrS_phiSegHiRes )
           EpmCrS_tiSegHiRes = ----------------------------------------
                                        (4 * EpmCrS_phiSeg)
        */
            EpmCrS_tiSegHiRes = SrvB_MulDiv_S32S32S32_S32(EpmCrS_tiSeg,(sint32)SrvB_MulDiv32(EpmCrS_phiSegHiRes,5,4),(sint32)(EpmCrS_phiSeg));
        }
        else
        {
            EpmCrS_tiSegHiRes = MAXSINT32;
        }
        #endif
    }

    #if (HEM_SY > 0)
    /* save old value for falling edge detection */
    EpmCrS_bAverageOld_b = bAverage_b;
    #endif  /* (HEM_SY > 0) */

    /**
    *-----------------------------------------------------------------------------------------------
    *
    * Calculation of segment counter EpmCrS_numSeg.
    *
    * The segment counter will increment at each segment interrupt. Zero of the counter is the
    * segment, that contains TDC1 (Epm_ctCyl = 0). At the first segment interrupt the counter has
    * to start immediately with its right value. If there are no segment interrupts the counter
    * will be set to zero.
    *
    *-----------------------------------------------------------------------------------------------
    */

    /* Check if current interrupt type is any S_0/S_1..._FIRST/_START type                        */
    if(EpmSeq_numInt < S_EPM)
    {
        /* Calculate segment counter as multiple of cylinder number and segments per cylinder     */
        /* sub 2 to get the right phase (zero at TDC1) of the counter              */
        ctSeg = (sint)((((sint)Epm_ctCyl * EpmCrS_numSegPerTDC) - EpmCrS_numSeg2TDC) - 2);

        /* Add one additional segment in case of an S_0 interrupt                                 */
        if(SrvB_GetBit(EpmSeq_numInt, EPMSEQ_NUMINT_BIT_TYPE) == 0)
        {
            ctSeg++;
        }

        /* In SLAVE ECU or standard applications, the schedule sequence starts always with zero   */
        /* In HIGHEND applications and in MASTER ECU it starts with one for the last segment      */
        #if ((EPM_TIMING_SY == 1) || (EPM_TIMING_SY == 2))
        ctSeg = ctSeg - Epm_ctCycle;
        #endif

        /* Check for any under- or overflow                                                       */
        if(ctSeg < 0)
        {
            /* Underflow, correct value back into range                                           */
            ctSeg += (sint)EpmCrS_ctSegMax;
        }
        else if(ctSeg >= EpmCrS_ctSegMax)
        {
            /* Overflow, correct value back into range                                            */
            ctSeg -= (sint)EpmCrS_ctSegMax;
        }
        else
        {
            /* Do nothing as in range but satisfy MISRA                                           */
            ;
        }

        /* Assign temporary variable to real message                                              */
        EpmCrS_numSeg = (uint8)ctSeg;
    }
    else
    {
        /* In backup crankshaft mode the S_Epm interrupt could be between S_0 or S_1 interrupt*/
        /* Do not destroy in this case the segment counter */
        if( Epm_stOpMode != EPM_MODE_BACKUP_CRS )
        {
            EpmCrS_numSeg = 0;
        }
    }

    #if ((EPM_MEASURE_SY >= 1) && (CRSSENSTYP_SY == 1))
    /* Calculation of minimum, maximum and average pulse width of the last segment */
    EpmCrs_PlsWidthMeas();
    #endif

    #if (EPMCRS_TIINCOUT_SC > 0)
    /* read the tooth time to output inc. buffer in INCA (not in MP but as a message!) */
    if( (EpmSeq_numInt==S_0) || (EpmSeq_numInt==S_0_FIRST) || (EpmSeq_numInt==S_0_FIRST_START) )
    {
        EpmCrS_TTOutput();
    }
    #endif

    #if (EPM_MEASURE_SY >= 2)
    /* if the measure function is activated via Bit 0, read the tooth time to measure buffer in INCA */
    if( SrvB_GetBit( EpmCrS_stTTMeasure_C, 0) && ( (EpmSeq_numInt != S_1) || (EpmCrS_swtMeasActvnS1_C == 1))  )
    {
        EpmCrS_TTMeasure();
    }
    #endif

    #if ( (EPM_MEASURE_SY >= 2) && ( (CRS_ANGLECOR_SY == 1) || (CRS_ANGLECOR_SY == 3) ) )
    /* if the deviation measure function is activated, read tooth deviation to measure buffer in INCA */
    EpmHCrS_IncDvtMeas();
    #endif


} /************************* End of EpmCrS_Seg_Syn_Proc ***********************************************/

#if (EPMCRS_TIINCOUT_SC > 0)
/**
 ***************************************************************************************************
 * tooth time output function
 *
 * Type: function
 *
 * The function reads out the contents of the crankshaft buffer.
 *
 * The output variable can be selected by EPMCRS_TIINCOUTPVBL_SC.
 * 1 = EpmCrS_tiInc
 * 2 = EpmCrS_tiIncLRes
 * 3 = EpmCrS_tiInc and EpmCrS_tiIncLRes
 ***************************************************************************************************
 */
void EpmCrS_TTOutput( void )
{
    #if ((EPMCRS_TIINCOUTPVBL_SC == 1)||(EPMCRS_TIINCOUTPVBL_SC == 3))
    /* tooth-times will be saved in the buffer variable EpmCrS_tiInc */
    EpmCrS_TTOutput_tiInc();
    #endif

    #if ((EPMCRS_TIINCOUTPVBL_SC == 2)||(EPMCRS_TIINCOUTPVBL_SC == 3))
    /* tooth-times will be saved in the buffer variable EpmCrS_tiIncLRes */
    EpmCrS_TTOutput_tiIncLRes();
    #endif

    EpmCrS_numNewIncOutp = (uint8)EPMCRS_NUMINCOUT_SC; /* the number of elements in the array */
}
#endif /* (EPMCRS_TIINCOUT_SC > 0) */

#if (EPM_MEASURE_SY >= 2)
/**
 ***************************************************************************************************
 * tooth time measure function
 *
 * Type: function
 *
 * The function reads the contents of the crank-shaft buffer and writes the tooth periods in measure
 * variable array for INCA. The function calculates teh differnce between two synchros and updates the
 * value in buffer.In case ofv error it does not enter in function because of function call EpmHCrS_GetBufAry
 ***************************************************************************************************
 */
void EpmCrS_TTMeasure( void )
{
    __PRAGMA_USE__epm__nsync__InitRAM__x8__START
    static sint16 idxRdLast = 0;
    __PRAGMA_USE__epm__nsync__InitRAM__x8__END
    sint32 tiPer[EPMCRS_NUMINCOUT_SC];   /* Array for the number of the desired tooth times(buffer) */
    sint16 idxWrPtr = 0;                 /* temporary Pointer to the data buffer    */
    sint16 ctIncPtr = 0;                 /* temporary Pointer to the counter buffer */
    sint16 idxRd;                        /* index  for the counter  */
    sint16 ctIncDiff;                    /* difference between index of two s0 and s1 */
    /* Local variable initialisation */
    uint8 stBufRead = 0;
#if (CRS_TAA_SY > 0)
    bool swtIncSrc;
#endif

    for(idxRd = 0; idxRd < EPMCRS_NUMINCOUT_SC; idxRd++)
    {
        tiPer[idxRd] = 0;                /* local tooth Buffer initialisation */
    }


    /* calculate the distance since last interrupt */
    idxRd = EpmHCrS_GetRdIdx();

    ctIncDiff = ((idxRd + (sint16) EPMHCRS_SIGBUF_MAX) - idxRdLast);

    ctIncDiff = SrvB_Mod_S32S32_S16_inline((sint32)ctIncDiff, EPMHCRS_SIGBUF_MAX);

    idxRdLast = idxRd;

    /*  Limit new incs to array size */
    if(ctIncDiff > EPMCRS_NUMINCOUT_SC )//EPMCRS_NUMINCOUT_SC -maximum number of measurable Crank-Shaft-tooth times
    {
        ctIncDiff = EPMCRS_NUMINCOUT_SC;
    }

#if (CRS_TAA_SY > 0)

    // check if raw value should be read or values from TAA-correction
    swtIncSrc = SrvB_GetBit( EpmCrS_stTTMeasure_C, 1);

#endif


#if (CRS_TAA_SY > 0)
    if(swtIncSrc == FALSE )
    {
        /* This function returns the number of tooth times from the crankshaft data buffer */
        stBufRead = EpmHCrS_GetBufAry(ctIncDiff, tiPer, &idxWrPtr, &ctIncPtr, LIS_MSK, resNano);

    }
    else
    {
        stBufRead = EpmHCrS_GetBufAry(ctIncDiff, tiPer, &idxWrPtr, &ctIncPtr, TAA_MSK | LIS_MSK, resNano);

    }
#else
         /* This function returns the number of tooth times from the crankshaft data buffer */
        stBufRead = EpmHCrS_GetBufAry(ctIncDiff, tiPer, &idxWrPtr, &ctIncPtr, LIS_MSK, resNano);
#endif


    for(idxRd = 0; idxRd < EPMCRS_NUMINCOUT_SC; idxRd++)
    {

        EpmCrS_tiInc_mp[idxRd] = tiPer[idxRd];       /* copy tooth time to measurement buffer */

    }

    EpmCrS_numNewInc_mp = (uint8)ctIncDiff;    /* copy number of new teeth since last syncro */
    /* to remove compiler warning */
    PARAM_UNUSED(stBufRead);
}
#endif /* (EPM_MEASURE_SY >= 2) */



/*
****************************************************************************************************
* calculation of segment time
*               - read valid tooth periods from buffer, minimum is 1 teeth
*               - if necessary sort out the long gap tooth
*               - add tooth periods as a segment time and return this for speed calculation
*               - return MAXSINT32 in error case
* parameters:
*               - stSigMode : status of crank shaft
*               - numTeeth : number of teeth for segment time
*               - tiSeg: Segment time to be calculated in Microseconds
****************************************************************************************************
*/
bool EpmCrS_tiSegCalc (uint8 stSigMode, uint16 numTeeth, sint32 *tiSeg)
{
    /* local variable definitions */

    sint32             tiSegTmp       = 0;          /* temporary segment time                */
    sint16             phiAbs         = 0;
    sint16             phiLen         = 0;
    uint16             ctInc          = 0;

    ctInc  = (uint16)EpmHCrS_GetCurrInc();

    /* Calculate the absolute position based on the newest increment stored in the CrS-buffer */
    phiAbs = EpmSrv_CnvInc2AgAbs((sint32)ctInc);

    /* Calculate segment length in CrS deg for numTeeth Crank periods */
    phiLen = EpmSrv_CnvInc2Ag((sint16)numTeeth);

    if(stSigMode == WAITGAP)
    {
        /* If the gap position is not found yet, only the newest period may be the */
        /* gap-time. */
        /* -> the newest time is ignored.   */
        phiAbs -= EpmSrv_CnvInc2Ag(1);
    }

    if(EpmHCrS_GetBufSeg( phiAbs, phiLen, &tiSegTmp) == EPMHCRS_ERROR)
    {
        /* Return maximum segment time if the buffer is not filled (i.e read from buffer
           is not successful)*/
        *tiSeg = MAXSINT32;
        return (FALSE);
    }

     /* Copy the value of segment time */
    *tiSeg  = tiSegTmp;
    return (TRUE);
}

#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 1)||(EPMCRS_TIINCOUTPVBL_SC == 3)))
/*
****************************************************************************************************
 * tooth time output function (EpmCrS_tiInc)
 *
 * Type: function
 *
 * The function reads out the tooth times one by one from the crankshaft buffer with respect to last
 * synchro and delivers the set of tooth times as a message array EpmCrS_tiInc[].
 * Resolution of tooth period is 50ns. EpmCrS_tiInc[0] = Oldest tooth period.
 *
 * On demand the tooth times will be corrected by TAA-function and the status of TAA will be built.
****************************************************************************************************
*/
static void EpmCrS_TTOutput_tiInc( void )
{
    sint32 tiIncPer;
    sint16 ctInc;
    sint16 idxWr;

    if ( Epm_nEng < TIOUTMAXRPM )
    {
        /* EpmCrS_tiInc has 16 bits and 50 ns resolution */
        /* ==> it will show wrong values under 310 rpm because of overflow */
        for( ctInc = 0 ; ctInc < EPMCRS_NUMINCOUT_SC ; ctInc++ )
        {
            EpmCrS_tiInc[ctInc] = 0;    /* to avoid any confusion */
        }
    }
    else
    {
        /* get the number of tooth times since last S_0 interrupt out of the buffer  */
        for( ctInc = EPMCRS_NUMINCOUT_SC-1 ; ctInc >= 0; ctInc-- )
        {
            #if (CRS_TAA_SY > 0)
            if( EpmCrS_swtIncSrcOutp_C == EPMCRS_INC_RAW )
            {
            if( EpmHCrS_GetBufPerRaw( ctInc, &tiIncPer ) == EPMHCRS_ERROR )
                {
                    tiIncPer = 0;
                }
            }
            else
            {
                if( EpmHCrS_GetBufPerTAA( ctInc, &tiIncPer ) == EPMHCRS_ERROR )
                {
                    tiIncPer = 0;
                }
            }
            #else  /* if (CRS_TAA_SY == 0)*/
            if( EpmHCrS_GetBufPerRaw( ctInc, &tiIncPer ) == EPMHCRS_ERROR )
            {
                tiIncPer = 0;
            }
            #endif

            /* convert to 50 ns resolution*/
            tiIncPer = tiIncPer / EPMCRS_TI_NS_Q1_2_Q50;
            /* convert the index in reverse order, i.e. [0] is the oldest value */
            idxWr = (sint16)(EPMCRS_NUMINCOUT_SC-1) - ctInc;
            EpmCrS_tiInc[idxWr] = (uint16)tiIncPer;
        }
    }

    #if (CRS_TAA_SY == 2)
    Epm_stToothCkCor = TAA_stToothChkCor;
    #else
    Epm_stToothCkCor = TOOTHCKCOR;
    #endif
}
#endif /* output of EpmCrS_tiInc */


#if ((EPMCRS_TIINCOUT_SC > 0) && ((EPMCRS_TIINCOUTPVBL_SC == 2)||(EPMCRS_TIINCOUTPVBL_SC == 3)))
/*
****************************************************************************************************
 * tooth time output function (EpmCrS_tiIncLRes)
 *
 * Type: function
 *
 * The function reads out a set of tooth times from the crankshaft buffer w.r.t last synchro
 * and delivers it as a message EpmCrS_tiIncLRes[].
 * Resolution of tooth period is 1us and EpmCrS_tiIncLRes[0] = Latest tooth period at synchro
****************************************************************************************************
*/
static void EpmCrS_TTOutput_tiIncLRes( void )
{

    sint32 tiIncPer;
    uint16 ctInc;

    /* get the number of tooth times since last S_0 interrupt out of the buffer  */
    for( ctInc = 0; ctInc < EPMCRS_NUMINCOUT_SC; ctInc++ )
    {
        if( EpmHCrS_GetBufPerRaw( ctInc, &tiIncPer ) == EPMHCRS_ERROR )
        {
            tiIncPer = 0;
        }

        /* convert to ns to us resolution*/
        tiIncPer = tiIncPer / EPMCRS_TIINC_NS_2_US;
        EpmCrS_tiIncLRes[ctInc] = (uint32)tiIncPer;
    }
}
#endif /* output of EpmCrS_tiIncLRes */


/*
****************************************************************************************************
* Calculation of segment time from defined angle position from S0 or S1.
*
****************************************************************************************************
*/
static void EpmCrS_GetSegTime(uint8 numInt)
{
    sint32 tiSegTmp;
    sint16 phiOfs;
    sint16 phiSeg_i16;

    if ((numInt == S_0) || (numInt == S_0_FIRST) || (numInt == S_0_FIRST_START)
    #if (EPM_TDCDSTCLB_SC == 1)
    || (numInt == S_0_H)
    #endif
    )
    #if(EPM_HIRESLSEGLENCAL_SC == 1) //calibration labels are used for calculation of Epm_dnEngHiRes
    {
        EpmCrS_phiSegPos = EpmCrS_phiAgfromS0_C;
    }
    else
    {
        EpmCrS_phiSegPos = EpmCrS_phiAgfromS1_C;
    }
    #else
    {
        EpmCrS_phiSegPos = 0;      //default value of 0 deg CrS is used
    }
    #endif
    /* In case of start interrupts shift the position */
    if (EpmSeq_stCurrInt == ST_S_0_START)
    {
        EpmCrS_phiSegPos = (EpmCrS_phiSegPos - EpmCrS_phiSegPosnCorrnS0) & (sint16) EPM_PHIMAXMSK;
    }
    else if (EpmSeq_stCurrInt == ST_S_1_START)
    {
        EpmCrS_phiSegPos = (EpmCrS_phiSegPos - EpmCrS_phiSegPosnCorrnS1) & (sint16) EPM_PHIMAXMSK;
    }
    else
    {
        /* do nothing */
    }
    phiOfs = (EpmSyn_phiInt - EpmCrS_phiSegPos) & (sint16) EPM_PHIMAXMSK;           // segment position from S0 or S1
    phiSeg_i16 = (sint16)(EpmCrS_phiSegHiRes >> 4);                                   // segment length for the Engine speed calculation

    if (EpmHCrS_GetBufSegHi(phiOfs, phiSeg_i16, &tiSegTmp) == EPMHCRS_ERROR)
    {
        /* The buffer does not have enough time stamps, use EpmCrS_tiSeg as replacement
           Convert EpmCrS_tiSeg to 50ns resolution and Convert EpmCrS_phiSegHiRes to 45.511111 /degCrS resolution

                               ( EpmCrS_tiSeg *(1ms/50ns)) * (EpmCrS_phiSegHiRes / 16)
           EpmCrS_tiSegHiRes = -----------------------------------------------------
                                                     EpmCrS_phiSeg

                               ( 5 * EpmCrS_tiSeg * EpmCrS_phiSegHiRes )
           EpmCrS_tiSegHiRes = ----------------------------------------
                                        (4 * EpmCrS_phiSeg)

        */
        EpmCrS_tiSegHiRes = SrvB_MulDiv_S32S32S32_S32(EpmCrS_tiSeg,(sint32)SrvB_MulDiv32(EpmCrS_phiSegHiRes,5,4), (sint32)(EpmCrS_phiSeg));
    }
    else
    {
        /* the buffer contains enough time stamps, the segment time tiSegTmp is valid */
        /* EpmHCrS_GetBufSegHi return time with resolution 1ns per bit; Convert to 50 ns resolution */
        EpmCrS_tiSegHiRes = SrvB_Div_S32U32_S32(tiSegTmp, 50);
    }
}

#if ((EPM_MEASURE_SY >= 1) && (CRSSENSTYP_SY == 1))
/*
****************************************************************************************************
* Calculation of minimum, maximum and average pulse width over the last segment
*
* Type: Function
* - Calculation of min, max and average pulse width information in case of the engine is stopping
*   or running backwards.
* - Min, max and average pulse width information will be used for better calibration of the
*   plausibility limits.
****************************************************************************************************
*/

static void EpmCrs_PlsWidthMeas(void)
{
    __PRAGMA_USE__epm__nsync__InitRAM__x16__START
    static sint16   ctBufRdIdxLast = 0;
    __PRAGMA_USE__epm__nsync__InitRAM__x16__END
    uint32   plsWidth[6];                  /* Array for min, max and average pulse width for both
                                              forward and reverse direction */
    sint16   ctBufRdIdx;                  /* index  for the counter  */
    sint16   ctIncDiff;                    /* difference between index of two s0 and s1 */
    uint8    stBufRead = 0;

    /* calculate the distance since last interrupt */
    ctBufRdIdx = EpmHCrS_GetRdIdx();
    /* overflow handling */
    ctIncDiff = ((ctBufRdIdx + (sint16) EPMHCRS_SIGBUF_MAX) - ctBufRdIdxLast);
    /* Limit the number elements to EPMHCRS_SIGBUF_MAX */
    ctIncDiff = SrvB_Mod_S32S32_S16_inline((sint32)ctIncDiff, EPMHCRS_SIGBUF_MAX);

    ctBufRdIdxLast = ctBufRdIdx;

    /* check for atleast one new element in the crackshfat buffer */
    if(ctIncDiff > 0)
    {
        stBufRead = EpmHCrS_GetPlsWidthMeasBufAry(ctBufRdIdx, ctIncDiff, plsWidth);

        if(stBufRead == 0)
        {
            EpmCrS_tiDgiPlsFwdMin  = plsWidth[0];
            EpmCrS_tiDgiPlsFwdMax  = plsWidth[1];
            EpmCrS_tiDgiPlsFwdAvrg = plsWidth[2];
            EpmCrS_tiDgiPlsRvsMin  = plsWidth[3];
            EpmCrS_tiDgiPlsRvsMax  = plsWidth[4];
            EpmCrS_tiDgiPlsRvsAvrg = plsWidth[5];
        }
    }
}
#endif
