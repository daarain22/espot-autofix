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

/**
 ***************************************************************************************************
 * \moduledescription
 *
 * reading values of last equidistant camshaft-edge, calculation and correction
 * of camshaft engine speed
 *
 * \scope INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "epmcas_seg_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef EPM_PHIMAXMSK
    #error >>>> 'EPM_PHIMAXMSK' not defined!
#endif
#ifndef EPM_PHIMAX
    #error >>>> 'EPM_PHIMAX' not defined!
#endif
#ifndef CAS_I1_SY
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_I2_SY
    #error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O1_SY
    #error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_O2_SY
    #error >>>> 'CAS_O2_SY' not defined!
#endif
#if (( CAS_I1_SY==0) &&  ( CAS_I2_SY==0) && ( CAS_O1_SY==0) && ( CAS_O2_SY==0))
    #error >>>> No camshaft configured. At least one camshaft must be present!
#endif
#ifndef CAS_FAC_PLAUS_SY
    #error >>>> 'CAS_FAC_PLAUS_SY' not defined!
#endif
#ifndef CAS_ANGLE_SY
    #error >>>> 'CAS_ANGLE_SY' not defined!
#endif
#ifndef CAS_ADAP_SY
    #error >>>> 'CAS_ADAP_SY' not defined!
#endif
#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#endif

#ifndef CAS_DELAY_SC
    #error >>>> 'CAS_DELAY_SC' not defined!
#endif

#ifndef CAMSFT_VARIINTK_SC
    #error >>>> 'CAMSFT_VARIINTK_SC' not defined!
#endif

#ifndef CAMSFT_VARIOUTL_SC
    #error >>>> 'CAMSFT_VARIOUTL_SC' not defined!
#endif

#ifndef CASTYP_SY
    #error >>>> 'CASTYP_SY' not defined!
#endif

#ifndef EPM_INDCAMSFTCFG_SC
    #error >>>> 'EPM_INDCAMSFTCFG_SC' not defined!
#endif

#ifndef EPMCAS_PHITEMPADAPCORSIZEDSTX_SC 
    #error >>>> 'EPMCAS_PHITEMPADAPCORSIZEDSTX_SC' not defined!
#endif
#if ((EPM_INDCAMSFTCFG_SC > 0) && (NUMCASMAX == 1))
    #error >>>> Only one camshaft can be configured, Set EPM_INDCAMSFTCFG_SC to 0!
#endif



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
const sint16* EpmCaS_phiSegLen_p[NUMCASMAX];
#if(CASTYP_SY != 2)
const sint16* EpmCaS_phiSegLenTol_p[NUMCASMAX];
#endif

__PRAGMA_USE__epm__10ms__RAM__x16__START
static sint16 EpmCaS_nEngOld;                       // camshaft speed of previous CaS revolution.
static sint16 EpmCaS_ctCaS1EdgeLst;                 // last edge count of CaS1 for speed plaus.
__PRAGMA_USE__epm__10ms__RAM__x16__END


sint16 EpmCaS_phiRefPos[NUMCASMAX][EPMCAS_NUMSEG_SC];  // reference position of edges
uint8 EpmCaS_dSegSeriesInt[NUMCASMAX][EPMCAS_NUMSEG_SC];
uint8 EpmCaS_numEquiEdge[NUMCASMAX];                           //number of equidistant camshaft edges
const uint8* EpmCaS_dSegSeries_p[NUMCASMAX];

uint8 EpmCaS_numSegSerLst[NUMCASMAX];
uint16 EpmCaS_numPriCamShft;

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#if (CAS_ANGLE_SY>0)
static sint16 EpmCaS_CalcPhiDiff(enum EpmHCaS_numCaS_t numCaS, sint16 phiEdge, uint8 numEdge);
static void EpmCaS_ChkFIdCaSSeg(enum EpmHCaS_numCaS_t numCaS, bool* stCaSIn, bool* stFIdPerm);
static void EpmCaS_LimAgPhaShift(uint8* stAgPhaShift, sint16* agPhaShift, sint16 phiLoLim, sint16 phiUpLim);
#endif

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */
void EpmCaS_SnsrDeActvn_Proc_Ini(void)
{
    enum EpmHCaS_numCaS_t ctCaS;

    /* Assign Primary camshaft selected by calibration */
    EpmCaS_numPriCamShft = EpmCaS_numPriCamSel_C;
    #if (EPM_CAMSFTSNSRDEACTVN_SC == 1)
    /* Deactivate or activate sensor based on calibration */
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        switch(ctCaS)
        {
            #if (CAS_I1_SY == 1)
            case CAS_I1:
            {
                EpmCaS_stSnsrDeActvn[CAS_I1] = EpmCaS_stCaSI1DeActvn_C;
                break;
            }
            #endif
            #if (CAS_O1_SY == 1)
            case CAS_O1:
            {
                EpmCaS_stSnsrDeActvn[CAS_O1] = EpmCaS_stCaSO1DeActvn_C;
                break;
            }
            #endif
            #if (CAS_I2_SY == 1)
            case CAS_I2:
            {
                EpmCaS_stSnsrDeActvn[CAS_I2] = EpmCaS_stCaSI2DeActvn_C;
                break;
            }
            #endif
            #if (CAS_O2_SY == 1)
            case CAS_O2:
            {
                EpmCaS_stSnsrDeActvn[CAS_O2] = EpmCaS_stCaSO2DeActvn_C;
                break;
            }
            #endif
            default:
            {
                break;
            }
        }
    }

    /* Enable Primary camshaft even if it has been disabled by calibration */
    EpmCaS_stSnsrDeActvn[EpmCaS_numPriCamShft] = FALSE;
    #else
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        /* All sensors are active */
        EpmCaS_stSnsrDeActvn[ctCaS] = FALSE;
    }
#endif
}

/**
 ***************************************************************************************************
 * initialize camshaft segment time calculation
 *
 * detailed description of function: The function sets the used global variables in epmcas_seg to 0.
 * The reference position of the camshaft edges is calculated for every configured camshaft.
 ***************************************************************************************************
 */
void EpmCaS_Seg_Proc_IniEnd(void)
{
    #if (CAS_ANGLE_SY==VIA_MESSAGE)
    enum EpmHCaS_numCaS_t    ctCaS;
    #endif
    // initialize global variables of CaS-Seg-System
    EpmCaS_nEng                     = 0;
    EpmCaS_stNEng                   = 0;
    EpmCaS_ctCaS1EdgeLst            = MINSINT16;

    /* MISRA RULE 86 VIOLATION: return value not important */
    /* MISRA RULE 16.10 VIOLATION: return value not important */
    SrvB_MemFill(EpmCaS_phiTempCor, 0, sizeof(EpmCaS_phiTempCor[0])*NUMCASMAX);
    /* MISRA RULE 86, 16.10 VIOLATION: return value not important */
    SrvB_MemFill(EpmCaS_phiCor, 0, sizeof(EpmCaS_phiCor[0])*NUMCASMAX);
    #if (CAS_ANGLE_SY==VIA_MESSAGE)
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        EpmCaS_stphiDiffLim[ctCaS] = RET_SYNADP;
        EpmCaS_phiDiffLim[ctCaS] = 0;
        EpmCaS_tiDifAgPhaLstEdge_mp[ctCaS] = 0;
        EpmCaS_tiDifAgPhaLstTwoEdges_mp[ctCaS] = 0;
        EpmCaS_stAgPhaShift_mp[ctCaS] = EPMCAS_STAGINVALID;
        EpmCaS_stPhaAdpn_mp[ctCaS] = EpmCaS_stAdap[ctCaS];
        EpmCaS_stPhaRefAdpn_mp[ctCaS] = EpmCaS_CheckRefAdapState(ctCaS);
        EpmCaS_ctEdgeEquid[ctCaS] = 0;
        EpmCaS_ctEdgeEquidInt[ctCaS] = 0;
        EpmCaS_tiEdge[ctCaS] = 0;
        EpmCaS_tiEdgeInt[ctCaS] = 0;
        EpmCaS_phiEdge[ctCaS] = 0;
        EpmCaS_phiEdgeInt[ctCaS] = 0;
		EpmCaS_phiTempCorEng[ctCaS]= 0;
    }
    #endif
    DSM_RepSignalQuality (DSQ_EpmCaSSigQuality, DSM_QUAL_ALL_OK );
}

