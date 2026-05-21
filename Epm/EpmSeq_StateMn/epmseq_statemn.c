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
#include "epmseq_statemn_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef CRS_BACKUP_SY
    #error >>>> 'CRS_BACKUP_SY' not defined!
#endif

#ifndef EPM_TIMING_SY
    #error >>>> 'EPM_TIMING_SY' not defined!
#endif

#ifndef EPM_TDCDSTCLB_SC
    #error >>>> 'EPM_TDCDSTCLB_SC' not defined!
#endif

#ifndef EPM_NRAGEVE_SC
    #error >>>> 'EPM_NRAGEVE_SC' not defined !
#endif


/*
 ***************************************************************************************************
 * Local defines
 ***************************************************************************************************
 */
/* Bit-positions in EpmSeq_stIntrptGenn and EpmSeq_stReqIntrptGenn for released interrupt types                             */
#define EPMSEQ_GEN_STRT_INTRPT_POS     0  /* Start-interrupts are released                     */
#define EPMSEQ_GEN_DLYD_INTRPT_POS     1  /* Delayed interrupts are released                   */
#define EPMSEQ_GEN_RGL_INTRPT_POS      2  /* Regular interrupts are released                   */
#define EPMSEQ_GEN_BCR_INTRPT_POS      3  /* Interrupts of crankshaft backup-mode are released */

/* defines for EpmErr_Trace information */
#define EPMSEQ_REQINTRPT_WRONG_PARAM 1
#define EPMSEQ_NO_INTRPT_SEL         2
#define EPMSEQ_S0H_INTRPT_WRONG_CLB  3

// number of elements in the interrupt data array EpmSeq_IntrptDataAry[]
#define EPMSEQ_NUMELM_INTRPTDATAARY 2*NUMCYLMAX_SY

/*
 ***************************************************************************************************
 * Local data types
 ***************************************************************************************************
 */
typedef struct
{
    sint16 phiIntrptAbs;
    sint16 phiDelIntrptAbs;
    uint8  ctCyl;
    enum EpmSeq_numInt_t numIntrpt;
    enum EpmSeq_stInt_t stCurrIntrpt;
}EpmSeq_IntrptData_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__epm__nsync__RAM__x16__START
sint16 EpmSeq_phiNxtInt; // EpmSeq_pihNxtInt: Position of next syncro-IR
__PRAGMA_USE__epm__nsync__RAM__x16__END


// interrupt data array for interrupt sequence determination
static EpmSeq_IntrptData_t EpmSeq_IntrptDataAry[EPMSEQ_NUMELM_INTRPTDATAARY];


/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmSeq_InctAryIdx(sint16* idxAry, sint16 numElmAry);
static bool EpmSeq_CalcIntrptDataAry(uint8 stIntrptGen);
static uint8 EpmSeq_RglStrtInt(uint8 stInt, sint16 nEng, uint8 stCrSSigMode);
static uint8 EpmSeq_IntrptGen(uint8 stOpMode, uint8 stInt, sint16 nEng, uint8 stCrSSigMode);


/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Inline Functions
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__epm__NormalSpeed__START
LOCAL_INLINE sint16 EpmSeq_LimNumInc(sint16 numInc);
__PRAGMA_USE__CODE__epm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Initialization process: void EpmSeq_Proc_SyncIni(void)
 * This process initializes the state machine and the interrupt types of the EpmSeq-System.
 ***************************************************************************************************
 */
void EpmSeq_Proc_SyncIni(void)
{
    if (!SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        #if (CRS_BACKUP_SY > 0)
        if ( EpmBCr_stTmrModeStarted != FALSE )
        {
            EpmSeq_Init(EPMSEQ_INITBCR);
        }
        else
        #endif
        {
            EpmSeq_Init(EPMSEQ_INIT);
        }
    }
}


/**
 ***************************************************************************************************
 * Initialization function: void EpmSeq_Init(uint32 stMode)
 *
 * This function initializes the state machine of the EpmSeq-System to the state ST_EPM. The angle
 * between the S_0- and the S_1-(S_0-)IR are calculated.
 * With stMode it is chosen if the interrupts are generated at the normal positions or if the
 * function is initialized for backup crankshaft
 *
 * \param           stMode: EPMSEQ_INIT: normal position; EPMSEQ_INITBCR: position for backup
 ***************************************************************************************************
 */

void EpmSeq_Init(uint32 stMode)
{
    PARAM_UNUSED(stMode); // legacy parameter, not yet removed due to time lack

	/* set state of interrupts */
    EpmSeq_stCurrInt = ST_EPM;
    EpmSeq_stInt = ST_EPM;

	// store the previous interrupt
    EpmSeq_numIntPrev = EpmSeq_numInt;
    // set current interruptM
    EpmSeq_numInt = S_EPM;

#if (CRS_BACKUP_SY > 0)
    EpmSeq_numIntTempCaS = S_EPM;
#endif

	// reset all interrupt requests from external modules
    EpmSeq_stReqIntrptGen = 0;
    // force first interrupt generation
    EpmSeq_stGenFirstIntrpt = TRUE;
}


/**
 ***************************************************************************************************
 * Function: bool EpmSeq_InctAryIdx(sint16* idxAry, sint16 numElmAry)
 * This function incremets the index of an array under consideration of array borders.
 * In case of crossing the array borders a FALSE will be returned.
 *
 * \param idxAry - current array index to calculate the next array index
 * \param numElmAry - array size
 * \return stIncSucc - information whether next array index could be calculated
 ***************************************************************************************************
 */
LOCAL_INLINE bool EpmSeq_InctAryIdx(sint16* idxAry, sint16 numElmAry)
{
    bool stInctSucc; // flag to identify whether incremetenting of array index was successful

    if (*idxAry < (numElmAry - 1))
    {
        *idxAry += 1;
        stInctSucc = TRUE;
    }
    else
    {
		// limit array index to prevent access to wrong memory area
		*idxAry = numElmAry - 1;
        stInctSucc = FALSE;
    }
    return stInctSucc;
}

