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
 *    Administrative Information(automatically filled in by eASEE)      *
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
 * camshaft segment offset calculation
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "epmcas_ofsdiag_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef CAMSFT_VARIINTK_SC
    #error >>>> 'CAMSFT_VARIINTK_SC' not defined!
#endif

#ifndef CAMSFT_VARIOUTL_SC
    #error >>>> 'CAMSFT_VARIOUTL_SC' not defined!
#endif

#ifndef EPM_SYNCSLV_SY
    #error >>>> 'EPM_SYNCSLV_SY' not defined!
#endif

#ifndef CAS_ADAP_SY
    #error >>>> 'CAS_ADAP_SY' not defined!
#elif(CAS_ADAP_SY < 0) ||(CAS_ADAP_SY > 3)
    #error >>>> 'CAS_ADAP_SY' is outside of range 0 .. 3!
#endif

//* for future LMFS extension
#ifndef CAS_DIAG_SY
    #error >>>> 'CAS_DIAG_SY' not defined!
#elif(CAS_DIAG_SY < 0) ||(CAS_DIAG_SY > 3)
    #error >>>> 'CAS_DIAG_SY' is outside of range 0 .. 3!
#endif

#if(CAS_DIAG_SY == 0)
//    #error >>>> 'CAS_DIAG_SY' must be set to >=1 or remove variant EpmCaS_OfsDiag from make!
    #error >>>> 'CAS_DIAG_SY' == 0, remove ClearCase-Label from ConfigSpec or set CAS_DIAG_SY > 0!
#endif

#ifndef EPM_PHIMAXMSK
    #error >>>> 'EPM_PHIMAXMSK' not defined!
#endif

#ifndef CAS_I1_SY
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_O1_SY
    #error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_I2_SY
    #error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O2_SY
    #error >>>> 'CAS_O2_SY' not defined!
#endif

#ifndef EPMCAS_NUMSEG_SC
    #error >>>> 'EPMCAS_NUMSEG_SC' not defined!
#endif

#ifndef EPMCAS_OFFSDIAGDTRENA_SC
    #error >>>> 'EPMCAS_OFFSDIAGDTRENA_SC' not defined!
#endif

#define EPMCAS_NUM_OFSMINREV 2   /* minimum of CrS revolutions for updating the debounce counter */
#define EPMCAS_IDX_REF_POS_INVLD 0xFF


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START

static void EpmCaS_ChkFIdOfsDiag(bool* bCaSDiagOk,
                                 bool* bCaSOfsOk,
                                 bool* bCaSRefPosOk);

static void EpmCaS_DebOfsErr(const uint8* stOfsErr);

static void EpmCaS_IdxEquidEdgInRefPos1(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                        const sint16 phiSegOfsCaS,
                                        uint8* idxEquidEdgInRefPos,
                                        uint8* numVldEquidEdg,
                                        uint8* numMplPatEquidEdg,
										enum EpmHCaS_numCaS_t ctCaS);

static void EpmCaS_IdxEquidEdgInRefPos(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                       const sint16 phiSegOfsCaS,
                                       uint8* idxEquidEdgInRefPos,
                                       uint8* numVldEquidEdg,
                                       uint8* numMplPatEquidEdg,
									   enum EpmHCaS_numCaS_t ctCaS);

static void EpmCaS_GetIdxInRefPos(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                  const sint16 phiSegOfsCaS,
                                  const bool* stEquidEdg,
                                  uint8* idxInRefPos,
								  enum EpmHCaS_numCaS_t ctCaS);

static bool EpmCaS_ChkLevBefEquidEdg(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                     const uint8* idxEquidEdgInRefPos,
									 enum EpmHCaS_numCaS_t ctCaS);

static sint16 EpmCaS_LosEquidEdg(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                 const uint8* idxEquidEdgInRefPos,
                                 uint8* numLosEquidEdg,
								 enum EpmHCaS_numCaS_t ctCaS);

static bool EpmCaS_AgIntervClsd(sint16 phiMeas,
                                 sint16 phiRef,
                                 sint16 phiTol);

static sint16 EpmCaS_AgOfsAvg(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                              const sint16 phiSegOfsCaS,
                              const uint8* idxEquidEdgInRefPos,
                              const uint8 numVldEquidEdg,
							  enum EpmHCaS_numCaS_t ctCaS);

__PRAGMA_USE__CODE__epm__NormalSpeed__END


/*
 ***************************************************************************************************
 * Local variable definition
 * Variables are used local and do not have any further declaration
 ***************************************************************************************************
 */
__PRAGMA_USE__epm__nsync__RAM__arr32__START
static sint32   EpmCaS_stOfsPT1[NUMCASMAX];            //* PT1 state for raw offset filtering
__PRAGMA_USE__epm__nsync__RAM__arr32__END

sint16 EpmCaS_phiRefPosEquiEdg[NUMCASMAX][EPMCAS_NUMSEG_SC];
uint8  EpmCaS_stRefLevBefEquidEdg[NUMCASMAX][EPMCAS_NUMSEG_SC];
static bool EpmCaS_stOfsDiagStop[NUMCASMAX];	/*EpmCaS_stOfsDiagStop will stop the respective cam offset diagnostics for the current driving cycle after DFC set*/
static uint8 EpmCaS_stOfsDiagModeInt;		/*Ofs Diag stop heal for the current cycle*/


#if(CAS_ADAP_SY >= 2)      // Mountcheck enabled
 /**
 ***************************************************************************************************
 * Check mount error of the camshaft
 *
 * Type: service function
 *
 * The function checks the given phiAdapDiffArg against the calibrated limits EpmCaS_phiMntErrMin_C
 * and EpmCaS_phiMntErrMax_C.
 *
 * /param phiAdapDiffAvrg: average angle difference from adapted to calibrated positions
 * /param numCaS: number of camshaft for which the mount check should be done
 *
 * /return: average value is inside the limits.
 * /retval: TRUE: average value is in the closed interval of EpmCaS_phiMntErrMin_C and
 *                EpmCaS_phiMntErrMax_C
 * /retval: FALSE: average value exceeds the limits.
 ***************************************************************************************************
 */