/**
 ***************************************************************************************************
 * initialize camshaft segment time calculation after loss of synchronization
 *
 * detailed description of function: The function (re-)sets some values based on application
 * parameters, which may have changed by INCA.
 ***************************************************************************************************
 */
void EpmCaS_Seg_Proc_SyncIni(void)
{
    uint32  ctEdge;
    enum EpmHCaS_numCaS_t    ctCaS;

    #if ((EPM_INDCAMSFTCFG_SC == 0)&&(NUMCASMAX > 1))
    sint16                  phiEdge;
    sint16                  phiGap2Gap;
    uint8                   numSegId;
    #endif

    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {

        #if(EPM_INDCAMSFTCFG_SC == 0)
        // use the normal application
        /* MISRA RULE 86 VIOLATION: return value not needed */
        for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            SrvB_MemCopy(   &(EpmCaS_dSegSeriesInt[ctCaS][0]),
                        &(EpmCaS_dSegSeries_CA[0]),
                            (sizeof(EpmCaS_dSegSeriesInt[0][0]) * EPMCAS_NUMSEG_SC)
                        );
            EpmCaS_phiSegLen_p[ctCaS] = &EpmCaS_phiSegLen_CA[0];
            #if(CASTYP_SY != 2)
            EpmCaS_phiSegLenTol_p[ctCaS] = &EpmCaS_phiSegLenTol_CA[0];
            #endif
        }
        #else
        #if(CAS_I1_SY == 1)
        SrvB_MemCopy(   &(EpmCaS_dSegSeriesInt[CAS_I1][0]),
                        &(EpmCaS_dSegSeriesI1_CA[0]),
                        (sizeof(EpmCaS_dSegSeriesInt[0][0]) * EPMCAS_NUMSEG_SC)
                    );

        EpmCaS_phiSegLen_p[CAS_I1] = &EpmCaS_phiSegLenI1_CA[0];
        #if(CASTYP_SY != 2)
        EpmCaS_phiSegLenTol_p[CAS_I1] = &EpmCaS_phiSegLenTolI1_CA[0];
        #endif
        #endif

        #if(CAS_O1_SY == 1)
        SrvB_MemCopy(   &(EpmCaS_dSegSeriesInt[CAS_O1][0]),
                        &(EpmCaS_dSegSeriesO1_CA[0]),
                        (sizeof(EpmCaS_dSegSeriesInt[0][0]) * EPMCAS_NUMSEG_SC)
                    );

        EpmCaS_phiSegLen_p[CAS_O1] = &EpmCaS_phiSegLenO1_CA[0];
        #if(CASTYP_SY != 2)
        EpmCaS_phiSegLenTol_p[CAS_O1] = &EpmCaS_phiSegLenTolO1_CA[0];
        #endif
        #endif

        #if(CAS_I2_SY == 1)
        SrvB_MemCopy(   &(EpmCaS_dSegSeriesInt[CAS_I2][0]),
                        &(EpmCaS_dSegSeriesI2_CA[0]),
                        (sizeof(EpmCaS_dSegSeriesInt[0][0]) * EPMCAS_NUMSEG_SC)
                    );

        EpmCaS_phiSegLen_p[CAS_I2] = &EpmCaS_phiSegLenI2_CA[0];
        #if(CASTYP_SY != 2)
        EpmCaS_phiSegLenTol_p[CAS_I2] = &EpmCaS_phiSegLenTolI2_CA[0];
        #endif
        #endif

        #if(CAS_O2_SY == 1)
        SrvB_MemCopy(   &(EpmCaS_dSegSeriesInt[CAS_O2][0]),
                        &(EpmCaS_dSegSeriesO2_CA[0]),
                        (sizeof(EpmCaS_dSegSeriesInt[0][0]) * EPMCAS_NUMSEG_SC)
                    );

        EpmCaS_phiSegLen_p[CAS_O2] = &EpmCaS_phiSegLenO2_CA[0];
        #if(CASTYP_SY != 2)
        EpmCaS_phiSegLenTol_p[CAS_O2] = &EpmCaS_phiSegLenTolO2_CA[0];
        #endif
        #endif
        #endif
    }

        // initialize global variables of CaS-Seg-System
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {

            /* copy calibration value EpmCaS_numSegSerLst_C to message EpmCaS_numSegSerLst for export */
            /* EpmCaS_numSegSerLst contains the number of calibrated camshaft segments - 1 */
            #if(EPM_INDCAMSFTCFG_SC > 0)
            EpmCaS_numSegSerLst[ctCaS] = EpmCaS_numSegSerLst_CA[ctCaS];
            #else
            EpmCaS_numSegSerLst[ctCaS] = EpmCaS_numSegSerLst_C;
            #endif

            /******************************************************************************************/
            /* generate a segment information array with corrected GAP information for systems with   */
            /* several identical, but phase shifted, camshaft wheels.                                 */
            /******************************************************************************************/

            #if ((EPM_INDCAMSFTCFG_SC == 0)&&(NUMCASMAX > 1))
            if (ctCaS != EpmCaS_numPriCamShft)
            {
                phiGap2Gap = ((EPM_PHIMAX) / (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY));
                /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
                phiEdge = (Epm_phiGap2Zero_C + EpmCaS_phiSegOfs_CA [ctCaS]) & (sint16) EPM_PHIMAXMSK;

                for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
                {
                    if (phiEdge > phiGap2Gap)
                    {
                        phiEdge -= phiGap2Gap;
                    }

                    numSegId    = EpmCaS_dSegSeriesInt[ctCaS][ctEdge];
                    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
                    phiEdge     = (phiEdge +
                                   EpmCaS_phiSegLen_p [ctCaS][SrvB_GetBitField( numSegId, SEG_ID_SEG_POS, SEG_ID_SEG_LEN )])
                                   & (sint16) EPM_PHIMAXMSK;

                    if (phiEdge > phiGap2Gap)
                    {
                        SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 1);
                    }
                    else
                    {
                        SrvB_PutBit( numSegId, SEG_ID_GAP_POS, 0);
                    }
                    EpmCaS_dSegSeriesInt[ctCaS][ctEdge] = numSegId;
                }
            }
            #endif

            /* Initialize pointer to camshaft segment information */
            EpmCaS_dSegSeries_p[ctCaS] = &EpmCaS_dSegSeriesInt[ctCaS][0];

            // program maximum number of edges down to EpmHCaS - the value is used for the ctEdgeWcy
            EpmHCaS_SetNumEdgeMax(ctCaS, EpmCaS_numSegSerLst[ctCaS]);

            // calculate values of EpmCaS_phiRefPos and EpmCaS_numEquiEdge
            EpmCaS_phiRefPos[ctCaS][0] = EpmCaS_phiSegOfs_CA[ctCaS];
            EpmCaS_numEquiEdge[ctCaS] = 0;

            for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
            {
                if(ctEdge != EpmCaS_numSegSerLst[ctCaS])
				{
					/* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
					EpmCaS_phiRefPos[ctCaS][ctEdge+1] =
						(EpmCaS_phiRefPos [ctCaS] [ctEdge] +
						 EpmCaS_phiSegLen_p [ctCaS][ EpmCaS_dSegSeriesInt[ctCaS][ctEdge] & WITH_SEG]) & ((sint16)EPM_PHIMAXMSK);
				}
                //calculate number of equidistant edges from the calibration
                if (SrvB_GetBit(EpmCaS_dSegSeriesInt[ctCaS][ctEdge],SEG_ID_SEGEDGE_POS))
                {
                    EpmCaS_numEquiEdge[ctCaS]++;
                }
            }

            if (EpmCaS_numEquiEdge[ctCaS] == 0)
            {   //prevent bad consequences in case of wrong calibration
                //we need at least one equidistant edge
                EpmCaS_numEquiEdge[ctCaS] = 1;
            }

            EpmCaS_stPosValid[ctCaS]=FALSE;
        }

        #if (CAS_DELAY_SC == 1)
        // program delay-angle for camshaft-signal
        EpmHCaS_SetDelayAngle(EpmCaS_phiDelaySig_C);
        #endif
    }



/**
 ***************************************************************************************************
 * segment time calculation and angle difference to applicated value
 *
 * detailed description of function: The function calculates the camshaft segment time and the
 * angle difference from the real edge-value to the applicated values
 ***************************************************************************************************
 */
void EpmCaS_Seg_10ms_Proc(void)
{
    EpmHCaS_stBufCtr_t    stBufCtr;         // control structure for camshaft buffer accesses

    sint32                tiRev;            // temporary segment-time
    sint32                tiEdge;
    sint32                tiEdgeLst;
    sint32                nEngLow;
    sint32                nEngHigh;
    sint16                ctCaSEdge;                // value of current edge counter
    sint16                numEdgeDiff;              // temp. diff between new and last edge count
    sint16                numSuperiorEdges;         // temp. number of edges after reference edge
    uint8                 numSegSerLst = EpmCaS_numSegSerLst[EpmCaS_numPriCamShft] + 1;
__PRAGMA_USE__epm__10ms__RAM__arr16__START
    static SrvB_SWTmrS16 EpmCaS_TimeoutTmr[NUMCASMAX];         // camshaft SW-Timer for timeout
    static sint16        EpmCaS_ctCaSEdgeLast[NUMCASMAX]; // value of edge counter at start of SW-Timer
__PRAGMA_USE__epm__10ms__RAM__arr16__END
    enum EpmHCaS_numCaS_t ctCaS;      // counter for camshaft number

    #if (CAS_ANGLE_SY==VIA_MESSAGE)
    EpmCaS_Ifc_t tempCaSPos;
    #endif
    #if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0))
    if(Epm_nEng > EpmCaS_nCaSSigInvld_C)
    {
        DSM_RepSignalQuality (DSQ_EpmCaSSigQuality, DSM_QUAL_INVALID );
    }
    else if(Epm_nEng <= EpmCaS_nCaSSigVld_C)
    {
        DSM_RepSignalQuality (DSQ_EpmCaSSigQuality, DSM_QUAL_ALL_OK );
    }
    else
    {
        //no change in signal quality
    }
    #else
    DSM_RepSignalQuality (DSQ_EpmCaSSigQuality, DSM_QUAL_ALL_OK );
    #endif

    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        if(EpmCaS_stSnsrDeActvn[ctCaS] == FALSE)
        {
            /**********************************************************************************/
            /* AngleCorrect                                                                   */
            /**********************************************************************************/

            EpmCaS_phiCor[ctCaS]=SrvX_IpoCurveS16( (sint32) Epm_nEng, EpmCaS_phiNCor_CUR)
                                                + EpmCaS_phiTempCor[ctCaS];
            // correction of camshaft sensor calibration because of engine-speed and temperature
            EpmHCaS_SetAgCor(ctCaS,EpmCaS_phiCor[ctCaS],EpmCaS_phiCor[ctCaS]);




            if ( EpmHCaS_PrepBuf(ctCaS, &stBufCtr) )
            {
                // access to buffer of this camshaft is possible

                /**************************************************************************************/
                /* Camshaft counters                                                                  */
                /**************************************************************************************/
                EpmCaS_allCaSEdges[ctCaS] = (uint8) stBufCtr.ctEdge;

                switch(ctCaS)
                {
                    #if (CAS_I1_SY == 1)
                    case CAS_I1:
                    {
                        EpmCaS_CASI1ctEdge10msU8 = EpmCaS_allCaSEdges[ctCaS];
                        break;
                    }
                    #endif
                    #if (CAS_O1_SY == 1)
                    case CAS_O1:
                    {
                        EpmCaS_CASO1ctEdge10msU8 = EpmCaS_allCaSEdges[ctCaS];
                        break;
                    }
                    #endif
                    #if (CAS_I2_SY == 1)
                    case CAS_I2:
                    {
                        EpmCaS_CASI2ctEdge10msU8 = EpmCaS_allCaSEdges[ctCaS];
                        break;
                    }
                    #endif
                    #if (CAS_O2_SY == 1)
                    case CAS_O2:
                    {
                        EpmCaS_CASO2ctEdge10msU8 = EpmCaS_allCaSEdges[ctCaS];
                        break;
                    }
                    #endif
                    default:
                    {
                        break;
                    }

                }

                /**************************************************************************************/
                /* CheckTimeout                                                                       */
                /**************************************************************************************/
                ctCaSEdge = EpmHCaS_GetCtEdge(&stBufCtr);
                if ( EpmCaS_ctCaSEdgeLast[ctCaS] != ctCaSEdge)
                {
                    // start SW-Timer after new edge on camshaft signal
                    SrvB_StartSWTmrS16(&EpmCaS_TimeoutTmr[ctCaS]);
                    EpmCaS_ctCaSEdgeLast[ctCaS] = ctCaSEdge;
                }
                else
                {
                    // no new edge since last call of function - check timeout
                    if (SrvB_DiffSWTmrS16(&EpmCaS_TimeoutTmr[ctCaS]) >= (EpmCaS_tiTimeout_C))
                    {
                         // Timeout reached
                        if ( (EpmCrS_stSigMode != WAITGAP) && (EpmCrS_stSigMode != GAPFOUND) )
                        {
                            // crankshaft signal is not plausible - reset ctValidTime of camshaftbuffer
                            EpmHCaS_ResetCtValidTime(ctCaS);
                            if (ctCaS == EpmCaS_numPriCamShft)
                            {
                               // initialize values for camshaft speed plausibilisation
                                EpmCaS_ctCaS1EdgeLst    = MINSINT16;
                                EpmCaS_nEng             = 0;
                                EpmCaS_nEngOld          = 0;
                                EpmCaS_stNEng           = 0;
                            }
                        }
                    }
                }

                /**************************************************************************************/
                /* SegTime                                                                     */
                /**************************************************************************************/
                if (ctCaS == EpmCaS_numPriCamShft)
                {
                    // after initialisation only set the start edge count. This determines the
                    // reference edge for measuring one camshaft revolution.
                    if(EpmCaS_ctCaS1EdgeLst == MINSINT16)
                    {
                        EpmCaS_ctCaS1EdgeLst    = ctCaSEdge;
                    }
                    else
                    {
                        // calculate the edge count difference
                        /* MISRA RULE 37 VIOLATION: overflow is avoided by EPMHCAS_EDGECNT_MAX */
                        numEdgeDiff          = (ctCaSEdge - EpmCaS_ctCaS1EdgeLst) & EPMHCAS_EDGECNT_MAX;

                        // if at least one camshaft revolution is passed calculate time diff. between
                        // reference edge and the same edge one revolution ago.
                        if (numEdgeDiff > numSegSerLst)
                        {
                            numSuperiorEdges        = (sint16)(numEdgeDiff % numSegSerLst);

                            // set last edge count to the reference edge of the new cycle
                            EpmCaS_ctCaS1EdgeLst    += numEdgeDiff - numSuperiorEdges;

                            // the camshaft-engine-speed is only calculated from the first camshaft
                            // read the time-stamps of the last edge and the corresponding edge one
                            // revolution before!
                            /* MISRA RULE 33 VIOLATION: the parameter is not used if FALSE is returned*/
                            if (EpmHCaS_GetBufTime(&stBufCtr, &tiEdgeLst, numSegSerLst) && EpmHCaS_GetBufTime(&stBufCtr, &tiEdge, 0))
                            {
                                // calculate time for one camshaft-revolution - both times are valid
                                if (tiEdge > tiEdgeLst)
                                {
                                    tiRev = (sint32) (tiEdge - tiEdgeLst);
                                }
                                else
                                {
                                    // handling for the overflow of the timer
                                    tiRev = (sint32) (tiEdge - tiEdgeLst) + (sint32)EpmHwe_GetCaSTimestampMax();
                                }
                            }
                            else
                            {
                                // at least one time is not valid - set tiRev to maximum
                                tiRev = MAXSINT32;
                            }

                            // save the previous value of the camshaft speed
                            EpmCaS_nEngOld = EpmCaS_nEng;

                            // calculate camshaft-speed in CrS-rev/min - time is based on CaS-rev,
                            // but engine-speed is based on CrS-rev - multiply with 2
                            EpmCaS_nEng = SrvB_Div16( (FAC_USEC_TO_RPM * EPM_N_RES_REV * 2), tiRev );

                            //write the camshaft speed to measurement point - this value is calculated
                            // into real camshaft speed
                            EpmCaS_nCaS_mp = EpmCaS_nEng;
                        }
                    }
                }
            }
            else
            {
                // access to buffer not possible - do nothing (until now!)
            }
            #if (CAS_ANGLE_SY==VIA_MESSAGE)
            tempCaSPos.agPhaShiftRel = EpmCaS_phiDiffLim[ctCaS];
            tempCaSPos.tiDifAgPhaLstEdge = 0;
            tempCaSPos.tiDifAgPhaLstTwoEdges = 0;
            EpmCaS_getPos(ctCaS, &tempCaSPos);
            EpmCaS_ctEdgeEquid[ctCaS] = EpmCaS_ctEdgeEquidInt[ctCaS];
            EpmCaS_tiEdge[ctCaS] = EpmCaS_tiEdgeInt[ctCaS];
            EpmCaS_phiEdge[ctCaS] = EpmCaS_phiEdgeInt[ctCaS];
            EpmCaS_phiDiffLim[ctCaS] = tempCaSPos.agPhaShiftRel;
            EpmCaS_tiDifAgPhaLstEdge_mp[ctCaS] = tempCaSPos.tiDifAgPhaLstEdge;
            EpmCaS_tiDifAgPhaLstTwoEdges_mp[ctCaS] = tempCaSPos.tiDifAgPhaLstTwoEdges;
            EpmCaS_stAgPhaShift_mp[ctCaS] = tempCaSPos.stAgPhaShift;
            EpmCaS_stPhaAdpn_mp[ctCaS] = tempCaSPos.stPhaAdpn;
            EpmCaS_stPhaRefAdpn_mp[ctCaS] = tempCaSPos.stPhaRefAdpn;
            #endif
        }
    }

    /**********************************************************************************************/
    /* EpmCaS_SpdPlaus                                                                            */
    /**********************************************************************************************/

    // plausibilisation of camshaft-engine-speed  (only done for first camshaft)
    if ( (EpmCaS_nEngOld != 0) && (EpmCaS_nEng != 0) )
    {
        // calculate lower plaus-limit
        nEngLow = SrvB_MulDiv32((sint32) EpmCaS_nEngOld,
                                (sint32) SrvX_IpoGroupCurveS16( SrvX_DistrSearchS16( EpmCaS_nEng,
                                                                EpmCaS_facPlaus_DST[0],
                                                                &EpmCaS_facPlaus_DST[1]),
                                                                EpmCaS_facPlausLow_GCUR),
                                  CAS_FAC_PLAUS_SY);
        // calculate upper plaus-limit
        nEngHigh = SrvB_MulDiv32((sint32) EpmCaS_nEngOld,
                                 (sint32) SrvX_IpoGroupCurveS16( SrvX_DistrSearchS16( EpmCaS_nEng,
                                                                EpmCaS_facPlaus_DST[0],
                                                                &EpmCaS_facPlaus_DST[1]),
                                                                EpmCaS_facPlausHigh_GCUR),
                                 CAS_FAC_PLAUS_SY);

        if (EpmCaS_nEng < nEngLow )
        {
            // Reset Valid Bit because of error occurrence
            SrvB_ClrBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS);
            // EpmCaS_nEng is below lower plaus-limit
            SrvB_SetBit(EpmCaS_stNEng, EPMCAS_DYNLOW_POS);
            EpmCaS_tiNEngRstTimer=EpmCaS_tiTimeout_C;
        }
        else if (EpmCaS_nEng > nEngHigh)
        {
            // Reset Valid Bit because of error occurrence
            SrvB_ClrBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS);
            // EpmCaS_nEng is above upper plaus-limit
            SrvB_SetBit(EpmCaS_stNEng, EPMCAS_DYNHIGH_POS);
            EpmCaS_tiNEngRstTimer=EpmCaS_tiTimeout_C;
        }
        else if( EpmCaS_nEng > EPM_NMAX )
        {
            // Reset Valid Bit because of error occurrence
            SrvB_ClrBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS);
            // EpmCaS_nEng is above maximum speed
            SrvB_SetBit(EpmCaS_stNEng, EPMCAS_HIGHSPEED_POS);
            EpmCaS_tiNEngRstTimer=EpmCaS_tiTimeout_C;
        }
        else if(!DSM_GetDscPermission (FId_EpmCaSSpdPlaus))
        {
            // Reset Valid Bit because of error occurrence
            SrvB_ClrBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS);
            // FId for the used camshaft is locked
            SrvB_SetBit(EpmCaS_stNEng, EPMCAS_FID_POS);
            EpmCaS_tiNEngRstTimer=EpmCaS_tiTimeout_C;
        }
        else
        {
            if(EpmCaS_tiNEngRstTimer>0)
            {
                EpmCaS_tiNEngRstTimer--;
            }
            else
            {   //reset error bits after healing time passed
                EpmCaS_stNEng=0;
                // EpmCaS_nEng-value is tested
                SrvB_SetBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS);
            }
        }
    }
}