/**
 ***************************************************************************************************
 * Function: bool EpmSeq_CalcIntrptDataAry(uint8 stIntrptGen)
 *
 * This function calculates or recalculates the Interrupt-Data-Array EpmSeq_IntrptDataAry[]
 * at every time, in case there is a change of system conditions for interrupt generation.
 * In case of successful calculation of EpmSeq_IntrptDataAry[] return vaule is TRUE,
 * otherwise (in case of array overflow due to bad calibration) return value is FALSE.
 *
 * \param: stIntrptGen - possible/allowed interrupts based on current system conditions
 * \return stInctAryIdxSucc - information whether EpmSeq_IntrptDataAry[] was successfully calculated
 ***************************************************************************************************
 */
static bool EpmSeq_CalcIntrptDataAry(uint8 stIntrptGen)
{
    bool stInctAryIdxSucc;
    uint8 ctCyl;
    sint16 idxIntrptData;
    sint16 phiIntrpt_S1;
    sint16 phiIntrpt_S0;
    sint16 phiDelIntrpt_S1;
    sint16 phiDelIntrpt_S0;
    enum EpmSeq_stInt_t stInt_S0;
    enum EpmSeq_stInt_t stInt_S1;

#if (EPM_TDCDSTCLB_SC == 1)
    enum EpmSeq_stInt_t stInt_S0H;
    bool stHlpIntrptInsdRng; // flag to identify whether the helper interrupt is inside range of S_0 interrupt
    sint16 phiAbsRngMin;
    sint16 phiAbsRngMax;
    sint16 phiIntrptAbs_S0H;
	sint16 phiS0H;

	phiS0H = EpmSeq_phiS0H_C;
#endif

    // check whether delayed interrupts are activated
    if (SrvB_GetBit(stIntrptGen, EPMSEQ_GEN_DLYD_INTRPT_POS))
    {
        phiDelIntrpt_S1 = EpmSeq_phiDelayMax_CA[1];
        phiDelIntrpt_S0 = EpmSeq_phiDelayMax_CA[0];
    }
    else
    {
        phiDelIntrpt_S1 = 0;
        phiDelIntrpt_S0 = 0;
    }

    // calculate first the interrupt positions based interrupts to be generated
    if (SrvB_GetBit(stIntrptGen, EPMSEQ_GEN_RGL_INTRPT_POS))
    {
        // in case regular interrupts have to be generated
        phiIntrpt_S1 = EpmSeq_phiInt_CA[1];
        phiIntrpt_S0 = EpmSeq_phiInt_CA[0];
        stInt_S1 = ST_S_1;
        stInt_S0 = ST_S_0;
#if (EPM_TDCDSTCLB_SC == 1)
        stInt_S0H = ST_S_0_H;
#endif
    }
    else if (SrvB_GetBit(stIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS))
    {
        // in case start interrupts have to be generated
        phiIntrpt_S1 = EpmSeq_phiStrtInt_CA[1];
        phiIntrpt_S0 = EpmSeq_phiStrtInt_CA[0];
        stInt_S1 = ST_S_1_START;
        stInt_S0 = ST_S_0_START;
#if (EPM_TDCDSTCLB_SC == 1)
        stInt_S0H = ST_S_0_H_START;
#endif
    }
    else if (SrvB_GetBit(stIntrptGen, EPMSEQ_GEN_BCR_INTRPT_POS))
    {
        // in case BCr interrupts have to be generated
#if (CRS_BACKUP_SY > 0)
        phiIntrpt_S1 = EpmSeq_phiIntBCr_CA[1];
        phiIntrpt_S0 = EpmSeq_phiIntBCr_CA[0];
        stInt_S1 = ST_S_1;
        stInt_S0 = ST_S_0;
#if (EPM_TDCDSTCLB_SC == 1)
        stInt_S0H = ST_S_0_H;
#endif
#endif
    }
    else
    {
        // must not occure -> call error tracer, no interrupt type selected
        EpmErr_TraceErrRprt(EPMSEQ_STATEMN_ID, EPMERR_RPRT_E, EPMSEQ_NO_INTRPT_SEL, NULL);
        // in error case assume that regular interrupts have to be generated
        phiIntrpt_S1 = EpmSeq_phiInt_CA[1];
        phiIntrpt_S0 = EpmSeq_phiInt_CA[0];
        stInt_S1 = ST_S_1;
        stInt_S0 = ST_S_0;
#if (EPM_TDCDSTCLB_SC == 1)
        stInt_S0H = ST_S_0_H;
#endif
    }

    // fill the interrupt data array EpmSeq_IntrptDataAry[] with data now
	stInctAryIdxSucc = FALSE;
    idxIntrptData = -1;
    for (ctCyl = 0; ctCyl < Epm_numCylInt; ctCyl++)
    {
        if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_NOS1IR_POS))
        {
#if (EPM_TDCDSTCLB_SC == 1)
            /* in case S_1 interrupts are deactivated by calibration and EPM_TDCDSTCLB_SC = 1 helper interrupts
               will be placed if distance between 2 TDCs is bigger than EpmSeq_phiS0H_C */

            /* range around S0 interrupt is defined
               phiIntrptAbs_S0_NxtCyl - EpmSeq_phiS0H_C/2  <= RANGE <= phiIntrptAbs_S0_NxtCyl + EpmSeq_phiS0H_C/2 */
            phiAbsRngMin = (Epm_phiCyl[ctCyl] - (phiIntrpt_S0 + (phiS0H / 2))) & (sint16)EPM_PHIMAXMSK;
            phiAbsRngMax = (Epm_phiCyl[ctCyl] - (phiIntrpt_S0 - (phiS0H / 2))) & (sint16)EPM_PHIMAXMSK;

            /* determine positions of helper interrupts
               as long as helper interrupt is not inside the range of next S0 interrupt. */
            stHlpIntrptInsdRng = FALSE;
            phiIntrptAbs_S0H = (Epm_phiCyl[EpmSrv_GetLstCyl(ctCyl)] - phiIntrpt_S0) & (sint16)EPM_PHIMAXMSK;
            while (!stHlpIntrptInsdRng)
            {
                phiIntrptAbs_S0H = (phiIntrptAbs_S0H + phiS0H) & (sint16)EPM_PHIMAXMSK;
                // check whether helper interrupt is inside the range of next S0 interrupt.
                if (EpmSrv_IntervClsd(phiAbsRngMin, phiIntrptAbs_S0H, phiAbsRngMax))
                {
                    // inside the range of next S0 interrupt
                    stHlpIntrptInsdRng = TRUE;
                }
                else
                {
					stInctAryIdxSucc = EpmSeq_InctAryIdx(&idxIntrptData, (sint16)EPMSEQ_NUMELM_INTRPTDATAARY);
                    if (stInctAryIdxSucc)
                    {
                        EpmSeq_IntrptDataAry[idxIntrptData].numIntrpt = S_0_H;
                        EpmSeq_IntrptDataAry[idxIntrptData].stCurrIntrpt = stInt_S0H;
                        EpmSeq_IntrptDataAry[idxIntrptData].ctCyl = ctCyl;
                        EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs = phiIntrptAbs_S0H;
                        EpmSeq_IntrptDataAry[idxIntrptData].phiDelIntrptAbs
                            = (EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs + phiDelIntrpt_S0) & (sint16)EPM_PHIMAXMSK;
                    }
                    else
                    {
						// bad calibration, calculation of EpmSeq_IntrptDataAry[] not possible
                        EpmErr_TraceErrRprt(EPMSEQ_STATEMN_ID, EPMERR_RPRT_E, EPMSEQ_S0H_INTRPT_WRONG_CLB, NULL);
                        break; // break the while loop because array borders reached/crossed
 
                    }
                }
            }
#endif
            stInctAryIdxSucc = EpmSeq_InctAryIdx(&idxIntrptData, (sint16)EPMSEQ_NUMELM_INTRPTDATAARY);
            // in case S_1 interrupts are deactivated by calibration only S_0 interrupts are available
            EpmSeq_IntrptDataAry[idxIntrptData].numIntrpt = S_0;
            EpmSeq_IntrptDataAry[idxIntrptData].stCurrIntrpt = stInt_S0;
            EpmSeq_IntrptDataAry[idxIntrptData].ctCyl = ctCyl;
            EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs = (Epm_phiCyl[ctCyl] - phiIntrpt_S0) & (sint16)EPM_PHIMAXMSK;
            EpmSeq_IntrptDataAry[idxIntrptData].phiDelIntrptAbs
                = (EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs + phiDelIntrpt_S0) & (sint16)EPM_PHIMAXMSK;
        }
        else
        {
            stInctAryIdxSucc = EpmSeq_InctAryIdx(&idxIntrptData, (sint16)EPMSEQ_NUMELM_INTRPTDATAARY);
            // S_1 and S_0 interrupts are activated by calibration
            // calculate S_1 interrupt info first
            EpmSeq_IntrptDataAry[idxIntrptData].numIntrpt = S_1;
            EpmSeq_IntrptDataAry[idxIntrptData].stCurrIntrpt = stInt_S1;
            EpmSeq_IntrptDataAry[idxIntrptData].ctCyl = ctCyl;
            // the angle between all interrupts must be the same if calibrated by EpmSeq_swtInt_C
            if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_AUTOCALC_POS))
            {
                EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs =
                    (Epm_phiCyl[ctCyl] - (phiIntrpt_S0 + EpmSrv_CnvInc2Ag((EPMHCRS_NUMINC / Epm_numCylInt)))) & (sint16)EPM_PHIMAXMSK;
            }
            else
            {
                EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs = (Epm_phiCyl[ctCyl] - phiIntrpt_S1) & (sint16)EPM_PHIMAXMSK;
            }
            EpmSeq_IntrptDataAry[idxIntrptData].phiDelIntrptAbs
                = (EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs + phiDelIntrpt_S1) & (sint16)EPM_PHIMAXMSK;

            stInctAryIdxSucc = EpmSeq_InctAryIdx(&idxIntrptData, (sint16)EPMSEQ_NUMELM_INTRPTDATAARY);
            // calculate S_0 info afterwards
            EpmSeq_IntrptDataAry[idxIntrptData].numIntrpt = S_0;
            EpmSeq_IntrptDataAry[idxIntrptData].stCurrIntrpt = stInt_S0;
            EpmSeq_IntrptDataAry[idxIntrptData].ctCyl = ctCyl;
            EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs = (Epm_phiCyl[ctCyl] - phiIntrpt_S0) & (sint16)EPM_PHIMAXMSK;
            EpmSeq_IntrptDataAry[idxIntrptData].phiDelIntrptAbs
                = (EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs + phiDelIntrpt_S0) & (sint16)EPM_PHIMAXMSK;
        }
    }
    // calculate the number of valid interrupts in the EpmSeq_IntrptDataAry[]
    EpmSeq_numActvIntrpt = idxIntrptData + 1;

    //return information whether EpmSeq_IntrptDataAry[] was successfully calculated
    return stInctAryIdxSucc;
}


