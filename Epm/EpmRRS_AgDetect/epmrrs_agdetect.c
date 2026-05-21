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
 * EpmRRS_AgDetect
 * (*E*ngine *P*osition *M*anagement: *R*everse *R*otation detection and *S*top angle detection)
 *
 * function is running under following conditions:
 * - engine start abort (slow engine speed, big negative engine speed difference)
 * - engine stop/run out (switch off)
 * - engine stalling (slow engine speed, big negative engine speed difference)
 *
 * reads from hardwarebuffer:
 * - tooth periods for EPMRRS_NUMPER teeth
 * - tooth counter for last read tooth
 * - hardwarebuffer index for last read hardwarebuffer-index
 *
 * if a DG-I is installed, the function reads from hardwarebuffer:
 * - direction for EPMRRS_NUMPER teeth
 * - tooth counter for last read tooth
 * - hardwarebuffer index for last read hardwarebuffer-index
 *
 * calculates:
 * - most recent tooth, teeth ratios between 3teeth -> long tooth period
 * - crankshaft angle belonging to long tooth
 * - tries to detect if the engine is changing its direction
 *
 * results:
 * - emergency stop the engine (injection and ignition) if detected possible reverse rotation
 *   if available ((EPMRRS_SY == 2):
 *   - engine stop angle
 *   - validity -> last known engine position at standstill for faster restart
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * General includes
 ***************************************************************************************************
 */
#include "common.h"

/*
 ***************************************************************************************************
 * Atomic interface includes
 ***************************************************************************************************
 */

#include "epmrrs_agdetect_inf.h"
#include "epmrrs_prot.h"

/*
 ***************************************************************************************************
 * check all defines and (system-)constants for validity and implementation,
 * use defines from epmrrs_prot.h for local feature (system)constants
 ***************************************************************************************************
 */

#ifndef CASTYP_SY
    #error >>>> 'CASTYP_SY' not defined!
#endif

#ifndef EPMRRS_SY
    // from epmrrs_agdetect_pavast.xml: medc_varconst_ds_gs_pavast.xml
    #error >>>> 'EPMRRS_SY' not defined!
#elif (EPMRRS_SY > 2)
    #error >>>> 'EPMRRS_SY' greater than 2 not supported
#elif (EPMRRS_SY < 0)
    #error >>>> 'EPMRRS_SY' less than 0 not supported
#endif

#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#elif (CRSSENSTYP_SY < 0)
    #error >>>> 'CRSSENSTYP_SY' less than 0 not supported
#elif (CRSSENSTYP_SY > 1)
    #error >>>> 'CRSSENSTYP_SY' greater than 1 not supported
#endif

#ifndef EPM_KEEPDGISYNC_SC
    #error >>>> 'EPM_KEEPDGISYNC_SC' not defined!
#endif

#ifndef CMBTYP_SY
    // from epmrrs_agdetect_pavast.xml: medc_varconst_ds_gs_pavast.xml -> epmrrs*_dat.h
    #error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef CMBTYP_GS
    // from epmrrs_agdetect_pavast.xml: medc_varconst_ds_gs_pavast.xml -> epmrrs*_dat.h
    #error >>>> 'CMBTYP_GS' not defined!
#endif

#ifndef STSP_SY
    // from epmrrs_agdetect_pavast.xml: medc_varconst_ds_gs_pavast.xml -> epmrrs*_dat.h
    #error >>>> 'STSP_SY' not defined!
#endif

#ifndef EPMRVSROTYMETH_SY
    // from epmrrs_agdetect_pavast.xml: medc_varconst_ds_gs_pavast.xml -> epmrrs*_dat.h
    #error >>>> 'EPMRVSROTYMETH_SY' not defined!
#elif (EPMRVSROTYMETH_SY == 1) && (CRSSENSTYP_SY != 1)
    #error >>>> Combination 'EPMRVSROTYMETH_SY'==1 and 'CRSSENSTYP_SY'!=1 not supported
#endif

#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#elif (EPM_MEASURE_SY < 0) || (EPM_MEASURE_SY > 2)
    #error >>>> 'EPM_MEASURE_SY' is outside of range 0 .. 2!
#endif

#ifndef EPMHCRS_NUMINC
    // from epmrrs_agdetect_pavast.xml: epm_conf.xml -> epm_auto_pavast.xml -> epmrrs*_dat.h
    #error >>>> 'EPMHCRS_NUMINC' not defined!
#endif

#ifndef EPMHCRS_NUMGAP
    // from epm_conf.xml -> epm_auto_conf.h -> epm_prot.h
    #error >>>> 'EPMHCRS_NUMGAP' not defined!
#endif

#ifndef EPMHCRS_NUMINCGAP
    // from epm_conf.xml -> epm_auto_conf.h -> epm_prot.h
    #error >>>> 'EPMHCRS_NUMINCGAP' not defined!
#endif

#ifndef EPM_NUMCRSREVWCY
    // from epmrrs_agdetect_pavast.xml: epm_ini_pavast.xml -> epmrrs*_dat.h
    #error >>>> 'EPM_NUMCRSREVWCY' not defined!
#endif

#ifndef EPM_PHIMAXMSK
    // from epmrrs_agdetect_pavast.xml
    #error >>>> 'EPM_PHIMAXMSK' not defined!
#endif

#ifndef EPMRRS_NUMPER
    // from epmrrs_agdetect_pavast.xml: epmrrs*_dat.h
    #error >>>> 'EPMRRS_NUMPER' not defined!
#endif

#ifndef EPMRRS_TITOOTHPERTOL
    // from epmrrs_agdetect_pavast.xml: epmrrs*_dat.h
    #error >>>> 'EPMRRS_TITOOTHPERTOL' not defined!
#endif

#ifndef EPMHCRS_SIGBUF_MAX
    // from epm_conf.xml -> epm_auto.h -> epm_prot.h
    #error >>>> 'EPMHCRS_SIGBUF_MAX' not defined!
#endif

#ifndef EPMHCRS_REVINC_POS
    // from epmhcrs_prot.h -> epm_prot.h
    #error >>>> 'EPMHCRS_REVINC_POS' not defined!
#endif

#ifndef EPMHCRS_SIGBUFGAP_POS
    // from epmhcrs_pub.h
    #error >>>> 'EPMHCRS_SIGBUFGAP_POS' not defined!
#endif

#ifndef  EPMHCRS_SIGBUFFWD_POS
    // from epmhcrs_pub.h
    #error >>>> 'EPMHCRS_SIGBUFFWD_POS' not defined!
#endif

#ifndef EPMHCRS_SIGBUFRVS_POS
    // from epmhcrs_pub.h
    #error >>>> 'EPMHCRS_SIGBUFRVS_POS' not defined!
#endif

#ifndef EPMRRS_IGNLOCKRELSIMDT_SC
    #error >>>> 'EPMRRS_IGNLOCKRELSIMDT_SC' not defined!
#endif

/*
 ***************************************************************************************************
 * Local defines for constants
 ***************************************************************************************************
 */
// absolute number of tooth increments + 1 (counts from 0..(NUMINCABS - 1): 0..119)
// NUMINCABS = 120 (60 * 2) = ctInc
#define NUMINCABS  (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY)
// absolute number of hardware buffer entries + 1 (counts from 0..(EPMHCRS_SIGBUF_MAX - 1): 0..61)
// HCRSSIGBUF = 62 = idxWr
#define HCRSSIGBUF (EPMHCRS_SIGBUF_MAX)
// absolute number of gaps per workingcycle
#define NUMGAP     (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY)

#define EPMRRS_MAXNEWTEETH  (EPMRRS_NUMPER-(EPMHCRS_NUMINCGAP+1))

// number of increments per gap
#define NUMINCPERNUMGAP      (EPMHCRS_NUMINC/EPMHCRS_NUMGAP)
// last increment before first gap
#define LASTTOOTHBEFFIRSTGAP (NUMINCPERNUMGAP - EPMHCRS_NUMINCGAP - 1)

#define INCGAPONE   (EPMHCRS_NUMINC - EPMHCRS_NUMINCGAP)
#define INCGAPTWO   (NUMINCABS - EPMHCRS_NUMINCGAP)
#define INCGAPTHREE ((EPMHCRS_NUMINC / 2) - EPMHCRS_NUMINCGAP)
#define INCGAPFOUR  (NUMINCABS - (EPMHCRS_NUMINC / 2) - EPMHCRS_NUMINCGAP)

// Number of crankshaft revolutions to debounce the phase offset to recoginze a reverse running
// engine with a simple camshaft
#define DEB_CRS_REV  3


// defines for Bitpositions in EpmRRS_stReason
#define RESET_REASON          0

// defines for Bitpositions in EpmRRS_stReason
#define CAS_PHASE_OFFSET      0
#define CAS_PATTERN_MATCHING  1
#define CRS_TOOTH_TIME        2
#define CRS_DGI               3

#define CRS_TOOTH_TIME_MSK   (1<<CRS_TOOTH_TIME)
#define CRS_DGI_MSK          (1<<CRS_DGI)
#define CRS_MSK              (CRS_TOOTH_TIME_MSK | CRS_DGI_MSK)

#if(EPMRRS_IGNLOCKRELSIMDT_SC == 1)
// defines for constants of physical values
#define TIME_ZERO             0
#define ENGSPD_ZERO           0
#define NUM_ZERO              0
#endif
/*
 ***************************************************************************************************
 * Local defines for tooth and angle conditions as bitpositions in variable stToothAgCond
 ***************************************************************************************************
 */
// common RRS
#define TI_COND_TENG          0     // T_{n} > T(EngDa_tEng)
#define TI_COND_LONG          1     // T_{n-1} < T_{n} > T_{n+1}
#define TI_COND_MEAN          2     // T_{n} > (T_{n-1} + T_{n+1}) / 2 + TOL


#define AG_COND_CONF          0     // angle confirm condition
#define AG_COND_UDEF          1     // angle undef condition
#define AG_COND_NONE          2     // no angle limit exceeded
#define AG_COND_INVALID       3     // angle is invalid after first change of direction

// Return value of FindMaxTooth
#define BUFFER_OK             0
#define NO_NEW_TOOTH          1
#define NO_TOOTH_TIMEOUT      2
#define NO_BUFFER             3
#define EXCEED_NUM_TOOTH      4


// number of teeth to calculate engine stop condition
#define NUMTEETHTIMOUT        4

// defines for stRotDir
#define AMBI                  0     // rotation direction forward
#define FORWARD               1     // rotation direction forward
#define BACKWARD              2     // rotation direction backward
#define STOPPED               3     // engine stopped

// timeout cycle values at engine stand still and in EPMRRS_STOP
#define NONEWTOOTH_TIMEOUT    25    // 250ms timeout (no new tooth) for RRS

#define THREE_TEETH     3

#define GAP_TOOTH_TOL_FIRST_RR  1           // tolerance for gap detection and increment correcion
                                            // for the first detected long tooth
#define GAP_TOOTH_TOL_ALE       2           // tolerance for gap detection and increment correcion
                                            // after reverse roatation was detected

#define EPMRRS_DISABLE  0
#define EPMRRS_ENABLE   1
#define EPMRRS_CONFIRM  2

#define SEARCH_GAP_MARK 0
#define SUM_UP_GAP_MARK 1

/*
 ***************************************************************************************************
 * Local type definitions for state variable
 ***************************************************************************************************
 */
#if (EPMRRS_SY > 0)
typedef struct // tiToothPerBuf_t
{
    uint32  tiToothPer[EPMRRS_NUMPER];      // tooth time array
    sint16  idxWr;                          // Index counter from EpmHCrS tooth time buffer
    uint16  ctInc;                          // Increment number of the most actual tooth time
                                            // in the tooth time buffer (tiToothPer[0])
    uint16  ctNewTeethOrig;                 // original number of new teeth since last call of
                                            // EpmRRS_GetToothPerBuffer
    uint8   ctNewTeeth;                     // corrected number of new teeth since last call of
                                            // EpmRRS_GetToothPerBuffer ctNewTeeth is also used as
                                            // counter for remaining teeth in the working loop in
                                            // EpmRRS_CheckMaxTooth
}tiToothPerBuf_t;
#endif // #endif (EPMRRS_SY > 0)


/*
 ***************************************************************************************************
 * Local function declarations
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START

#if (EPMRRS_SY > 0)

    #if ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1))

    static        uint16 EpmRRS_calc_ctInc(const sint32 ctInc, const sint32 delta, const uint8 stRotDir);
    LOCAL_INLINE  sint16 EpmRRS_calc_diffct(const sint16 idxWrctInc1,
                                            const sint16 idxWrctInc2,
                                            const sint16 overflow);

    LOCAL_INLINE  uint8  EpmRRS_ChangeRotDir      (uint8 stRotDir);
    static uint8 EpmRRS_GetToothPerBuffer (tiToothPerBuf_t* pToothPerBuf,
                                                  const bool bInit);
    LOCAL_INLINE  uint8 EpmRRS_CorrectGap        (tiToothPerBuf_t* pToothPerBuf);
    #if (EPMRRS_SY == 2)
    LOCAL_INLINE  bool  EpmRRS_PlausAngleALE(sint16 phiEng,
                                             sint16 phiEngFirstRR);
    LOCAL_INLINE  sint16 EpmRRS_calc_diffAg(const sint16 upperAg,
                                            const sint16 lowerAg);
    #endif
    LOCAL_INLINE  bool  EpmRRS_GetNextTooth      (tiToothPerBuf_t* pToothPerBuf,
                                                  uint32* teeth);
    static        bool  EpmRRS_CorrectIncNearGap (uint16* actInc,
                                                  uint8 rotDir,
                                                  uint8 range);

    #endif
#endif // #endif (EPMRRS_SY > 0)
#if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
    LOCAL_INLINE  uint8 predict_ToothTimeout (uint16 ctInc);
    LOCAL_INLINE  uint8 extrapol_toothtime (const sint32* tiToothPer);
#endif // #endif ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))

__PRAGMA_USE__CODE__epm__NormalSpeed__END


/*
 ***************************************************************************************************
 * Local variable definitions
 * Definitions for owned local variables
 * variables are used locally and do not have any further declaration/definition
 * this variables must not be used outside EpmRRS_AgDetect
 * \statusvariables       (EpmRRS_stAgDetect)
 ***************************************************************************************************
 */

 #if ((CRSSENSTYP_SY == 1)&&(EPMRRS_SY == 2)&&(EPMRRS_IGNLOCKRELSIMDT_SC == 1))

__PRAGMA_USE__epm__10ms__RAM__x16__START
static SrvB_SWTmrS16 EpmRRS_SWTmrS16Rst;
__PRAGMA_USE__epm__10ms__RAM__x16__END

#endif
/*
 ***************************************************************************************************
 * define variables in non-volatile ram
 * memlay is not able to write messages or variables, which were defined in pavast, that is why
 * EpmRRS_AgDetect needs to use global variables definitions here and extern declarations in prot.h
 * \nonvolatile variables (EpmRRS_stEngStopAg, EpmRRS_phiEngStopEnvRam)
 * \auxiliary variables   (ctIncRevMax, ctIncEngstop, idxWr10msOld)
 ***************************************************************************************************
 */
#if (EPMRRS_SY > 0)
MEMLAY_USE_ENVRAM(EpmRRS_stEngStopAg_t, EpmRRS_stEngStopAg);
MEMLAY_USE_ENVRAM(sint16, EpmRRS_phiEngStopEnvRam);   // engine stop angle
#endif // #endif EPMRRS_SY == ALE


/*
 ***************************************************************************************************
 * EpmRRS_AgDetect_Proc_IniEnd
 * description: initialize variables and messages used in EpmRRS_AgDetect
 *
 * \constants             (EPMRRS_SY)
 * \parameters            (EpmRRS_phiMax_C, EpmRRS_uDiffMax_C, EpmRRS_phiUndef_C, Epm_phiTdc1_C)
 * \functions and macros  (EpmSrv_CnvAg2Inc, SrvB_Sub16, SrvB_Mod)
 * \statusvariables       (EpmRRS_stAgDetect)
 * \imported messages     (Epm_phiDiffTDC)
 * \exported messages     (EpmRRS_bEngSwOff; EpmRRS_bEngStopAg, EpmRRS_phiEngStopEnvRam)
 * \used variables        (ctIncRevMax, ctIncEngStop)
 ***************************************************************************************************
 */

void EpmRRS_AgDetect_Proc_IniEnd (void)
{
    /***********************************************************************************************
    * hierarchy Initialize
    ***********************************************************************************************/
    EpmRRS_bEngSwOff     = FALSE;                      // clear engine emergency stop bit
    DSM_RepSignalQuality (DSQ_EpmReverseRun, DSM_QUAL_ALL_OK );
#if (EPM_RVSROTPRED_SC)
    DSM_RepSignalQuality (DSQ_RvsRotPred,    DSM_QUAL_ALL_OK );
#endif

#if (EPMRRS_SY > 0)

#if (EPMRRS_SY == 2)
    // initialzation for ALE and DGIALE
    if ((Eep_EnvRamInvld != 0) || (Eep_EnvRamHist != 0))
    {
        // invalid or old envram: initialise values otherwise use stored values
        // also used in Epm_OpMode!
        EpmRRS_stPlausAngle = EPMRRS_INVLD_STOP_POS;
        EpmRRS_stEngStopAg  = EPMRRS_INVLD_STOP_POS;
        EpmRRS_phiEngStopEnvRam = 0;                      // reset stop angle
    }


    // state of statemachine EPMRRS_DISABLE
    EpmRRS_stAgDetect = EPMRRS_DISABLE;

    if (EpmRRS_stEngStopAg == EPMRRS_VLD_STOP_POS)
    {
        EpmRRS_bEngStopAg = EPMRRS_AG_VLD;
    }
    else
    {
        EpmRRS_bEngStopAg = EPMRRS_AG_INVLD;        // validity bit
    }

    EpmRRS_stEngStopAg_mp = EpmRRS_stEngStopAg;
    EpmRRS_phiEngStop     = EpmRRS_phiEngStopEnvRam;
#endif // #endif (EPMRRS_SY == 2)

#if (EPM_MEASURE_SY > 0)
    EpmRRS_stReason_mp  = RESET_REASON;
#endif

#endif // #endif (EPMRRS_SY > 0)

#if ((CRSSENSTYP_SY == 1)&&(EPMRRS_SY == 2)&&(EPMRRS_IGNLOCKRELSIMDT_SC == 1))
    // Counter starts always with zero
    EpmRRS_ctRst  = NUM_ZERO;
#endif

} // end EpmRRS_AgDetect_Proc_IniEnd


/*
 ***************************************************************************************************
 * EpmRRS_AgDetect_10ms
 *
 * Computes crankshaft angle from tooth position and detects reverse rotation and stop angle.
 *
 * This function computes the crankshaft angle for tooth maxtime position.
 * The engine is switched off (injection [and ignition] fade out) in case of reverse rotation.
 * If available the engine stop angle and validity bit will be calculated.
 *
 * \parameters
 * \constants             (EPMRRS_NUMPER, EPMRRS_SY, NUMINCABS,
 *                         EPMHCRS_ERROR, EPMRRS_NUMPERTOL, TOOTHCRITCOND)
 * \statusvariables       (EpmRRS_stEnable)
 * \retmessages           (EpmRRS_bEngSwOff; if available: EpmRRS_bEngStopAg, EpmRRS_phiEngStopEnvRam)
 ***************************************************************************************************
 */

void EpmRRS_AgDetect_10ms_Proc (void)
{

#if(CASTYP_SY == 0)
    uint8 stCmplxPat;
    enum EpmHCaS_numCaS_t ctCaS;
#endif

#if (EPMRRS_SY == 2)
    if (EpmRRS_bAgDetectflgClr != FALSE)
    {
        // initialise/reset values
        EpmRRS_phiEngStopEnvRam = 0;                      // reset stop angle
        EpmRRS_stPlausAngle = EPMRRS_INVLD_STOP_POS;
        EpmRRS_stEngStopAg  = EPMRRS_INVLD_STOP_POS;      // validity state (new)
        EpmRRS_bEngStopAg   = EPMRRS_AG_INVLD;            // validity bit (old)

        EpmRRS_bAgDetectflgClr = FALSE;  /* -> new clear request could be detected */
    }
    else
#endif
    {
        uint8 stReason = 0;
    #if (CRSSENSTYP_SY == 1)
        uint8 loopCntr_u8   = 0;
        uint8 nrCurrCyl_u8  = 0;
        uint8 nrNxtCyl_u8   = 1;
        uint8 nrEngPosCyl_u8= 0;
    #endif

    #if (CASTYP_SY == 0)

        stCmplxPat = FALSE;
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            if(EpmCaS_numSegSerLst[ctCaS] > 1)
            {
                stCmplxPat = TRUE;
            }
        }

        /* simple single tooth camshaft signal is calibrated on all camshafts - check offset */
        if (stCmplxPat == FALSE)
        {
            if (EpmRRS_CheckAngleDiff ())
            {
                SrvB_SetBit(stReason, CAS_PHASE_OFFSET);
            }
        }
        /* complex camshaft signal is calibrated on at least one camshaft - check backwards pattern matching */
        else
        {
            if (EpmRRS_CheckCaSPattern ())
            {
                SrvB_SetBit(stReason, CAS_PATTERN_MATCHING);
            }
        }
    #endif

    #if (CASTYP_SY == 4)
        if (EpmRRS_CheckAngleDiff ())
        {
            SrvB_SetBit(stReason, CAS_PHASE_OFFSET);
        }
    #endif

    #if ((CASTYP_SY != 4) && (CASTYP_SY != 0))
        if (EpmRRS_CheckCaSPattern ())
        {
            SrvB_SetBit(stReason, CAS_PATTERN_MATCHING);
        }
    #endif

    #if (EPMRRS_SY > 0)
        if (EpmRRS_stEnable != FALSE)
        {
            if (EpmRRS_StopCondition())
            {
                EpmRRS_stEnable = FALSE;
            }
        }
        else
        {
            if (EpmRRS_StartCondition ())
            {
                EpmRRS_stEnable = TRUE;
            }
        }

        #if (CRSSENSTYP_SY == 1)
        #if (EPMRVSROTYMETH_SY == 1)
        if (EpmRRS_swtMethod_C == 1)
        {
        #endif
            if (EpmRRS_CheckDGI (EpmRRS_stEnable))
            {
                SrvB_SetBit(stReason, CRS_DGI);
            }
            if(EpmRRS_phiEngPos != MAXSINT16)
            {
                // calculate the engine position with respect to first TDC position
                EpmRRS_phiStopPos = ((EpmRRS_phiEngPos + (sint16)(PHI(720) - 1) - Epm_phiTdc1_C) & (sint16)(PHI(720) - 1));
                //  calculate the index corresponding to next TDC
                while (loopCntr_u8 < Epm_numCylInt)
                {
                    if (EpmSrv_IntervROpen(Epm_phiCyl[nrCurrCyl_u8],EpmRRS_phiEngPos,Epm_phiCyl[nrNxtCyl_u8]))
                    {
                        nrEngPosCyl_u8 = nrNxtCyl_u8;
                        break;
                    }
                    nrCurrCyl_u8 = nrNxtCyl_u8;
                    nrNxtCyl_u8 = EpmSrv_GetNxtCyl(nrCurrCyl_u8);
                    loopCntr_u8++;
                }
                // calculate the distance between current position and next TDC
                EpmRRS_phiStopPosCyl = ((Epm_phiCyl[nrEngPosCyl_u8] + (sint16)(PHI(720) - 1) - EpmRRS_phiEngPos) & (sint16)(PHI(720) - 1));
            }
            else
            {
                EpmRRS_phiStopPos    = MAXSINT16;
                EpmRRS_phiStopPosCyl = MAXSINT16;
            }
        #if (EPMRVSROTYMETH_SY == 1)
        }
        else
        {
            if (EpmRRS_CheckMaxTooth (EpmRRS_stEnable))
            {
                if (SrvB_GetBit(EpmRRS_EnaIgnInj_CW, 0))
                {
                   SrvB_SetBit(stReason, CRS_TOOTH_TIME);
                }
            }
        }
        #endif
        #else
        if (EpmRRS_CheckMaxTooth (EpmRRS_stEnable))
        {
            if (SrvB_GetBit(EpmRRS_EnaIgnInj_CW, 0))
            {
               SrvB_SetBit(stReason, CRS_TOOTH_TIME);
            }
        }
        #endif
    #endif

        if (EpmRRS_SetCondition (stReason, &EpmRRS_bEngSwOff))
        {
            // if any function has detected a reverse running engine
            // set signal quality, to lock other diagnosis
            DSM_RepSignalQuality (DSQ_EpmReverseRun, DSM_QUAL_INVALID );

            #if (CMBTYP_SY == CMBTYP_GS)
            igndd_fadeOutIgn(IGN_FDOUT_RDE);                 //in case of gasoline, switch off ignitions
            igndd_fadeOutImmediate();                        //switch off ignition immediately
            #endif // #endif (CMBTYP_SY == CMBTYP_GS)
        }

        if (EpmRRS_ResetCondition (stReason, &EpmRRS_bEngSwOff))
        {
            // switch on ignition and injection
            DSM_RepSignalQuality (DSQ_EpmReverseRun, DSM_QUAL_ALL_OK );

            #if (CMBTYP_SY == CMBTYP_GS)
            igndd_fadeInIgn(IGN_FDOUT_RDE);
            #endif // #endif (CMBTYP_SY == CMBTYP_GS)
        }

    #if (EPMRRS_SY == 2)
        // Adapter for old Interface
        if (EpmRRS_stEngStopAg == EPMRRS_VLD_STOP_POS)
        {
            EpmRRS_bEngStopAg = EPMRRS_AG_VLD;
        }
        else
        {
            EpmRRS_bEngStopAg = EPMRRS_AG_INVLD;
        }
    #endif

    #if (EPM_MEASURE_SY > 0)
        EpmRRS_stReason_mp      = stReason;
    #endif
    }
#if (EPMRRS_SY == 2)
    EpmRRS_stEngStopAg_mp = EpmRRS_stEngStopAg;
    EpmRRS_phiEngStop     = EpmRRS_phiEngStopEnvRam;
#endif

} // end EpmRRS_AgDetect_10ms_Proc