#if (CAS_ANGLE_SY>0)

__PRAGMA_USE__CODE__epm__NormalSpeed__START
/**
 ***************************************************************************************************
 * Calculate angle between current edge position and adapted/ calibrated angle position.
 *
 *
 * \param EpmHCaS_numCaS_t numCaS number of camshaft.
 * \param sint16 phiEdge current edge position.
 * \param uint8 numEdge number of the edge for which the calculation will be done.
 * \retval sint16 calculated angle between current edge position and adapted edge position. If no
 *                adapted position available calibrated position will be used
 ***************************************************************************************************
 */
static sint16 EpmCaS_CalcPhiDiff(enum EpmHCaS_numCaS_t numCaS, sint16 phiEdge, uint8 numEdge)
{
    sint16 phiDiff;
    sint16 phiEdgeRefPos;
	sint16 phiTempCorEng; // temperature correction factor
	
	//Message is copied to a local in order to avoid message copies
	phiTempCorEng = EpmCaS_phiTempCorEng[numCaS];
	
    #if (CAS_ADAP_SY>0)
    if(EpmCaS_stAdap[numCaS]==EPMCAS_STFULLADAP)
    {
        // phiRefPos is obtained at Current temperature 
        phiEdgeRefPos = EpmCaS_GetAgAdapRefPos(numCaS, numEdge);
    }
    else
    {
        /* phiRefPos takes the calibrated value which is at reference temperature , this is  
		brought to current temperature by adding temperature correction factor*/
		
        phiEdgeRefPos = EpmCaS_phiRefPos[numCaS][numEdge];
		phiEdgeRefPos = (phiEdgeRefPos + phiTempCorEng);		
    }
    #else
	/* phiRefPos takes the calibrated value which is at reference temperature , this is  
    brought to current temperature by adding temperature correction factor*/
    phiEdgeRefPos = EpmCaS_phiRefPos[numCaS][numEdge];
	phiEdgeRefPos = (phiEdgeRefPos + phiTempCorEng);
   #endif
    phiDiff = phiEdge - phiEdgeRefPos;

    if (phiDiff > (EPM_PHIMAX / 2))
    {
        phiDiff = (phiDiff - EPM_PHIMAX);

    }
    else if(phiDiff < (-EPM_PHIMAX / 2))
    {
        phiDiff = (phiDiff + EPM_PHIMAX);
    }
    else
    {
        //do nothing, for MISRA
    }
    return(phiDiff);

}
__PRAGMA_USE__CODE__epm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * calculate correction value on temperature for existing camshafts
 *
 * detailed description of function: The function calculates the correction values for EpmCaS_phi
 * on engine temperature in in 1000ms process
 ***************************************************************************************************
 */