/**
 ***************************************************************************************************
 * Function: uint8 EpmSeq_FndFirstInt(sint16 phiCurrPos)
 *
 * In this function the position of the first/next possible interrupt,
 * interrupt type and the state of the EpmSeq_StateMn-state machine is determined.
 * The current position is provided by the calling function.
 * The next coming engine-speed-synchronous interrupt is programmed via function EpmHInt_SetNxtInt().
 * If at the current position an engine-speed-synchronus interrupt can be activated, the
 * according interrupt info is calculated and next coming interrupt programmed via function EpmHInt_SetNxtInt().
 *
 * The return value is the cylinder counter for which the interrupt is generated
 *
 * \param: phiCurrPos - current absolute engine position
 * \return: cylinder counter
 ***************************************************************************************************
 */
uint8 EpmSeq_FndFirstInt(sint16 phiCurrPos)
{
    sint16 idxIntrptData;    // array index to step through EpmSeq_IntrptDataAry[]
    sint16 idxIntrptDataNxt; // array index to step through EpmSeq_IntrptDataAry[]
    sint16 phiIntrptAbs;     // absolute position of CURRENT interrupt
    sint16 phiDelIntrptAbs;  // latest/delayed absolute position of CURRENT interrupt
    sint16 phiIntrptAbsNxt;  // absolute position of NEXT interrupt
    sint16 numIncAbsNext; // position of next interrupt as absolute increment number
    uint8 ctCyl;             // cylinder counter returned by this function
    bool stCylFound;
    enum EpmSeq_stInt_t stCurrIntrpt;      // value of the EpmSeq_StateMn to identify CURRENT interrupt type
    enum EpmSeq_stInt_t stIntrpt;          // value of the EpmSeq_StateMn to identify NEXT interrupt type
    enum EpmSeq_numInt_t numIntrpt;	// CURRENT interrupt type

    ctCyl = 0;
    numIntrpt = S_INI;
    stIntrpt = ST_EPM;
    stCurrIntrpt = ST_EPM;
    idxIntrptData = 0;
    idxIntrptDataNxt = 0;
    phiIntrptAbsNxt = 0;

    /* determine all possible/allowed interrupts based on current system conditions
       by calculatation of EpmSeq_stIntrptGen */
    EpmSeq_stIntrptGen = EpmSeq_IntrptGen(Epm_stOpMode, EpmSeq_stInt, Epm_nEng, EpmCrS_stSigMode);

    // only possible if calculation of EpmSeq_IntrptDataAry[] was successful
    if (EpmSeq_CalcIntrptDataAry(EpmSeq_stIntrptGen))
    {
        // check all ranges to determine the interrupt to be be triggered
        stCylFound = FALSE;
        idxIntrptData = -1;
        while (!stCylFound && (idxIntrptData < EpmSeq_numActvIntrpt))
        {
            idxIntrptData += 1;

            /* check whether static interrupts can be generated immediately.
               in case phiDelIntrptAbs == phiIntrptAbs and phiCurr == phiIntrptAbs
               EpmSrv_InternClsd will return TRUE */
            phiIntrptAbs = EpmSeq_IntrptDataAry[idxIntrptData].phiIntrptAbs;
            phiDelIntrptAbs = EpmSeq_IntrptDataAry[idxIntrptData].phiDelIntrptAbs;
            stCylFound = EpmSrv_IntervClsd(phiIntrptAbs, phiCurrPos, phiDelIntrptAbs);

            idxIntrptDataNxt = idxIntrptData + 1;
            // prevent reading from wrong memory or array element -> wrap around
            if (idxIntrptDataNxt >= EpmSeq_numActvIntrpt)
            {
                idxIntrptDataNxt = 0;
            }

            if (stCylFound)
            {
                /* S_1_FIRST, S_1_FIRST_START, S_0_FIRST, S_0_FIRST_START, S_0_H_FIRST, S_0_H_FISRT_START
                   interrupts can be generated immediately */
                numIntrpt = EpmSeq_IntrptDataAry[idxIntrptData].numIntrpt;
                // mark this interrupt as first inetrrupt
                SrvB_SetBit(numIntrpt, EPMSEQ_NUMINT_BIT_FIRST);
                // stop first inetrrupt generation in the following interrupts
                EpmSeq_stGenFirstIntrpt = FALSE;

                stCurrIntrpt = EpmSeq_IntrptDataAry[idxIntrptData].stCurrIntrpt;
                ctCyl = EpmSeq_IntrptDataAry[idxIntrptData].ctCyl;

                stIntrpt = EpmSeq_IntrptDataAry[idxIntrptDataNxt].stCurrIntrpt;
                phiIntrptAbsNxt = EpmSeq_IntrptDataAry[idxIntrptDataNxt].phiIntrptAbs;
            }
            else
            {
                // S_0_FIRST or S_1_FIRST interrupts can NOT be generated immediately
                phiIntrptAbsNxt = EpmSeq_IntrptDataAry[idxIntrptDataNxt].phiIntrptAbs;
                stCylFound = EpmSrv_IntervROpen(phiIntrptAbs, phiCurrPos, phiIntrptAbsNxt);
                if (stCylFound)
                {
                    numIntrpt = S_EPM;
                    stCurrIntrpt = ST_EPM;
					ctCyl = EpmSeq_IntrptDataAry[idxIntrptDataNxt].ctCyl;
                    stIntrpt = EpmSeq_IntrptDataAry[idxIntrptDataNxt].stCurrIntrpt;
                }
            }
        }
    }

	// store the previous interrupt data
    EpmSeq_numIntPrev = EpmSeq_numInt;
	// calculate new interrupt data
    EpmSeq_numInt = numIntrpt;
    EpmSeq_stCurrInt = stCurrIntrpt;
    EpmSeq_stInt = stIntrpt;

    EpmSeq_idxIntrptData = idxIntrptData;
    EpmSeq_idxIntrptDataNxt = idxIntrptData + 1;
    // prevent reading from wrong memory or array element -> wrap around
    if (EpmSeq_idxIntrptDataNxt >= EpmSeq_numActvIntrpt)
    {
        EpmSeq_idxIntrptDataNxt = 0;
    }

    EpmSeq_phiNxtInt = phiIntrptAbsNxt;
    EpmSeq_phiNxtInt_msg = EpmSeq_phiNxtInt;

    // programm next interrupt position down to the interrupt-generator. The absolute angle must be
    // converted to an absolute increment-counter
    numIncAbsNext = EpmSeq_LimNumInc(EpmSrv_CnvAg2IncAbs(EpmSeq_phiNxtInt));
    EpmHInt_SetNxtInt(numIncAbsNext);

    return ctCyl;
}