#if (EPM_RVSROTPRED_SC == 1)

/*
 ***************************************************************************************************
 * EpmRRS_RvsRotPred_2ms_Proc
 *
 * Prediction of possible reverse rotation and setting of DSQ_RvsRotPred
 *
 * The increment times are evaluated continuously and compared with angle position dependent
 * threshold, which represents the minimum engine speed at this position sufficient for attaining
 * next TDC.
 *
 ***************************************************************************************************
 */

void EpmRRS_AgDetect_2ms_Proc (void)
{
    sint32 tiIncPer     = EpmCrS_tiIncPer;                  // last measured toothtime
    bool   stInjIgnLock = FALSE;                            // status: do lockoperations
    if (!EpmRRS_stEngRunOnce)
    {
        // activation condition: CoEng_st at least one time at COENG_RUNNING
        EpmRRS_stEngRunOnce = (bool)(CoEng_st == COENG_RUNNING);
    }
    // execution condition: engine speed lower than threshold
    if ((tiIncPer > EpmRRS_nRvsRotPredActv_C) || (tiIncPer == 0))
    {
        uint32 tiIncRvsMin = 0;         // minimum increment period with reverse rotation predicted
        sint16 phiRelPos   = 0;         // position relative to TDC (+/-: before/after TDC)
        sint16 tEngRvsPred = 0;         // engine temperature for reverse rotation prediction
        if ((CoEng_st != COENG_RUNNING) && (EpmRRS_stEngRunOnce))
        {
            // deactivation after engine stopped
            #if ((EPMRRS_SY == 2) || ((EPMRRS_SY == 1) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1))))
            EpmRRS_stEngRunOnce = (!EpmRRS_stEngStop);
            #else
            EpmRRS_stEngRunOnce = (bool)(Epm_nEng10ms != 0);
            #endif
        }
        // activation condition: starter not activated
        if (
		#if (PTACTVN_SC==0)
        (Strt_stStaActv == 0)
	    #elif (PTACTVN_SC==1)
        (Strt_stStaActvTyp == 0)
        #endif
		&& EpmRRS_stEngRunOnce)
        {
            // check if engine posiiton system is synchronous
            if ((EpmHCrS_stSigMode == GAPFOUND) && (Epm_stSync == EPM_FULL_SYNC))
            {
                sint16 phiAbsPos;       // position in absolute angle system
                bool   stPosCrit;       // state: angle range, critical for reverse rotation
                // get actual value of angle clock
                phiAbsPos = EpmHCrS_GetCurrPos();
                // convert to signed relative value referred to actual TDC
                phiRelPos = ((EPMSRV_GETAGCYL(Epm_ctCyl)-phiAbsPos) & (sint16)EPM_PHIMAXMSK);
                if (phiRelPos > PHI(360))
                {
                    phiRelPos = (sint16)(phiRelPos - EPM_PHIMAX);
                }
                // check CrS angle for activation
                stPosCrit = (EpmSrv_IntervClsd(EpmRRS_phiRvsMin_C, phiRelPos, EpmRRS_phiRvsMax_C));
                // at active angle interval
                if (stPosCrit)
                {
                    // calculate increment time prediction threshold tiIncRvsMin
                    tEngRvsPred  = EngDa_tFld[EpmRRS_ctEngTempSel_C];
                    tiIncRvsMin  = (uint32)SrvX_IpoMapS16S16 (phiRelPos, tEngRvsPred,
                                                                         EpmRRS_nIncRvsMax_MAP);
                    tiIncRvsMin  = tiIncRvsMin << ENGN2TIINCPERLOW_SHFT;
                    // if instantaneous engine speed lower than threshold set lock state
                    stInjIgnLock = (bool)(tiIncPer > (sint32)tiIncRvsMin);
                }
            }
            else
            {
                // if EPM not synchronous set lock state
                stInjIgnLock = TRUE;
            }
            // perform lock operations once at transition to lock state == TRUE
            if (!EpmRRS_stInjIgnLockOld && stInjIgnLock)
            {
                // set signal quality, to lock injection
                DSM_RepSignalQuality (DSQ_RvsRotPred, DSM_QUAL_INVALID );
                #if (CMBTYP_SY == CMBTYP_GS)
                igndd_fadeOutIgn(IGN_FDOUT_RDE);                 //in case of gasoline, switch off ignitions
                igndd_fadeOutImmediate();                        //switch off ignition immediately
                #endif // #endif (CMBTYP_SY == CMBTYP_GS)
                // set old lock state
                EpmRRS_stInjIgnLockOld = TRUE;
            }
        }
        // update maesurement point information
        EpmRRS_tiIncRvsMin_mp = tiIncRvsMin;
        EpmRRS_phiRelPos_mp   = phiRelPos;
        EpmRRS_tEngRvsPred_mp = tEngRvsPred;
    }
    // perform unlock operations once at transition to lock state == FALSE
    if (EpmRRS_stInjIgnLockOld && !stInjIgnLock)
    {
        // switch on injection
        DSM_RepSignalQuality (DSQ_RvsRotPred, DSM_QUAL_ALL_OK );
        // switch on ignition
        #if (CMBTYP_SY == CMBTYP_GS)
        igndd_fadeInIgn(IGN_FDOUT_RDE);
        #endif // #endif (CMBTYP_SY == CMBTYP_GS)
        // set old lock state
        EpmRRS_stInjIgnLockOld = FALSE;
    }
}   // end EpmRRS_RvsRotPred_2ms_Proc