void EpmCaS_SegTempCor_Proc_1000ms(void)
{
    sint32 TmpTempDistPnt = 0;                 // temporary temperature distribution point in DST
    sint16 tCurr;                              // temporary value for current temperature 
    sint16 phiTempCorr;

    // search for TmpTempDistPnt in DST once for all camshafts
    TmpTempDistPnt = SrvX_DistrSearchS16( (sint32)EngDa_tEng,
                                      EpmCaS_phiTempCor05_DST[0], &EpmCaS_phiTempCor05_DST[1]);

    // check for the current temperature
	tCurr = EngDa_tFld[EpmCaS_nrTempSeln_C];
	
    // calculate phiTempCorr for every camshaft sensors
    #if (CAS_I1_SY == 1)
    // inlet camshaft1 exists
    if(EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE)
    {
    EpmCaS_phiTempCor[CAS_I1]=SrvX_IpoGroupCurveS16(TmpTempDistPnt,EpmCaS_phiTempCorI1_GCUR);
	phiTempCorr = SrvX_IpoCurveS16(tCurr, EpmCaS_phiTempCorEngI1_CUR);
	// The temperature correction for engine characteristics is calculated for inlet camshaft1 
	EpmCaS_phiTempCorEng[CAS_I1] =(phiTempCorr - SrvX_IpoCurveS16(EpmCaS_tRefCal_C, EpmCaS_phiTempCorEngI1_CUR));
    }
    #endif

    #if (CAS_O1_SY == 1)
    // outlet camshaft1 exists
    if(EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE)
    {
    EpmCaS_phiTempCor[CAS_O1]=SrvX_IpoGroupCurveS16(TmpTempDistPnt,EpmCaS_phiTempCorO1_GCUR);
	phiTempCorr = SrvX_IpoCurveS16(tCurr, EpmCaS_phiTempCorEngO1_CUR);
    // The temperature correction for engine characteristics is calculated for outlet camshaft1
	EpmCaS_phiTempCorEng[CAS_O1] =(phiTempCorr - SrvX_IpoCurveS16(EpmCaS_tRefCal_C, EpmCaS_phiTempCorEngO1_CUR));
    }
    #endif

    #if (CAS_I2_SY == 1)
    // inlet camshaft2 exists
    if(EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE)
    {
    EpmCaS_phiTempCor[CAS_I2]=SrvX_IpoGroupCurveS16(TmpTempDistPnt,EpmCaS_phiTempCorI2_GCUR);
	phiTempCorr = SrvX_IpoCurveS16(tCurr, EpmCaS_phiTempCorEngI2_CUR);
	// The temperature correction for engine characteristics is calculated for inlet camshaft2
	EpmCaS_phiTempCorEng[CAS_I2] =(phiTempCorr - SrvX_IpoCurveS16(EpmCaS_tRefCal_C, EpmCaS_phiTempCorEngI2_CUR));
    }
    #endif

    #if (CAS_O2_SY == 1)
    // outlet camshaft2 exists
    if(EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE)
    {
    EpmCaS_phiTempCor[CAS_O2]=SrvX_IpoGroupCurveS16(TmpTempDistPnt,EpmCaS_phiTempCorO2_GCUR);
	phiTempCorr = SrvX_IpoCurveS16(tCurr, EpmCaS_phiTempCorEngO2_CUR);
	// The temperature correction for engine characteristics is calculated for outlet camshaft2
	EpmCaS_phiTempCorEng[CAS_O2] =(phiTempCorr - SrvX_IpoCurveS16(EpmCaS_tRefCal_C, EpmCaS_phiTempCorEngO2_CUR));
    }
    #endif
}