/**
 ***************************************************************************************************
 * Set next S_0 or S_1 interrupt
 *
 * This function programms the next interrupt and sets the interrupt-type variable of the current
 * interrupt. The position of the next interrupt depends on the state machine and is calculated and
 * then programmed with the function EpmHInt_SetNxtInt().
 *
 ***************************************************************************************************
 */
void EpmSeq_SetNxtInt(void)
{
    sint16 numIncAbsNext; // position of next interrupt as absolute increment number
    sint16 phiIntrptAbs;
    uint8 stIntrptGenTmp;
    enum EpmSeq_numInt_t numIntrpt;

    // store the previous interrupt data
    EpmSeq_numIntPrev = EpmSeq_numInt;

    // update indexes for current calculation moment (current interrupt)
    EpmSeq_idxIntrptData = EpmSeq_idxIntrptDataNxt;
    EpmSeq_idxIntrptDataNxt += 1;
    // prevent reading from wrong memory or array element -> wrap around
    if (EpmSeq_idxIntrptDataNxt >= EpmSeq_numActvIntrpt)
    {
        EpmSeq_idxIntrptDataNxt = 0;
    }

    // calculate data for current interrupt
    EpmSeq_stCurrInt = EpmSeq_IntrptDataAry[EpmSeq_idxIntrptData].stCurrIntrpt;
    numIntrpt = EpmSeq_IntrptDataAry[EpmSeq_idxIntrptData].numIntrpt;
    if (EpmSeq_stGenFirstIntrpt)
    {
        // mark this interrupt as XXX_FIRST interrupt
        SrvB_SetBit(numIntrpt, EPMSEQ_NUMINT_BIT_FIRST);
        // stop first inetrrupt generation in the following interrupts
        EpmSeq_stGenFirstIntrpt = FALSE;

        // check whether this interrupt must be a XXX_FIRST_START interrupt
        if ((EpmSeq_stCurrInt == ST_S_0_START)
			|| (EpmSeq_stCurrInt == ST_S_1_START)
			|| (EpmSeq_stCurrInt == ST_S_0_H_START))
        {
            SrvB_SetBit(numIntrpt, EPMSEQ_NUMINT_BIT_START);
        }
    }


    // calculate following next interrupt data
    // changes to other interrupt positions are allowed only if current interrupt is S_0
    if (numIntrpt == S_0)
    {
        stIntrptGenTmp = EpmSeq_stIntrptGen;
        // check released interrupt types
        EpmSeq_stIntrptGen = EpmSeq_IntrptGen(Epm_stOpMode, EpmSeq_stInt, Epm_nEng, EpmCrS_stSigMode);
        // only if there is a change in EpmSeq_stIntrptGen recalculate EpmSeq_IntrptDataAry[]
        if (stIntrptGenTmp != EpmSeq_stIntrptGen)
        {
			// recalculate EpmSeq_IntrptDataAry[]
            EpmSeq_CalcIntrptDataAry(EpmSeq_stIntrptGen);
        }
    }


   /* calculate the increment number between interrupts.
      EpmSeq_phiIntrpt is position from previous interrupt
	  EpmSeq_phiNxtInt is the position of current interrupt. Both will be updated later/below */
    phiIntrptAbs = EpmSeq_phiNxtInt;
    if (((EpmSeq_numIntPrev == S_0) || (EpmSeq_numIntPrev == S_0_H))
        && ((numIntrpt == S_0) || (numIntrpt == S_0_H) || (numIntrpt == S_1)))
    {
        EpmSeq_numIncDiffInt[0] = EpmSrv_CnvAg2Inc(EpmSrv_ModuloAg(phiIntrptAbs - EpmSeq_phiIntrpt));
    }
    else if ((EpmSeq_numIntPrev == S_1) && (numIntrpt == S_0))
    {
        EpmSeq_numIncDiffInt[1] = EpmSrv_CnvAg2Inc(EpmSrv_ModuloAg(phiIntrptAbs - EpmSeq_phiIntrpt));
    }
    else
    {
        EpmSeq_numIncDiffInt[0] = 0;
        EpmSeq_numIncDiffInt[1] = 0;
    }

	/* store EpmSeq_phiIntrpt for calculation of EpmSeq_numIncDiffInt[] only in S_1 and S_0 interrupts */
	if ((numIntrpt == S_0) || (numIntrpt == S_1))
	{
		EpmSeq_phiIntrpt = phiIntrptAbs;
	}

    EpmSeq_numInt = numIntrpt;
    EpmSeq_stInt = EpmSeq_IntrptDataAry[EpmSeq_idxIntrptDataNxt].stCurrIntrpt;
    EpmSeq_phiNxtInt = EpmSeq_IntrptDataAry[EpmSeq_idxIntrptDataNxt].phiIntrptAbs;
    EpmSeq_phiNxtInt_msg = EpmSeq_phiNxtInt;

    // programm next interrupt position down to the interrupt-generator. The absolute angle must be
    // converted to an absolute increment-counter
    numIncAbsNext = EpmSeq_LimNumInc(EpmSrv_CnvAg2IncAbs(EpmSeq_phiNxtInt));
    EpmHInt_SetNxtInt(numIncAbsNext);
}