bool EpmCaS_ChkMntErr(sint16 phiAdapDiffAvrg, enum EpmHCaS_numCaS_t numCaS)
{
    bool stAgOk;
    stAgOk = SrvB_IntervalClosed_S32_B(EpmCaS_phiMntErrMin, phiAdapDiffAvrg, EpmCaS_phiMntErrMax);

#if(CAS_I1_SY == 1)
    if(numCaS == CAS_I1)
    {
        if(stAgOk)
        {
            DSM_RepCheck(DFC_EpmCaSI1MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSI1MntErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
    }
#endif

#if(CAS_I2_SY == 1)
    if(numCaS == CAS_I2)
    {
        if(stAgOk)
        {
            DSM_RepCheck(DFC_EpmCaSI2MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSI2MntErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
    }
#endif

#if(CAS_O1_SY == 1)
    if(numCaS == CAS_O1)
    {
        if(stAgOk)
        {
            DSM_RepCheck(DFC_EpmCaSO1MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSO1MntErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
    }
#endif

#if(CAS_O2_SY == 1)
    if(numCaS == CAS_O2)
    {
        if(stAgOk)
        {
            DSM_RepCheck(DFC_EpmCaSO2MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSO2MntErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
    }
#endif

    return(stAgOk);
}

#endif // CAS_ADAP_SY >= 2

 /**
 ***************************************************************************************************
 * init camshaft segment offset calculation
 *
 * Type: Ini-Process
 *
 * The process initializes the camshaft segment offset calculation in case of system init.
 *
 ***************************************************************************************************
 */
void EpmCaS_OfsDiag_Proc_SyncIni(void)
{
    enum EpmHCaS_numCaS_t ctCaS;

    uint8 ctEdge;
    uint8 ctIdx;
    sint16 phiSegLen;
	sint16 phiSegLenNxt;


    #if(CAS_ADAP_SY >= 2)      // Mountcheck enabled
    /* Internal copy of calibration label */
	EpmCaS_phiMntErrMin = EpmCaS_phiMntErrMin_C;
	EpmCaS_phiMntErrMax = EpmCaS_phiMntErrMax_C;
    #endif // CAS_ADAP_SY >= 2

    if(!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        //******************************************************************************************
        //* Initialize variables for camshaft segment offset calculation
        //******************************************************************************************

		//* Reset revolution counter
		EpmCaS_ctOfsCrSRev = 0;
		EpmCaS_stOfsDiagModeInt = EpmCaS_stOfsDiagMode_C;		/*Local copy of the calibration value*/
		
        for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            if(!EpmCaS_stOfsDiagStop[ctCaS])
			{
				EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_AMBI;
				EpmCaS_phiOfsCorr[ctCaS] = 0;
				EpmCaS_phiCaSOfsAvg[ctCaS] = 0;
				EpmCaS_phiOfsAvrgUnflt[ctCaS] = 0;
				EpmCaS_stOfsAvrgUnflt[ctCaS]  = 0;

				/* Reset debounce counter */
				EpmCaS_ctOfsErr[ctCaS] = 0;

				/* Reset entries in raw offset buffer */
				EpmCaS_phiLosEquidEdg_mp[ctCaS] = 0;

				//* Reset the internal state of PT1-filter
				SrvX_PT1SetState(&(EpmCaS_stOfsPT1[ctCaS]), 0L);
				/* Update measurement points */
				EpmCaS_numVldEquidEdg_mp[ctCaS] = 0;
				EpmCaS_phiLosEquidEdg_mp[ctCaS] = 0;
				EpmCaS_numLosEquidEdg_mp[ctCaS] = 0;
				EpmCaS_numMplPatEquidEdg_mp[ctCaS] = 0;
			}
			/* Calculate the reference positions of the equidistant cam-shaft edges WITHOUT the cam-shaft specific offset.
			In case of several cams-hafts their specific offsets EpmCaS_phiSegOfs_CA[ctCaS] can be different */
			ctIdx = 0;
			phiSegLen = 0;
			EpmCaS_phiSegLenTolc[ctCaS] = EPM_PHIMAXMSK;
			for(ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
			{
				if(SrvB_GetBit((uint32)(EpmCaS_dSegSeries_p[ctCaS][ctEdge]),(uint32)(EPMCAS_EQUIDEDGE_POS)))
				{
					/* Calculate the reference position of the equidistant cam-shaft edge */
					EpmCaS_phiRefPosEquiEdg[ctCaS][ctIdx] = phiSegLen;
					/* Get the segment level BEFORE the edge. Note: EpmCaS_dSegSeries defines the level of a
					segment resp. the level after the edge. The level is inverted here therefore */
					EpmCaS_stRefLevBefEquidEdg[ctCaS][ctIdx] =
						!((bool)SrvB_GetBit((uint32)(EpmCaS_dSegSeries_p[ctCaS][ctEdge]),(uint32)(EPMCAS_CASLEV_POS)));

					ctIdx++;
				}

				phiSegLenNxt = EpmCaS_phiSegLen_p[ctCaS][(EpmCaS_dSegSeries_p[ctCaS][ctEdge] & 0x0F)];
				phiSegLen =(phiSegLen + phiSegLenNxt) &(sint16)EPM_PHIMAXMSK;


				/* Calculate the tolerance for the segment lenght by taking the half of the smallest cam-shaft segment.
				It is used as a tolerance for the equidistant length */
				EpmCaS_phiSegLenTolc[ctCaS]  = SrvB_Min_S16(EpmCaS_phiSegLenTolc[ctCaS] , phiSegLenNxt);
			}
			EpmCaS_numEquidEdg[ctCaS] = ctIdx; /* Total calibrated number of equidistant edges */
			EpmCaS_phiSegLenTolc[ctCaS]  = EpmCaS_phiSegLenTolc[ctCaS]  / 2;

			/* Determine the distantance between equidistant edges and
			the tolerance to find the absolute position of the equidistant edges */
			EpmCaS_phiDstEquidEdg[ctCaS] = SrvB_Div16(EPM_PHIMAXMSK, EpmCaS_numEquidEdg[ctCaS]);
			EpmCaS_phiOfsTolc[ctCaS] =(EpmCaS_phiDstEquidEdg[ctCaS] / 2);
		}
    }
	#if(CAS_I1_SY == 1)
	if(EpmCaS_stSnsrDeActvn[CAS_I1]==TRUE)
	{
		#if(CAS_ADAP_SY >= 2)
		DSM_RepCheck(DFC_EpmCaSI1MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#endif
		DSM_RepCheck(DFC_EpmCaSI1OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
		DSM_RepTstRslt (DTR_EpmCaSI1OfsErr
					  ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_I1]
					  ,(sint32)EpmCaS_phiOfsMax_C
					  ,(sint32)EpmCaS_phiOfsMin_C
					  ,DTR_CTL_NORMAL);
		#endif
		#if(CAS_DIAG_SY==3)
		DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSI1);
		#endif
	}
	#endif
	#if(CAS_I2_SY == 1)	
	if(EpmCaS_stSnsrDeActvn[CAS_I2]==TRUE)
	{
		#if(CAS_ADAP_SY >= 2)
		DSM_RepCheck(DFC_EpmCaSI2MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);	
		#endif
        DSM_RepCheck(DFC_EpmCaSI2OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        DSM_RepTstRslt (DTR_EpmCaSI2OfsErr
                       ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_I2]
                       ,(sint32)EpmCaS_phiOfsMax_C
                       ,(sint32)EpmCaS_phiOfsMin_C
                       ,DTR_CTL_NORMAL);
		#endif
		#if(CAS_DIAG_SY==3)
		DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSI2);
		#endif
	}
	#endif
	#if(CAS_O1_SY == 1)
	if(EpmCaS_stSnsrDeActvn[CAS_O1]==TRUE)
	{
		#if(CAS_ADAP_SY >= 2)
		DSM_RepCheck(DFC_EpmCaSO1MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#endif
        DSM_RepCheck(DFC_EpmCaSO1OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        DSM_RepTstRslt (DTR_EpmCaSO1OfsErr
                      ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_O1]
                      ,(sint32)EpmCaS_phiOfsMax_C
                      ,(sint32)EpmCaS_phiOfsMin_C
                      ,DTR_CTL_NORMAL);
		#endif 
		#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSO1);
		#endif
	}
	#endif	
	#if(CAS_O2_SY == 1)	
	if(EpmCaS_stSnsrDeActvn[CAS_O2]==TRUE)
	{
		#if(CAS_ADAP_SY >= 2)
		DSM_RepCheck(DFC_EpmCaSO2MntErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#endif
		DSM_RepCheck(DFC_EpmCaSO2OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
		#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        DSM_RepTstRslt (DTR_EpmCaSO2OfsErr
                      ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_O2]
                      ,(sint32)EpmCaS_phiOfsMax_C
                      ,(sint32)EpmCaS_phiOfsMin_C
                      ,DTR_CTL_NORMAL);
		#endif
		#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSO2);
		#endif
	}
	#endif
}

/**
 ***************************************************************************************************
 * Reinitialize Stop camshaft offset diagnostic system
 *
 * Type: ReIni_Process
 *
 * The process Reinitialize the camshaft offset diagnostic EpmCaS_stOfsDiagStop system in aborted postdrive
 ***************************************************************************************************
 */
#if (CMBTYP_SY == 1) 
void EpmCaS_OfsDiag_Proc_ReIni(void)
{
	enum EpmHCaS_numCaS_t ctCaS;
	
	for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
		{
			EpmCaS_stOfsDiagStop[ctCaS] = FALSE;			/*Clear the EpmCaS_stOfsDiagStop for all the Camshaft if DFC Clear requested*/
			EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_AMBI;
			EpmCaS_phiOfsCorr[ctCaS] = 0;
			EpmCaS_phiCaSOfsAvg[ctCaS] = 0;
			EpmCaS_phiOfsAvrgUnflt[ctCaS] = 0;
			EpmCaS_stOfsAvrgUnflt[ctCaS]  = 0;

			/* Reset debounce counter */
			EpmCaS_ctOfsErr[ctCaS] = 0;

			/* Reset entries in raw offset buffer */
			EpmCaS_phiLosEquidEdg_mp[ctCaS] = 0;

			//* Reset the internal state of PT1-filter
			SrvX_PT1SetState(&(EpmCaS_stOfsPT1[ctCaS]), 0L);
			/* Update measurement points */
			EpmCaS_numVldEquidEdg_mp[ctCaS] = 0;
			EpmCaS_phiLosEquidEdg_mp[ctCaS] = 0;
			EpmCaS_numLosEquidEdg_mp[ctCaS] = 0;
			EpmCaS_numMplPatEquidEdg_mp[ctCaS] = 0;
		}
}
#endif

 /**
 ***************************************************************************************************
 * reset offset diagnostic system
 *
 * Type: Process
 *
 * The process resets offset diagnostic system on tester demand.
 *
 ***************************************************************************************************
 */
void EpmCaS_OfsDiag_fcmclr(void)
{
    if (
		FALSE
        #if (CAS_I1_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSI1OfsErr)
        #endif
        #if (CAS_I2_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSI2OfsErr)
        #endif
        #if (CAS_O1_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSO1OfsErr)
        #endif
        #if (CAS_O2_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSO2OfsErr)
        #endif
       )  /* clear request for DFC_EpmCaSOfsErr is present */
    {
        EpmCaS_bOfsErrflgClr = TRUE;    /* internal states must be reset */
    }
}

/**
 ***************************************************************************************************
 * process for camshaft segment offset calculation
 *
 * Type: Process
 *
 * The process identifies the position of the equidistant edges of the camshaft and calculates the
 * offset to the applicated position. The result of max. one camshaft revolution is stored in the
 * raw offset buffer.
 * The average value of the measured camshaft edge offsets is PT1 filtered and stored in the
 * message EpmCaS_phiOfsCorr. This is the main output of the process.
 *
 * The filtered offset value is compared against the applicated limit EpmCaS_phiOfsMax_C. When lower
 * or equal the offset sync-condition for switching Epm_stOpMode from EPM_MODE_VERIFY to EPM_MODE_OK
 * is set and the DFC error entry is reset.
 *
 ***************************************************************************************************
 */
void EpmCaS_OfsDiag_100ms_Proc(void)
{


    enum EpmHCaS_numCaS_t ctCaS;

    EpmHCaS_CopyBuf_t CaSBufCpy[EPMCAS_NUMSEG_SC];
    bool idxEquidEdgInRefPos[EPMCAS_NUMSEG_SC]; /* The agle in CaSBufCpy[idx].phiEdge is according to the
                                                angle in EpmCaS_phiRefPosEquiEdg[idxEquidEdgInRefPos[idx]]
                                                The CaS-level in  CaSBufCpy[idx].stLev is according to the
                                                level in EpmCaS_stRefLevBefEquidEdg[idxEquidEdgInRefPos[idx]] */

    uint8 numVldEquidEdg;
    uint8 numLosEquidEdg;
    uint8 numMplPatEquidEdg; /* Number of multiple patterns of equidistant edges */
    sint16 phiLosEquidEdg;

    bool stMasterECU;
	bool stCaSRdy2Diag;
    bool stCaSBufCpySuc;
	bool stDiagCondOk;

    bool bCaSDiagOk[NUMCASMAX];
    bool bCaSOfsOk[NUMCASMAX];
    bool bCaSRefPosOk[NUMCASMAX];

	for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
	{
		EpmCaS_stOfsAvrgUnflt[ctCaS] = 0;
	}

	if (EpmCaS_bOfsErrflgClr)/* clear request for DFC_EpmCaSOfsErr */
	{
		for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
		{
			//* reset debounce counter
			EpmCaS_ctOfsErr[ctCaS] = 0;
			EpmCaS_stOfsDiagStop[ctCaS] = FALSE;	/*Clear the EpmCaS_stOfsDiagStop for all the Camshaft if DFC Clear requested*/
		}
		EpmCaS_bOfsErrflgClr = FALSE; /* -> new clear request could be detected */
	}
	else/* diagnose won't be done if fcmclr-bit set */
	{
		stMasterECU = TRUE;
		/* Master/slave w. sync via CAN */
		#if((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))
		stMasterECU = (bool)( (Epm_stMSid != CPU_SLAVE_ECU)  || (Epm_swtSyncSlv_C == 0) );
		#endif

		/* For array based access prepare the FId states depending on the number of the configured camshafts */
		EpmCaS_ChkFIdOfsDiag(bCaSDiagOk, bCaSOfsOk, bCaSRefPosOk);

		if((stMasterECU == TRUE) &&
		   (EpmRRS_bEngSwOff == FALSE) &&
		   ((Epm_stOpMode == EPM_MODE_VERIFY) ||
		   ((Epm_stOpMode == EPM_MODE_OK) &&(SrvB_GetBit(EpmCaS_stOfsDiagModeInt, 0) == FALSE))))
		{
			stDiagCondOk = TRUE;
		}
		else
		{
			stDiagCondOk = FALSE;
		}

		if(stDiagCondOk)
		{
			//******************************************************************************************
			//* If not already started start the revolution counter now
			//******************************************************************************************
			if(EpmCaS_ctOfsCrSRev == 0)
			{
				EpmCrS_StrtRevCnt(&EpmCaS_ctOfsCrSRev);
			}

			//******************************************************************************************
			//* Check if at least one camshaft revolution has passed
			//******************************************************************************************
			if(EpmCrS_DiffRevCnt(&EpmCaS_ctOfsCrSRev, EPMCAS_NUM_OFSMINREV) != FALSE)
			{
				/* Store the current value of the revolution counter for the next comparison */
				EpmCrS_StrtRevCnt(&EpmCaS_ctOfsCrSRev);

				//******************************************************************************************
				//* Loop over all configured camshafts
				//******************************************************************************************
				for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
				{
					if(!EpmCaS_stOfsDiagStop[ctCaS])
					{
						if((EpmCaS_numEquidEdg[ctCaS] > 0) && (EpmCaS_stSnsrDeActvn[ctCaS]==FALSE))
						{
							numVldEquidEdg = 0;
							numLosEquidEdg = 0;
							numMplPatEquidEdg = 0;
							phiLosEquidEdg = 0;
							//**************************************************************************************
							//* Only if offset diagnosis for this camshaft is not locked by a camshaft diag fault
							//* and the camshaft is in reference position(this condition is always TRUE for
							//* systems without camshaft control).
							//**************************************************************************************
							stCaSRdy2Diag =(bCaSDiagOk[ctCaS] && bCaSRefPosOk[ctCaS]) ? TRUE : FALSE;
							#if(CAS_ADAP_SY >= 2)
							stCaSRdy2Diag =(stCaSRdy2Diag &&(EpmCaS_stRefAdap[ctCaS] != EPMCAS_REQREFADAP)) ? TRUE : FALSE;
							#endif
							if(stCaSRdy2Diag)
							{
								//**********************************************************************************
								//* Initialize variables
								//**********************************************************************************

								//* always start in state EPMCAS_OFS_WAITSEG
								EpmCaS_stOfs[ctCaS] = EPMCAS_OFS_WAITSEG;

								//**********************************************************************************
								//* Get a snapshot of the edge values from the HW buffer for this camshaft
								//**********************************************************************************
								stCaSBufCpySuc = EpmHCaS_CopyBuf(ctCaS, EPMCAS_NUMSEG_SC, CaSBufCpy);

								//**********************************************************************************
								//* If edge values for 1 working cycle could be copied start searching equidistant
								//* edges
								//**********************************************************************************
								if(stCaSBufCpySuc)
								{
									phiLosEquidEdg = 0;

									EpmCaS_stOfs[ctCaS] = EPMCAS_OFS_SEGCALC;

									/* Search for equidistant edges in the CaSBufCpy */
									if(EpmCaS_numEquidEdg[ctCaS] == 1)
									{
										EpmCaS_IdxEquidEdgInRefPos1(CaSBufCpy,
																	   EpmCaS_phiSegOfs_CA[ctCaS],
																	   idxEquidEdgInRefPos,
																	   &numVldEquidEdg,
																	   &numMplPatEquidEdg,
																	   ctCaS);
									}
									else
									{
										EpmCaS_IdxEquidEdgInRefPos(CaSBufCpy,
																	   EpmCaS_phiSegOfs_CA[ctCaS],
																	   idxEquidEdgInRefPos,
																	   &numVldEquidEdg,
																	   &numMplPatEquidEdg,ctCaS);
									}

									if(numVldEquidEdg == 0)
									{
										/* No equidistant edges could be identified because no edges with equidistand distance found */
										EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_NOEQUI_EDGE;

										/* Keep EpmCaS_phiCaSOfsAvg[ctCaS] as it is! */

										/* All equidistant edges are lost */
										numLosEquidEdg = EpmCaS_numEquidEdg[ctCaS];
									}
									else if(numMplPatEquidEdg > 1)
									{
										/* No equidistant edges could be identified because more than 1 equidistant pattern are found */
										EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_NOEQUI_EDGE;

									/* Keep EpmCaS_phiCaSOfsAvg[ctCaS] as it is! */

										/* Due to many CaS pattern it is not possible to say how many edges were lost, hence 0xFF */
										numLosEquidEdg = 0xFF;
									}
									else if(numVldEquidEdg >= (EpmCaS_numEquidEdg[ctCaS] - 1))
									{
										/* Equidistant edges could be found
										The comparison with >= is done because it is possible that one not equidistant edge is lost
										and due to that fact another equidistant edge is in the CaSBufCpy-buffer
										The comparison with(EpmCaS_numEquidEdg[ctCaS] - 1) is done because it is possible that an
										equidistant edge is lost and due to that fact another not equidistant edge is in the CaSBufCpy-buffer */

										/* Calculate the angle difference EpmCaS_phiCaSOfsAvg[ctCaS] */
										EpmCaS_phiCaSOfsAvg[ctCaS] =
											EpmCaS_AgOfsAvg(CaSBufCpy, EpmCaS_phiSegOfs_CA[ctCaS], idxEquidEdgInRefPos, numVldEquidEdg,ctCaS);

										/* Calculate the position of possibly lost equidistant edge.
										The algorithm can detect only one missing edge */
										phiLosEquidEdg = EpmCaS_LosEquidEdg(CaSBufCpy, idxEquidEdgInRefPos, &numLosEquidEdg,ctCaS);
									}
									else
									{
										/* Equidistant edges could be found but their number is
										less than(EpmCaS_numEquidEdg[ctCaS] - 1).
										But unique equidistant pattern could be also detected */
										EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_LOWEQUI_EDGE;

										/* Keep EpmCaS_phiCaSOfsAvg[ctCaS] as it is! */
										numLosEquidEdg = SrvB_Sub_U32U32_U8(EpmCaS_numEquidEdg[ctCaS], numVldEquidEdg);
									}

									if (EpmCas_stDirOfsAvrgUnflt_C == 0)
									{
										EpmCaS_phiOfsAvrgUnflt[ctCaS] = (sint16)EpmCaS_phiCaSOfsAvg[ctCaS];
									}
									else
									{
										EpmCaS_phiOfsAvrgUnflt[ctCaS] = -(sint16)(EpmCaS_phiCaSOfsAvg[ctCaS]);
									}
									EpmCaS_stOfsAvrgUnflt[ctCaS] = 1;

									#if(CAS_ADAP_SY >= 2)
									EpmCaS_phiCaSOfsAvg[ctCaS] -=(sint32)EpmCaS_phiDiffAvrgLim[ctCaS];
									#endif
									/* Calculate PT1 filtered value of the camshaft offset angle */
									EpmCaS_phiOfsCorr[ctCaS]  = SrvX_PT1S16(EpmCaS_phiCaSOfsAvg[ctCaS], //* average raw value
																		&EpmCaS_stOfsPT1[ctCaS],    //* PT1 status pointer
																	   (sint32)EpmCaS_tiOfsPT1_C,  //* time factor recipr. val
																		DT);                        //* Sample time - 100mSec

									/* Test the average offset against the offset limit */
									if(SrvB_IntervalClosed_S32_B(EpmCaS_phiOfsMin_C, EpmCaS_phiCaSOfsAvg[ctCaS], EpmCaS_phiOfsMax_C))
									{
										/* The camshaft average offset angle is inside the tolerated range. Set the
										EpmCaS_stOfsErr state to OK, if no DSM fault is set, respectively
										start/cont. healing if a DSM fault entry is present. */
										if(bCaSOfsOk[ctCaS])
										{
											/* No offset error was set before. To avoid delay for Epm_stOpMode
											switching set the state to OK at once(quick check). */
											EpmCaS_ctOfsErr[ctCaS] = 0;
											EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_OK;
										}
										else
										{
											/* Healing debouncing */
											if(EpmCaS_ctOfsErr[ctCaS] > 0)
											{
												EpmCaS_ctOfsErr[ctCaS]--;
											}
											else
											{
												EpmCaS_ctOfsErr[ctCaS] = EpmCaS_numOfsErr_C;
												EpmCaS_ctOfsErr[ctCaS]--;
											}

											if(EpmCaS_ctOfsErr[ctCaS] == 0)
											{
												EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_OK;
											}
										}
									}
									else
									{
										/* The camshaft average offset angle exceeds the applicated limit.
										Increment the defect debounce counter. */
										if(EpmCaS_ctOfsErr[ctCaS] < EpmCaS_numOfsErr_C)
										{
											EpmCaS_ctOfsErr[ctCaS]++;
										}

										if(EpmCaS_ctOfsErr[ctCaS] >= EpmCaS_numOfsErr_C)
										{
											EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_EXCEED;
											if(SrvB_GetBit(EpmCaS_stOfsDiagModeInt, 2))		/*Check Ofs Diag stop heal for the current cycle is Enabled*/
											{
												EpmCaS_stOfsDiagStop[ctCaS] = TRUE;			/*Block the respective cam offset diag for the current driving cycle*/
											}
										}
									}
								}
							}
							/* Update measurement points */
							EpmCaS_numVldEquidEdg_mp[ctCaS] = numVldEquidEdg;
							EpmCaS_phiLosEquidEdg_mp[ctCaS] = phiLosEquidEdg;
							EpmCaS_numLosEquidEdg_mp[ctCaS] = numLosEquidEdg;
							EpmCaS_numMplPatEquidEdg_mp[ctCaS] = numMplPatEquidEdg;
						}
						else
						{
							EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_AMBI;
							/* Reset debounce counter */
							EpmCaS_ctOfsErr[ctCaS] = 0;
						}
					}
				}

			}
        }
		else
		{
			/* Not in supervisor range, initialize variables */
			for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
			{
				EpmCaS_stOfsErr[ctCaS] = EPMCAS_OFS_AMBI;

				/* Reset debounce counter */
				EpmCaS_ctOfsErr[ctCaS] = 0;
			}
			EpmCaS_ctOfsCrSRev = 0; /* Reset revolution counter */
		}

	    /* Debounce offset error */
		if((Epm_stOpMode != EPM_MODE_OK) ||(SrvB_GetBit(EpmCaS_stOfsDiagModeInt, 1) == FALSE))
		{
			EpmCaS_DebOfsErr(EpmCaS_stOfsErr);
		}
    }
}


__PRAGMA_USE__CODE__epm__NormalSpeed__START
 /*
 ***************************************************************************************************
 * Function EpmCaS_ChkFIdOfsDiag() checks camshaft-specific FIds.
 * Returns values are camshaft-sepcific permission states bCaSDiagOk, bCaSOfsOk, bCaSRefPosOk.
 ***************************************************************************************************
 */
static void EpmCaS_ChkFIdOfsDiag(bool* bCaSDiagOk,
                                 bool* bCaSOfsOk,
                                 bool* bCaSRefPosOk)
{
    /* Check for 1st intake cam-shaft */
#if(CAS_I1_SY == 1)
    bCaSDiagOk[CAS_I1] = DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSI1);
    bCaSOfsOk[CAS_I1] = DSM_GetDscPermission(FId_EpmCaSOfsErrCaSI1);
    bCaSRefPosOk[CAS_I1] = TRUE;
#if(CAMSFT_VARIINTK_SC > 0)
    bCaSRefPosOk[CAS_I1] = AirSys_bCaSEdgAdapIntk;
#endif
#endif

    /* Check for 2nd intake cam-shaft */
#if(CAS_I2_SY == 1)
    bCaSDiagOk[CAS_I2] = DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSI2);
    bCaSOfsOk[CAS_I2] = DSM_GetDscPermission(FId_EpmCaSOfsErrCaSI2);
    bCaSRefPosOk[CAS_I2] = TRUE;
#if(CAMSFT_VARIINTK_SC > 0)
    bCaSRefPosOk[CAS_I2] = AirSys_bCaSEdgAdapIntk;
#endif
#endif

    /* Check for 1st outlet cam-shaft */
#if(CAS_O1_SY == 1)
    bCaSDiagOk[CAS_O1] = DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSO1);
    bCaSOfsOk[CAS_O1] = DSM_GetDscPermission(FId_EpmCaSOfsErrCaSO1);
    bCaSRefPosOk[CAS_O1] = TRUE;
#if(CAMSFT_VARIOUTL_SC > 0)
    bCaSRefPosOk[CAS_O1] = AirSys_bCaSEdgAdapExh;
#endif
#endif

    /* Check for 2nd outlet camhaft */
#if(CAS_O2_SY == 1)
    bCaSDiagOk[CAS_O2] = DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSO2);
    bCaSOfsOk[CAS_O2] = DSM_GetDscPermission(FId_EpmCaSOfsErrCaSO2);
    bCaSRefPosOk[CAS_O2] = TRUE;
#if(CAMSFT_VARIOUTL_SC > 0)
    bCaSRefPosOk[CAS_O2] = AirSys_bCaSEdgAdapExh;
#endif
#endif
}

 /*
 ***************************************************************************************************
 * Function EpmCaS_DebOfsErr()
 * checks the error state stOfsErr and
 * sets the according DFCs.
 ***************************************************************************************************
 */
static void EpmCaS_DebOfsErr(const uint8* stOfsErr)
{

#if(CAS_I1_SY == 1)
    if(stOfsErr[CAS_I1] == EPMCAS_OFS_EXCEED)
    {
        DSM_RepCheck(DFC_EpmCaSI1OfsErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_I1] >= EpmCaS_numOfsErr_C )
        {
            DSM_RepTstRslt (DTR_EpmCaSI1OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_I1]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */

#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSI1);
#endif
    }
    else if((stOfsErr[CAS_I1] == EPMCAS_OFS_OK) ||(stOfsErr[CAS_I1] == EPMCAS_OFS_NOEQUI_EDGE))
    {
        DSM_RepCheck(DFC_EpmCaSI1OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_I1] == 0)
        {
            DSM_RepTstRslt (DTR_EpmCaSI1OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_I1]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */

#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSI1);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else
    {
        /* do nothing */
    }
#endif /* endif(CAS_I1_SY == 1) */

#if(CAS_I2_SY == 1)
    if(stOfsErr[CAS_I2] == EPMCAS_OFS_EXCEED)
    {
        DSM_RepCheck(DFC_EpmCaSI2OfsErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_I2] >= EpmCaS_numOfsErr_C )
        {
            DSM_RepTstRslt (DTR_EpmCaSI2OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_I2]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */


#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSI2);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else if((stOfsErr[CAS_I2] == EPMCAS_OFS_OK) ||(stOfsErr[CAS_I2] == EPMCAS_OFS_NOEQUI_EDGE))
    {
        DSM_RepCheck(DFC_EpmCaSI2OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_I2] == 0 )
        {
            DSM_RepTstRslt (DTR_EpmCaSI2OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_I2]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */

#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSI2);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else
    {
        /* do nothing */
    }
#endif /* endif(CAS_I2_SY == 1) */

#if(CAS_O1_SY == 1)
    if(stOfsErr[CAS_O1] == EPMCAS_OFS_EXCEED)
    {
        DSM_RepCheck(DFC_EpmCaSO1OfsErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_O1] >= EpmCaS_numOfsErr_C )
        {
            DSM_RepTstRslt (DTR_EpmCaSO1OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_O1]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */

#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSO1);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else if((stOfsErr[CAS_O1] == EPMCAS_OFS_OK) ||(stOfsErr[CAS_O1] == EPMCAS_OFS_NOEQUI_EDGE))
    {
        DSM_RepCheck(DFC_EpmCaSO1OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_O1] == 0 )
        {
            DSM_RepTstRslt (DTR_EpmCaSO1OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_O1]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */

#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSO1);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else
    {
        /* do nothing */
    }
#endif /* endif(CAS_O1_SY == 1) */

#if(CAS_O2_SY == 1)
    if(stOfsErr[CAS_O2] == EPMCAS_OFS_EXCEED)
    {
        DSM_RepCheck(DFC_EpmCaSO2OfsErr, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_O2] >= EpmCaS_numOfsErr_C )
        {
            DSM_RepTstRslt (DTR_EpmCaSO2OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_O2]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */

#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSO2);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else if((stOfsErr[CAS_O2] == EPMCAS_OFS_OK) ||(stOfsErr[CAS_O2] == EPMCAS_OFS_NOEQUI_EDGE))
    {
        DSM_RepCheck(DFC_EpmCaSO2OfsErr, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);

#if(EPMCAS_OFFSDIAGDTRENA_SC == 1)
        /* DTR Reporting to DSM, if DFC is Tested */
        if(EpmCaS_ctOfsErr [CAS_O2] == 0 )
        {
            DSM_RepTstRslt (DTR_EpmCaSO2OfsErr
                          ,(sint32)EpmCaS_phiCaSOfsAvg[CAS_O2]
                          ,(sint32)EpmCaS_phiOfsMax_C
                          ,(sint32)EpmCaS_phiOfsMin_C
                          ,DTR_CTL_NORMAL);
        }
#endif /* endif(EPMCAS_OFFSDIAGDTRENA_SC == 1) */
#if(CAS_DIAG_SY==3)
        DIUMPR_RlsNum(FId_EpmCaSOfsErrCaSO2);
#endif /* endif(CAS_DIAG_SY==3) */
    }
    else
    {
        /* do nothing */
    }
#endif /* endif(CAS_O2_SY == 1) */
}

 /*
 ***************************************************************************************************
 * Function EpmCaS_IdxEquidEdgInRefPos1()
 * searches for a SINGLE equidistant edge in CaSBufCpy[] and
 * returns it's index(idxEquidEdgInRefPos) in EpmCaS_phiRefPosEquiEdg[].
 * Furthermore this function returns the number of valid equidistant edges(numVldEquidEdg) and
 * a number of multiple patterns with equidastant edges(numMplPatEquidEdg).
  ***************************************************************************************************
 */
static void EpmCaS_IdxEquidEdgInRefPos1(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                            const sint16 phiSegOfsCaS,
                                            uint8* idxEquidEdgInRefPos,
                                            uint8* numVldEquidEdg,
                                            uint8* numMplPatEquidEdg,
											enum EpmHCaS_numCaS_t ctCaS)
{
    bool stEquidEdgTmp[EPMCAS_NUMSEG_SC];
    uint8 idxEquidEdgInRefPosTmp[EPMCAS_NUMSEG_SC];

    bool stCaSSegLvlEvalActv; /* Evaluation of the cam-shaft segment level is activated */
    bool stLevBefEquidEdgOk;
    uint8 i;
#if (EPM_INDCAMSFTCFG_SC == 1)
    stCaSSegLvlEvalActv = SrvB_GetBit(EpmSyn_dCaSSegMsk_CA[ctCaS], EPMCAS_CASLEV_POS);
#else
    stCaSSegLvlEvalActv = SrvB_GetBit(EpmSyn_dCaSSegMsk_C, EPMCAS_CASLEV_POS);
#endif
    *numVldEquidEdg = 0;
    *numMplPatEquidEdg = 0;
    SrvB_MemFillU8(idxEquidEdgInRefPos, EPMCAS_IDX_REF_POS_INVLD, EPMCAS_NUMSEG_SC);


#if(EPMCAS_NUMSEG_SC == 1)

    /* Only one segment and hence only one edge defined. This edge is an equidistant edge.
    Just take only this one existing edge */
    idxEquidEdgInRefPos[0] = 0;
    *numVldEquidEdg = 1;
    *numMplPatEquidEdg = 1;
#else
    /*The search makes only sense if the CaS-level evaluation is activated.
    Without CaS-level search can not be performed */
    if(stCaSSegLvlEvalActv)
    {
        /* Loop over whole CaSBufCpy take every edge and check the level before this edge */
        for(i = 0; i <= EpmCaS_numSegSerLst[ctCaS]; i++)
        {
            SrvB_MemFillU8(stEquidEdgTmp, 0, EPMCAS_NUMSEG_SC);
            /* Mark only this one edge as equidistant edge */
            stEquidEdgTmp[i] = TRUE;

            EpmCaS_GetIdxInRefPos(CaSBufCpy, phiSegOfsCaS, stEquidEdgTmp, idxEquidEdgInRefPosTmp,ctCaS);
            stLevBefEquidEdgOk = EpmCaS_ChkLevBefEquidEdg(CaSBufCpy, idxEquidEdgInRefPosTmp,ctCaS);

            if(stLevBefEquidEdgOk)
            {
               (*numVldEquidEdg)++;
               (*numMplPatEquidEdg)++;
                SrvB_MemCopyU8(idxEquidEdgInRefPos, idxEquidEdgInRefPosTmp, EPMCAS_NUMSEG_SC);
            }
            else
            {
                /* Just keep the previously selected array */
            }
        }
    }
#endif
}

 /*
 ***************************************************************************************************
 * Function EpmCaS_IdxEquidEdgInRefPos()
 * searches for equidistant edges in CaSBufCpy[] and
 * returns whose indices(idxEquidEdgInRefPos) in EpmCaS_phiRefPosEquiEdg[].
 * Furthermore this function returns the number of valid equidistant edges(numVldEquidEdg) and
 * a number of multiple patterns with equidastant edges(numMplPatEquidEdg).
  ***************************************************************************************************
 */
static void EpmCaS_IdxEquidEdgInRefPos(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                           const sint16 phiSegOfsCaS,
                                           uint8* idxEquidEdgInRefPos,
                                           uint8* numVldEquidEdg,
                                           uint8* numMplPatEquidEdg,
										   enum EpmHCaS_numCaS_t ctCaS)
{
    bool stEquidEdgTmp[EPMCAS_NUMSEG_SC];
    uint8 idxEquidEdgInRefPosTmp[EPMCAS_NUMSEG_SC];

    bool stCaSSegLvlEvalActv; /* Evaluation of the cam-shaft segment level is activated */
    bool stAllLevBefEquidEdgOk;
    uint8 i;
    uint8 idxEdgStrt;
    uint8 idxEdg1;
    uint8 idxEdg2;

    sint16 phiEdg1;
    sint16 phiEdg2;
    sint16 phiEdg2Edg;

    uint8 numEquidEdgTmp; /* Number of detected equidistant edges in one search step */
#if (EPM_INDCAMSFTCFG_SC == 1)
    stCaSSegLvlEvalActv = SrvB_GetBit(EpmSyn_dCaSSegMsk_CA[ctCaS], EPMCAS_CASLEV_POS);
#else
    stCaSSegLvlEvalActv = SrvB_GetBit(EpmSyn_dCaSSegMsk_C, EPMCAS_CASLEV_POS);
#endif
    *numVldEquidEdg = 0;
    *numMplPatEquidEdg = 1;
    SrvB_MemFillU8(idxEquidEdgInRefPos, EPMCAS_IDX_REF_POS_INVLD, EPMCAS_NUMSEG_SC);

    /* Loop over almost whole CaSBufCpy until all equidistant edges are found.
    Do not set idxEdg1 to last idxEdg in CaSBufCpy because then idxEdg2 makes no sense.
    Hence the stop criteria (numCaSBufCpySize - 1) of the first while-loop is sufficient */

    idxEdgStrt = 0;
    while(idxEdgStrt < EpmCaS_numSegSerLst[ctCaS])
    {
        idxEdg1 = idxEdgStrt;
        idxEdg2 = idxEdg1 + 1;
        SrvB_MemFillU8(stEquidEdgTmp, 0, EPMCAS_NUMSEG_SC);

        while(idxEdg2 <= EpmCaS_numSegSerLst[ctCaS])
        {
            phiEdg1 = CaSBufCpy[idxEdg1].phiEdge;
            phiEdg2 = CaSBufCpy[idxEdg2].phiEdge;

            /* Difference calculation.
            Hint: On the time bar the edge phiEdg1 is coming after(later than) the edge phiEdg2 */
            phiEdg2Edg =(phiEdg1 - phiEdg2) &(sint16)EPM_PHIMAXMSK;

            /* Difference between edges is equidistant OR
            Difference between edges is double sized of equidistant difference,
            in this case one equidistant edge is missed */
            if(EpmCaS_AgIntervClsd(phiEdg2Edg, EpmCaS_phiDstEquidEdg[ctCaS], EpmCaS_phiSegLenTolc[ctCaS]) ||
                EpmCaS_AgIntervClsd(phiEdg2Edg,(2 * EpmCaS_phiDstEquidEdg[ctCaS]), EpmCaS_phiSegLenTolc[ctCaS]))
            {
                /* Mark these 2 edges as equidistant edges */
                stEquidEdgTmp[idxEdg1] = TRUE;
                stEquidEdgTmp[idxEdg2] = TRUE;
                /* Set the idxEdg1 to position of idxEdg2 and increment idxEdg2 by 1 for next search */
                idxEdg1 = idxEdg2;
                idxEdg2++;
            }
            /* Difference between edges is to high */
            else if(phiEdg2Edg >(((2 * EpmCaS_phiDstEquidEdg[ctCaS]) + EpmCaS_phiSegLenTolc[ctCaS]) &(sint16)EPM_PHIMAXMSK))
            {
                /* Further search with idxEdg1 makes no sense! */
                break;
            }
            /* Both edges are not equidistant */
            else
            {
                idxEdg2++;
            }
        }

        /* Calculate the number of equidistant edges in stEquidEdgTmp[] */
        numEquidEdgTmp = 0;
        for(i = 0; i <= EpmCaS_numSegSerLst[ctCaS]; i++)
        {
            if(stEquidEdgTmp[i])
            {
                numEquidEdgTmp++;
            }
        }

        EpmCaS_GetIdxInRefPos(CaSBufCpy, phiSegOfsCaS, stEquidEdgTmp, idxEquidEdgInRefPosTmp,ctCaS);

        /* Check the matching of all CaS-levels before equidistant edges if the CaS-level evaluation is activated */
        if(stCaSSegLvlEvalActv)
        {
            stAllLevBefEquidEdgOk = EpmCaS_ChkLevBefEquidEdg(CaSBufCpy, idxEquidEdgInRefPosTmp,ctCaS);
        }
        else
        {
            stAllLevBefEquidEdgOk = TRUE;
        }

        /* Select the array with maximum equidistant edges */
        if((numEquidEdgTmp > *numVldEquidEdg) && stAllLevBefEquidEdgOk)
        {
            *numVldEquidEdg = numEquidEdgTmp;
            *numMplPatEquidEdg = 1;
            SrvB_MemCopyU8(idxEquidEdgInRefPos, idxEquidEdgInRefPosTmp, EPMCAS_NUMSEG_SC);
        }
        /* The comparison of idxEquidEdgInRefPos and idxEquidEdgInRefPosTmp is done because while parsing of CaSBufCpy
        equidistant edges can be detected twice. For exampe: if the first two edegs in CaSBufCpy are not
        equidistant edges but the 3rd one */
        else if((numEquidEdgTmp == *numVldEquidEdg) && stAllLevBefEquidEdgOk)
        {
           (*numMplPatEquidEdg)++;
        }
        else
        {
            /* Just keep the previously selected array */
        }

        idxEdgStrt++;
    }
}
 /*
 ***************************************************************************************************
 * Function EpmCaS_GetIdxInRefPos()
 * is taking camshaft specific offest phiSegOfsCaS and
 * the edges from CaSBufCpy[idx] selected by stEquidEdg[idx]==TRUE
 * and returns the indices(idxEquidEdgInRefPos) in EpmCaS_phiRefPosEquiEdg[] of these selected edges.
 * Measured edge in CaSBufCpy[idx] is according to
 * reference edge in EpmCaS_phiRefPosEquiEdg[idxInRefPos[idx]].
 ***************************************************************************************************
 */
static void EpmCaS_GetIdxInRefPos(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                  const sint16 phiSegOfsCaS,
                                  const bool* stEquidEdg,
                                  uint8* idxInRefPos,
								  enum EpmHCaS_numCaS_t ctCaS)
{
    sint16 phiMeasEquidEdg;
    sint16 phiRefPosEquidEdg;

    uint8 idxMeasEquidEdg;
    uint8 idxRefPosEquidEdg;

    SrvB_MemFillU8(idxInRefPos, EPMCAS_IDX_REF_POS_INVLD, EPMCAS_NUMSEG_SC);

    /* Loop over the array with marked equidistant edges */
    for(idxMeasEquidEdg = 0; idxMeasEquidEdg <= EpmCaS_numSegSerLst[ctCaS]; idxMeasEquidEdg++)
    {
        /* Select only the equidistant edge */
        if(stEquidEdg[idxMeasEquidEdg])
        {
            phiMeasEquidEdg = CaSBufCpy[idxMeasEquidEdg].phiEdge;

            /* Search for phiMeasEquidEdg in the reference array */
            idxRefPosEquidEdg = 0;
            while(idxRefPosEquidEdg < EpmCaS_numEquidEdg[ctCaS])
            {
                phiRefPosEquidEdg =(EpmCaS_phiRefPosEquiEdg[ctCaS][idxRefPosEquidEdg] + phiSegOfsCaS) &(sint16)EPM_PHIMAXMSK;
                if(EpmCaS_AgIntervClsd(phiMeasEquidEdg, phiRefPosEquidEdg, EpmCaS_phiOfsTolc[ctCaS]))
                {
                    idxInRefPos[idxMeasEquidEdg] = idxRefPosEquidEdg;
                    break;
                }
                idxRefPosEquidEdg++;
            }
        }
    }

}
 /*
 ***************************************************************************************************
 * Function EpmCaS_ChkLevBefEquidEdg()
 * is comparing the levels before(as equidistant marked) edges from CaSBufCpy[idx]
 * and the levels before equidistant edges from EpmCaS_stRefLevBefEquidEdg[idxEquidEdgInRefPos[idx]].
 * Return value is TRUE if EACH level before(as equidistant marked) measured edge is equal
 * to level before according equidistant edge in reference array.
 ***************************************************************************************************
 */
static bool EpmCaS_ChkLevBefEquidEdg(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                     const uint8* idxEquidEdgInRefPos,
									 enum EpmHCaS_numCaS_t ctCaS)
{
    uint8 idxMeasEquidEdg;
    uint8 idxRefEquidEdg;

    bool stCaSLevMeasBefEquidEdg;
    bool stCaSLevRefBefEquidEdg;
    bool stAllLevBefEquidEdgOk;

    stAllLevBefEquidEdgOk = TRUE;

    /* Loop over the array with marked equidistant edges */
    for(idxMeasEquidEdg = 0; idxMeasEquidEdg <= EpmCaS_numSegSerLst[ctCaS]; idxMeasEquidEdg++)
    {
        /* Select only the equidistant edge */
        if(idxEquidEdgInRefPos[idxMeasEquidEdg] != EPMCAS_IDX_REF_POS_INVLD)
        {
            /* Take the CaS-level before measured equidistant edge */
            stCaSLevMeasBefEquidEdg = CaSBufCpy[idxMeasEquidEdg].stLev;

            /* Calculate the index of the according edge in the reference position */
            idxRefEquidEdg = idxEquidEdgInRefPos[idxMeasEquidEdg];

            /* Take the CaS-level before  reference equidistant edge */
            stCaSLevRefBefEquidEdg = EpmCaS_stRefLevBefEquidEdg[ctCaS][idxRefEquidEdg];

            if(stCaSLevMeasBefEquidEdg != stCaSLevRefBefEquidEdg)
            {
                stAllLevBefEquidEdgOk = FALSE;
                break;
            }
        }
    }
    return stAllLevBefEquidEdgOk;
}


 /*
 ***************************************************************************************************
 * Function EpmCaS_LosEquidEdg()
 * is calculating the position of lost equidstant edge.
 * Return value is the angle of the first lost edge and
 * a number of lost equidistant edges numLosEquidEdg. It can be either 0 or 1 because
 * the search is stopped after finding of the first lost edge.
 ***************************************************************************************************
 */
static sint16 EpmCaS_LosEquidEdg(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                    const uint8* idxEquidEdgInRefPos,
                                    uint8* numLosEquidEdg,
									enum EpmHCaS_numCaS_t ctCaS)
{
    uint8 idxEdg1;
    uint8 idxEdg2;
    sint16 phiEdg1;
    sint16 phiEdg2;
    sint16 phiEdg2Edg;
    sint16 phiLosEquidEdg;

    bool stLosEquidEdgFound;

    phiLosEquidEdg = 0;
    *numLosEquidEdg = 0;
    stLosEquidEdgFound = FALSE;

    idxEdg1 = 0;
    idxEdg2 = 0;
    /* Search lost equidistant edges between the first equidistant edge and the last equidistant edge */
    /* The s*/
    while((idxEdg1 <= EpmCaS_numSegSerLst[ctCaS]) &&(idxEdg2 <= EpmCaS_numSegSerLst[ctCaS]) && !stLosEquidEdgFound)
    {
        if(idxEquidEdgInRefPos[idxEdg1] != EPMCAS_IDX_REF_POS_INVLD)
        {
            /* This edge is marked as equidistant edge so set idxEdg2 accordingly to the next position */
            idxEdg2 = idxEdg1 + 1;
            while((idxEdg2 <= EpmCaS_numSegSerLst[ctCaS]) && !stLosEquidEdgFound)
            {
                if(idxEquidEdgInRefPos[idxEdg2] != EPMCAS_IDX_REF_POS_INVLD)
                {
                    /* This edge is also marked as equidistant edge.
                    Two equidistant edges detected. Compare the angle difference between these both edges. */
                    phiEdg1 = CaSBufCpy[idxEdg1].phiEdge;
                    phiEdg2 = CaSBufCpy[idxEdg2].phiEdge;
                    phiEdg2Edg =(phiEdg1 - phiEdg2) &(sint16)EPM_PHIMAXMSK;

                    if(EpmCaS_AgIntervClsd(phiEdg2Edg, EpmCaS_phiDstEquidEdg[ctCaS], EpmCaS_phiSegLenTolc[ctCaS]))
                    {
                        /* This is a standard case */
                        idxEdg1 = idxEdg2;
                        idxEdg2++;
                    }
                    else
                    {
                        /* This is the case where one edge is lost */
                        /* Due to the fact that on the time bar phiEdg1 is coming after(later than) the edge phiEdg2
                        the equidistant angle EpmCaS_phiDstEquidEdg[ctCaS] is added to the phiEdg2*/
                        phiLosEquidEdg =(CaSBufCpy[idxEdg2].phiEdge + EpmCaS_phiDstEquidEdg[ctCaS]) &(sint16)EPM_PHIMAXMSK;
                        stLosEquidEdgFound = TRUE;
                    }
                }
                else
                {
                    idxEdg2++;
                }
            }
        }
        else
        {
            idxEdg1++;
        }
    }

    /* Search lost equidistant edges between the last equidistant edge and the first equidistant edge in CaSBufCpy*/
    /* idxEdg1 is on the last equidistant edge in CaSBufCpy */
    /* keep the idxEdg1 from the previous while loop */
    idxEdg2 = 0;
    while((idxEdg2 <= EpmCaS_numSegSerLst[ctCaS]) && !stLosEquidEdgFound)
    {
        if(idxEquidEdgInRefPos[idxEdg2] != EPMCAS_IDX_REF_POS_INVLD)
        {
            /* This edge is also marked as equidistant edge.
            Two equidistant edges detected. Compare the difference between these edges. */
            phiEdg1 = CaSBufCpy[idxEdg1].phiEdge;
            phiEdg2 = CaSBufCpy[idxEdg2].phiEdge;
            phiEdg2Edg =(phiEdg1 - phiEdg2) &(sint16)EPM_PHIMAXMSK;

            if(EpmCaS_AgIntervClsd(phiEdg2Edg, EpmCaS_phiDstEquidEdg[ctCaS], EpmCaS_phiSegLenTolc[ctCaS]) ||
                EpmCaS_AgIntervClsd(phiEdg2Edg, PHI(0), EpmCaS_phiSegLenTolc[ctCaS]))
            {
                /* This is a standard case stop this while loop.
                Further search is not needed because lost edges between this edge and the next one were checked
                in in the previous loop */
                break;
            }
            else
            {
                /* This is the case where one edge is lost */

                /* Due to the fact that on the time bar phiEdg1 is coming after(later than) the edge phiEdg2
                the equidistant angle EpmCaS_phiDstEquidEdg[ctCaS] is added to the phiEdg2*/
                phiLosEquidEdg =(CaSBufCpy[idxEdg2].phiEdge + EpmCaS_phiDstEquidEdg[ctCaS]) &(sint16)EPM_PHIMAXMSK;
                stLosEquidEdgFound = TRUE;
            }
        }
        else
        {
            idxEdg2++;
        }
    }

    if(stLosEquidEdgFound)
    {
        *numLosEquidEdg = 1;
    }

    return phiLosEquidEdg;
}



/**
 ***************************************************************************************************
 * The function determines if a given angle is inside a tolerance band defined by a reference
 * angle and the tolerance angle used in negative and positive direction(range = 2 x phiRef).
 * The values of the angle parameters must be in a valid positive range between zero and
 * EPM_PHIMAXMSK.
 *
 * detailed description of function:
 *(phiRef - phiTol) <= phiMeas <=(phiRef + phiTol)
 *
 * \param   phiMeas:    CrS angle of the measured angle
 * \param   phiRef:     CrS angle of the reference angle
 * \param   phiTol:     CrS angle of the tolerance angle, used for negative and positive deviation
 * \return  bool:       result of the comparison
 * \retval  TRUE:       phiMeas is inside the interval including the limits
 * \retval  FALSE:      phiMeas is outside the interval
 ***************************************************************************************************
 */
static bool EpmCaS_AgIntervClsd(sint16 phiMeas,
                                 sint16 phiRef,
                                 sint16 phiTol)
{
    sint16                  phiHighLimit;
    sint16                  phiLowLimit;
    bool                    bAgIntervClsd;

    /* overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 12.7 VIOLATION: signed bit(MSB/Bit15) won't be evaluated */
    phiLowLimit =(phiRef - phiTol) &(sint16)EPM_PHIMAXMSK;

    /* overflow is avoided by system constant EPM_PHIMAXMSK */
    /* MISRA RULE 12.7 VIOLATION: signed bit(MSB/Bit15) won't be evaluated */
    phiHighLimit =(phiRef + phiTol) &(sint16)EPM_PHIMAXMSK;

    //**********************************************************************************************
    //* In case an underflow of phiLowLimit or an overflow of phiHighLimit has occured it is
    //* necessary to check the range from phiLowLimit to max.angle and from zero to phiHighLimit
    //* separately.
    //**********************************************************************************************
    if(phiLowLimit <= phiHighLimit)
    {
        //* check normal range between phiLowLimit and phiHighLimit
        bAgIntervClsd   = SrvB_IntervalClosed_S32_B(phiLowLimit, phiMeas, phiHighLimit);
    }
    else
    {
        //* check the two ranges between phiLowLimit upto max. angle and zero upto phiHighLimit
        bAgIntervClsd   =(bool)((phiLowLimit <= phiMeas ) ||
                                 (SrvB_IntervalClosed_S32_B(0, phiMeas, phiHighLimit)) );
    }

    return(bAgIntervClsd);
}


/*
 ***************************************************************************************************
 * Function EpmCaS_AgOfsAvg()
 * is taking the camshaft specific offset phiSegOfsCaS and
 * is calculating the differences between the measured equidistant edges from CaSBufCpy[idx] and
 * the according equidistant edges from EpmCaS_phiRefPosEquiEdg[idxEquidEdgInRefPos[idx]].
 * Return value is the average angle calculated by the sum over all angle differences
 * devided by the number of valid equidistant edges numVldEquidEdg.
 ***************************************************************************************************
 */
static sint16 EpmCaS_AgOfsAvg(const EpmHCaS_CopyBuf_t* CaSBufCpy,
                                  const sint16 phiSegOfsCaS,
                                  const uint8* idxEquidEdgInRefPos,
                                  const uint8 numVldEquidEdg,
								  enum EpmHCaS_numCaS_t ctCaS)
{
    uint8 idxMeasEquidEdg;
    uint8 idxRefEquidEdg;
    sint16 phiMeasEquidEdg;
    sint16 phiRefEquidEdg;
    sint16 phiOffsAtEquidEdg;
    sint16 phiOfsAvg;
    sint32 phiOfs;
	sint16 phiTempCorEng; // temperature correction factor
    //EpmCaS_phiTempCorEng - Temperature correction factor is copied to a local in order to avoid message copies
	phiTempCorEng = EpmCaS_phiTempCorEng[ctCaS];
    phiOfs = 0;

    /* Loop over the array with marked equidistant edges */
    for(idxMeasEquidEdg = 0; idxMeasEquidEdg <= EpmCaS_numSegSerLst[ctCaS]; idxMeasEquidEdg++)
    {
		
        /* Select only the equidistant edge */
        if(idxEquidEdgInRefPos[idxMeasEquidEdg] != EPMCAS_IDX_REF_POS_INVLD)
        {
            /* Take the measured angle */
            phiMeasEquidEdg = CaSBufCpy[idxMeasEquidEdg].phiEdge;

            /* Take the reference angle */
            idxRefEquidEdg = idxEquidEdgInRefPos[idxMeasEquidEdg];
            phiRefEquidEdg =(EpmCaS_phiRefPosEquiEdg[ctCaS][idxRefEquidEdg] + phiSegOfsCaS) &(sint16)EPM_PHIMAXMSK;
			
			/*phiRefEquidEdg takes the calibrated value which is at reference temperature , this is  
		    brought to current temperature by adding temperature correction factor*/
			phiRefEquidEdg = ((phiRefEquidEdg + phiTempCorEng) & (sint16)EPM_PHIMAXMSK);	
            /* Calculate the offset between the reference and the measured angles */
            phiOffsAtEquidEdg =(phiRefEquidEdg - phiMeasEquidEdg) &(sint16)EPM_PHIMAXMSK;

            /* separate the positive number range into two halves.
            Convert the upper half( = offsets in direction 'late') to a negative value. */
            if(phiOffsAtEquidEdg > PHI(360))
            {
                phiOffsAtEquidEdg =(sint16)(phiOffsAtEquidEdg - EPM_PHIMAX);
            }

            phiOfs = SrvB_Add32(phiOfs, phiOffsAtEquidEdg);
        }
    }

    phiOfsAvg = SrvB_Div16(phiOfs, numVldEquidEdg);
    return phiOfsAvg;
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END