#if (CAS_ANGLE_SY>0)
/**
***************************************************************************************************
* calculate position and status of the position calculation for the specified camshaft
*
* numCaS number of the specified camshaft
*  CaSPos pointer to the structure containing shift angle and status information for the requested camshaft
 ***************************************************************************************************
 */
void EpmCaS_getPos(enum EpmHCaS_numCaS_t numCaS, EpmCaS_Ifc_t* CaSPos)
{
    EpmHCaS_stBufCtr_t      stBufCtr;         // control structure for camshaft buffer accesses
    EpmHCaS_BufValEquid_t   BufVal;           // structure for values of equidistant edges
    sint32 tiEdgeLast;
    sint16 phiDiffCurr;
    uint8  tmp_status;
    uint8  stCaSPos; //local copy of EpmSyn_stCaSPos
    bool   FIdPermission;//result of the FId test for the evaluated camshaft
    bool   bankin; //temp. variable which shows if the camshaft is on the inlet bank

    /* local variables for camshaft position filter */
    EpmHCaS_BufValEquid_t BufValTmp;
    sint16 phiDiffEdgeOld;
    sint16 phiEdgeDvtOld;
    sint16 phiEdgeDvtCurr;
    sint16 phiEdgeDvtDiff;
    sint16 phiEdgeCorr;
    sint32 phiDiffAvrgAccmlte;
    bool   stPhiDiffAvrgVld;
    uint8  numEdgeFltAvrgInt;
    uint8  numEdgeAvrg;

    numEdgeFltAvrgInt = EpmCaS_numEdgeFltAvrg_CA[numCaS];

    if((Epm_stSync >= EpmCaS_stMinSyncCaSAg_C)
        #if (CAS_ADAP_SY>0)
        &&
        (
            (EpmCaS_stAdap[numCaS] == EPMCAS_STFULLADAP)
            ||
            (SrvB_GetBit(EpmCaS_swtSeg_C, EPMCAS_DSBLSTADAPCHK_POS))
        )
        #endif
        &&
        (EpmCaS_stSnsrDeActvn[numCaS] == FALSE)
      )
    {
        stCaSPos = EpmSyn_stCaSPos[numCaS];// make a local copy
        if((stCaSPos==EPMSYN_CASPOS_VALID) || (stCaSPos==EPMSYN_CASPOS_SWTOFF))
        {
            //valid position found or pattern matching disabled for this camshaft, calculate angle
            EpmCaS_stPosValid[numCaS]=TRUE;
        }
        else if ( (stCaSPos == EPMSYN_WRONG_SEG_LEN) ||
             (stCaSPos == EPMSYN_SIGTAB_END)    ||
             (stCaSPos == EPMSYN_SIGTAB_SEQ)    ||
             (stCaSPos == EPMSYN_EXCEED_TOLC)
            )
        {
            //there was an error, stop angle calculation until a valid position found
            EpmCaS_stPosValid[numCaS]=FALSE;
        }
        else
        {
            //neither an error nor a valid position found, keep the status of angle calculation
        }


        if (EpmCaS_stPosValid[numCaS])
        {
            switch(numCaS)
            {
                #if (CAS_I1_SY==1)
                case CAS_I1:
                {
                    FIdPermission=DSM_GetDscPermission (FId_EpmCaSSegI1);
                    bankin=TRUE;
                    break;
                }
                #endif
                #if (CAS_O1_SY==1)
                case CAS_O1:
                {
                    FIdPermission=DSM_GetDscPermission (FId_EpmCaSSegO1);
                    bankin=FALSE;
                    break;
                }
                #endif
                #if (CAS_I2_SY==1)
                case CAS_I2:
                {
                    FIdPermission=DSM_GetDscPermission (FId_EpmCaSSegI2);
                    bankin=TRUE;
                    break;
                }
                #endif
                #if (CAS_O2_SY==1)
                case CAS_O2:
                {
                    FIdPermission=DSM_GetDscPermission (FId_EpmCaSSegO2);
                    bankin=FALSE;
                    break;
                }
                #endif
                default:
                {
                    FIdPermission=FALSE;
                    bankin=TRUE;
                    break;
                }

            }

            if (FIdPermission)
            {
                if ( EpmHCaS_PrepBuf(numCaS, &stBufCtr) != FALSE )
                {
                    /****************************************************************************/
                    /* ReadSigBuf                                                               */
                    /****************************************************************************/


                    // get angle and time of last equidistant edge
                    if ( EpmHCaS_GetBufAgTimEquid(&stBufCtr, &BufVal, 1) == AG_AND_TIME_VALID )
                    {
                        tiEdgeLast=BufVal.tiEdge;

                        // get angle and time of current equidistant edge
                        if ( EpmHCaS_GetBufAgTimEquid(&stBufCtr, &BufVal, 0) == AG_AND_TIME_VALID )
                        {
                            //copy to messages if this is selected by feature, necessary for some customer adaptation algorithms
                            #if (CAS_ANGLE_SY==VIA_MESSAGE)
                                EpmCaS_ctEdgeEquidInt[numCaS]=BufVal.ctEdgeEquid;
                                EpmCaS_tiEdgeInt[numCaS]=BufVal.tiEdge;
                                EpmCaS_phiEdgeInt[numCaS]=BufVal.phiEdge;
                            #endif

                            /******************************************************************************************************************/
                            /** If EpmCaS_numEdgeFltAvrg_C is calibrated to 0 the averaging function is deactivated and only element 0 of       */
                            /** the camshaft buffer of equidistant edges is used.                                                             */
                            /** If EpmCaS_numEdgeFltAvrg_C is calibrated to > 0, additionally the equidistant edges from elements               */
                            /** EpmCaS_numEdgeFltAvrg_C to element 1 are used to calculate an average position and the deviation of the       */
                            /** edge element EpmCaS_numEdgeFltAvrg_C to the average position.                                                  */
                            /** To compensate a cyclical disturbance EpmCaS_numEdgeFltAvrg_C has to be calibrated to number of the equidistant*/
                            /** edge that should be used as a reference for the compensation of the latest edge.                              */
                            /******************************************************************************************************************/
                            if(numEdgeFltAvrgInt>0)
                            {
                                /* set status of averaging to valid */
                                stPhiDiffAvrgVld = TRUE;
                                phiDiffAvrgAccmlte = PHI(0);
                                phiDiffEdgeOld = PHI(0);

                                for (numEdgeAvrg = numEdgeFltAvrgInt; numEdgeAvrg >= 1; numEdgeAvrg--)
                                {
                                    /* consider the size of EPMHWE_CAS_NUMBUFSIZE for the oldest element required for averaging */
                                    if( EpmHCaS_GetBufAgTimEquid(&stBufCtr, &BufValTmp, numEdgeAvrg) != AG_AND_TIME_VALID )
                                    {
                                        /* set status of averaging to invalid since there are not a sufficient number of valid equidistant
                                           edges in the buffer */
                                        stPhiDiffAvrgVld = FALSE;
                                    }
                                    else
                                    {
                                        /* accumulate the camshaft positions for averaging */
                                        phiDiffAvrgAccmlte += EpmCaS_CalcPhiDiff(numCaS,BufValTmp.phiEdge,BufValTmp.ctEdgeEquid) ;
                                        if(numEdgeAvrg == numEdgeFltAvrgInt)
                                        {
                                            /* store measured angle deviation of the reference edge element No. EpmCaS_numEdgeFltAvrg_C */
                                            phiDiffEdgeOld = EpmCaS_CalcPhiDiff(numCaS,BufValTmp.phiEdge,BufValTmp.ctEdgeEquid);
                                        }
                                    }
                                }

                                /* check if status for averaging is still valid, that means all necessary edges could be read successfully */
                                if(stPhiDiffAvrgVld)
                                {
                                    /* calculate the average camshaft position of the edges No. EpmCaS_numEdgeFltAvrg_C to No. 1 */
                                    phiDiffAvrgAccmlte = SrvB_Div32(phiDiffAvrgAccmlte, numEdgeFltAvrgInt);
                                    /* calculate the deviation of the edge No. EpmCaS_numEdgeFltAvrg_C to the average camshaft position */
                                    phiEdgeDvtOld = (sint16)phiDiffAvrgAccmlte - phiDiffEdgeOld;
                                    /* calculate the deviation of the current edge to the average camshaft position */
                                    phiEdgeDvtCurr = (sint16)phiDiffAvrgAccmlte - EpmCaS_CalcPhiDiff(numCaS,BufVal.phiEdge,BufVal.ctEdgeEquid);
                                    /* calculate the difference between the deviation of the edge No. EpmCaS_numEdgeFltAvrg_C and the current
                                       edge to the average camshaft position. With that value dynamics in the camshaft position can be detected */
                                    phiEdgeDvtDiff = SrvB_Abs16(phiEdgeDvtOld-phiEdgeDvtCurr);
                                    /* copy phiEdgeDvtDiff to measurement point to assist the calibration of EpmCaS_phiEdgeDvtMax_CA */
                                    EpmCaS_phiEdgeDvt_mp[numCaS] = phiEdgeDvtDiff;

                                    /* check if dynamics in the camshaft position is smaller than EpmCaS_phiEdgeDvtMax_CA */
                                    if (phiEdgeDvtDiff <= EpmCaS_phiEdgeDvtMax_CA[numCaS])
                                    {
                                        /* set correction value for current edge to the deviation value phiEdgeDvtOld of the edge No. EpmCaS_numEdgeFltAvrg_C */
                                        phiEdgeCorr = phiEdgeDvtOld;
                                        EpmCaS_stAgPhaShiftFltActv_mp[numCaS] = 1;
                                    }
                                    else
                                    {
                                        /* dynamics are to large, use uncorrected camshaft position value - set correction value for current edge to 0 */
                                        phiEdgeCorr = 0;
                                        EpmCaS_stAgPhaShiftFltActv_mp[numCaS] = 0;
                                    }

                                }
                                /* status for averaging is not valid, that means not all necessary edges could be read - set correction value for current edge to 0 */
                                else
                                {
                                    phiEdgeCorr = 0;
                                    EpmCaS_stAgPhaShiftFltActv_mp[numCaS] = 0;
                                }

                                /* calculate the current camshaft position value with correction of filter */
                                phiDiffCurr=EpmCaS_CalcPhiDiff(numCaS,BufVal.phiEdge+phiEdgeCorr,BufVal.ctEdgeEquid);
                            }
                            else
                            {
                                /* calculate the current camshaft position value without correction of filter */
                                phiDiffCurr=EpmCaS_CalcPhiDiff(numCaS,BufVal.phiEdge,BufVal.ctEdgeEquid);
                                EpmCaS_stAgPhaShiftFltActv_mp[numCaS] = 0;
                            }

                            //get time between 2 last equidistant edges
                            CaSPos->tiDifAgPhaLstTwoEdges= BufVal.tiEdge-tiEdgeLast;
                            if(CaSPos->tiDifAgPhaLstTwoEdges<0)
                            {   // handling for the overflow of the timer
                                CaSPos->tiDifAgPhaLstTwoEdges=CaSPos->tiDifAgPhaLstTwoEdges + (sint32)EpmHwe_GetCaSTimestampMax();
                            }

                            //get time between last equidistant edge and now
                            CaSPos->tiDifAgPhaLstEdge=(sint32)EpmHwe_CnvTimeClockTicks2US (EpmHwe_GetTimeClock())-BufVal.tiEdge;
                            if(CaSPos->tiDifAgPhaLstEdge<0)
                            {   // handling for the overflow of the timer
                                CaSPos->tiDifAgPhaLstEdge=CaSPos->tiDifAgPhaLstEdge + (sint32)EpmHwe_GetCaSTimestampMax();
                            }

                            /******************************************************************/
                            /* mech_limit                                                     */
                            /******************************************************************/

                            if(bankin)
                            {
                                #if ((CAS_I1_SY==1) || (CAS_I2_SY==1))
                                if(phiDiffCurr>EpmCaS_phiUpLimIn_C)
                                {
                                   CaSPos->agPhaShiftRel = EpmCaS_phiUpLimIn_C;
                                   EpmCaS_ActivatePatmat(numCaS);
                                   tmp_status=RET_MECHLIM;
                                   CaSPos->stAgPhaShift = EPMCAS_STAGLIMITED;
                                }
                                else if(phiDiffCurr<EpmCaS_phiLoLimIn_C)
                                {
                                   CaSPos->agPhaShiftRel= EpmCaS_phiLoLimIn_C;
                                   EpmCaS_ActivatePatmat(numCaS);
                                   tmp_status=RET_MECHLIM;
                                   CaSPos->stAgPhaShift = EPMCAS_STAGLIMITED;
                                }
                                else
                                {
                                   CaSPos->agPhaShiftRel=  phiDiffCurr;
                                   tmp_status=RET_OK;
                                   CaSPos->stAgPhaShift = EPMCAS_STAGVALID;
                                }
                                #endif
                            }
                            else
                            {
                                #if ((CAS_O1_SY==1) || (CAS_O2_SY==1))
                                if(phiDiffCurr>EpmCaS_phiUpLimOut_C)
                                {
                                   CaSPos->agPhaShiftRel= EpmCaS_phiUpLimOut_C;
                                   EpmCaS_ActivatePatmat(numCaS);
                                   tmp_status=RET_MECHLIM;
                                   CaSPos->stAgPhaShift = EPMCAS_STAGLIMITED;
                                }
                                else if(phiDiffCurr<EpmCaS_phiLoLimOut_C)
                                {
                                   CaSPos->agPhaShiftRel= EpmCaS_phiLoLimOut_C;
                                   EpmCaS_ActivatePatmat(numCaS);
                                   tmp_status=RET_MECHLIM;
                                   CaSPos->stAgPhaShift = EPMCAS_STAGLIMITED;
                                }
                                else
                                {
                                   CaSPos->agPhaShiftRel=  phiDiffCurr;
                                   tmp_status=RET_OK;
                                   CaSPos->stAgPhaShift = EPMCAS_STAGVALID;
                                }
                                #endif
                            }
                        }
                        else
                        {
                            tmp_status=RET_GETCUR;
                            CaSPos->stAgPhaShift = EPMCAS_STAGFROZEN;
                        }
                    }
                    else
                    {
                        tmp_status=RET_GETLST;
                        CaSPos->stAgPhaShift = EPMCAS_STAGFROZEN;
                    }
                }
                else
                {
                    tmp_status=RET_PREP;
                }
            }
            else
            {
                tmp_status=RET_PERM;
            }
        }
        else
        {
            tmp_status=RET_NOVALIDEDGE;
        }
    }
    else
    {
        tmp_status=RET_SYNADP;
    }

    if ((tmp_status==RET_SYNADP)||(tmp_status==RET_PERM)||(tmp_status==RET_PREP)||(tmp_status==RET_NOVALIDEDGE))
    {
        CaSPos->tiDifAgPhaLstEdge = 0;
        CaSPos->tiDifAgPhaLstTwoEdges = 0;
        CaSPos->agPhaShiftRel = 0;
        CaSPos->stAgPhaShift = EPMCAS_STAGINVALID;
    }
    CaSPos->stPhaAdpn = EpmCaS_stAdap[numCaS];

    CaSPos->stPhaRefAdpn = EpmCaS_CheckRefAdapState(numCaS);

    #if (CAS_ADAP_SY == 3)
    CaSPos->agPhaDeAdpnToRefAdpn = EpmCaS_phiCaSOfs[numCaS];
    #else
    CaSPos->agPhaDeAdpnToRefAdpn = 0;
    #endif

    #if (CAS_ANGLE_SY==VIA_MESSAGE)
    EpmCaS_stphiDiffLim[numCaS] = tmp_status;
    #endif

}
#endif