/**
 ***************************************************************************************************
 * Set next interrupt
 *
 * This function programms the next interrupt and sets the interrupt-type variable of the current
 * interrupt. The position of the interrupt depends on the current postion and the second parameter
 * of the function.
 *
 * \param           phiCurrPos  Current positon of the engine
 * \param           phiDiffInt  angle after which the next interrupt should be generated
 ***************************************************************************************************
 */
void EpmSeq_SetNxtIntRel(sint16 phiCurrPos, sint16 phiDiffInt)
{
    sint16 numIncNext;
    /* Current state of interrupt */
    EpmSeq_stCurrInt = EpmSeq_stInt;
    // state machine is set to ST_EPM
    EpmSeq_stInt = ST_EPM;
	// store the previous interrupt data
    EpmSeq_numIntPrev = EpmSeq_numInt;
    // set current Interrupttype EpmSeq_numInt
    EpmSeq_numInt = S_EPM;

    // calculate position of next interrupt and scale to angle range
    /* MISRA RULE 37 VIOLATION: overflow is avoided by sys-constant EPM_PHIMAXMSK */
    EpmSeq_phiNxtInt    = (phiCurrPos + phiDiffInt) & (sint16)EPM_PHIMAXMSK;
    EpmSeq_phiNxtInt_msg = EpmSeq_phiNxtInt;

    // programm next interrupt position down to the interruptgenerator. The absolute angle must be
    // converted to a relative increment-counter
    numIncNext = EpmSeq_LimNumInc(EpmSrv_CnvAg2IncAbs(EpmSeq_phiNxtInt));

    EpmHInt_SetNxtInt(numIncNext);

}