#endif

#if (CRSSENSTYP_SY == 1)
/*
 ***************************************************************************************************
 * EpmRRS_GetEngPosTooth
 *
 * Service in order to get crankshaft position based on teeth information.
 *
 * parameter:   None
 *
 * retval:      Tooth number referring to referent mark engine 0 degree
 *
 * Hint:
 * return value of EpmHCrS_ctIncEngPos with a 60-2 wheel: 0 ... 119.
 * Value unvalid: MAXUINT16 (0xFFFF)
 *
 ***************************************************************************************************
 */

uint16 EpmRRS_GetEngPosTooth(void)
{
    /* local variable */
    sint32 retval;

    retval = EpmHCrS_ctIncEngPos;

    /* do only if value of EpmHCrS_ctIncEngPos is valid; EpmHCrS_ctIncEngPos unequal to MAXUINT16 */
    if(retval!=MAXUINT16)
    {
        /* Tooth number referring to referent mark engine 0 degree */
        retval = SrvB_Mod(SrvB_Sub16(EpmHCrS_ctIncEngPos,
                                     SrvB_Div16(Epm_phiGap2Zero_C,EPMSRV_CNVINC2AG(1L))),
                                     NUMINCABS);

        /* prevent negative values */
        if(retval < 0)
        {
            retval = SrvB_Add32(retval,NUMINCABS);
        }

    }

    /* return value */
    return((uint16)retval);

} /* end EpmRRS_GetEngPosTooth */
#endif


#if (EPMRRS_SY == 2)
/*
 ***************************************************************************************************
 * EpmRRS_AgDetect_fcmclr process
 *
 * resets values in envram, if dsm is cleared
 * This function resets values in envram
 *
 ***************************************************************************************************
 */

void EpmRRS_AgDetect_fcmclr (void)
{
    EpmRRS_bAgDetectflgClr = TRUE; /* request of FCMCLR */

} // end EpmRRS_AgDetect_fcmclr
#endif // #endif (EPMRRS_SY == 2)

#if (EPMRRS_SY == 2)
/*
 ***************************************************************************************************
 * EpmRRS_AgDetect_RstbEngStopAg function call
 *
 * resets the validity bit if externally (Epm_OpMode) requested
 * This function resets the validity bit
 *
 ***************************************************************************************************
 */

void EpmRRS_AgDetect_RstbEngStopAg (void)
{
    // reset validity bit from external function call Epm_OpMode
    EpmRRS_bEngStopAg   = EPMRRS_AG_INVLD;            // validity bit (old)
    EpmRRS_stPlausAngle = EPMRRS_INVLD_STOP_POS;
    EpmRRS_stEngStopAg  = EPMRRS_INVLD_STOP_POS;
} // end EpmRRS_AgDetectRst_bEngStopAg
#endif // #endif (EPMRRS_SY == 2)



#if ((EPMRRS_SY > 0) && (CRSSENSTYP_SY == 1))
/*
 ***************************************************************************************************
 * EpmRRS_AgDetect_RdPosDGI (sint16 *phiEng) function call
 *
 * function call from Epm_OpMode, this is stop-start-mode
 * read last valid tooth and calculate engine angle for this tooth
 * this is without initialization
 *
 * \return messages           (*phiEng)
 ***************************************************************************************************
 */

bool EpmRRS_AgDetect_RdPosDGI (sint16 *phiEng)
{
    uint16 ctIncTmp      = MAXUINT16;
    sint16 phitmp        = MAXSINT16;
    bool   retval        = FALSE;

    // read tooth counter from hwe and calculate angle
    if (DSM_GetDscPermission(FId_EpmRRSRdCheck))
    {
        // copy tooth in local variable
        #if (ECU_GENR_SY == 6)
        ctIncTmp = EpmHCrS_ctIncEngPos;
        #else
        ctIncTmp = EpmHCrS_ctIncEngPosStrt;
        #endif

        if (ctIncTmp != MAXUINT16)
        {
            /* cast of (sint16)ctIncTmp possible, because it never gets negative values */
            /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
            phitmp  = (EpmSrv_CnvInc2Ag((sint16)ctIncTmp) - Epm_phiGap2Zero_C) & EPM_PHIMAXMSK;
            *phiEng = phitmp;
            retval  = TRUE;
        } // no else for invalid tooth counter as retval = FALSE initialized
    } // no else for failed fault check as retval = FALSE initialized

    // write measurement points
    EpmRRS_ctIncRdPos_mp = ctIncTmp;
    EpmRRS_phiRdPos_mp   = phitmp;

    return (retval);

} // end EpmRRS_AgDetect_RdPosDGI
#endif // #endif ((EPMRRS_SY > 0) && (CRSSENSTYP_SY == 1))


#if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1) && (ECU_GENR_SY != 6))
/*
 ***************************************************************************************************
 * EpmRRS_AgDetect_CalcPosDGI (sint16 *phiEng) function call
 *
 * function calculates the gap offset if the position detected by engine stop position detection
 * is before gap
 * start is over initialization
 *
 * \return messages           (*phiEng)
 ***************************************************************************************************
 */