/**
 ***************************************************************************************************
 * check the error state of a camshaft, check if it is an intake camshaft
 *
 *
 * \param EpmHCaS_numCaS_t numCaS number of camshaft.
 * \param bool* stCaSIn pointer to the variable containing the state if it is an intake camshaft
 * \param bool* stFIdPerm pointer to the variable containing the permission state
 * \retval void
 ***************************************************************************************************
 */
#if (CAS_ANGLE_SY>0)
static void EpmCaS_ChkFIdCaSSeg(enum EpmHCaS_numCaS_t numCaS, bool* stCaSIn, bool* stFIdPerm)
{
	switch (numCaS)
	{
#if (CAS_I1_SY==1)
        case CAS_I1:
        {
            *stFIdPerm = DSM_GetDscPermission(FId_EpmCaSSegI1);
			*stCaSIn = TRUE;
            break;
        }
#endif
#if (CAS_O1_SY==1)
		case CAS_O1:
		{
			*stFIdPerm = DSM_GetDscPermission(FId_EpmCaSSegO1);
			*stCaSIn = FALSE;
			break;
		}
#endif
#if (CAS_I2_SY==1)
        case CAS_I2:
        {
            *stFIdPerm = DSM_GetDscPermission(FId_EpmCaSSegI2);
			*stCaSIn = TRUE;
            break;
        }
#endif
#if (CAS_O2_SY==1)
        case CAS_O2:
        {
            *stFIdPerm = DSM_GetDscPermission(FId_EpmCaSSegO2);
			*stCaSIn = FALSE;
            break;
        }
#endif
        default:
        {
            *stFIdPerm = FALSE;
			*stCaSIn = TRUE;
            break;
        }
    }
}
#endif //(CAS_ANGLE_SY>0)