/**
 ***************************************************************************************************
 * Set the state machine back to the Ini-State
 *
 * This function sets the state machine in the state ST_EPM.
 *
 ***************************************************************************************************
 */
void EpmSeq_SetIniSync(void)
{
	/* set state of interrupts */
    EpmSeq_stCurrInt = ST_EPM;
    EpmSeq_stInt = ST_EPM;

	// store the previous interrupt
    EpmSeq_numIntPrev = EpmSeq_numInt;
    // set current interrupt
    EpmSeq_numInt = S_INI;
}

#if (CRS_BACKUP_SY > 0)
/**
 ***************************************************************************************************
 * Set the current interrupt-type to S_EPM
 *
 * This function sets the current interrupt-type to S_EPM. The state-machine stays in the state.
 * This is for example necessary at backup crankshaft then a camshaft-IR caused the EPM-internal-
 * task and the ESC should not activate another task
 ***************************************************************************************************
 */
void EpmSeq_NoSyncInt(void)
{
    if (EpmSeq_numInt != S_EPM)
    {
        // store interrupt-type only if the current type is not S_EPM (second CaS-Edge after sync-IR
        // without another sync-IR
        EpmSeq_numIntTempCaS = EpmSeq_numInt;
        // set the current-interrupt-type as EPM-internal-interrupt
        EpmSeq_numInt = S_EPM;
    }
}

/**
 ***************************************************************************************************
 * change a sync-IR-position
 *
 * This function changes the position of a programmed syncro-IR. This is for example necessary at
 * backup crankshaft then the offset of the angle-base was changed after a camshaft-edge.
 ***************************************************************************************************
 */
void EpmSeq_ChgCurrInt(void)
{
    sint16 numIncNext;
    // programm next interrupt position down to the interruptgenerator. The absolute angle must be
    // converted to a relative increment-counter
    numIncNext = EpmSeq_LimNumInc(EpmSrv_CnvAg2IncAbs(EpmSeq_phiNxtInt));

    EpmHInt_SetNxtInt(numIncNext);
    EpmSeq_phiNxtInt_msg = EpmSeq_phiNxtInt;
}

/**
 ***************************************************************************************************
 * program a timeout interrupt
 *
 * This function programs a timeout interrupt. The possition is the current-position + phiDiffInt.
 * The interrupt-type is set to S_EPM, but the statemachine keeps the current state. This is
 * necessary if a normal syncro-interrupt is programmed before the timeout-interrupt occurs.
 * \param           phiCurrPos  Current positon of the engine
 * \param           phiDiffInt  angle after which the timeout-IR should be generated
 ***************************************************************************************************
 */
void EpmSeq_SetTimeoutInt(sint16 phiCurrPos, sint16 phiDiffInt)
{
    sint16 numIncNext;
    // save temporary position of next syncro-interrupt
    EpmSeq_phiNxtIntTemp = EpmSeq_phiNxtInt;
    // save temporary interrupt type of last syncro-IR
    EpmSeq_numIntTemp = EpmSeq_numInt;

    // set current Interrupttype EpmSeq_numInt
    EpmSeq_numInt = S_EPM;

    // calculate position of next interrupt and scale to angle range
    /* MISRA RULE 37 VIOLATION: overflow is avoided by sys-constant EPM_PHIMAXMSK */
    EpmSeq_phiNxtInt    = (phiCurrPos + phiDiffInt) & (sint16)EPM_PHIMAXMSK;
    EpmSeq_phiNxtInt_msg = EpmSeq_phiNxtInt;

    // programm next interrupt position down to the interruptgenerator. The absolute angle must be
    // converted to a relative increment-counter
    numIncNext = EpmSeq_LimNumInc(EpmSrv_CnvAg2IncAbs(EpmSeq_phiNxtInt));
    EpmHInt_SetNxtInt(numIncNext);
}

/**
 ***************************************************************************************************
 * restore a syncro-IR after a timeout-interrupt was programmed
 *
 * This function restores a earlier programmed syncro-IR that was overwritten from a programmed
 * timeout-interrupt
 ***************************************************************************************************
 */
void EpmSeq_RestoreSyncInt(void)
{
    sint16 numIncNext;
    // restore old Syncro-interrupt-position
    EpmSeq_phiNxtInt = EpmSeq_phiNxtIntTemp;
    EpmSeq_phiNxtInt_msg = EpmSeq_phiNxtInt;
    // restore last interrupt-type
    EpmSeq_numInt = EpmSeq_numIntTemp;
    // programm next interrupt position down to the interruptgenerator. The absolute angle must be
    // converted to a relative increment-counter
    numIncNext = EpmSeq_LimNumInc(EpmSrv_CnvAg2IncAbs(EpmSeq_phiNxtInt));
    EpmHInt_SetNxtInt(numIncNext);
}

/**
 ***************************************************************************************************
 * Restore Interrupt-type
 *
 * This function restores the interrupt-type if a camshaft-edge occured and the interrupt-type was
 * set to S_EPM in function EpmSeq_NoSyncInt
 ***************************************************************************************************
 */
void EpmSeq_RestoreNumInt(void)
{
    if (EpmSeq_numInt == S_EPM)
    {
        EpmSeq_numInt = EpmSeq_numIntTempCaS;
    }
}
#endif

#if (EPM_TIMING_SY != 0)
/**
 ***************************************************************************************************
 * Set the interrupt typ to S_1
 *
 * This function is only necessary for HighEnd application to change the interrupt type during
 * one schedule sequence in the hardware interrupt. The HighEnd system has only a S_0 interrupt.
 *
 ***************************************************************************************************
 */
void EpmSeq_SwtIntTyp(void)
{
    // set current Interrupttype EpmSeq_numInt to S_1
    EpmSeq_numInt = S_1;
}
#endif


/**
 ***************************************************************************************************
 * Set the state machine back to the Ini-State
 *
 * This function sets the state machine in the state ST_EPM.
 *
 ***************************************************************************************************
 */
void EpmSeq_ResyncUpperLvl(void)
{
    // set Resync Upper Level
    SrvB_SetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS);
    EpmSeq_stGenFirstIntrpt = TRUE; // Force first interrupt generation
}