bool EpmRRS_AgDetect_CalcPosDGI (sint16 *phiEng)
{
    sint16 phitmp;
    sint16 ctIncEngOfs  = 1; // in general refer to next increment after stored value
    sint16 ctIncEngStop;
    sint16 numIgnInc;
    sint16 ctIncTmp;
    // transform stop angle to increment relative to second tooth after gap
    ctIncEngStop = EpmSrv_CnvAg2Inc((sint16)((EpmRRS_phiEngStopEnvRam + Epm_phiGap2Zero_C)
                                              & EPM_PHIMAXMSK));
    // calculate number of ignored increments
    numIgnInc    = EpmSrv_CnvAg2Inc(EpmCrS_phiIgnInc);
    // transform to first gap
    ctIncTmp     = (sint16)(ctIncEngStop % NUMINCPERNUMGAP);
    if (((LASTTOOTHBEFFIRSTGAP - numIgnInc) <= ctIncTmp) && (ctIncTmp <= LASTTOOTHBEFFIRSTGAP))
    {
        // Add lost gap increments and set to next increment after stored value
        ctIncEngOfs = EPMHCRS_NUMINCGAP;
    }
    phitmp = (sint16)((EpmRRS_phiEngStopEnvRam + EpmSrv_CnvInc2Ag(ctIncEngOfs)) & EPM_PHIMAXMSK);
    // write measurement point
    EpmRRS_phiCalcPos_mp = phitmp;

    *phiEng = phitmp;
    return (TRUE);
} // end EpmRRS_AgDetect_CalcPosDGI
#endif // #endif ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1) && (ECU_GENR_SY != 6))

/*
 ***************************************************************************************************
 ***************************************************************************************************
 ***************************************************************************************************
 * local functions
 ***************************************************************************************************
 ***************************************************************************************************
 ***************************************************************************************************
 */


#if (EPMRRS_SY > 0)
/*
 ***************************************************************************************************
 * EpmRRS_StartCondition
 *
 * Calculates the start condition for RRS
 *
 * retval:  TRUE  - Start condition is met
 *          FALSE - Start condition is not met
 *
 ***************************************************************************************************
 */

bool EpmRRS_StartCondition (void)
{
    bool retval = FALSE;

#if (CRSSENSTYP_SY == 1)    // DGI

    #if (EPMRVSROTYMETH_SY == 1)
        if (EpmRRS_swtMethod_C == 1)
        {
    #endif
        if (Epm_nEng10ms < EpmRRS_nEngMax_C)
        {
            if (DSM_GetDscPermission(FId_EpmRRSDGIFaultCheck))
            {
                retval = TRUE;
            }
        }
    #if (EPMRVSROTYMETH_SY == 1)
        }
        else
        {
            if ((Epm_nEng10ms < EpmRRS_nEngMax_C)
                && (Epm_stSync == EPM_FULL_SYNC)
                && 
				#if (PTACTVN_SC==0)
				(Strt_stStaActv == 0)
			    #elif (PTACTVN_SC==1)
               (Strt_stStaActvTyp == 0)
                #endif
                && ((VehV_v < EpmRRS_vVehMax_C) || !(DSM_GetDscPermission(FId_EpmRRSVehVFaultChck)))
                && (DSM_GetDscPermission(FId_EpmRRSCrSFaultCheck)))
            {
                retval = TRUE;
            }
        }
    #endif
#else

    if ((Epm_nEng10ms < EpmRRS_nEngMax_C)
        && (Epm_stSync == EPM_FULL_SYNC)
        &&  
		#if (PTACTVN_SC==0)
		(Strt_stStaActv == 0)
		#elif (PTACTVN_SC==1)
        (Strt_stStaActvTyp == 0)
        #endif
        && ((VehV_v < EpmRRS_vVehMax_C) || !(DSM_GetDscPermission(FId_EpmRRSVehVFaultChck)))
        && (DSM_GetDscPermission(FId_EpmRRSCrSFaultCheck)))
    {
        retval = TRUE;
    }

#endif

    return (retval);
}
#endif // (EPMRRS_SY > 0)


#if (EPMRRS_SY > 0)
/*
 ***************************************************************************************************
 * EpmRRS_StopCondition
 *
 * Calculates the stop condition for RRS
 *
 * retval:  TRUE  - Stop condition is met
 *          FALSE - Stop condition is not met
 *
 ***************************************************************************************************
 */

bool EpmRRS_StopCondition (void)
{
    bool retval = FALSE;

#if (CRSSENSTYP_SY == 1)    // DGI
    #if (EPMRVSROTYMETH_SY == 1)
        if (EpmRRS_swtMethod_C == 1)
        {
    #endif

        /* MISRA RULE 33 VIOLATION: The call of the DSM function has no side-effects */
        if ((Epm_nEng10ms >= EpmRRS_nEngMax_C)
            || !(DSM_GetDscPermission(FId_EpmRRSDGIFaultCheck)))
        {
            retval = TRUE;
        }
    #if (EPMRVSROTYMETH_SY == 1)
        }
        else
        {
            if((( EpmRRS_stEngStop != FALSE )||( Epm_nEng10ms > EpmRRS_nEngMax_C ))
                || (!DSM_GetDscPermission(FId_EpmRRSCrSFaultCheck))
                || (
                   #if (PTACTVN_SC==0)
                   ( Strt_stStaActv > 0 )
	               #elif (PTACTVN_SC==1)
                   ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
                   #endif
				   && (SrvB_GetBit(EpmRRS_EnaIgnInj_CW, 1))))
            {
                retval = TRUE;
            }
        }
    #endif

#else
    /* MISRA RULE 33 VIOLATION: The call of the DSM function has no side-effects */
    if((( EpmRRS_stEngStop != FALSE )||( Epm_nEng10ms > EpmRRS_nEngMax_C ))
        || (!DSM_GetDscPermission(FId_EpmRRSCrSFaultCheck))
        || (
            #if (PTACTVN_SC==0)
            ( Strt_stStaActv > 0 )
	        #elif (PTACTVN_SC==1)
           ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
           #endif
		   && (SrvB_GetBit(EpmRRS_EnaIgnInj_CW, 1))))
    {
        retval = TRUE;
    }

#endif


    return (retval);
}
#endif // (EPMRRS_SY > 0)


/*
 ***************************************************************************************************
 * EpmRRS_SetCondition
 *
 * Calculates the set condition for ignition lock state
 *
 * retval:  TRUE  - Ignition has to be faded out
 *          FALSE - Nothing to do
 *
 ***************************************************************************************************
 */

bool EpmRRS_SetCondition (uint8 stReason, bool* bEngSwOff)
{
    bool stSetShOff;
	
	#if (CRS_BACKUP_SY > 0)
    // if crankshaft backup mode started
    if (EpmBCr_stTmrModeStarted)
    {
        // prevent switch off condition, if no reverse rotation information from camshaft
        stReason &= (~CRS_MSK);
    }
    #endif
	
    stSetShOff = (bool)((stReason > RESET_REASON) && !(*bEngSwOff));
    if (stSetShOff)
    {
         *bEngSwOff    = TRUE;
    }
    return (stSetShOff);
}


/*
 ***************************************************************************************************
 * EpmRRS_ResetCondition
 *
 * Calculates the reset condition for ignition lock state
 *
 * retval:  TRUE  - Ignition has to be faded in
 *          FALSE - Nothing to do
 *
 ***************************************************************************************************
 */

bool EpmRRS_ResetCondition (uint8 stReason, bool* bEngSwOff)
{
    bool    stRstActv;
    bool    stRstShOff  = FALSE;
    #if (CRSSENSTYP_SY == 0)
    bool    stUseRotDirInfo   = FALSE;
    #else
    #if (EPMRVSROTYMETH_SY == 1)
    bool    stUseRotDirInfo   = EpmRRS_swtMethod_C;
    #else
    bool    stUseRotDirInfo   = TRUE;
    #endif
    #endif

    #if ((CRSSENSTYP_SY == 1)&&(EPMRRS_SY == 2)&&(EPMRRS_IGNLOCKRELSIMDT_SC == 1))
    sint16  tiStab    = TIME_ZERO;
    bool    stEngRun, stEngStop;
    #endif

    stRstActv = (bool)((stReason == RESET_REASON) && (*bEngSwOff));

    // Solution without rotation direction information
    #if ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1))
    if (stRstActv && !stUseRotDirInfo)
    {
        stRstShOff =  (bool)(( Epm_nEng10ms  == 0 )
        #if (EPMRRS_SY > 0)
                         ||  ( EpmRRS_stEngStop != FALSE )
                         ||  (
                             #if (PTACTVN_SC==0)
                             ( Strt_stStaActv > 0 )
	                         #elif (PTACTVN_SC==1)
                             ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
                             #endif
						 && (SrvB_GetBit(EpmRRS_EnaIgnInj_CW, 1)))
        #endif
                         ||  (!DSM_GetDscPermission(FId_EpmRRSCrSFaultCheck)));
    }
    #endif
    // Solution with rotation direction information
    #if (CRSSENSTYP_SY == 1)

    if (stUseRotDirInfo)
    {
        // Solution with engine stop information
        #if (EPMRRS_SY == 2)
            #if(EPMRRS_IGNLOCKRELSIMDT_SC == 0)
            stRstShOff = (bool)(stRstActv && (EpmRRS_stEngStop || (EpmRRS_stRotDir == FORWARD)));
            #else

            /* Engine running in forward direction */
            stEngRun = (bool)((EpmRRS_stRotDir == FORWARD) && (Epm_nEng10ms >= EpmRRS_nMinStab_C));

            /* Engine Stopped or starter engaged */
            stEngStop = (bool)( EpmRRS_stEngStop ||
			            #if (PTACTVN_SC==0)
                        ( Strt_stStaActv > 0 )
	                    #elif (PTACTVN_SC==1)
                        ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
                        #endif
			            );

            /* Handle immediate ignition release counter */
            if (stEngStop)
            {
                /* Engine stopped - Reset immediate ignition release counter and stop timer */
                EpmRRS_ctRst  = NUM_ZERO;
                SrvB_StopSWTmrS16(&EpmRRS_SWTmrS16Rst);

                /* Release ignition if stRstActv is TRUE */
                stRstShOff = stRstActv;
            }
            else if (stEngRun)
            {
                /* engine is rotating forward */
                if (SrvB_TestSWTmrS16(&EpmRRS_SWTmrS16Rst))
                {
                    /* Check if immediate ignition release was performed at least once or
                       if Ignition shut off is active */
                    if ((EpmRRS_ctRst != 0) || (stRstActv == TRUE))
                    {
                        /* start timer to reset EpmRRS_ctRst or Ignition shut off */
                        SrvB_StartSWTmrS16(&EpmRRS_SWTmrS16Rst);
                    }
                }

                if (!SrvB_TestSWTmrS16(&EpmRRS_SWTmrS16Rst))
                {
                    tiStab = SrvB_DiffSWTmrS16(&EpmRRS_SWTmrS16Rst);
                    if (tiStab >= EpmRRS_tiMinStab_C)
                    {
                        /* engine is stable forward rotation for a minimum duration
                           - immediate ignition release counter can be reset */
                        EpmRRS_ctRst  = NUM_ZERO;
                        SrvB_StopSWTmrS16(&EpmRRS_SWTmrS16Rst);

                        /* Release ignition if stRstActv is TRUE */
                        stRstShOff = stRstActv;
                    }
                }
            }
            else
            {
                /* engine has not stopped and also its speed is not high */
                SrvB_StopSWTmrS16(&EpmRRS_SWTmrS16Rst);
                if ((stRstActv) && (EpmRRS_ctRst < EpmRRS_numRstMax_C))
                {
                    /* Reverse rotation is not detected and ignitions are locked */
                    /* An immediate ignition release can be performed */
                    EpmRRS_ctRst++;
                    stRstShOff = TRUE;
                }
            }
            EpmRRS_tiStab_mp = tiStab;
            #endif
        #else
        // Solution without engine stop information
        stRstShOff = (bool)(stRstActv && ((Epm_nEng10ms == 0 ) || (EpmCrS_stSigMode >= WAITGAP)));
        #endif
    }
    #endif
	
	#if (CRS_BACKUP_SY > 0)
    // if crankshaft backup mode started
    if (EpmBCr_stTmrModeStarted)
    {
        // reset switch off condition, if no reverse rotation information from camshaft
        stRstShOff = (stRstShOff || (((stReason & ~CRS_MSK) == RESET_REASON) && (*bEngSwOff)));
    }
    #endif

    if (stRstShOff)
    {
        *bEngSwOff = FALSE;
    }
    return (stRstShOff);
}


#if ((CASTYP_SY == 4) || (CASTYP_SY == 0))
/*
 ***************************************************************************************************
 * EpmRRS_CheckAngleDiff
 *
 * Reverse running detection simple camshaft
 * Detection of angle shift between gap and camshaft edge
 *
 * retval:  TRUE  - Reverse running engine detected
 *          FALSE - normal condition
 ***************************************************************************************************
 */