/**
 ***************************************************************************************************
 * check if the angle of the camshaft shift has to be limited
 *
 *
 * \param uint8* stAgPhaShift pointer to the state of camshaft shift angle.
 * \param sint16* agPhaShift pointer to the state of camshaft shift angle.
 * \param sint16 phiLoLim lower limit for the shift angle
 * \param sint16 phiUpLim upper limit for the shift angle
 * \retval void
 ***************************************************************************************************
 */
#if (CAS_ANGLE_SY>0)
static void EpmCaS_LimAgPhaShift(uint8* stAgPhaShift, sint16* agPhaShift, sint16 phiLoLim, sint16 phiUpLim)
{
    if (*agPhaShift > phiUpLim)
    {
        *agPhaShift = phiUpLim;
        *stAgPhaShift = EPMCAS_STAGLIMITED;
    }
    else if (*agPhaShift < phiLoLim)
    {
		*agPhaShift = phiLoLim;
        *stAgPhaShift = EPMCAS_STAGLIMITED;
    }
    else
    {
        *stAgPhaShift = EPMCAS_STAGVALID;
    }
}
#endif //(CAS_ANGLE_SY>0)

#if (CAS_ANGLE_SY>0)
/**
***************************************************************************************************
* extended calculation of the position and status of the position calculation for the specified camshaft
*
* EpmHCaS_numCaS_t numCaS number of the specified camshaft
* EpmCaS_IfcExtd_t* PhaShiftData pointer to the structure containing shift angle and status information for the requested camshaft
* uint8 numEdges number of edge to use for calculation
* bool stEquidEdge flag if only equidistant edges should be used
 ***************************************************************************************************
 */