/**
 ***************************************************************************************************
 * Clear flag EPMSEQ_RESYNCUPPERLVL_POS in EpmSeq_numIntTyp
 *
 ***************************************************************************************************
 */
void EpmSeq_ClrResyncUpperLvl(void)
{
    // clear Resync Upper Level
    SrvB_ClrBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS);
}




/**
 ***************************************************************************************************
 * function limits amount increments to value for 720 degrees
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE sint16 EpmSeq_LimNumInc(sint16 numInc)
{
    if (numInc >= (sint16)(EPMHCRS_NUMINC * EPM_NUMCRSREVWCY) )
    {
        numInc -= (sint16)(EPMHCRS_NUMINC * EPM_NUMCRSREVWCY);
    }

    return (numInc);
}

/**
 ***************************************************************************************************
 *  EpmSeq_ReqIntrptActn() - External interrupt action request
 *
 *  This function is called from modules outside Epm and requests or cancels specified interrupts.
 *  Function comes to action in case bit 4 on EpmSeq_swtInt_C.4 is set.
 *  \param: stIntrptActn - external request to generate or cancel start interrupts 
 ***************************************************************************************************
*/
void EpmSeq_ReqIntrptActn(uint32 stIntrptActn)
{
    switch (stIntrptActn)
    {
        case EPMSEQ_GEN_STRT_INTRPT:
        {
            // start interrups are requested
            SrvB_SetBit(EpmSeq_stReqIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS);
            break;
        }
        case EPMSEQ_CNCL_STRT_INTRPT:
        {
            // start interrupts are cancelled
            SrvB_ClrBit(EpmSeq_stReqIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS);
            break;
        }
        default:
        {
            /* should never been reached -> call error tracer */
            /* wrong parameter "Interrupt request"            */
            EpmErr_TraceErrRprt(EPMSEQ_STATEMN_ID,
                                EPMERR_RPRT_E,
                                EPMSEQ_REQINTRPT_WRONG_PARAM,
                                NULL);
            break;
        }
    }
}


/**
 ***************************************************************************************************
 *  EpmSeq_RglStrtInt() - Selection between start and regular interrupts
 *
 *  This function enables start or regular interrupts based on current system conditions.
 *
 *  \param: stInt - EpmSeq_stInt
 *  \param: nEng - Epmn_Eng
 *  \param: stCrSSigMode - EpmCrS_stSigMode
 ***************************************************************************************************
*/
static uint8 EpmSeq_RglStrtInt(uint8 stInt, sint16 nEng, uint8 stCrSSigMode)
{
    uint8 stIntrptGen; // possible/allowed interrupts based on current system conditions

    stIntrptGen = 0;
    // if external interrupt request is enabled by calibration
    if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_EXT_INTRPT_REQ_ACTV_POS))
    {
        SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_RGL_INTRPT_POS);
    }
    else
    {
        // check conditions for start-interrupts and Epm-interrupts depending on engine speed
        if (((stInt == ST_S_0_START) || (stInt == ST_S_1_START) || (stInt == ST_EPM))
            && (nEng < EpmSeq_nMaxStrtInt_C))
        {
            // check if start-interrupts should only be generated until a crank-shaft gap was found
            if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_STRTUNTILGAP_POS))
            {
                if (stCrSSigMode == GAPFOUND)
                {
                    SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_RGL_INTRPT_POS);
                }
                else
                {
                    SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS);
                }
            }
            else
            {
                SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS);
            }
        }
        else
        {
            SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_RGL_INTRPT_POS);
        }
    }
    return stIntrptGen;
}


/**
 ***************************************************************************************************
 *  EpmSeq_IntrptGen() - Determination of all possible/allowed interrupts
 *
 *  This function determines all possible/allowed interrupts based on current system conditions.
 *  The activation state of each interrupt is located bitwise on EpmSeq_stIntrptGen.
 *
 *  \param: stOpMode - Epm_stOpMode
 *  \param: stInt - EpmSeq_stInt
 *  \param: nEng - Epmn_Eng
 *  \param: stCrSSigMode - EpmCrS_stSigMode
 *  \return: stIntrptGen - possible/allowed interrupts based on current system conditions
 ***************************************************************************************************
*/
static uint8 EpmSeq_IntrptGen(uint8 stOpMode, uint8 stInt, sint16 nEng, uint8 stCrSSigMode)
{
    uint8 stIntrptGen; // possible/allowed interrupts based on current system conditions

    stIntrptGen = 0;
    if (stOpMode == EPM_MODE_BACKUP_CRS)
    {
        // in case backup mode for defective crank-shaft signal is active enable BCr interrupts
        SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_BCR_INTRPT_POS);
    }
    else
    {
        /* if external interrupt request is enabled by calibration
           and start interrupts are already requested externally */
        if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_EXT_INTRPT_REQ_ACTV_POS)
            && SrvB_GetBit(EpmSeq_stReqIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS))
        {
            // enable start interrupts
            SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_STRT_INTRPT_POS);
        }
        else
        {
            if (SrvB_GetBit(EpmSeq_swtInt_C, EPMSEQ_DELAYIR_POS))
            {
                // delayed interrupts are enabled by calibration also regular interrupts are enabled
                SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_RGL_INTRPT_POS);
                if (nEng < EpmSeq_nMaxStrtInt_C)
                {
                    SrvB_SetBit(stIntrptGen, EPMSEQ_GEN_DLYD_INTRPT_POS);
                }
            }
            else
            {
                stIntrptGen = EpmSeq_RglStrtInt(stInt, nEng, stCrSSigMode);
            }
        }
    }
    return stIntrptGen;
}