bool EpmRRS_CheckAngleDiff (void)
{
__PRAGMA_USE__epm__10ms__InitRAM__x16__START
    static uint16   ctCrSRev = 0;
__PRAGMA_USE__epm__10ms__InitRAM__x16__END

__PRAGMA_USE__epm__10ms__InitRAM__x8__START
    static bool     stRevCntRunning = FALSE;
__PRAGMA_USE__epm__10ms__InitRAM__x8__END

    bool    retval = FALSE;


    //** Reverse running detection simple camshaft
    //----------------------------------------------------------------------------------------------
    // In case of a backwards rotationous engine, the camshaft is shift to early.
    // This method to recognize a backwards running engine is only possible for camshafts
    // with one cam (simple camshaft).
    // if the synchronisation is in verification and the debouncing has not started until now
    if( (Epm_stOpMode == EPM_MODE_VERIFY) && (!stRevCntRunning) )
    {
        EpmCrS_StrtRevCnt(&ctCrSRev);                         //start crankshaft revolution counter
        stRevCntRunning = TRUE;                                 //debouncing is running now
    }

    // if debouncing is running
    if( stRevCntRunning )
    {
        // if synchronisation is still under verification and the angle difference between camshaft
        // and crankshaft during synchronisation is greater than the threshold
        if( (Epm_stOpMode == EPM_MODE_VERIFY) && (EpmSyn_phiDiff > EpmRRS_phiSynDiffMax_C) )
        {
            // the if condition above must non interrupted present for 3 crankshaft revolutions
            if( EpmCrS_DiffRevCnt(&ctCrSRev, DEB_CRS_REV) )
            {
                //reason how a reverse running engine was detected
                EpmCrS_StopRevCnt(&ctCrSRev);                   //stop debounce counter
                stRevCntRunning = TRUE;                         //reset debounce state
                retval = TRUE;                                  // reverse rotation for 3 crs revolutions
            }
        }
        else
        {
            // the synchronisation was interrupted reset the debouncing
            EpmCrS_StopRevCnt(&ctCrSRev);
            stRevCntRunning = FALSE;
        }
    }

    return (retval);
}
#endif // (CASTYP_SY == 4) || (CASTYP_SY == 0)


#if (CASTYP_SY != 4)
/*
 ***************************************************************************************************
 * EpmRRS_CheckCaSPattern
 *
 * Reverse running detection pattern matching
 * Detection of reverse camshaft pattern
 *
 * retval:  TRUE  - Reverse running engine detected
 *          FALSE - normal condition
 ***************************************************************************************************
 */

bool EpmRRS_CheckCaSPattern (void)
{
    enum EpmHCaS_numCaS_t ctCaS;

    bool   retval = FALSE;

    //** Reverse running detection pattern matching
    //----------------------------------------------------------------------------------------------
    // Check each camshaft. If there was at least on one one camshaft a back rotation, set
    // reverse rotation BIT
    if 
	#if (PTACTVN_SC==0)
    (Strt_stStaActv == 0)
	#elif (PTACTVN_SC==1)
    (Strt_stStaActvTyp == 0)
    #endif
    {
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            if( EpmSyn_stRR[ctCaS] == EPMSYN_BACKWARDS)
            {
                retval = TRUE;
            }
        }
    }

    return (retval);
}
#endif // (CASTYP_SY != 4)




#if ((EPMRRS_SY > 0) && (CRSSENSTYP_SY == 1))
/*
 ***************************************************************************************************
 * EpmRRS_CheckDGI
 *
 * Reverse running detection for DGI sensor
 * reverse running engine detection is active at any engine speed
 *
 * parameter:   bRRS_StartCond
 *                      TRUE - Conditions for engine stop position calculation is met
 *
 * retval:  TRUE  - Reverse running engine detected
 *          FALSE - normal condition
 ***************************************************************************************************
 */

bool EpmRRS_CheckDGI (const bool bRRS_StartCond)
{
    #if (EPMRRS_SY == 2)
__PRAGMA_USE__epm__10ms__InitRAM__x16__START
    static uint16 ctIncEngStopOld     = MAXUINT16;
    static uint16 ctIncEngStop        = MAXUINT16;
__PRAGMA_USE__epm__10ms__InitRAM__x16__END

__PRAGMA_USE__epm__10ms__InitRAM__x8__START
    static uint8  ctNoNewTooth        = 0;        // counter for no new tooth
    static uint8  tToothTimeout       = NONEWTOOTH_TIMEOUT;
    static bool   stOpModeOKOnce      = FALSE;
    static bool   bFrstEngStop        = FALSE;    // first engine stop after stop demand or KL15 off
    #if (STSP_SY == 1)
    static bool   bStopAnf            = FALSE;    // engine stop demand by engine coordinator
    #endif
__PRAGMA_USE__epm__10ms__InitRAM__x8__END
    sint16 ctIncEngOfs  = 1;                      // refer to next increment after stored value
    sint16 numIgnInc;                             // number of ignored increments
    sint16 ctIncTmp;
    EpmRRS_stEngStopAg_t  stEngStopAg = EPMRRS_INVLD_STOP_POS;
    #endif
    uint8  stRotDir  = EpmHCrS_stRotDir;
    #if (EPMRRS_SY == 2)
    if (bRRS_StartCond)
    {
        // if mode ok is reached once
        if (Epm_stOpMode == EPM_MODE_OK)
        {
            stOpModeOKOnce = TRUE;
        }
        // initialization once after start condition is set
        if (EpmRRS_stAgDetect == EPMRRS_DISABLE)
        {
            EpmRRS_stAgDetect = EPMRRS_ENABLE;
            bFrstEngStop = TRUE;
            // start-stop system
            #if (STSP_SY == 1)
            // demand for engine stop
            if (CoVeh_stEngStopOrd == 1)
            {
                bStopAnf = TRUE;
            }
            #endif
        }
    }
    else
    {
        EpmRRS_stAgDetect = EPMRRS_DISABLE;
        // reset of local variables
        stOpModeOKOnce = FALSE;
        #if (STSP_SY == 1)
        bStopAnf = FALSE;
        #endif
    }

    if (EpmRRS_stAgDetect == EPMRRS_ENABLE)
    {
        // get actual increment count from EpmHCrS
        ctIncEngStop = EpmHCrS_ctIncEngPos;
        // until mode OK has reached..

        if (!stOpModeOKOnce)
        {
            // ..hold old value
            stEngStopAg = EpmRRS_stEngStopAg;
        }
        if (ctIncEngStop != MAXUINT16)
        {

            // new tooth detected
            if (ctIncEngStopOld != ctIncEngStop)
            {
                // engine is still running or is running again after stopped
                // -> no valid STOP-position
                EpmRRS_stEngStop = FALSE;
                EpmRRS_stEngPos  = stOpModeOKOnce;
                // transform to first gap
                ctIncTmp         = (sint16)(ctIncEngStop % NUMINCPERNUMGAP);
                // calculate number of ignored increments
                numIgnInc        = EpmSrv_CnvAg2Inc(EpmCrS_phiIgnInc);
                if (((LASTTOOTHBEFFIRSTGAP - numIgnInc) <= ctIncTmp) && (ctIncTmp <= LASTTOOTHBEFFIRSTGAP))
                {
                    // Add lost gap increments and set to next increment after stored value
                    ctIncEngOfs = EPMHCRS_NUMINCGAP;
                }
                EpmRRS_phiEngPos = (sint16)((EpmSrv_CnvInc2Ag((sint16)(ctIncEngStop+ctIncEngOfs)) -
                                              Epm_phiGap2Zero_C) & EPM_PHIMAXMSK);

                // tooth time prediction only works under some conditions:
                // engine really runs out first time and is not cranking again after running out
                // engine is in post drive or in stop-mode
                if (bFrstEngStop && ((SyC_stSub == SYC_POSTDRIVE)
                #if (STSP_SY == 1)
                || bStopAnf
                #endif
                ))
                {
                    tToothTimeout = predict_ToothTimeout(ctIncEngStop);
                }
                else
                {
                    tToothTimeout = EpmRRS_tiMaxToothTime_C;
                }
                ctNoNewTooth = 0;
                ctIncEngStopOld = ctIncEngStop;
            }
            // no new tooth detected
            else
            {
                // check for timeout: ctInc10ms has not changed since last cycle
                ctNoNewTooth ++;
                // timeout is reached, reset RRS and write EpmRRS_stEngStopAg
                if (ctNoNewTooth >= tToothTimeout)
                {
                    // limit and avoid overflow
                    ctNoNewTooth = tToothTimeout;

                    // indicate Engine Stop
                    EpmRRS_stEngStop = TRUE;
                    stRotDir         = STOPPED;

                    // set valid Stop Angle only if Epm_stOpMode is in state EPM_MODE_WAIT
                    // Epm has not yet detected a restart
                    // -> EPMOPMODE and EPMRRS correspond to each other
                    if ((Epm_stOpMode == EPM_MODE_WAIT) && stOpModeOKOnce)
                    {
                        stEngStopAg  = EPMRRS_VLD_STOP_POS;
                        bFrstEngStop = FALSE;
                        #if (ECU_GENR_SY == 6)
                        EpmHCrS_StoreStopPos();
                        // can be removed later
                        #endif
                        EpmRRS_phiEngStopEnvRam = ((sint16) (EpmSrv_CnvInc2Ag((sint16)ctIncEngStop) - Epm_phiGap2Zero_C))
                                                                                                    & EPM_PHIMAXMSK;
                    }
                }
            }
        }
    }
    else  // EpmRRS_stAgDetect == EPMRRS_DISABLE
    {
        // set global state to invalid stop position
        EpmRRS_phiEngPos = MAXSINT16;
        EpmRRS_stEngPos  = FALSE;
    }

    EpmRRS_stEngStopAg = stEngStopAg;

    // write measurement points
    #if (EPM_MEASURE_SY > 0)
    EpmRRS_ctIncEngStop_mp = ctIncEngStop;
    EpmRRS_ctToothTimeout_mp = ctNoNewTooth;
    #endif
    #endif // (EPMRRS_SY == 2)

    EpmRRS_stRotDir = stRotDir;
    return ((bool)(stRotDir == BACKWARD));
}
#endif // ((EPMRRS_SY > 0) && (CRSSENSTYP_SY == 1))



#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_CheckMaxTooth
 *
 * Computes crankshaft angle from tooth position and detects reverse rotation and stop angle.
 *
 * This function computes the crankshaft angle for tooth maxtime position.
 * The engine is switched off (injection [and ignition] fade out) in case of reverse rotation.
 * If available the engine stop angle and validity bit will be calculated.
 *
 * parameters:  bRRS_EnableCond
 *                      TRUE - Condition for reverse running engine detection is met
 *
 * retval:  TRUE  - Reverse running engine detected
 *          FALSE - normal condition
 ***************************************************************************************************
 */