void EpmCaS_GetPosExtd(enum EpmHCaS_numCaS_t numCaS, EpmCaS_IfcExtd_t* PhaShiftData, uint8 numEdges, bool stEquidEdge)
{
	EpmHCaS_stBufCtr_t stBufCtr; // control structure for camshaft buffer accesses
	EpmHCaS_BufValEquid_t BufVal;

    bool stEvalActv;
    bool stFIdPerm = FALSE;
    bool stCaSIn = FALSE;

    uint8 idxEdge;
    uint8 stAgPhaShift;
	uint8  stCaSPos;
    sint16 agPhaShift;
    sint32 tiEdge;
    sint32 tiSrvExe;

    /* Enable the cam-shaft shift evaluation dependent from the synchronization status */
    if (Epm_stSync >= EpmCaS_stMinSyncCaSAg_C)
    {
        stEvalActv = TRUE;
    }
    else
    {
        stEvalActv = FALSE;
    }

    /* Enable the cam-shaft shift evaluation dependent from previous release and adaptation status */
#if (CAS_ADAP_SY>0)
    if (stEvalActv && ((EpmCaS_stAdap[numCaS] == EPMCAS_STFULLADAP) || SrvB_GetBit(EpmCaS_swtSeg_C, EPMCAS_DSBLSTADAPCHK_POS)))
    {
        stEvalActv = TRUE;
    }
    else
    {
        stEvalActv = FALSE;
    }
#endif

	stCaSPos = EpmSyn_stCaSPos[numCaS];
	/* Enable the cam-shaft shift evaluation dependent from previous releases and cam-shaft status */
	if (!stEvalActv)
	{
		EpmCaS_stPosValid[numCaS] = FALSE;
	}
	else if ((stCaSPos == EPMSYN_CASPOS_VALID) || (stCaSPos == EPMSYN_CASPOS_SWTOFF))
	{
		EpmCaS_stPosValid[numCaS] = TRUE;
	}
	else if ((stCaSPos == EPMSYN_WRONG_SEG_LEN)
		|| (stCaSPos == EPMSYN_SIGTAB_END)
		|| (stCaSPos == EPMSYN_SIGTAB_SEQ)
		|| (stCaSPos == EPMSYN_EXCEED_TOLC))
	{
		EpmCaS_stPosValid[numCaS] = FALSE;
	}
	else
	{
		/* EpmCaS_stPosValid[numCaS] remains unchanged! */
	}

	/* Check the FId permission state of the selected cam-shaft and calc the inlet/outlet type for angle threshold usage */
    if (EpmCaS_stPosValid[numCaS])
    {
		EpmCaS_ChkFIdCaSSeg(numCaS, &stCaSIn, &stFIdPerm);
	}

	if (EpmHCaS_PrepBuf(numCaS, &stBufCtr) && EpmCaS_stPosValid[numCaS] && stFIdPerm)
	{
		for (idxEdge = 0; idxEdge < numEdges; idxEdge++)
		{
			if (EpmHCaS_GetBufAgTime(&stBufCtr, &BufVal, idxEdge, stEquidEdge) == AG_AND_TIME_VALID)
            {		
				agPhaShift = EpmCaS_CalcPhiDiff(numCaS, BufVal.phiEdge, BufVal.ctEdgeEquid);
				
				/* Limitate the aphase shift angle to the mechanical min/max cam-shaft shift limits */
	            if(stCaSIn) /* Limits for the inlet cam-shafts */
                {
					#if ((CAS_I1_SY==1) || (CAS_I2_SY==1))
					EpmCaS_LimAgPhaShift(&stAgPhaShift, &agPhaShift, EpmCaS_phiLoLimIn_C, EpmCaS_phiUpLimIn_C);
					#endif
                }
                else /*  Limits for the outlet cam-shafts */
                {
					#if ((CAS_O1_SY==1) || (CAS_O2_SY==1))
				    EpmCaS_LimAgPhaShift(&stAgPhaShift, &agPhaShift, EpmCaS_phiLoLimOut_C, EpmCaS_phiUpLimOut_C);
					#endif
                }
				
				if (stAgPhaShift == EPMCAS_STAGLIMITED)
				{
					EpmCaS_ActivatePatmat(numCaS);
				}
				PhaShiftData->stAgPhaShift[idxEdge] = stAgPhaShift;
				PhaShiftData->agPhaShift[idxEdge] = agPhaShift;
				PhaShiftData->agPhaEdge[idxEdge] = BufVal.phiEdge;
				PhaShiftData->tiEdge[idxEdge] = BufVal.tiEdge;
			}
			else
			{
				PhaShiftData->stAgPhaShift[idxEdge] = EPMCAS_STAGFROZEN;
			}
		}

		/* Calculate the time between this service execution and last/newest cam-shaft edge */
        if (PhaShiftData->stAgPhaShift[0] == EPMCAS_STAGVALID)
		{
			tiSrvExe = EpmHwe_GetTimeUs();
			tiEdge = PhaShiftData->tiEdge[0];
			PhaShiftData->tiSrvExeToLstEdge = tiSrvExe - tiEdge;
			/* Check timer overflow */
			if (PhaShiftData->tiSrvExeToLstEdge < 0)
			{
				PhaShiftData->tiSrvExeToLstEdge = PhaShiftData->tiSrvExeToLstEdge + (sint32)EpmHwe_GetCaSTimestampMax();			
			}
		}
		else
		{
			PhaShiftData->tiSrvExeToLstEdge = 0;
		}
	}
	else /* Cam-shaft buffer acces not possible */
	{
		PhaShiftData->tiSrvExeToLstEdge = 0;
		for (idxEdge = 0; idxEdge < numEdges; idxEdge++)
		{
			PhaShiftData->stAgPhaShift[idxEdge] = EPMCAS_STAGINVALID;
			PhaShiftData->agPhaShift[idxEdge] = 0;
			PhaShiftData->agPhaEdge[idxEdge] = 0;
			PhaShiftData->tiEdge[idxEdge] = 0;
		}
	}

	PhaShiftData->stPhaAdpn = EpmCaS_stAdap[numCaS];
    PhaShiftData->stPhaRefAdpn = EpmCaS_CheckRefAdapState(numCaS);
    #if (CAS_ADAP_SY == 3)
    PhaShiftData->agPhaDeAdpnToRefAdpn = EpmCaS_phiCaSOfs[numCaS];
    #else
    PhaShiftData->agPhaDeAdpnToRefAdpn = 0;
    #endif
}

/**
***************************************************************************************************
* extended calculation of the position and status of the position calculation for the specified camshaft
*
* EpmHCaS_numCaS_t numCaS number of the specified camshaft
* EpmCaS_IfcExtd4_t* PhaShiftData pointer to the structure containing shift angle and status information for the requested camshaft
* bool stEquidEdge flag if only equidistant edges should be used
 ***************************************************************************************************
 */
void EpmCaS_GetPosExtd4(enum EpmHCaS_numCaS_t numCaS, EpmCaS_IfcExtd4_t* PhaShiftData, bool stEquidEdge)
{
	uint8 idxEdge;

	// Define local PhaShiftData
	EpmCaS_IfcExtd_t PhaShiftDataLoc; 

	sint16 agPhaShift[4];
    sint16 agPhaEdge[4]; 
    uint8 stAgPhaShift[4];
    sint32 tiEdge[4];     
	
	PhaShiftDataLoc.agPhaShift = agPhaShift;
    PhaShiftDataLoc.agPhaEdge = agPhaEdge; 
    PhaShiftDataLoc.stAgPhaShift = stAgPhaShift;
    PhaShiftDataLoc.tiEdge = tiEdge;

	EpmCaS_GetPosExtd(numCaS, &PhaShiftDataLoc, 4, stEquidEdge);

	// Copy all data from PhaShiftDataLoc to PhaShiftData 
	for (idxEdge = 0; idxEdge < 4; idxEdge++)
	{
		PhaShiftData->agPhaShift_a[idxEdge] = PhaShiftDataLoc.agPhaShift[idxEdge];
		PhaShiftData->agPhaEdge_a[idxEdge] = PhaShiftDataLoc.agPhaEdge[idxEdge]; 
		PhaShiftData->stAgPhaShift_a[idxEdge] = PhaShiftDataLoc.stAgPhaShift[idxEdge];
		PhaShiftData->tiEdge_a[idxEdge] = PhaShiftDataLoc.tiEdge[idxEdge];
	}
	PhaShiftData->agPhaDeAdpnToRefAdpn = PhaShiftDataLoc.agPhaDeAdpnToRefAdpn;
	PhaShiftData->stPhaAdpn = PhaShiftDataLoc.stPhaAdpn;
	PhaShiftData->stPhaRefAdpn = PhaShiftDataLoc.stPhaRefAdpn;
	PhaShiftData->tiSrvExeToLstEdge = PhaShiftDataLoc.tiSrvExeToLstEdge;
}
#endif //(CAS_ANGLE_SY>0)