#if (EPM_NRAGEVE_SC != 0)
/**
 ***************************************************************************************************
 * Disable the anglular event interrupt in the IniSyn Task
 *
 * This is done by disabling the SRE bit of the Interrupt Service Node
 *
 ***************************************************************************************************
*/
void EpmSeq_AngleEvent_SyncIni (void)
{
    EpmHInt_AngleEvent_Disabl();
}
/**
 ***************************************************************************************************
 * Initialisation for angular task generation.
 *
 * In this function absolute angular position of all the tasks for all the cylinders are calculated
 * and stored.
 ***************************************************************************************************
*/
void EpmSeq_AngleEvent_IniEnd (void)
{
    uint8 cntTdc;
    sint8 cntTsk;
    uint8 idx;

    idx = 0;
    /* Calculate the absolute angle position of all the tasks. cntTdc counts the number of TDC. */
    /* cntTsk counts the number of tasks for each cylinder. Absolute position of the task is */
    /* calculated by subtracting the angle position of the tasks in calibration array */
    /* EpmSeq_phiAgEvt_CA[] from the absolute position of cylinder TDC. */

    for (cntTdc = 0;cntTdc < Epm_numCyl ; cntTdc++ )
    {
        for (cntTsk =(EPM_NRAGEVE_SC - 1) ; cntTsk >= 0 ; cntTsk -- )
        {
            EpmSeq_phiAgEvtAbs[idx] = (Epm_phiCyl[cntTdc] -  EpmSeq_phiAgEvt_CA[cntTsk]) & (sint16) EPM_PHIMAXMSK;
            idx ++ ;
        }
    }
    /* Sort the array in Ascending order from 0 - 720 */
    SrvB_SortAscS16( EpmSeq_phiAgEvtAbs,(uint8) (Epm_numCyl * EPM_NRAGEVE_SC));
}
/**
 ***************************************************************************************************
 * Angle event genertion starts after synchronisation.Hence this function is called in the
 * SyncFirst Task.
 *
 * This function is called only for scheduling the angular task after synchronisation.This function
 * gets the current absolute angle and compares with the absolute angular positions of the tasks
 * stored in the array EpmSeq_phiAgEvtAbs. It updates the index EpmSeq_AgEvtIdx which points to the
 * values in the array EpmSeq_phiAgEvtAbs accordingly and schedules the next event.
 ***************************************************************************************************
 */
void EpmSeq_AngleEvent_SyncFirst (void)
{
    sint16 phiAbs;
    uint8 idx;
    bool IdxFound = FALSE;
    sint32 GtTicks;
    sint32 phiLimit;

    phiAbs = EpmHCrS_GetCurrPos(); /* Get the current absolute angle */

    /* Compare the absolute angular positions of angular tasks with the present angular position */
    /* and set the index to point at the task which should be scheduled next */

    for (idx=0;idx < (EPM_NRAGEVE_SC * Epm_numCyl) ;idx++)
    {
        if ((EpmSeq_phiAgEvtAbs[idx] >= phiAbs) && (IdxFound == FALSE))
        {
            EpmSeq_AgEvtIdx = idx;
            IdxFound = TRUE;
        }
    }
    /* If present angle comes in between the last task position and the first task position, then*/
    /* the comparison does not succeed. So set the index to first element,because that is the next*/
    /* task. For example, if the last task is at 700 degree and first task is at 25 degree, now if the present*/
    /* angle is 710 degree, then the comparison doesn't succeed.We have to set the index to 0 */
    if (IdxFound != TRUE)
    {
        EpmSeq_AgEvtIdx = 0 ;
    }

    /* The function EpmHCrS_CnvAgCor converts absolute angular position stored in  */
    /* EpmSeq_phiAgEvtAbs to the hardware angle base (e.g. GT1 counter).The function also  */
    /* checks if the angle is in the past or in the future. phiLimit is the length of the future.*/
    /* It is taken as 2 segment length */
    phiLimit = 2 * EpmCrS_phiSeg ;
    GtTicks = EpmHCrS_CnvAgCor ((sint16)EpmSeq_phiAgEvtAbs [EpmSeq_AgEvtIdx], phiLimit);
    /* Configure GTC for the next event. Make a function call to Epm_HInt which configures the */
    /* GTC for next event. */
    EpmHInt_AngleEvent_GtcUpdate (GtTicks);
    /* Increment the index so that it points to the angular position of the next task.If it */
    /* overflows roll it back to zero */
    EpmSeq_AgEvtIdx ++ ;
    if (EpmSeq_AgEvtIdx == (EPM_NRAGEVE_SC * NUMCYLACT_SY))
    {
        EpmSeq_AgEvtIdx = 0;
    }



}
/**
 ***************************************************************************************************
 * Process for angle event generation
 *
 * This function is run in the hardware interrupt. It schedules the next angular event and updates
 * the index. It also updates an ESC variable, which is read by ESC module and activates the OS_Task
 *
 ***************************************************************************************************
 */
void EpmSeq_AngleEvent_Proc (void)
{
    sint32 GtTicks;
    sint32 phiLimit;
    static uint8 idx = 0;
    /* The function EpmHCrS_CnvAgCor converts absolute angular position stored in  */
    /* EpmSeq_phiAgEvtAbs to the hardware angle base (e.g. GT1 counter).The function also  */
    /* checks if the angle is in the past or in the future. phiLimit is the length of the future.*/
    /* It is taken as 2 segment length */
    phiLimit = 2 * EpmCrS_phiSeg ;
    GtTicks = EpmHCrS_CnvAgCor ((sint16)EpmSeq_phiAgEvtAbs [EpmSeq_AgEvtIdx], phiLimit);
    /* Configure GTC for the next event. Make a function call to Epm_HInt which configures the */
    /* GTC for next event. */
    EpmHInt_AngleEvent_GtcUpdate (GtTicks);
    /* Measure the absolute angle at this point and store it in a measurement point array. */
    /* This is for testing. Hence all angles between two Synchro are stored. */
    EpmSeq_phiAgEvtCurr_mp[idx] = EpmHCrS_GetCurrPos();
    idx++ ;
    if(idx == EPM_NRAGEVE_SC)
    {
        idx = 0;
    }
    /* Increment the index so that it points to the angular position of the next task. If it */
    /* overflows roll it back to zero */
    EpmSeq_AgEvtIdx ++ ;
    if (EpmSeq_AgEvtIdx == (EPM_NRAGEVE_SC * NUMCYLACT_SY))
    {
        EpmSeq_AgEvtIdx = 0;
    }
    /* Update the variable with type of Task so that ESC can activate the required task */
    EpmSeq_numAgEvtInt = S_ANGULAR ;


}
#endif