bool EpmRRS_CheckMaxTooth (const bool bRRS_EnableCond)
{
__PRAGMA_USE__epm__10ms__RAM__x32__START
    static tiToothPerBuf_t toothPerBuf;
__PRAGMA_USE__epm__10ms__RAM__x32__END

__PRAGMA_USE__epm__10ms__InitRAM__x16__START
    static uint16   actInc          = MAXUINT16;            // actual tooth increment based on the
                                                            // engine angle system
    static sint16   incSynOffs      = MAXSINT16;            // initial increment offset (see phiSynOffs)
__PRAGMA_USE__epm__10ms__InitRAM__x16__END

    uint32  teeth[THREE_TEETH];
#if (EPM_MEASURE_SY > 1)
    sint32  ctTooth;
#endif
    sint16  phiEngAct     = MAXSINT16;            // actual enging angle
    uint8   stToothPerBuf = 0;
    uint8   maxToothCond  = 0;

    bool retval = FALSE;


    // save synchronisation offset for Inc2Ag calculation
    if ((Epm_stSync == EPM_FULL_SYNC) && (EpmRRS_stAgDetect == EPMRRS_DISABLE))
    {
        incSynOffs = EpmSrv_CnvAg2Inc(EpmSyn_phiOffs);
        EpmRRS_stRotDir = FORWARD;

        EpmRRS_phiEngRR = MINSINT16;    // angle of first direction change
    }

#if (EPM_MEASURE_SY > 1)
    EpmRRS_GapDetected_mp = 0;

    for (ctTooth=0; ctTooth<(EPMRRS_NUMPER); ctTooth++)
    {
        EpmRRS_maxToothCondAr_mp[ctTooth] = 0;
        EpmRRS_actIncAr_mp[ctTooth]= 0;
    }
#endif

    if (bRRS_EnableCond)
    {
        // get tooth times from HCrS and remove gap teeth
        if (EpmRRS_stAgDetect == EPMRRS_DISABLE)
        {
            // call EpmRRS_GetToothPerBuffer for the first time
            stToothPerBuf = EpmRRS_GetToothPerBuffer (&toothPerBuf,TRUE);
        }
        else
        {
            stToothPerBuf = EpmRRS_GetToothPerBuffer (&toothPerBuf,FALSE);
        }

        if (stToothPerBuf == BUFFER_OK)
        {
            // new teeth available -> reset timeout value
            EpmRRS_stEngStop = FALSE;

            // First run, Check if actual increment counter is valid
            if ((EpmRRS_stAgDetect == EPMRRS_DISABLE) && (toothPerBuf.ctInc < NUMINCABS))
            {

                // calculate start Increment
                actInc = EpmRRS_calc_ctInc((sint32)toothPerBuf.ctInc,
                                           (sint32)(toothPerBuf.ctNewTeethOrig + incSynOffs),
                                            BACKWARD);

                // Initialization was sucessful, RRS can start
                EpmRRS_stAgDetect = EPMRRS_ENABLE;
                EpmRRS_stRotDir   = FORWARD;


#if (EPMRRS_SY == 2)
                // Engine angle is valid
                EpmRRS_stPlausAngle = EPMRRS_VLD_STOP_POS;
#endif
            }

            // actInc is valid, go on
            if ((EpmRRS_stAgDetect != EPMRRS_DISABLE) && (actInc < NUMINCABS))
            {
                // As long as there are new teeths in the buffer
                // toothPerBuf->ctNewTeeth will be decremented by 1 each call of EpmRRS_GetNextTooth
                while (EpmRRS_GetNextTooth (&toothPerBuf,&teeth[0]))
                {

                    // check teeth[1] for tooth time maximum
                    maxToothCond = EpmRRS_MaxToothCondition (teeth[0],teeth[1],teeth[2]);

#if (EPM_MEASURE_SY > 1)
                    // calculate engine angle for actInc
                    /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                    EpmRRS_actIncAr_mp[toothPerBuf.ctNewTeeth+1]        = actInc;
                    EpmRRS_maxToothCondAr_mp[toothPerBuf.ctNewTeeth+1]  = maxToothCond;
#endif

                    // check if the long tooth time (TI_COND_LONG) and
                    // tooth time average (TI_COND_MEAN) condition is met
                    if ((SrvB_GetBit(maxToothCond, TI_COND_MEAN)) &&
                        (SrvB_GetBit(maxToothCond, TI_COND_LONG)))
                    {
                        // if this would be the first change of direction,
                        // check for the temperature condition
                        if (EpmRRS_stAgDetect != EPMRRS_CONFIRM)
                        {
                            // a long tooth time was found -> check if this was a gap
                            // and correct actInc if necessary
                            if (EpmRRS_CorrectIncNearGap(&actInc, EpmRRS_stRotDir, GAP_TOOTH_TOL_FIRST_RR) == FALSE)
                            {
                                // Long tooth time is not near the gap
                                // calculate engine angle for actInc
                                /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                                phiEngAct = (sint16)((EpmSrv_CnvInc2Ag((sint16) actInc)) & EPM_PHIMAXMSK);

                                if (SrvB_GetBit(maxToothCond, TI_COND_TENG))
                                {
                                    // check if the long tooth is inside the plausible range of
                                    // an enginge direction change
                                    if (EpmRRS_PlausAngleRR (phiEngAct))
                                    {
                                        // A direction change was detected
                                        EpmRRS_phiEngRR = phiEngAct;
                                        EpmRRS_stRotDir = EpmRRS_ChangeRotDir(EpmRRS_stRotDir);
                                        EpmRRS_stAgDetect = EPMRRS_CONFIRM;
                                        retval = TRUE;
                                    }
                                }
                            }
                            else
                            {
#if (EPM_MEASURE_SY > 1)
                                // gap detected
                                EpmRRS_GapDetected_mp = 1;
#endif
                            }
                        }
#if (EPMRRS_SY == 2)
                        else
                        {
                            // a long tooth time was found -> check if this was a gap
                            // and correct actInc if necessary
                            if (EpmRRS_CorrectIncNearGap(&actInc, EpmRRS_stRotDir, GAP_TOOTH_TOL_ALE) == FALSE)
                            {
                                // Long tooth time is not near the gap
                                // calculate engine angle for actInc
                                /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                                phiEngAct = (sint16)((EpmSrv_CnvInc2Ag((sint16) actInc)) & EPM_PHIMAXMSK);

                                // check if the engine position is still in the valid range
                                /* MISRA RULE 86 VIOLATION: return value not important */
                                /* MISRA RULE 16.10 VIOLATION: return value not important */
                                EpmRRS_PlausAngleALE (phiEngAct,EpmRRS_phiEngRR);

                                // Assume it is a direction change in any case
                                EpmRRS_stRotDir = EpmRRS_ChangeRotDir(EpmRRS_stRotDir);
                                retval = TRUE;
                            }
                            else
                            {
                                #if (EPM_MEASURE_SY > 1)
                                // gap detected
                                EpmRRS_GapDetected_mp = 1;
                                #endif
                            }
                        }
#endif      // #if (EPMRRS_SY == 2)
                    }
                    else    // maxToothCond - no max tooth found
                    {
#if (EPMRRS_SY == 2)
                        // For ALE - check if the engine position stays inside the plausible angle
                        // after the first direction change.
                        // if not, set engine stop angle to invalid
                        if (EpmRRS_stAgDetect == EPMRRS_CONFIRM)
                        {
                            // calculate engine angle for actInc
                            /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                            phiEngAct = (sint16)((EpmSrv_CnvInc2Ag((sint16) actInc)) & EPM_PHIMAXMSK);

                            // for ALE check if the engine position is still inside the plausible range
                            /* MISRA RULE 16.10 VIOLATION: return value not important */
                            EpmRRS_PlausAngleALE (phiEngAct, EpmRRS_phiEngRR);
                        }
#endif
                    }
                    // increment/decrement actInc by one tooth
                    actInc = EpmRRS_calc_ctInc ((sint32)actInc,1,EpmRRS_stRotDir);
#if (EPM_MEASURE_SY > 1)
                    ctTooth++;
#endif
                }   // end while

#if (EPMRRS_SY == 2)
               /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
               EpmRRS_phiEngStopEnvRam = (sint16)((EpmSrv_CnvInc2Ag((sint16) actInc)) & EPM_PHIMAXMSK);
#endif
            }   // if ((EpmRRS_stAgDetect != EPMRRS_DISABLE) && (actInc != MAXUINT16))
        }
        else if (stToothPerBuf == NO_TOOTH_TIMEOUT)
        {
            // Engine has stopped
            EpmRRS_stEngStop   = TRUE;
            EpmRRS_stAgDetect  = EPMRRS_DISABLE;
#if (EPMRRS_SY == 2)
            EpmRRS_stEngStopAg = EpmRRS_stPlausAngle;
#endif
        }
        else if ((stToothPerBuf == NO_BUFFER) ||
                 (stToothPerBuf == EXCEED_NUM_TOOTH))
        {
            // Problem with buffer access, try to start over again
            EpmRRS_stAgDetect = EPMRRS_DISABLE;
        }
        else
        {
            // stToothPerBuf == NO_NEW_TOOTH  -> timeout timer is running
        }
    }
    else   // if (bRRS_EnableCond)
    {
        EpmRRS_stAgDetect = EPMRRS_DISABLE;
    }

    EpmRRS_actInc_mp         = actInc;

#if (EPM_MEASURE_SY > 1)
    EpmRRS_actIncAr_mp[0]    = actInc;
    EpmRRS_actIncOrig_mp     = EpmRRS_calc_ctInc((sint32)actInc, incSynOffs, FORWARD);
    EpmRRS_actIncBuf_mp      = toothPerBuf.ctInc;
    EpmRRS_stToothPerBuf_mp  = stToothPerBuf;
    EpmRRS_incSynOffs_mp     = incSynOffs;
#endif

    return (retval);
}
#endif  // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))




#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * local function calc_diffct (idxWrctInc1, idxWrctInc2, overflow)
 *
 * calculates the difference idxWrctInc1 - idxWrctInc2 and considers the possible underflow
 * at "overflow"
 * is used for ctInc as well as idxWr
 * function is like SrvB_Sub16(idxWrctInc1,idxWrctInc2) so the caller has to take care of the values
 *
 * \retmessages           (didxWrdctInc)
 ***************************************************************************************************
 */

LOCAL_INLINE sint16 EpmRRS_calc_diffct(const sint16 idxWrctInc1, const sint16 idxWrctInc2, const sint16 overflow)
{
    // write as macro?
    sint16 didxWrdctInc = 0;

    didxWrdctInc = SrvB_Sub16((sint32) idxWrctInc1, (sint32) idxWrctInc2);
    if (didxWrdctInc < 0)
    {
        // underflow at overflow (HCRSSIGBUF for idxWr or NUMINCABS for ctInc)
        didxWrdctInc = SrvB_Add16((sint32) didxWrdctInc, (sint32) overflow);
    }
    else
    {
        // overflow must considered for patch of idxWr10msOld from findmaxtooth,
        // where idxWrctInc2 is negative
        if (didxWrdctInc >= overflow)
        {
            didxWrdctInc = SrvB_Sub16((sint32) overflow, (sint32) didxWrdctInc);
        }
    } // endif didxWrdctInc
    return (didxWrdctInc);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))



#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * local function calc_ctInc(ctInc10msOld, didxWrTmp, stRotDir)
 *
 * calculates the ctInc10ms
 * includes old calcchg_dir_ctInc10msOld (ctIncMax, ctTooth, stRotDir)
 * calculates the ctInc10msOld at changed direction
 *
 * \retmessages           (ctInc10ms)
 ***************************************************************************************************
 */

static uint16 EpmRRS_calc_ctInc(const sint32 ctInc, const sint32 delta, const uint8 stRotDir)
{
    sint16 ctIncTmp = 0;

    if (stRotDir == FORWARD)
    {
        ctIncTmp = SrvB_Add16(ctInc, delta);
        while (ctIncTmp >= NUMINCABS)
        {
            ctIncTmp = SrvB_Sub16((sint32) ctIncTmp, NUMINCABS);
        }
    }
    else //stRotDir == BACKWARD
    {
        ctIncTmp = SrvB_Sub16(ctInc, delta);
        while (ctIncTmp < 0)
        {
            ctIncTmp = SrvB_Add16((sint32) ctIncTmp, NUMINCABS);
        }
    }
    return ((uint16) ctIncTmp);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))


#if ((EPMRRS_SY == 2) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * local function EpmRRS_calc_diffAg (upperAg, lowerAg)
 *
 * calculates the difference between two engine position
 *
 *
 * \retmessages           (angle delta)
 ***************************************************************************************************
 */

LOCAL_INLINE sint16 EpmRRS_calc_diffAg (const sint16 upperAg, const sint16 lowerAg)
{
    sint16 detlaAg = 0;

    detlaAg =  upperAg - lowerAg;

    if (detlaAg < 0)
    {
        // no overflow possible cast is OK
        detlaAg = (sint16)(EPM_PHIMAXMSK + detlaAg);
    }

    return (detlaAg);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))



#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_MaxToothCondition
 *
 * Check for max tooth time condition
 *
 * retval:  bit coded
 *                  Bit 0 - TI_COND_TENG temperature condition for direction change is met
 *                  Bit 1 - TI_COND_LONG max tooth time condition is met
 *                  Bit 2 - TI_COND_MEAN average tooth time condition is met
 ***************************************************************************************************
 */

uint8 EpmRRS_MaxToothCondition (uint32 tiTooth1,uint32 tiTooth2,uint32 tiTooth3)
{
    uint8   retval = 0;
    uint32  titEng_tmp;

    /*******************************************************************************************
    * hierarchy MaxToothCondition1
    * T_n     < T_{n+1} > T_{n+2}
    *******************************************************************************************/
    if ((tiTooth2 > tiTooth1) && (tiTooth2 > tiTooth3))
    {
        SrvB_SetBit(retval, TI_COND_LONG);
    }

    /*******************************************************************************************
    * hierarchy MaxToothCondition2
    * T_{n+1} > (T_{n}  + T_{n+2})/2 + EPMRRS_TITOOTHPERTOL
    *******************************************************************************************/
    if (tiTooth2 > (uint32) SrvB_Add32(SrvB_Average((sint32)tiTooth1, (sint32)tiTooth3),(EPMRRS_TITOOTHPERTOL)))
    {
        SrvB_SetBit(retval, TI_COND_MEAN);
    }

    /*******************************************************************************************
    * hierarchy MaxToothCondition3
    * T_{n+1} > typical toothperiod for possible reverse rotation
    *******************************************************************************************/
    // value from temperature curve with interpolation and typecast
    titEng_tmp = (uint32) SrvX_IpoCurveS16(EngDa_tEng,EpmRRS_tiTemp_CUR);

    if (tiTooth2 > titEng_tmp)
    {
        SrvB_SetBit(retval, TI_COND_TENG);
    }

    return (retval);
}
#endif // #if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))




#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_ChangeRotDir
 *
 * parameter:       actual rotation direction
 *
 * retval:          new rotation direction
 ***************************************************************************************************
 */

LOCAL_INLINE uint8 EpmRRS_ChangeRotDir(uint8 stRotDir)
{
    if (stRotDir == FORWARD)
    {
        stRotDir = BACKWARD;
    }
    else
    {
        stRotDir = FORWARD;
    }

    return (stRotDir);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))



#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_PlausAngleRR
 *
 * parameter:       engine position
 *
 * retval:  TRUE  - Rotation direction has changed
 *          FALSE - Rotation direction has not changed
 ***************************************************************************************************
 */

bool EpmRRS_PlausAngleRR (sint16 phiEng)
{
    sint16  phiRelTDC;
    bool    retval = FALSE;

#if (EPMRRS_SY == 2)
    // phiEngFirstRR is invalid -> no direction change so far
    // the Stop angle has to be valid
    EpmRRS_stPlausAngle = EPMRRS_VLD_STOP_POS;
#endif
    /* Calculate angle relative to (Epm_phiDiffTDC/2) before the next TDC and limit to 0 deg - 720 deg */
    /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
    phiRelTDC = (sint16)((phiEng + ((Epm_phiDiffTDC/2)- Epm_phiTdc1_C)) & EPM_PHIMAXMSK);

    // Limit Angle to the range between 2 TDCs
    phiRelTDC = (sint16) SrvB_Mod(phiRelTDC, Epm_phiDiffTDC);

    // Calculate angle relative to the TDC
    phiRelTDC -= (Epm_phiDiffTDC/2 );

    // Limit Angle to the range around first TDC
    if (phiRelTDC > (Epm_phiDiffTDC/2))
    {
         phiRelTDC -= Epm_phiDiffTDC;
    }

    // Check Limits
    if (phiRelTDC > EPMSRV_CNVINC2AG (1))
    {
        retval = FALSE;                                 // Angle behind TDC -> Expansion
                                                        // 1 increment behind TDC is still
                                                        // regarded as a change in direction
                                                        // EpmRRS_stPlausAngle stays valid
    }
    else if (phiRelTDC > (0-EpmRRS_phiUndef_C))         // Angle near TDC -> Undefined
    {
#if (EPMRRS_SY == 2)
        EpmRRS_stPlausAngle = EPMRRS_VLD_PHASE_DETECT;  // Stop angle is not valid anymore
#endif
        retval = TRUE;                                  // but we know the phase
    }
    else                                                // Angle before TDC -> Compression
    {
         retval = TRUE;                                 // Angle is in the valid range for
                                                        // backward rotation
                                                        // Stop angle stays valid
    }

#if (EPM_MEASURE_SY > 1)
    EpmRRS_phiRelTDC_mp = phiRelTDC;
#endif
    return (retval);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))



#if ((EPMRRS_SY == 2) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_PlausAngleALE
 *
 * parameter:       engine position
 *
 * retval:  TRUE  - Rotation direction has changed, Angle is inside plausible range
 *          FALSE - Rotation is outside plausible range
 ***************************************************************************************************
 */

LOCAL_INLINE bool EpmRRS_PlausAngleALE (sint16 phiEng, sint16 phiEngFirstRR)
{
    sint16  phiEngDiff;
    bool    retval = TRUE;

    // There was a change in direction already
    // check if the engine position is still in a plausible range EpmRRS_phiMax_C from
    // first direction change
    phiEngDiff = EpmRRS_calc_diffAg (phiEngFirstRR, phiEng);

    if (phiEngDiff >= EpmRRS_phiMax_C)
    {
        EpmRRS_stPlausAngle = EPMRRS_INVLD_STOP_POS;    // Angle is outside the plausible range
                                                        // Stop angle becomes invalid

        retval = FALSE;
    }

    return (retval);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))


#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_CorrectGap
 *
 * parameter:   pToothPerBuf - reference to the tooth time buffer struct
 *
 * check tooth time buffer for gap mark and add gap teeth to one long tooth
 * In normal operation EpmHCrS inserts the missing gap teeth into the tooth time buffer.
 * For later operation these additional tooth times are summed up to one long tooth time
 * the ctNewTeeth counter is decremented by the number of gap teeth.
 *
 * Reason for this function: In the case if EpmHCrS detects a wrong gap and adds additional
 *                           tooth time perriods for the missing gap teeth, EpmRRS would not be able
 *                           to detect this wrongly detected gap
 *
 * organisation of the tooth time buffer (example):
 *  N - new teeth (max EPMRRS_MAXNEWTEETH elements)
 *  O - old teeth (EPMRRS_NUMPER-EPMRRS_MAXNEWTEETH elements)
 *  G - gap teeth
 *
 *  N N N N N G G G N N N N | O O O O
 *
 *
 * retval:  number of gaps found inside tooth time buffer
 *
 ***************************************************************************************************
 */
LOCAL_INLINE uint8 EpmRRS_CorrectGap (tiToothPerBuf_t *pToothPerBuf)
{
    sint    idxRead      = 0;
    sint    idxWrite     = 0;
    sint    idxGap       = 0;
    uint    stCorrectGap = SEARCH_GAP_MARK;
    uint16  ctNewTeethOrig   = pToothPerBuf->ctNewTeethOrig;
    uint8   ctNewTeeth   = (uint8) pToothPerBuf->ctNewTeethOrig;   // ctNewTeethOrig is already limited
    uint8   ctGapFound   = 0;

    bool    bGapMark = FALSE;

    // Loop over all entries in the tooth time buffer
    while (idxRead < EPMRRS_NUMPER)
    {
        switch (stCorrectGap)
        {
            case SEARCH_GAP_MARK:
            {
                bGapMark = SrvB_GetBit(pToothPerBuf->tiToothPer[idxRead],EPMHCRS_SIGBUFGAP_POS);

                /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                pToothPerBuf->tiToothPer[idxWrite] = pToothPerBuf->tiToothPer[idxRead] &
                                                     EPMHCRS_SIGBUF_TIMAX;

                // if a gap mark is found and the beginning of the gap is among the new teeth
                // or the last tooth of the previous run
                // sum up the tooth times of the gap
                if ((bGapMark) && (idxRead <= ctNewTeethOrig))
                {
                    idxGap = idxRead;
                    ctGapFound++;
                    stCorrectGap = SUM_UP_GAP_MARK;
                }
                else
                {
                    idxWrite++;
                }

                idxRead++;
                break;
            }

            case SUM_UP_GAP_MARK:
            {
                if (SrvB_GetBit(pToothPerBuf->tiToothPer[idxRead],EPMHCRS_SIGBUFGAP_POS))
                {
                    /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                    pToothPerBuf->tiToothPer[idxWrite] += (pToothPerBuf->tiToothPer[idxRead] &
                                                           EPMHCRS_SIGBUF_TIMAX);

                    // correct ctNewTeeth and ctNewTeethOrig
                    // special treatment in case of the first activation. There the whole buffer
                    // is filled with "new" teeth and the oldest tooth times are regarded as "old".
                    // In this case it is possible that the beginning of the gap is
                    // in the new teeth section and the end of the gap is in the "old" teeth section
                    // N N N N N N N N N N N G | G G O O
                    // For further computation the gap it is not allowed to reach accross the sections
                    // so the new teeth section is redefined (ctNewTeeth) in order to end just
                    // before the gap
                    if (idxRead <= ctNewTeethOrig)
                    {
                        ctNewTeeth--;
                    }
                    else if (idxGap <= ctNewTeethOrig)
                    {
                        // ctNewTeethOrig is only used in the first time activation of RRS
                        // to calculate the start increment (actInc in EpmRRS_CheckMaxTooth)
                        // actInc is not allowed to be one of the gap teeth !!!
                        pToothPerBuf->ctNewTeethOrig++;
                    }
                    else
                    {
                        ;   // MISRA
                    }

                    idxRead++;
                }
                else
                {
                    stCorrectGap = SEARCH_GAP_MARK;
                    idxWrite++;
                }
                break;
            }

            default:
            {
                // should never come here, just in case do buffer operation, so that the
                // rest of the SW will not be affected
                /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                pToothPerBuf->tiToothPer[idxWrite] = (pToothPerBuf->tiToothPer[idxRead] &
                                                      EPMHCRS_SIGBUF_TIMAX);
                idxRead++;
                idxWrite++;
                break;
            }
        }
    }

    // initialize the rest of the tooth time buffer with 0
    for ( ; idxWrite < EPMRRS_NUMPER ; idxWrite++)
    {
        pToothPerBuf->tiToothPer[idxWrite] = 0;
    }

    // Set corrected number of new teeth
    pToothPerBuf->ctNewTeeth = ctNewTeeth;

    return (ctGapFound);
}
#endif // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))


#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_GetToothPerBuffer
 *
 * Calls EpmHCrS_GetBufNumPerRaw to get the actual part of the HW tooth time buffer
 *
 * parameter: pToothPerBuf - reference to the tooth time buffer struct
 *            nInit        - TRUE  -> first call of EpmRRS_GetToothPerBuffer, set number
 *                                     of new teeth to the maximum number of new tooth times
 *                         - FALSE -> ctNewTeeth contains the number of new tooth times in the buffer
 *
 * retval:  BUFFER_OK     - there are new teeth in the buffer
 *          NO_NEW_TOOTH  - Buffer OK but no new teeth since last call
 *          ERR_NO_BUFFER - Problem accessing the tooth time buffer
 *          ERR_INVLD_IDX - invalid index counter, tooth times may be invalid
 ***************************************************************************************************
 */

static uint8 EpmRRS_GetToothPerBuffer (tiToothPerBuf_t *pToothPerBuf, const bool bInit)
{

__PRAGMA_USE__epm__10ms__RAM__x8__START
    static uint8   ctToothTimeout;   // counter for engine stop detection
__PRAGMA_USE__epm__10ms__RAM__x8__END

    sint16  idxWrAct = 0;
    uint8   result   = 0;
    uint8   ctGapInBuffer = 0;

    uint8   retval = NO_NEW_TOOTH;


    pToothPerBuf->ctNewTeeth     = 0;
    pToothPerBuf->ctNewTeethOrig = 0;


    // get available tooth times, limited to EPMRRS_NUMPER (=16)
    /* MISRA RULE 11.4 VIOLATION: cast uint32* to sint32* in OK, SW takes care of sign bit */
    result = EpmHCrS_GetBufNumPerRaw(EPMRRS_NUMPER,
                                     (sint32*)pToothPerBuf->tiToothPer,
                                     &idxWrAct,
                                     &pToothPerBuf->ctInc);

#if (EPM_MEASURE_SY > 1)
    EpmRRS_ctGapInBuffer_mp  = 0;
    EpmRRS_ctNewTeeth_mp     = 0;
    EpmRRS_ctNewTeethOrig_mp[0] = 0;
    EpmRRS_ctNewTeethOrig_mp[1] = 0;

    EpmRRS_stGetBufNumPer_mp = result;
    EpmRRS_idxWrAct_mp       = idxWrAct;

    /* MISRA RULE 86 VIOLATION: return value not important */
    /* MISRA RULE 16.10 VIOLATION: return value not important */
    SrvB_MemCopy (EpmRRS_tiToothPerOrg_mp,
                  pToothPerBuf->tiToothPer,
                  sizeof(EpmRRS_tiToothPerOrg_mp));

#endif
    // Check if buffer access was successful
    if ((result != EPMHCRS_ERROR) && (idxWrAct != MAXSINT16))
    {
        // Calculate number of new teeth
        if (bInit)
        {
            // For the first run take the whole buffer limited to EPMRRS_MAXNEWTEETH
            pToothPerBuf->ctNewTeethOrig = EPMRRS_MAXNEWTEETH;
        }
        else
        {
            // calculate the number of new tooth times
            // EpmRRS_calc_diffct takes care of the ring buffer structure
            pToothPerBuf->ctNewTeethOrig = (uint16) EpmRRS_calc_diffct(idxWrAct,
                                                                       pToothPerBuf->idxWr,
                                                                       HCRSSIGBUF);
        }

#if (EPM_MEASURE_SY > 1)
        EpmRRS_ctNewTeethOrig_mp[0] = (uint8) pToothPerBuf->ctNewTeethOrig;
#endif

        // Check if the number of new teeth is larger than the allowed number of new elements
        // in the buffer. In this case calculate the actual engine position again.
        if (pToothPerBuf->ctNewTeethOrig <= EPMRRS_MAXNEWTEETH)
        {

            // save buffer index for HCrS buffer for new teeth calculation in the next 10ms raster
            pToothPerBuf->idxWr = idxWrAct;

            if (pToothPerBuf->ctNewTeethOrig > 0)
            {
                // There are new teeth in the buffer -> search for gap mark inside the buffer
                ctGapInBuffer = EpmRRS_CorrectGap (pToothPerBuf);

    #if (EPM_MEASURE_SY > 1)
                EpmRRS_ctGapInBuffer_mp  = ctGapInBuffer;
                EpmRRS_ctNewTeeth_mp     = pToothPerBuf->ctNewTeeth;
                EpmRRS_ctNewTeethOrig_mp[1] = (uint8) pToothPerBuf->ctNewTeethOrig;

                /* MISRA RULE 86 VIOLATION: return value not important */
                /* MISRA RULE 16.10 VIOLATION: return value not important */
                SrvB_MemCopy (EpmRRS_tiToothPer_mp,
                              pToothPerBuf->tiToothPer,
                              sizeof(EpmRRS_tiToothPer_mp));
    #endif
                ctToothTimeout = 0;
                retval = BUFFER_OK;
            }
            else
            {
                // Engine stop detection based on tooth timeout
                if (ctToothTimeout >= EpmRRS_tiMaxToothTime_C)
                {
                    // no new tooth since EpmRRS_tiMaxToothTime_C -> Engine has stopped
                    retval = NO_TOOTH_TIMEOUT;
                }
                else
                {
                    // count down the tooth timeout counter for engine stop detection
                    ctToothTimeout++;
                    retval = NO_NEW_TOOTH;
                }
            }
        }
        else
        {
            retval = EXCEED_NUM_TOOTH;
        }
    }
    else
    {
        retval = NO_BUFFER;
    }

#if (EPM_MEASURE_SY > 1)
    EpmRRS_ctToothTimeout_mp = ctToothTimeout;
#endif

    return (retval);
}
#endif  // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))




#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))
/*
 ***************************************************************************************************
 * EpmRRS_GetNextTooth
 *
 * extracts three tooth times out of the tooth time buffer
 * starting from the latest tooth time to the most actual one.
 *
 * newTooth = 6
 *
 * first call:
 * buffer:   N N N N N N O O O          N - New, O - Old
 * return             ^ ^ ^
 *
 * newTooth = 5
 *
 * next call:
 * buffer:   N N N N N N O O O          N - New, O - Old
 * return            ^ ^ ^
 *
 * newTooth = 4
 *
 * each time the newTooth counter is adapted
 *
 * parameter:   pToothPerBuf - reference to the tooth time buffer struct
 *              teeth        - reference to an array of 3 tooth times
 *
 * retval:  TRUE  - there are still tooth times in the buffer
 *          FALSE - tooth time buffer is empty
 ***************************************************************************************************
 */

LOCAL_INLINE bool EpmRRS_GetNextTooth (tiToothPerBuf_t* pToothPerBuf,uint32* teeth)
{
    uint32  i;
    bool retval = FALSE;

    if (pToothPerBuf->ctNewTeeth > 0)
    {
        retval = TRUE;
        for (i=0 ; i<THREE_TEETH ; i++)
        {
            teeth[i] = pToothPerBuf->tiToothPer[(pToothPerBuf->ctNewTeeth-1)+i];
        }
        pToothPerBuf->ctNewTeeth--;
    }
    return (retval);
}
#endif  // #endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))



/*
 ***************************************************************************************************
 * EpmRRS_CorrectIncNearGap
 *
 * Check if the increment is inside a range around the gap.
 * If actInc is inside that range, set actInc to the last gap tooth.
 *
 * parameter:   actInc - increment number of engine position relative to angle system
 *              rotDir - rotation direction
 *              range  - tolerance around real gap position
 *
 * retval:      TRUE  - increment is at or near gap
 *              FALSE - increment is not ner a gap
 ***************************************************************************************************
 */
#if ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))

static bool EpmRRS_CorrectIncNearGap (uint16* actInc, uint8 rotDir, uint8 range)
{
    uint16 ctGap;
    sint16 inc;
    sint16 gapPos;      // gap position
    sint16 gapPosLL;    // gap pos lower limit
    sint16 gapPosUL;    // gap pos upper limit
    bool   bGapDetected = FALSE;  // return value


    inc = (sint16)(*actInc);

    //positions of symmetric crankshaft gaps
    for(ctGap = 0; ctGap < NUMGAP; ctGap++)
    {
        /* MISRA RULE 10.1,12.7 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
        EpmRRS_phiGapPos[ctGap] = ((ctGap * (EPM_PHIMAX / NUMGAP)) - Epm_phiGap2Zero_C)
                                & EPM_PHIMAXMSK;
    }

#if (EPM_MEASURE_SY > 1)
    EpmRRS_incGapTest_mp = inc;
#endif

    ctGap = 0;
    do
    {
        // calculate the position of the first gap relative to the angle system
        // -> position first gap tooth.
        gapPos = EpmSrv_CnvAg2Inc(EpmRRS_phiGapPos[ctGap]);

        // Calculate gap increment number as seen from the sensor
        if (rotDir == FORWARD)
        {
            gapPos = (sint16)EpmRRS_calc_ctInc ((sint32)gapPos, EPMHCRS_NUMINCGAP, BACKWARD);
        }
        else
        {
            gapPos = (sint16)EpmRRS_calc_ctInc ((sint32)gapPos, (EPMHCRS_NUMINCGAP - 1), BACKWARD);
        }

        gapPosLL = (sint16)EpmRRS_calc_ctInc ((sint32)gapPos, range, BACKWARD);
        gapPosUL = (sint16)EpmRRS_calc_ctInc ((sint32)gapPos, range, FORWARD);

        if (EpmSrv_IntervClsd(gapPosLL, inc, gapPosUL))
        {
             // Gap detected -> set actInc to the last gap tooth
            inc = gapPos;
            *actInc = EpmRRS_calc_ctInc ((sint32)inc, (EPMHCRS_NUMINCGAP-1), rotDir);
            bGapDetected = TRUE;
        }
        else
        {
            ctGap++;
        }
    }
    while ((!bGapDetected) &&(ctGap <= NUMGAP));

    return (bGapDetected);
}
#endif   //#endif ((EPMRRS_SY > 0) && ((CRSSENSTYP_SY == 0) || (EPMRVSROTYMETH_SY == 1)))



#if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
/*
 ***************************************************************************************************
 *
 ***************************************************************************************************
 */

LOCAL_INLINE uint8 predict_ToothTimeout (uint16 ctInc)
{
    sint32 tiPer[NUMTEETHTIMOUT]       = {0L};      // tooth/increment time
    sint32 tiToothPer[NUMTEETHTIMOUT]  = {0L};      // tooth/increment time
    sint16 idxTmp         = 0;                      // temporary index of hardware buffer
    uint16 ctTmp          = 0;                      // temporary tooth/increment counter
    uint8  retval         = NONEWTOOTH_TIMEOUT;     // max timeout
    uint8  ctArray        = 0;                      // counter for array index for copy
    bool   bGapCor        = FALSE;                   // gap tooth times corrected


    if (EpmHCrS_GetBufNumPerRaw(NUMTEETHTIMOUT, &tiPer[0], &idxTmp, &ctTmp) != EPMHCRS_ERROR)
    {
        // go through toothtime array
        for (ctArray = 0; ctArray < NUMTEETHTIMOUT; ctArray ++)
        {
            // check if gap is already corrected
            if (SrvB_GetBit((uint32)tiPer[ctArray],EPMHCRS_SIGBUFGAP_POS))
            {
                bGapCor = TRUE;
            }
            // copy tooth times into array
            tiToothPer[ctArray] = (sint32)((uint32) tiPer[ctArray] & EPMHCRS_SIGBUF_TIMAX);
            #if (EPM_MEASURE_SY > 0)
            // write measurement-point
            EpmRRS_tiToothPerDGI_mp[ctArray] = tiToothPer[ctArray];
            #endif
        }
        // if gap tooth time is inbetween the fetched tooth times
        // and gap tooth time is not corrected, then prediction of tooth timout
        // would be wrong. Use max timout then.
        if ((   ((ctInc >= (INCGAPONE - 4)) && (ctInc <= (INCGAPONE + 4)))
            || ((ctInc >= (INCGAPTWO - 4)) && (ctInc <= (INCGAPTWO + 4))))
            && (!bGapCor)
           )
        {
            retval = EpmRRS_tiMaxToothTime_C;
        }
        else
        {
            retval = extrapol_toothtime (&tiToothPer[0]);
        }
    }
    // no valid tooth times in buffer -> no prediction of tooth timeout possible
    else
    {
        retval = EpmRRS_tiMaxToothTime_C;
    }
    // if last tooth before gap (forward or backward) then use max timeout
    if((ctInc == (INCGAPONE - 1)) || (ctInc == (INCGAPONE + 1))
       || (ctInc == (INCGAPTWO - 1)) || (ctInc == (INCGAPTWO + 1))
       #if (EPMHCRS_NUMGAP == 2)
       // two gaps on crankshaft wheel
       ||(ctInc == (INCGAPTHREE - 1))
       ||(ctInc == (INCGAPTHREE + 1))
       ||(ctInc == (INCGAPFOUR - 1))
       ||(ctInc == (INCGAPFOUR + 1))
       #endif
       )
    {
        retval = EpmRRS_tiMaxToothTime_C;
    }
    return (retval);
}
#endif // #endif ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))



#if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
/*
 ***************************************************************************************************
 *
 ***************************************************************************************************
 */

LOCAL_INLINE uint8 extrapol_toothtime (const sint32* tiToothPer)
{
    sint32  tiDiff_1    = 0;
    sint32  tiDiff_2    = 0;
    sint32  tiSum       = 0;
    sint32  tiFacExTTime_1    = 0;
    sint32  tiFacExTTime_2    = 0;


    sint16  expolquad        = NONEWTOOTH_TIMEOUT;     // max timeout
    sint16  expollin         = NONEWTOOTH_TIMEOUT;     // max timeout
    sint16  expolmax         = NONEWTOOTH_TIMEOUT;     // max timeout
    uint8   retval           = NONEWTOOTH_TIMEOUT;     // max timeout


    tiDiff_1 = SrvB_Sub32(tiToothPer[0], tiToothPer[1]);
    tiDiff_2 = SrvB_Sub32(tiToothPer[1], tiToothPer[2]);

    tiFacExTTime_1 = SrvB_Mul32 ((sint32)(EpmRRS_facExTTime_CA[0]),tiDiff_1);
    tiFacExTTime_2 = SrvB_Mul32 ((sint32)(EpmRRS_facExTTime_CA[1]),tiDiff_2);

    // quantization of EpmRRS_facExTTime_CA in 16L
    tiSum = SrvB_Div32 ( (SrvB_Add32(tiFacExTTime_1,tiFacExTTime_2)), 16);
    tiSum = SrvB_Add32(tiToothPer[0],tiSum);

    expolquad = SrvB_Div16 (tiSum,1000L);       // change of unity from us in ms

    /* second formula for extrapolating tooth times in case of falling tooth times
       this is a linear extrapolation */
    expollin = SrvB_MulDiv16((sint32)EpmRRS_facExTTime_CA[2], tiToothPer[0], 16000L);
    // use max value of both formulas
    expolmax = SrvB_Max_S16(expolquad, expollin);
    // quantisation in 1/10 ms and round up one increment
    expolmax = SrvB_Add16(SrvB_Div16(expolmax, 10L), 1L);
    #if (EPM_MEASURE_SY > 0)
    // write measurement-points
    expolquad_mp = expolquad;
    expollin_mp = expollin;
    expolmax_mp = expolmax;
    #endif
    // limit retval because formulas could give unplausible values for some tooth times
    retval = (uint8)SrvB_RangeLimiter_S16(expolmax, (sint16)EpmRRS_tiMinToothTime_C, (sint16)EpmRRS_tiMaxToothTime_C);
    return (retval);
}
#endif // #endif ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
