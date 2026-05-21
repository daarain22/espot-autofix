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

#include "common.h"
#include "rba_BswSrv.h"  /* needed to use nops and locks */
/* Prototype IgnH */

#include "ignh.h"
#include "ignh.d"

#include "rba_Gtm.h"
#include "rba_Reg.h"
#include RBA_REG_GTM_H
#include "mcu.h"

#include "epm_pub.h"

#include "Bfx.h"
#include "Mfx.h"
#include "ignh_auxgtm.h"
#include "ignh_prot.h"
#include "cdshdg_gtmlib_prot.h"

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ((defined(MSI_TMPR_SY)) && (MSI_TMPR_SY > 0))
    #include "ignclps_tmpr.h"
#endif

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( ((defined(IGNARCDURMONI_SY)) && (IGNARCDURMONI_SY > 0)) ||        \
      ((defined(IGNCLMPVLTGDURMON_SC)) && (IGNCLMPVLTGDURMON_SC > 0)) )
#include "igncl_plsdurnmon.h"
#endif

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ((defined(SY_DIGBT)) && (SY_DIGBT == 5u))
#include "ign_igbtdiag.h"
#include "ign_igbtdiag_auxgtm.h"
#endif

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if (( defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) ) || ( defined(MDG1_SYNOPSYS) ))
#include "CDrvTst.h"
#endif

#if defined(MDG1_SYNOPSYS)
#include "tspi.h"
#include RBA_REG_STM_H
#endif
/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
void IgnH_Test(void);
#endif

#define IGNH_EPM_PHIMAX (EPM_PHIMAX_SY+1)
#define IGNH_EPM_PHIFUTUREMAX 0x003fffff     /* angle difference to set up not-immediate angle match */
/* EPMSRV_CNVINC2AG(1) returns angle of one increment in angle clock units */
#define IGNH_EPMPHIINC (EPMSRV_CNVINC2AG(1u))

#if (IGNH_PIN_ACTIVE == 1u)
#define IGNH_PAS_OUTLVL CDSHDG_GTMLIB_OUTLVL_LOW
#define IGNH_ACT_OUTLVL CDSHDG_GTMLIB_OUTLVL_HIGH
#elif (IGNH_PIN_ACTIVE == 0u)
#define IGNH_PAS_OUTLVL CDSHDG_GTMLIB_OUTLVL_HIGH
#define IGNH_ACT_OUTLVL CDSHDG_GTMLIB_OUTLVL_LOW
#else
#error "IGNH_PIN_ACTIVE is wrongly set"
#endif

#define IGNH_DWL_100PERC 200u   /* Dwell time percentage 100% value */


/* Flags are always set in process call [IgnH_ChlStopImm or IgnH_ChlSetData] and cleared in ISR or vice versa.
   To avoid RMW conflicts, use boolean, which can be set/cleared atomically. */
static volatile boolean IgnH_ChlStarted_flg[IGNH_NUM_CHLS];
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLSTARTED_SET(chl) (IgnH_ChlStarted_flg[(chl)] = TRUE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLSTARTED_CLR(chl) (IgnH_ChlStarted_flg[(chl)] = FALSE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLSTARTED_TST(chl) (IgnH_ChlStarted_flg[(chl)])

static volatile boolean IgnH_ChlMOTPassed_flg[IGNH_NUM_CHLS];
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLMOTPASSED_SET(chl) (IgnH_ChlMOTPassed_flg[(chl)] = TRUE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLMOTPASSED_CLR(chl) (IgnH_ChlMOTPassed_flg[(chl)] = FALSE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLMOTPASSED_TST(chl) (IgnH_ChlMOTPassed_flg[(chl)])

static volatile boolean IgnH_ChlTrig_flg[IGNH_NUM_CHLS];
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLTRIG_SET(chl) (IgnH_ChlTrig_flg[(chl)] = TRUE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLTRIG_CLR(chl) (IgnH_ChlTrig_flg[(chl)] = FALSE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLTRIG_TST(chl) (IgnH_ChlTrig_flg[(chl)])

static volatile boolean IgnH_ChlStop_flg[IGNH_NUM_CHLS];
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLSTOP_SET(chl) (IgnH_ChlStop_flg[(chl)] = TRUE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLSTOP_CLR(chl) (IgnH_ChlStop_flg[(chl)] = FALSE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLSTOP_TST(chl) (IgnH_ChlStop_flg[(chl)])

static volatile boolean IgnH_ChlIni_flg[IGNH_NUM_CHLS];
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLINI_SET(chl) (IgnH_ChlIni_flg[(chl)] = TRUE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLINI_CLR(chl) (IgnH_ChlIni_flg[(chl)] = FALSE)
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_CHLINI_TST(chl) (IgnH_ChlIni_flg[(chl)])



/* channel specific private lock; #channel <-> #bit */
static volatile uint8 IgnH_ChlLock;

/* measurement variables of the GTM global time bases [for the debugger] */
static uint32 IgnH_gtm_TB1;

#ifdef MDG1_SYNOPSYS
uint32 IgnH_stm_Timestamp;
#endif

/* System runtime load and ignh runtime dependent settings. Be careful with changes! */
#define IGNH_WAITNOPS 50            /* Number of nops in wait loops to avoid heavy bus load on polling system timer.
                                       With 200MHz [peripheral core] one nop is 5ns; with 300MHz 3.333ns. */
#define IGNH_TIMEOUT_WAITMCS 4      /* Timeout in us for wait loops, e.g. to finish a MCS sequence event.
                                       2us for ARU latency + 2us for event execution. */
#define IGNH_TIMEOUT_WAITISR 200    /* Timeout in us for wait loops, e.g. to finish an ISR [IgnH_ChlStop].
                                       Depends on system latency - i.e. runtime load!
                                       This value implies an ISR priority setting to guarantee this deadline.
                                       WCET(IgnH_ChlStopImmDo_inl) = 3us. */

/* Guard angle/time for ATOM compare register update from CPU.
   If we are closer than this guard time, CPU write is in danger to coincide with HW ATOM event,
   i.e. to write on a locked CMx. */
#define IGNH_GUARD_AG (IGNH_EPMPHIINC>>1u)  /* Guard angle 1/2 increment:
                                               Be aware this parameter must be adapted to IgnH_ChlSetData WCET and to
                                               GTM clock!
                                               If angle clock is bursting @ 100MHz, this covers ~1.36us time interval
                                               with 273 ticks/increment. */
#define IGNH_GUARD_TI 25u                   /* Guard time 10us [in TBU_TS0 ticks of 400ns] */
/*************************************************************************************/

#define IGNH_CHLDATA_T_MSBYTE_MSK 0xff000000 /* most significant byte mask of 24bit value placed in an 32bit location */

IgnH_ChlRes_t IgnH_ChlRes[IGNH_NUM_CHLS];    /* IgnH channel specific resources */

/* variable channel data. To be allocated in RAM. */
typedef struct IgnH_ChlData_s
{
    uint32 IA;                   /* ignition angle or delay time [dep. on mode] */
    uint32 IAMax;                /* max. ignition angle */
    uint32 DwT;                  /* dwell time */
    uint32 FSPT;                 /* follow up sparks pause time */
    uint32 FSDwT;                /* follow up sparks dwell time */
    uint32 MinOffT;              /* minimum off time */
    uint32 TStmpIgn;             /* reference time stamp for min. off time - to be removed ..*/
    uint32 TStmpMOT;             /* target time stamp for min. off time */
    uint32 AgStrt0;              /* currently calculated start angle - to be removed ... */
    uint32 AgStrt1;              /* currently calculated aux. interrupt angle - to be removed ... */
    uint16 Cnt;                  /* ignition counter */
    uint8 NOFS;                  /* number of follow up pulses */
    uint8 DwTmin;                /* minimum dwelltime factor in 0.5% quantization */
    uint8 DwTmax;                /* maximum dwelltime factor in 0.5% quantization */
    uint8 DwTThd;                /* dwell continuation threshold in 0.5% quantization */
    IgnH_DrvMode_t mode;         /* channel mode of operation */
} IgnH_ChlData_t;

static IgnH_ChlData_t IgnH_ChlData[IGNH_NUM_CHLS];   /* IgnH channel work data */

/* timeout error flags */
#define IGNH_CHLSTOP_ERR   0x0001
#define IGNH_STRTDWL_ERR   0x0002
#define IGNH_MCSRESET_ERR  0x0004
#define IGNH_STRTATOM_ERR  0x0008
#define IGNH_STRTUP_ERR    0x0010
static uint32 IgnH_ChlErrNo[IGNH_NUM_CHLS];          /* IgnH channel error flags */

#define IGNH_TIINCPER_ERR  0x0080;
static uint32 IgnH_tiIncPerAvrg;

/* Make an index from a MCS-RAM offset address plsdata_p. */
LOCAL_INLINE uint8 IgnH_MakeSeqIdx(const uint8 chl);
LOCAL_INLINE uint8 IgnH_MakeSeqIdx(const uint8 chl)
{
    uint32 IgnH_BaseAdr;
    uint32 IgnH_CurrAdr;
    uint8 MCSNo;
    uint8 idx;

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    /* MISRA RULE 11.4 VIOLATION:
       Pointer cast is necessary to get suitable offset address as a number. */
    IgnH_BaseAdr = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].Seq_p->seq[0]), MCSNo);
    IgnH_CurrAdr = CdShdg_GtmLib_Get24((uint32)IgnH_ChlRes[chl].ChlMCSRam_p->Data.plsdata_p);
    idx = (uint8)((IgnH_CurrAdr - IgnH_BaseAdr) / sizeof(IgnH_Event_t));
    return((idx < IGNH_SEQLENGTH) ? idx : IGNH_SEQLENGTH);
}


/* Make an index from a MCS-RAM offset address plsdata_p.
   Shorter version with one peripheral access less. */
LOCAL_INLINE uint8 IgnH_MakeSeqIdxShrt(const uint8 chl, const uint32 baseadr);
LOCAL_INLINE uint8 IgnH_MakeSeqIdxShrt(const uint8 chl, const uint32 baseadr)
{
    uint32 IgnH_CurrAdr;
    uint8 idx;

    IgnH_CurrAdr = CdShdg_GtmLib_Get24((uint32)IgnH_ChlRes[chl].ChlMCSRam_p->Data.plsdata_p);
    idx = (uint8)((IgnH_CurrAdr - baseadr) / sizeof(IgnH_Event_t));
    return((idx < IGNH_SEQLENGTH) ? idx : IGNH_SEQLENGTH);
}


/* Make an index from MCS-RAM TStmps buffer offset address storeactdata_p. */
LOCAL_INLINE uint8 IgnH_MakeTStmpsIdx(const uint8 chl);
LOCAL_INLINE uint8 IgnH_MakeTStmpsIdx(const uint8 chl)
{
    uint32 IgnH_TStmps_BaseAdr;
    uint32 IgnH_TStmps_CurrAdr;
    uint8 idx;

    IgnH_TStmps_BaseAdr = CdShdg_GtmLib_Get24((uint32)IgnH_ChlRes[chl].ChlMCSRam_p->Data.storedata_p);
    /* equivalent: check, what needs less runtime, MCSNo from ChlData */
    /* IgnH_TStmps_BaseAdr = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&IgnH_TStmps[chl], MCSNo); */

    IgnH_TStmps_CurrAdr = CdShdg_GtmLib_Get24((uint32)IgnH_ChlRes[chl].ChlMCSRam_p->MCSWrkData.storeactdata_p);
    /* get index of storedata currently written by MCS routine <-- last index of TStmps */
    idx = (uint8)((IgnH_TStmps_CurrAdr - IgnH_TStmps_BaseAdr) / sizeof(IgnH_TStmps_t));
    return(idx);
}


/* Compare two 24bit values. Difference of the two input values must not exceed 0x7fffff!
   Values to be compared must be subtracted: If sign bit (bit #23) is set (negative), then
   first value is less than second value with respect to one half of the full 24bit range.
   Takes into account 2^24 modulo overflow. Returns TRUE, if x is less than y. */
LOCAL_INLINE boolean IgnH_isLess24bit(uint32 x, uint32 y);
LOCAL_INLINE boolean IgnH_isLess24bit(uint32 x, uint32 y)
{
    return((boolean)(((x-y) & IGNH_24BITS_SIGNBIT_MSK) == IGNH_24BITS_SIGNBIT_MSK));
}


/* Trigger a forced interrupt on ATOM of ignition chl.
   Bitmask ccu selects if CC0 or CCU1 or both [1 or 2 or 3] are to be triggered. */
LOCAL_INLINE void IgnH_ForceATOMInt(const uint8 chl, const uint8 ccu);
LOCAL_INLINE void IgnH_ForceATOMInt(const uint8 chl, const uint8 ccu)
{
    uint8 ATOMNo;
    uint8 ATOMCh;
    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    /* Since Bsw macro rba_Gtm_(Un)lockForcint writes a global GTM register GTM.CTRL RFPROT that can be written by
       any core, we need the lock here.
       RFPROT can be globally set unlocked [Bsw configuration RBA_GTM_FORCINT == STD_ON]. Then the lock is not
       necessary and rba_Gtm_(Un)lockForcint expands empty. */
#if (RBA_GTM_FORCINT == STD_OFF)
    RBA_BSWSRV_GET_LOCK_COMMON();
#endif
    /* IGNORE RULE 2895: Raised by Bsw macro; works as intended. */
    rba_Gtm_UnlockForcint();
    GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_FORCINT = ccu;
    rba_Gtm_LockForcint();
#if (RBA_GTM_FORCINT == STD_OFF)
    /* IGNORE RULE 2743: Raised by Bsw macro; works as intended. */
    RBA_BSWSRV_RELEASE_LOCK_COMMON();
#endif
}


LOCAL_INLINE IgnH_DrvMode_t IgnH_ChlGetMode_inl(const uint8 chl);
LOCAL_INLINE IgnH_DrvMode_t IgnH_ChlGetMode_inl(const uint8 chl)
{
    return(IgnH_ChlData[chl].mode);
}

IgnH_DrvMode_t IgnH_ChlGetMode(const uint8 chl)
{
    return(IgnH_ChlGetMode_inl(chl));
}

/* Make partial dwell time [in TBU_CH0 units] from percent ratio [0.5% quant.] and
   mininum dwell time. Maximum dt = 0x00ffffff [24bit]. */
LOCAL_INLINE uint32 IgnH_ChlCalcPartDT(const uint8 percdwl, const uint32 dt);
LOCAL_INLINE uint32 IgnH_ChlCalcPartDT(const uint8 percdwl, const uint32 dt)
{
    return((dt * percdwl) / IGNH_DWL_100PERC);
}


LOCAL_INLINE void IgnH_ChlStopImmDo_inl(const uint8 chl);
LOCAL_INLINE void IgnH_ChlStopImmDo_inl(const uint8 chl)
{
    uint32 agti_guard;
    uint32 agti_now;
    uint32 baseadr;
    uint32 elapseddwell;
    uint32 dt = IgnH_ChlData[chl].DwT;
    uint32 tiPercDwellThd;
    uint8 MCS_SeqIdx;
    boolean dwlstop_flg = TRUE;

    /* MISRA RULE 11.4 VIOLATION:
       Pointer cast is necessary to get suitable offset address as a number. */
    baseadr = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].Seq_p->seq[0]), IgnH_ChlRes[chl].MCSNo);
    MCS_SeqIdx = IgnH_MakeSeqIdxShrt(chl, baseadr);
    /* to be skipped in case of DwTThd=100% [from IgnDD_tiPercDwellThd_C] */
    if ((IgnH_ChlData[chl].DwTThd < IGNH_DWL_100PERC) && (MCS_SeqIdx == IGNH_DWLMIN))
    {
        agti_now = rba_Gtm_GetTbuTs0();
        /* IgnH_ChlRes[chl].TStmps[0].time holds timestamp of leading pulse edge.
           Need to mask lower 24bits of subtraction result to account for overflow. */
        elapseddwell = CdShdg_GtmLib_Get24(agti_now - IgnH_ChlRes[chl].TStmps[0].time);
        tiPercDwellThd = IgnH_ChlCalcPartDT(IgnH_ChlData[chl].DwTThd, dt);
        if (tiPercDwellThd < elapseddwell)
        {
            /* minimum partial dwell time */
            dt = IgnH_ChlCalcPartDT(IgnH_ChlData[chl].DwTmin, dt);
            /* Let dwell period finish with regular dwell time.
               Therefore set IADWLMAX, FUPAUSE to skip mode; repeat counter to 0 and use FUDWL to make the
               rest of the dwell time. */
            /* In case tiPercDwellThd is very small or 0, we could enter this block, while MCS is running its
               STRTDWL -> DWLMIN transition. Since we only modify sequence elements after DWLMIN this is not
               in danger, if DWLMIN time is longer than the runtime of this block. */
            IgnH_ChlSetEvtParEvn_RPT_FU(chl, 0);
            IgnH_ChlSetEvtDo(chl, IGNH_IADWLMAX, FALSE);
            IgnH_ChlSetEvtDo(chl, IGNH_FUPAUSE, FALSE);
            IgnH_ChlRes[chl].ChlMCSRam_p->Data.cntrpt = 0;
            IgnH_ChlSetEvtParEvn_FUDWL(chl, dt);
            IgnH_ChlSetEvtDo(chl, IGNH_FUDWL, TRUE);

            {
                /* Prevent CPU actions from being coincident with end of a MCS state.
                   Therefore keep a safe guard distance from expected MCS activity by reading a consistent pair of
                   {compare value; state [plsdata_ptr]} and comparison of current time/angle against compare value. */
                uint8 ATOMNo;
                uint8 ATOMCh;
                ATOMNo = IgnH_ChlRes[chl].ATOMNo;
                ATOMCh = IgnH_ChlRes[chl].ATOMCh;
                IGNH_DI;
                /* Following code sequence must be executed uninteruptibly to ensure fixed upper bound of runtime.
                 * **************************************************************************************************/
                /* ATOM in time compare mode - get time compare match value */
                agti_guard = GTM.ATOM[ATOMNo].CH[ATOMCh].CM0 - IGNH_GUARD_TI;
                RBA_BSWSRV_SET_SEQUENCE_POINT();  /* force MCS_SeqIdx to be set again ... */
                /* In a running MCS sequence state, on transition to the next sequence state after match event,
                   MCS sequence state will surely be incremented before next compare value is sent to ATOM CMx.
                   Therefore, if we first read current ATOM compare value CMx and then read the sequence index,
                   we can conclude that this CMx value refers to sequence state just read.
                   Right at start of a MCS state, we could see the old compare value of predecessor state and the
                   new state: in this case compare value must be in the past, so the guard interval check will
                   fail, i.e. "do nothing". */
                MCS_SeqIdx = IgnH_MakeSeqIdxShrt(chl, baseadr);
                RBA_BSWSRV_SET_SEQUENCE_POINT();
                agti_now = rba_Gtm_GetTbuTs0();
                /* MISRA RULE 12.4 VIOLATION: Don't need side effects of function call, if left condition is false. */
                if ((MCS_SeqIdx == IGNH_DWLMIN) && (IgnH_isLess24bit(agti_now, agti_guard)))
                {
                    /* don't touch; let pulse run until TDwl_min */
                    dwlstop_flg = FALSE;
                }
                /***************************************************************************************************/
                /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT().
                   Works as expected. */
                IGNH_EI;
                IGNH_CHLINI_CLR(chl);
            }
        }
    }

    if (dwlstop_flg)
    {
        uint8 MCSNo;
        uint8 MCSCh;
        MCSNo = IgnH_ChlRes[chl].MCSNo;
        MCSCh = IgnH_ChlRes[chl].MCSCh;
        /* 1st action - stop + reset ATOM to achieve save output state ... */
        /* reset ATOM state; restore SL immediately after disabling the output; disable ATOM-IR */
        IgnH_ChlResetATOM(chl);
        /* stop MCS chl program */
        IgnH_ChlMcsResetChl(chl);
        /* cancel pending MCS interrupts */
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        /* disable MCS CHL interrupt */
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_DIS_MCS;
        IgnH_ChlStartATOM(chl);
        IGNH_CHLINI_SET(chl);
    }
}


/* Set dwell time, follow-up pulse and IAMAX sequence parameters */
LOCAL_INLINE void IgnH_ChlSetSequence(const uint8 chl, const uint32 dt);
LOCAL_INLINE void IgnH_ChlSetSequence(const uint8 chl, const uint32 dt)
{
    uint32 dt_limit;
    uint32 fspt;
    uint32 fsdt;
    uint32 iamax;
    uint8 nofs;

    /* minimum dwell time */
    dt_limit = IgnH_ChlCalcPartDT(IgnH_ChlData[chl].DwTmin, dt);
    IgnH_ChlSetEvtParEven(chl, IGNH_DWLMIN, (dt - dt_limit));
    nofs = IgnH_ChlData[chl].NOFS;
    fspt= IgnH_ChlData[chl].FSPT;
    fsdt= IgnH_ChlData[chl].FSDwT;
    /* calculate compare values and set the sequence parameters ... */
    if (IgnH_ChlGetMode_inl(chl) == IGNH_DRV_NORMAL)
    {
        /* rest of dwell period after min. dwell = maximum dwell time - minimum dwell time */
        dt_limit = IgnH_ChlCalcPartDT(IgnH_ChlData[chl].DwTmax, dt) + dt_limit;
        iamax = IgnH_ChlData[chl].IAMax;
        IgnH_ChlSetEvtParOdd(chl, IGNH_DWLMIN, iamax);
        IgnH_ChlSetEvtParOdd(chl, IGNH_IAMAX, iamax);
        IgnH_ChlSetEvtParOdd(chl, IGNH_FUPAUSE, iamax);
        IgnH_ChlSetEvtParOdd(chl, IGNH_FUDWL, iamax);
    }
    else
    {
        /* IGNH_DRV_DIRECT; dt_limit = rest to get nominal dwell time */
        iamax = dt_limit + (nofs * (fspt + fsdt));
        IgnH_ChlSetEvtParEven(chl, IGNH_IAMAX, iamax);  /* iamax holds a time here */
    }
    IgnH_ChlSetEvtParEven(chl, IGNH_IADWLMAX, dt_limit);

    if (nofs > 0u)
    {
        /* execute follow-up pulse events */
        IgnH_ChlSetEvtParEven(chl, IGNH_FUPAUSE, fspt);
        IgnH_ChlSetEvtParEven(chl, IGNH_FUDWL, fsdt);
        IgnH_ChlSetEvtParEven(chl, IGNH_RPT_FU, nofs);
        IgnH_ChlSetEvtDo(chl, IGNH_FUDWL, TRUE);
        IgnH_ChlSetEvtDo(chl, IGNH_FUPAUSE, TRUE);
        IgnH_ChlSetEvtDo(chl, IGNH_RPT_FU, TRUE);
        /* reset the repeat counter: can be left >0, if a repetition sequence is aborted. */
        IgnH_ChlRes[chl].ChlMCSRam_p->Data.cntrpt = 0u;
    }
    else
    {
        /* skip all follow-up pulse events */
        IgnH_ChlSetEvtDo(chl, IGNH_FUDWL, FALSE);
        IgnH_ChlSetEvtDo(chl, IGNH_FUPAUSE, FALSE);
        IgnH_ChlSetEvtDo(chl, IGNH_RPT_FU, FALSE);
    }
}







/**
**************************************************************************************************
* Set ignition driver mode of one channel. Stop channel if mode requested is IGNH_DRV_STOP.
*
* To change mode of operation it is necessary that channels are stopped.
*
* \param chl - Channel number.
* \param mode - requested mode of operation from enum "IgnH_DrvMode".
* \retval - E_OK, if no timeout has occurred, E_NOT_OK, if transition is not allowed.
* \seealso enum IgnH_DrvMode
* \usedresources
**************************************************************************************************
*/
uint8 IgnH_ChlSetMode(const uint8 chl, const IgnH_DrvMode_t mode)
{
    IgnH_DrvMode_t from_mode;
    uint8 retval;

    from_mode = IgnH_ChlGetMode_inl(chl);

    if ((mode == IGNH_DRV_STOPPED) || (from_mode == IGNH_DRV_STOPPED))
    {
        uint8 MCSNo;
        uint8 MCSCh;
        uint8 ATOMNo;
        uint8 ATOMCh;

        MCSNo = IgnH_ChlRes[chl].MCSNo;
        MCSCh = IgnH_ChlRes[chl].MCSCh;
        ATOMNo = IgnH_ChlRes[chl].ATOMNo;
        ATOMCh = IgnH_ChlRes[chl].ATOMCh;

#if 0
        /* This commented code for future transitions DIRECT <--> NORMAL */
        if (IgnH_ChlRes[chl].ChlMCSRam_p->Data.eventctr <= IGNH_STDWL)
        {
            IgnH_ChlSetEvtStop(chl, IGNH_STDWL, TRUE);     /* stop sequence after IGNH_STDWL */
        }
        else
        {
            IgnH_ChlSetEvtStop(chl, IGNH_FUDWL, TRUE);     /* stop sequence after IGNH_FUDWL */
            IgnH_ChlSetEvtStop(chl, IGNH_FUPAUSE, TRUE);   /* stop sequence after IGNH_FUPAUSE */
        }
#endif

        switch (mode)
        {
          case IGNH_DRV_DIRECT:
              {
                  /* prepare for time based start of pulse */
                  IgnH_ChlSetEvtStop(chl, IGNH_ITERAG, FALSE);     /* run through ITERAG */
                  IgnH_ChlSetEvtDo(chl, IGNH_ITERAG, FALSE);       /* skip ITERAG */
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].evn = IGNH_EVT_STDWLDIRECT_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].evn = IGNH_EVT_DWLMINDIRECT_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].evn = IGNH_EVT_IADWLMAXDIRECT_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].odd = IGNH_EVT_IADWLMAX_ODD;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].evn = IGNH_EVT_FUPAUSEDIRECT_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].evn = IGNH_EVT_FUDWLDIRECT_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].evn = IGNH_EVT_ENDDIRECT_EVN;
                  IGNH_CHLSTARTED_CLR(chl);
                  IGNH_CHLTRIG_CLR(chl);
                  /* enable MCS CHL interrupt */
                  GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_EN_MCS;
                  /* enable ATOM CCU1 IR to enable Sw triggered start IR from IgnH_ChlSetData */
                  GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC;
                  break;
              }
          case IGNH_DRV_NORMAL:
              {
                  /* prepare for angle based start of pulse */
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].evn = IGNH_EVT_ITERAG_EVN;   /* restore sequence stop */
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].odd = IGNH_EVT_ITERAG_ODD;   /* restore sequence do */
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].evn = IGNH_EVT_STDWL_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].evn = IGNH_EVT_DWLMIN_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].evn = IGNH_EVT_IADWLMAX_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].odd = IGNH_EVT_IADWLMAX_ODD;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].evn = IGNH_EVT_FUPAUSE_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].evn = IGNH_EVT_FUDWL_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].evn = IGNH_EVT_IAMAX_EVN;
                  IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].odd = IGNH_EVT_IAMAX_ODD;
                  IGNH_CHLSTARTED_CLR(chl);
                  IGNH_CHLTRIG_CLR(chl);
                  /* enable ATOM and MCS CHL interrupt */
                  GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_EN_MCS;
                  GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC;
                  break;
              }
          case IGNH_DRV_STOPPED:
          default:
              {
                  /* ATOM OUTEN disabled to set output state immediately */
                  IgnH_ChlStopImm(chl);
                  /* Timeout: wait for STOP IR to finish ...; */
                  {
                      sint32 timeout;
                      boolean timeout_flg;
                      timeout = (sint32)Mcu_Rb_GetSysTicks() + (sint32)MCU_RB_US_TO_TIM0TICKS(IGNH_TIMEOUT_WAITISR);
                      timeout_flg = TRUE;
                      while ((IGNH_CHLSTOP_TST(chl)) && timeout_flg)
                      {
                          uint32 i;
                          /* Wait some nops to avoid heavy bus load by continuously polling system timer!
                             [Recommended by CDG-SMT/ESA1 - Hartl] */
                          for(i=0u; i<IGNH_WAITNOPS; i++)
                          {
                              RBA_BSWSRV_NOP();
                          }
                          timeout_flg = (boolean)(((sint32)Mcu_Rb_GetSysTicks() - timeout) < 0);
                      }
                      if (!timeout_flg)
                      {
                          IgnH_ChlErrNo[chl] |= IGNH_CHLSTOP_ERR;
                      }
                  }
                  break;
              }
        };
        IgnH_ChlData[chl].mode = mode;
        retval = E_OK;
    }
    else
    {
        retval = E_NOT_OK;
    }
    return(retval);
}



/*
 *
 **************************************************************************************************
 * Set ignition driver mode of operation for all channels simultaneously. Stop all channels if
 * mode requested is IGNH_DRV_STOPPED.
 *
 * To change mode of operation it is necessary that all channels are stopped.
 * \param mode - requested mode of operation from enum "IgnH_DrvMode".
 * \retval - E_OK, if no timeout has occurred, E_NO_OK, if timeout has occurred.
 * \seealso enum IgnH_DrvMode
 * \usedresources
 **************************************************************************************************
 */
uint8 IgnH_DrvSetMode(const IgnH_DrvMode_t mode)
{
    uint8 chl;
    uint8 retval;

    retval = E_OK;
    for (chl=0; chl < IGNH_NUM_USED_CHLS; chl++)
    {
        uint8 ret;
        ret = IgnH_ChlSetMode(chl, mode);
        if (ret != E_OK)
        {
            retval = ret;
        }
    }
    return (retval);
}



void IgnH_DrvCheckMOT(void)
{
    uint8 chl;

    for(chl=0; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        if (!IGNH_CHLMOTPASSED_TST(chl))
        {
            if (IgnH_isLess24bit(CdShdg_GtmLib_Get24(IgnH_ChlData[chl].TStmpMOT), rba_Gtm_GetTbuTs0()))
            {
                /* min.-off interval has already passed, min.-off state can be skipped */
                IGNH_CHLMOTPASSED_SET(chl);
            }
        }

        if (IGNH_CHLSTARTED_TST(chl))
        {
            if (IgnH_isLess24bit((IgnH_ChlData[chl].AgStrt0 + IGNH_EPM_PHIMAX), EpmHCrS_GetAngleCnt))
            {
                IGNH_CHLSTARTED_CLR(chl);
                IgnH_ChlErrNo[chl] |= IGNH_STRTUP_ERR;
            }
        }
    }
#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif
}




uint16 IgnH_ChlGetIgnCtr(const uint8 chl)
{
    return(IgnH_ChlData[chl].Cnt);
}


uint16 IgnH_DrvGetIgnCtr(void)
{
    uint8 chl;
    uint16 retval;
    retval = 0u;
    for (chl=0; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        retval = retval + IgnH_ChlGetIgnCtr(chl);
    }
    return(retval);
}



uint16 IgnH_DrvGetStartDwellCtr(void)
{
    return(IgnH_DrvGetIgnCtr());
}



/* IgnH IR service */
/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( ((!defined(IGNARCDURMONI_SY)) || ((defined(IGNARCDURMONI_SY)) && (IGNARCDURMONI_SY == 0))) && \
      ((!defined(IGNCLMPVLTGDURMON_SC)) || ((defined(IGNCLMPVLTGDURMON_SC)) && (IGNCLMPVLTGDURMON_SC == 0))) && \
      ((!defined(SY_DIGBT)) || ((defined(SY_DIGBT)) && (SY_DIGBT != 5u))) )

/* w/o ISRs hooked for spark duration or clamp diagnosis or for (SY_DIGBT != 5) */
void IgnH_ChlIsr(const uint8 chl)
{
    if (IgnH_ChlRes[chl].ChlMCSRam_p->Data.irstate == 3u)
    {
        /* end of main pulse */
        IgnH_ChlIgnCtrIsr(chl);
    }
    else if (IgnH_ChlRes[chl].ChlMCSRam_p->Data.irstate > 3u)
    {
        /* end of all pulse train / sequence */
#if ((defined(MSI_TMPR_SY)) && (MSI_TMPR_SY > 0))
		/* If temperature monitoring for MSI coil is activated, send the SPI sequence to request the temperature
		   information from CK200 registers */
		IgnClPs_Tmpr_StrtSeqTx_ISR(chl);
#endif
		IgnH_ChlEndSeqIsr(chl);
    }
    else
    {
        /* start of main pulse */
    }
}

#else

/* with ISRs for spark duration or clamp diagnosis or shunt diagnosis */
void IgnH_ChlIsr(const uint8 chl)
{
    if (IgnH_ChlRes[chl].ChlMCSRam_p->Data.irstate == 3u)
    {
        /* end of main pulse */
        IgnH_ChlIgnCtrIsr(chl);
    }
    else if (IgnH_ChlRes[chl].ChlMCSRam_p->Data.irstate > 3u)
    {
        /* end of all pulse train / sequence */
        IgnH_ChlEndSeqIsr(chl);
#if (defined(SY_DIGBT) && (SY_DIGBT == 5u))
        IgbtDiag_IgnEvntEndProc(chl);
#endif
    }
    else
    {
        /* start of main pulse */
#if (defined(IGNARCDURMONI_SY) && (IGNARCDURMONI_SY > 0))
        IgnCl_PlsDurnMon_ProcDat(chl, IGNCL_SPRKMON);
#endif
#if (defined(IGNCLMPVLTGDURMON_SC) && (IGNCLMPVLTGDURMON_SC > 0))
        IgnCl_PlsDurnMon_ProcDat(chl, IGNCL_CLMPMON);
#endif
#if (defined(SY_DIGBT) && (SY_DIGBT == 5u))
        IgbtDiag_EvntEnableProc(chl);
#endif
    }
}
#endif

/* IgnH counter increment IR service */
void IgnH_ChlIgnCtrIsr(const uint8 chl)
{
    IgnH_ChlData[chl].Cnt++;              /* increment ignition counter */
}

/* IgnH end sequence IR service */
void IgnH_ChlEndSeqIsr(const uint8 chl)
{
    uint32 TStmp;
    uint8 idx;
    uint8 MCSNo;
    uint8 MCSCh;

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;

    /* disable MCS CHL interrupt [acknowledges simultaneously] */
    GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_DIS_MCS;

    IgnH_gtm_TB1 = EpmHCrS_GetAngleCnt;     /* get current angle counter value */

    /* get index of last TStmps elements */
    idx = IgnH_MakeTStmpsIdx(chl); /* after last event in sequence TStmps pointer points to [last element + 1]! */
    TStmp = CdShdg_GtmLib_Get24(IgnH_ChlRes[chl].TStmps[(idx-2u)].time);   /* main pulse trailing edge time stamp */
    /* capture reference time stamp for min.-off time */
    if (IgnH_ChlData[chl].NOFS > 0)
    {
        uint32 TStmp_FS; /* time stamp of trailing edge of last follow-up pulse */
        /* with normal data setting (IgnH_ChlData[chl].FSPT + IgnH_ChlData[chl].FSDwT) will never
           lead to 24bit overflow in following multiplication. */
        TStmp_FS = TStmp + (IgnH_ChlData[chl].NOFS * (IgnH_ChlData[chl].FSPT + IgnH_ChlData[chl].FSDwT));
        if (IgnH_isLess24bit(TStmp_FS, TStmp))
        {
            TStmp = TStmp_FS;
        }
    }
    /*  reference for min.-off time */
    IgnH_ChlData[chl].TStmpMOT = TStmp + IgnH_ChlData[chl].MinOffT;
    IgnH_ChlData[chl].TStmpIgn = TStmp;

    IGNH_CHLMOTPASSED_CLR(chl);
    IGNH_CHLSTARTED_CLR(chl);
}



/* IgnH start dwell increment IR service [triggered by ATOM IR] */
void IgnH_ChlStrtDwlIsr(const uint8 chl, const uint8 stIRCCU0_1)
{
    uint32 start;
    uint32 ag_current;
    PARAM_UNUSED(stIRCCU0_1);

#if 0
    /* Only needed, if MCS-update is enabled! */
    /* Cancel MCS channel pending WURM and wait for channel to terminate its sequence program */
    {
        uint8 ModNo;
        uint8 ModCh;

        ModNo = IgnH_ChlRes[chl].MCSNo;
        ModCh = IgnH_ChlRes[chl].MCSCh;

#if (CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
        GTM.MCS[ModNo].RST = (1u << (RBA_REG_GTM_MCSx_RST_CWT0_POS + ModCh));
#else
        GTM.MCS[ModNo].GC.RST = (1u << (RBA_REG_GTM_MCSx_RST_CWT0_POS + ModCh));
#endif
        while (IgnH_ChlMcsChlisRunning(chl));        /* wait for sequence termination */
    }
#endif
    if (!IGNH_CHLSTOP_TST(chl))
    {
        if (IGNH_CHLTRIG_TST(chl))
        {
            /* this code exec'ed after call to IgnH_ChlSetData */
            uint32 ia = IgnH_ChlData[chl].IA;
            uint32 dt = IgnH_ChlData[chl].DwT;
            uint8 MCSNo = IgnH_ChlRes[chl].MCSNo;

            IgnH_ChlSetSequence(chl, dt);
            /* new ignition parameters passed */
            if (IgnH_ChlGetMode_inl(chl) == IGNH_DRV_NORMAL)
            {
                IgnH_tiIncPerAvrg = (uint32)EpmHCrS_tiIncPerAvrg;

                /* start-dwell angle */
                /* IGNORE RULE 2834: this code is only executed, if Epm is in synced state, in which valid
                       increment times != 0 are returned. */
                /* If increment time is too big, start angle is calculated near ignition angle., i.e.
                       min. dwell time will shift real ignition angle late. */
                start = IgnH_CalcStartAngle(chl, ia, dt, IgnH_tiIncPerAvrg);

                IgnH_ChlData[chl].AgStrt0 = start & IGNH_24BITS_MSK;
                /* immediately update angle sequence parameter in case MCS is before transition to state IGNH_STDWL ... */
                IgnH_ChlSetEvtParOdd(chl, IGNH_STDWL, start);

                /* first iteration angle: start-well angle minus lead angle from table ... */
                start = start - IgnH_TabLookUp((sint32)dt);
                IgnH_ChlData[chl].AgStrt1 = start & IGNH_24BITS_MSK;

                /* Requested ignition angle IA is beyond maximum ignition angle? */
                if (IgnH_isLess24bit(IgnH_ChlData[chl].IAMax, ia))
                {
                    ia = IgnH_ChlData[chl].IAMax;
                }
                IgnH_ChlSetEvtParOdd(chl, IGNH_IADWLMAX, ia);

                IgnH_ChlSetEvtParOdd_ITERAG(chl, start);
            }
            else  /* (IgnH_ChlData[chl].mode == DIRECT) [ISR not exec'ed if mode == STOPPED] */
            {
                {
                    uint8 ModNo;
                    uint8 ModCh;
                    /* disable ATOM interrupt */
                    ModNo = IgnH_ChlRes[chl].ATOMNo;
                    ModCh = IgnH_ChlRes[chl].ATOMCh;
                    /* disable all ATOM-IR, since start IR is now executed */
                    GTM.ATOM[ModNo].CH[ModCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_DIS_CCU0_1TC;
                }
                start = ia;   /* holds time stamp of pulse start now */

                IgnH_ChlSetEvtParEvn_STDWL(chl, start);
            }

            IgnH_ChlSetEvtParEven(chl, IGNH_WAITMOT, IgnH_ChlData[chl].TStmpMOT);

            /* reinit. the work data */
            IgnH_ChlRes[chl].ChlMCSRam_p->Data.eventctr = 0u;
            if (IGNH_CHLMOTPASSED_TST(chl))
            {
                /* MOT already passed; start with state IGNH_ITERAG */
                IgnH_ChlSetEvtDo(chl, IGNH_WAITMOT, FALSE);   /* skip WAITMOT */
            }
            else
            {
                /* MOT not yet passed; start with state IGNH_WAITMOT */
                IgnH_ChlSetEvtDo(chl, IGNH_WAITMOT, TRUE);
            }
            IgnH_ChlRes[chl].ChlMCSRam_p->Data.plsdata_p =
                /* MISRA RULE 11.4 VIOLATION:
                   Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT]), MCSNo);

            IgnH_ChlRes[chl].ChlMCSRam_p->Data.storedata_p =
                /* MISRA RULE 11.4 VIOLATION:
                   Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].TStmps[0]), MCSNo);
            IgnH_ChlMcsRestrtChl(chl);
            IGNH_CHLSTARTED_SET(chl);
            IGNH_CHLTRIG_CLR(chl);
        }
        else
        {
            /* ChlTriggered == FALSE; this code only exec'ed in NORMAL MODE */
            boolean iterag_flg;

            IgnH_tiIncPerAvrg = (uint32)EpmHCrS_tiIncPerAvrg;

            /* ITERAG event interrupt */
            start = IgnH_CalcStartAngle(chl, IgnH_ChlData[chl].IA, IgnH_ChlData[chl].DwT, IgnH_tiIncPerAvrg);
            ag_current = EpmHCrS_GetAngleCnt;
            /* recalculate start dwell angle, if we are not yet in last increment before start dwell */
            if(IgnH_isLess24bit((ag_current + IGNH_EPMPHIINC), start))
            {
                /* bit #24 [24bit sign bit] set:
                   ag_start lies in the future w.r.t TBU_CH1_BASE + PHIINC --> not in the last increment before action */
                start = ag_current + IGNH_EPMPHIINC;   /* setup next event after one increment */
                IgnH_Bfx_PutBitsMask_u32u32u32_inl(&start, IGNH_EVT_ITERAG_ODD, CDSHDG_GTMLIB_EVTDTA_FLGS_MSK);
                iterag_flg = TRUE;
            }
            else
            {
                /* bit #24 [24bit sign bit] not set:
                   ag_start lies in the past w.r.t TBU_CH1_BASE + PHIINC --> last increment before action */
                {
                    uint8 ModNo;
                    uint8 ModCh;
                    /* disable ATOM interrupt */
                    ModNo = IgnH_ChlRes[chl].ATOMNo;
                    ModCh = IgnH_ChlRes[chl].ATOMCh;
                    GTM.ATOM[ModNo].CH[ModCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_DIS_CCU0_1TC;
                }
                /* select sequence with pin action IGNH_STDWL */
                IgnH_Bfx_PutBitsMask_u32u32u32_inl(&start, IGNH_EVT_STDWL_ODD, CDSHDG_GTMLIB_EVTDTA_FLGS_MSK);
                IgnH_ChlData[chl].AgStrt0 = start & IGNH_24BITS_MSK;
                iterag_flg = FALSE;
            }

            /* Timeout: wait for MCS channel to finish ...; */
            {
                sint32 timeout;
                boolean timeout_flg;
                timeout = (sint32)Mcu_Rb_GetSysTicks() + (sint32)MCU_RB_US_TO_TIM0TICKS(IGNH_TIMEOUT_WAITMCS);
                timeout_flg = TRUE;
                while ((IgnH_ChlMcsChlisRunning(chl)) && timeout_flg)
                {
                    uint32 i;
                    /* Wait some nops to avoid heavy bus load by continuously polling system timer!
                       [Recommended by CDG-SMT/ESA1 - Hartl] */
                    for(i=0u; i<IGNH_WAITNOPS; i++)
                    {
                        RBA_BSWSRV_NOP();
                    }
                    timeout_flg = (boolean)(((sint32)Mcu_Rb_GetSysTicks() - timeout) < 0);
                }
                if (!timeout_flg)
                {
                    IgnH_ChlErrNo[chl] |= IGNH_STRTDWL_ERR;
                }
            }
            {
                /* restart the MCS channel */
                IgnH_ChlRes[chl].ChlMCSRam_p->Data.eventctr = 0u;
                {
                    uint8 ModNo;
                    ModNo = IgnH_ChlRes[chl].MCSNo;
                    /* set new compare values */
                    if (iterag_flg)
                    {
                        IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].odd = start;
                        IgnH_ChlSetEvtDo(chl, IGNH_ITERAG, TRUE);

                        IgnH_ChlRes[chl].ChlMCSRam_p->Data.plsdata_p =
                            /* MISRA RULE 11.4 VIOLATION:
                               Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                            CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG]), ModNo);
                    }
                    else
                    {
                        IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].odd = start;
                        IgnH_ChlRes[chl].ChlMCSRam_p->Data.plsdata_p =
                            /* MISRA RULE 11.4 VIOLATION:
                               Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                            CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL]), ModNo);
                    }

                    IgnH_ChlRes[chl].ChlMCSRam_p->Data.storedata_p =
                        /* MISRA RULE11.4 VIOLATION:
                           Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                        CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].TStmps[0]), ModNo);
                }
                IgnH_ChlMcsRestrtChl(chl);
            }
        }
    }
    else
    {
        /* ChlStop == TRUE */
        IgnH_ChlStopImmDo_inl(chl);
        IGNH_CHLSTOP_CLR(chl);
		IGNH_CHLSTARTED_CLR(chl);
    }
}



/* Initialize the resources table after AR post build selection of configuration data  */
void IgnH_InitResourceTable(void)
{
    uint8 chl;
    uint8 ModuleNum;
    uint8 ModuleCh;
    void* tempPntrOut_pst;

    for (chl=0; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        /* Initialize MCS resource numbers */
        /* MISRA RULE 10.1 VIOLATION:
           Non enum argument used to allow for loop over all used channels. Limitation of argument achieved
           by limitation of chl<Epm_numCyl. Bsw ensures that channel number enum is a contiguous block. */
        if (rba_Gtm_GetMcsIdx(rba_Gtm_Mcs_IgnH_Chl00+chl, &ModuleNum, &ModuleCh) == E_OK)
        {
            IgnH_ChlRes[chl].MCSNo = ModuleNum;
            IgnH_ChlRes[chl].MCSCh = ModuleCh;
        }
        else
        {
            IgnH_ChlRes[chl].MCSNo = 0xff;
            IgnH_ChlRes[chl].MCSCh = 0xff;
        }


        /* Initialize MCS RAM pointers */
        /* MISRA RULE 10.1 VIOLATION:
           Non enum argument used to allow for loop over all used channels. Limitation of argument achieved
           by limitation of chl<Epm_numCyl. Bsw ensures that channel number enum is a contiguous block. */
        if (rba_Gtm_GetPtrToMcsVars(rba_Gtm_Mcs_IgnH_Chl00+chl, (void*)&(tempPntrOut_pst)) == E_OK)
        {
            /* MISRA RULE 11.4 VIOLATION:
               Deliberately casted to IgnH pointer type to be able to access values by IgnH structure.
               Bsw returns an unspecific pointer.
               IGNORE RULE 2814:
               NULL pointer dereference prevented by E_OK test on call of rba_Gtm_GetPtrToMcsVars. */
            IgnH_ChlRes[chl].TStmps = (IgnH_TStmps_t *)
                &(((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_capBuf);
            /* MISRA RULE 11.4 VIOLATION:
               Deliberately casted to IgnH pointer type to be able to access values by IgnH structure.
               Bsw returns an unspecific pointer. */
            IgnH_ChlRes[chl].Seq_p = (IgnH_Sequence_t *)
                &(((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_cmdBuf);
            /* MISRA RULE 11.4 VIOLATION:
               Deliberately casted to IgnH pointer type to be able to access values by IgnH structure.
               Bsw returns an unspecific pointer. */
            IgnH_ChlRes[chl].ChlMCSRam_p = (CDShdg_GTMLib_ChlMCSRam_t *)
                &(((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_chanData);

            /* replace with Bsw API when available ... */
            IgnH_ChlRes[chl].MCS = (((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_WrAddr) >> 5;
            IgnH_ChlRes[chl].MCSWrSlot = (uint8)((((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_WrAddr)
                                                 & 0x1f);
            IgnH_ChlRes[chl].ATOM = ((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_RdAddr;
        }
        else
        {
            IgnH_ChlRes[chl].MCS = 0xff;
        }

        /* Initialize Atom resource numbers */
        /* MISRA RULE 10.1 VIOLATION:
           Non enum argument used to allow for loop over all used channels. Limitation of argument achieved
           by limitation of chl<Epm_numCyl. Bsw ensures that channel number enum is a contiguous block. */
        if (rba_Gtm_GetAtomIdx(rba_Gtm_Atom_IgnH_Chl00+chl, &ModuleNum, &ModuleCh) == E_OK)
        {
            IgnH_ChlRes[chl].ATOMNo = ModuleNum;
            IgnH_ChlRes[chl].ATOMCh = ModuleCh;
        }
        else
        {
            IgnH_ChlRes[chl].ATOMNo = 0xff;
            IgnH_ChlRes[chl].ATOMCh = 0xff;
        }
    }
/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
    /* call FCI test function ... */
    IgnH_Test();
#endif
}



void IgnH_Proc_Ini(void)
{
    uint8 chl;

    IgnH_DrvSetMinOffT(0u);

    /* MISRA RULE 16.10 VIOLATION: Return value intentionally not used.
       IGNORE RULE 2996, 2992: Raised by common macro PARAM_UNUSED, works as intended. */
    PARAM_UNUSED(IgnH_DrvSetMode(IGNH_DRV_STOPPED)); /* disable output; reset ATOM channel;
                                                        set SOMC with SL=out active level [--> out=!SL=passive level] */

    for (chl=0; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        uint8 MCSNo;
        uint8 MCSCh;
        uint8 ATOMNo;
        uint8 ATOMCh;

        MCSNo = IgnH_ChlRes[chl].MCSNo;
        MCSCh = IgnH_ChlRes[chl].MCSCh;
        ATOMNo = IgnH_ChlRes[chl].ATOMNo;
        ATOMCh = IgnH_ChlRes[chl].ATOMCh;

        IGNH_CHLMOTPASSED_SET(chl);
        IGNH_CHLSTARTED_CLR(chl);
        IGNH_CHLTRIG_CLR(chl);
        /* IgnH_ChlStop_flg is left cleared by above call of IgnH_DrvSetMode(IGNH_DRV_STOPPED) */

        /* Force 1st pulse train to start w/o min.-off time. */
        IgnH_ChlData[chl].TStmpMOT = rba_Gtm_GetTbuTs0();

        IgnH_ChlData[chl].Cnt = 0u;      /* reset ignition counter */
        IgnH_ChlErrNo[chl] = 0u;

        /* IGNH_CHLINI set/cleared in IgnH_DrvSetMode(IGNH_DRV_STOPPED) called above */
        if(IGNH_CHLINI_TST(chl))
        {
            /* init sequence buffer and MCS RAM data */
            GTM.MCS[MCSNo].CH[MCSCh].R5 =
                /* MISRA RULE 11.4 VIOLATION:
                   Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                (uint32)CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)IgnH_ChlRes[chl].ChlMCSRam_p, MCSNo);
            GTM.MCS[MCSNo].CH[MCSCh].R7 =
                /* MISRA RULE 11.4 VIOLATION:
                   Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                (uint32)CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].ChlMCSRam_p->MCSWrkData.stack), MCSNo);

            IgnH_ChlRes[chl].ChlMCSRam_p->Data.plsdata_p = CdShdg_GtmLib_MakeMCSRamPtr(
                           /* MISRA RULE 11.4 VIOLATION:
                              Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                             (uint32 *)IgnH_ChlRes[chl].Seq_p, MCSNo);
            IgnH_ChlRes[chl].ChlMCSRam_p->Data.storedata_p = CdShdg_GtmLib_MakeMCSRamPtr(
                           /* MISRA RULE 11.4 VIOLATION:
                              Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                             (uint32 *)&(IgnH_ChlRes[chl].TStmps[0]), MCSNo);
            IgnH_ChlRes[chl].ChlMCSRam_p->Data.MCSWrSlot = IgnH_ChlRes[chl].MCSWrSlot;
            IgnH_ChlRes[chl].ChlMCSRam_p->Data.ATOMARUWr_p = IgnH_ChlRes[chl].ATOM;

            /* set up sequence data */
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT].evn = IGNH_EVT_WAITMOT_EVN;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT].odd = IGNH_EVT_WAITMOT_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].evn = IGNH_EVT_ITERAG_EVN;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].odd = IGNH_EVT_ITERAG_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].odd = IGNH_EVT_STDWL_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].odd = IGNH_EVT_DWLMIN_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].odd = IGNH_EVT_IADWLMAX_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].odd = IGNH_EVT_FUPAUSE_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].odd = IGNH_EVT_FUDWL_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_RPT_FU].evn = IGNH_RPT_FU_EVN;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_RPT_FU].odd = IGNH_RPT_FU_ODD;
            IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].odd = IGNH_EVT_IAMAX_ODD;
            /* missing EVN sequence parameters differ from DIRECT to NORMAL mode and are set in IgnH_ChlSetData */
        }
        /* t.b. done by BSW */
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_MODE = CDSHDG_GTMLIB_IRQMODE;
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_MODE = CDSHDG_GTMLIB_IRQMODE;
    }

    /* setup ATOMs */
/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(MDG1_SYNOPSYS) && defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
    TspiHostPrintString("IgnH initialisation finished ... \n");
#endif
}



/* Set IgnH work data */
void IgnH_ChlSetData(const uint8 chl, uint32 ia, const uint32 dt,
                     const uint32 fspt, const uint32 fsdt, const uint16 nofs)
{
    uint8 ATOMNo;
    uint8 ATOMCh;

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;

    /* Update working data buffer.
       No measures for data consistency, since IA supplied from synchro dt, fsdt etc. supplied from 10ms. */
    IgnH_ChlData[chl].IA = ia;     /* holds ign. angle or timestamp of start depending on mode */
    IgnH_ChlData[chl].DwT = dt;
    IgnH_ChlData[chl].FSPT = fspt;
    IgnH_ChlData[chl].FSDwT = fsdt;
    IgnH_ChlData[chl].NOFS = (uint8)nofs;

    if (!IGNH_CHLSTARTED_TST(chl))
    {
        /* enable ATOM interrupt; if already running, must be reenabled, if in state IGNH_STDWL */
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC;
        /* signal software interrupt to start the sequence ... */
        IGNH_CHLTRIG_SET(chl);
        /* force a CCU1 interrupt, since HW interrupt by immediate event is lost due to IR disabled on GTM */
        IgnH_ForceATOMInt(chl, RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC);
    }
    else
    {
        /* Channel already started: stop the running sequence, if pulse is not yet active */
        uint32 agti_guard;
        uint32 agti_now;
        uint32 baseadr;
        uint8 MCS_SeqIdx;
        IgnH_DrvMode_t mode;
        /* If the channel is already running, trigger an interrupt to recalculate and set up iteration or
           start-dwell ... by a late update by CPU with an immediate event (compare value in the past).
           This immediate event also releases the ATOM and makes the MCS channel program terminate. */
        /* Intended as replacement for disabled parameter update in MCS sequence */
        mode = IgnH_ChlGetMode_inl(chl);

        /* MISRA RULE 11.4 VIOLATION:
           Pointer cast is necessary to get suitable offset address as a number. */
        baseadr = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].Seq_p->seq[0]), IgnH_ChlRes[chl].MCSNo);

        /* Read ATOM out level and current CMx value consistently:
           Since we first read CMx and shortly after read ATOM out level, we can conclude that CMx refers to
           the read out level. If CMx is too close or has passed current angle/time, ATOM is close to match or
           has already matched. */
        if (mode == IGNH_DRV_NORMAL)
        {
            IGNH_DI;
            /* Following code sequence must be executed uninteruptibly to ensure fixed upper bound of runtime.
             * **************************************************************************************************/
            /* Measured ~1.3us WCET between reading CMx until writing CMx [Core1 on JDP Dev 4 cut2].
               Guard time or guard angle equivalent time should not be exceeded.
               Otherwise the MCS driven match could occur shortly before and lock write access to CMx.
               This would cause a trap.
               So, CMx is only written, if angle or time have not yet passed (expected match - GUARD). */
            /* ATOM in angle compare mode - get angle compare match value */
            agti_guard = GTM.ATOM[ATOMNo].CH[ATOMCh].CM1 - IGNH_GUARD_AG;  /* CMx volatile */
            /* In a running MCS sequence state, on transition to the next sequence state after match event,
               MCS sequence state will surely be incremented before next compare value is sent to ATOM CMx.
               Therefore, if we first read current ATOM compare value CMx and then read the sequence index,
               we can conclude that this CMx value refers to sequence state just read. */
            MCS_SeqIdx = IgnH_MakeSeqIdxShrt(chl, baseadr);
            RBA_BSWSRV_SET_SEQUENCE_POINT();
            agti_now = EpmHCrS_GetAngleCnt;   /* TBU_CH1_BASE volatile */
            /* If sequence index is <IGNH_STDWL, MCS sequence is not yet started to set the pulse active, i.e.
               sequence is still in state IGNH_ITERAG, which terminates after match. Therefore, we can safely
               decide, whether transition from IGNH_ITERAG --> IGNH_STDWL is still far enough in future to set an
               immediate match by directly writing ATOM CMx register.
               This immediate match will then terminate the running IGNH_ITERAG on MCS. */
            /* MISRA RULE 12.4 VIOLATION: Don't need side effects of function call, if left condition is false. */
            if ((MCS_SeqIdx < IGNH_STDWL) && (IgnH_isLess24bit(agti_now, agti_guard)))
            {
                GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC;
                IGNH_CHLTRIG_SET(chl);            /* signal software interrupt to restart the sequence ... */
                GTM.ATOM[ATOMNo].CH[ATOMCh].CM1 = agti_now;        /* set immediate compare */
            }
            /***************************************************************************************************/
            /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT().
                                 Works as expected. */
            IGNH_EI;
        }
        else  /* (mode == IGNH_DRV_DIRECT) */
        {
            IGNH_DI;
            /* Following code sequence must be executed uninteruptibly to ensure fixed upper bound of runtime.
             * **************************************************************************************************/
            /* ATOM in time compare mode - get time compare match value */
            agti_guard = GTM.ATOM[ATOMNo].CH[ATOMCh].CM0 - IGNH_GUARD_TI;
            /* In a running MCS sequence state, on transition to the next sequence state after match event,
               MCS sequence state will surely be incremented before next compare value is sent to ATOM CMx.
               Therefore, if we first read current ATOM compare value CMx and then read the sequence index,
               we can conclude that this CMx value refers to sequence state just read. */
            MCS_SeqIdx = IgnH_MakeSeqIdxShrt(chl, baseadr);
            RBA_BSWSRV_SET_SEQUENCE_POINT();
            agti_now = rba_Gtm_GetTbuTs0();
            /* MISRA RULE 12.4 VIOLATION: Don't need side effects of function call, if left condition is false. */
            if ((MCS_SeqIdx < IGNH_STDWL) && (IgnH_isLess24bit(agti_now, agti_guard)))
            {
                GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_EN_CCU0TC;
                IGNH_CHLTRIG_SET(chl);            /* signal software interrupt to restart the sequence ... */
                GTM.ATOM[ATOMNo].CH[ATOMCh].CM0 = agti_now;        /* set immediate compare */
            }
            /***************************************************************************************************/
            /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT().
                                 Works as expected. */
            IGNH_EI;
        }
    }
}


/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if (defined(MSI_SC) && (MSI_SC == 1))
void IgnH_ChlSetDataMSI(const uint8 chl, uint32 ia, const uint32 dt, const uint32 fspt, const uint32 fsdt,
                        const uint16 nofs, boolean actvMSI)
{
        if(actvMSI)
        {
                IgnH_ChlSetData(chl, ia, dt, fspt, fsdt, 1u);
        }
        else
        {
                IgnH_ChlSetData(chl, ia, dt, fspt, fsdt, nofs);
        }
}
#endif




/* Set IgnH maximum ignition angle */
void IgnH_ChlSetIAmax(const uint8 chl, const uint32 iamax)
{
    if (!IGNH_CHLSTARTED_TST(chl))
    {
        IgnH_ChlData[chl].IAMax = iamax;
    }
}


/* Set IgnH minimum and maximum dwell times */
void IgnH_ChlSetDwtLimit(const uint8 chl, const uint8 rdtmin, const uint8 rdtmax)
{
    IgnH_ChlData[chl].DwTmin = rdtmin;
    IgnH_ChlData[chl].DwTmax = rdtmax;
}



/* Set IgnH minimum and maximum dwell times */
void IgnH_DrvSetDwtLimit(const uint8 rdtmin, const uint8 rdtmax)
{
    uint8 chl;
    for(chl=0u; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        IgnH_ChlData[chl].DwTmin = rdtmin;
        IgnH_ChlData[chl].DwTmax = rdtmax;
    }
}


/* Set IgnH dwell continuation thershold */
void IgnH_ChlSetDwTThd(const uint8 chl, const uint8 DwTThd)
{
    IgnH_ChlData[chl].DwTThd = DwTThd;
}



/* Set IgnH dwell continuation thershold */
void IgnH_DrvSetDwTThd( const uint8 DwTThd)
{
    uint8 chl;
    for(chl=0u; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        IgnH_ChlData[chl].DwTThd = DwTThd;
    }
}



/* Set IgnH minimum off-time */
void IgnH_DrvSetMinOffT(const uint32 minoffti)
{
    uint8 chl;
    for(chl=0u; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        IgnH_ChlData[chl].MinOffT = minoffti;
    }
}



/* Check MCS channel running. */
boolean IgnH_ChlMcsChlisRunning(const uint8 chl)
{
    uint8 ModNo;
    uint8 ModCh;

    ModNo = IgnH_ChlRes[chl].MCSNo;
    ModCh = IgnH_ChlRes[chl].MCSCh;
    /* start MCS chl program */
    return((boolean)((GTM.MCS[ModNo].CH[ModCh].CTRL & RBA_CDD_MCS_CHL_EN) == RBA_CDD_MCS_CHL_EN));
}



/* Restart MCS channel:
   reset the channel, initialize the data pointer registers, enable the interrupts and start the channel. */
void IgnH_ChlMcsRestrtChl(const uint8 chl)
{
    uint8 ModNo;
    uint8 ModCh;

    ModNo = IgnH_ChlRes[chl].MCSNo;
    ModCh = IgnH_ChlRes[chl].MCSCh;

    /* request MCS channel reset */
#if (CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
    GTM.MCS[ModNo].RST = (1u << ModCh);
#else
    GTM.MCS[ModNo].GC.RST = (1u << ModCh);
#endif
    /* restore IRQ_MODE, which is lost by MCS CH RST */
    GTM.MCS[ModNo].CH[ModCh].IRQ_MODE = CDSHDG_GTMLIB_IRQMODE;
    /* reinitialize registers: r5 = base pointer channel data set; r7 = stack pointer */
    GTM.MCS[ModNo].CH[ModCh].R5 =
        /* MISRA RULE 11.4 VIOLATION:
           Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
        (uint32)CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)IgnH_ChlRes[chl].ChlMCSRam_p, ModNo);
    GTM.MCS[ModNo].CH[ModCh].R7 =
        /* MISRA RULE 11.4 VIOLATION:
           Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
        (uint32)CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(IgnH_ChlRes[chl].ChlMCSRam_p->MCSWrkData.stack), ModNo);
    /* start MCS chl program */
    GTM.MCS[ModNo].CH[ModCh].CTRL = RBA_CDD_MCS_CHL_EN;
    /* enable MCS CHL interrupt */
    GTM.MCS[ModNo].CH[ModCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_EN_MCS;
}



/* Stop and reset MCS channel:
   reset the channel, initialize the data pointer registers, enable the interrupts and start the channel. */
void IgnH_ChlMcsResetChl(const uint8 chl)
{
    uint8 MCSNo;
    uint8 MCSCh;

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;

    /* request MCS channel reset */
#if (CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
    GTM.MCS[MCSNo].RST = (1u << MCSCh);
#else
    GTM.MCS[MCSNo].GC.RST = (1u << MCSCh);
#endif
    /* restore IRQ_MODE, which is lost by MCS CH RST */
    GTM.MCS[MCSNo].CH[MCSCh].IRQ_MODE = CDSHDG_GTMLIB_IRQMODE;

    /* Timeout: wait for reset to finish ... */
    {
        sint32 timeout;
        boolean timeout_flg;
        timeout = (sint32)Mcu_Rb_GetSysTicks() + (sint32)MCU_RB_US_TO_TIM0TICKS(IGNH_TIMEOUT_WAITMCS);
        timeout_flg = TRUE;
        while (IgnH_ChlMcsChlisRunning(chl) && timeout_flg)
        {
            uint32 i;
            /* Wait some nops to avoid heavy bus load by continuously polling system timer!
               [Recommended by CDG-SMT/ESA1 - Hartl] */
            for(i=0u; i<IGNH_WAITNOPS; i++)
            {
                RBA_BSWSRV_NOP();
            }
            timeout_flg = (boolean)(((sint32)Mcu_Rb_GetSysTicks() - timeout) < 0);
        }
        if (!timeout_flg)
        {
            IgnH_ChlErrNo[chl] |= IGNH_MCSRESET_ERR;
        }
    }
}



/**
**************************************************************************************************
* Query activity flag of a specific ignition channel.
*
* The activity flag is set on start dwell period and reset when IAMAX is reached.
*
* \param chl - channel number.
* \return boolean - activity state of channel
* \seealso
* \usedresources
**************************************************************************************************
*/
boolean IgnH_ChlGetActFlag(const uint8 chl)
{
    boolean retval;

    if (IGNH_CHLSTARTED_TST(chl))
    {
        uint8 index = IgnH_MakeSeqIdx(chl);
        /* Shortly after having finished an ITERAG, MCS sets sequence index to 0, with which IgnH_MakeSeqIdx
           returns IGNH_SEQLENGTH. To avoid "active" TRUE in the short time slot until next ITERAG is
           retriggered by its interrupt, we need the 2nd condition. */
        if ((index >= IGNH_STDWL) && (index < IGNH_SEQLENGTH))
        {
            retval = TRUE;
        }
        else
        {
            retval = FALSE;
        }
    }
    else
    {
        retval = FALSE;
    }
    return(retval);
}



/**
**************************************************************************************************
* Query activity flag of a specific ignition channel.
*
* The activity flag is set on start dwell interrupt and reset at the end of the last follow up
* pulse.
*
* \param chl - channel number.
* \return boolean - activity state of channel
* \seealso
* \usedresources
**************************************************************************************************
*/
boolean IgnH_ChlIsCycleActive(const uint8 chl)
{
    return(IgnH_ChlGetActFlag(chl));
}



/**
**************************************************************************************************
* Query activity flags of all ignition channels.
*
* Build a flagword that reflects channel activity states. bit# corresponds to channel number.
*
* \return uint16 - activity state flagword
* \seealso
* \usedresources
**************************************************************************************************
*/
uint16 IgnH_DrvGetActFlag(void)
{
    uint16 flag;
    uint8 chl;

    flag = 0;
    for (chl=0u; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        if (IgnH_ChlGetActFlag(chl))
        {
            flag |= (1u << chl);
        }
    }
    return(flag);
}


/* Set an event parameter in the sequence buffer:
   even index - the parameter must be a time */
void IgnH_ChlSetEvtParEven(const uint8 chl, const uint8 idx, const uint32 par)
{
    uint32 seq;

    seq = IgnH_ChlRes[chl].Seq_p->seq[idx].evn;
    //SrvB_SetBitField(seq, CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS, CDSHDG_GTMLIB_EVTDTA_PARAMETER_LEN, par);
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[idx].evn = seq;
}


/* Set an event parameter in the sequence buffer:
   odd index - the parameter must be an angle */
void IgnH_ChlSetEvtParOdd(const uint8 chl, const uint8 idx, const uint32 par)
{
    uint32 seq;

    seq = IgnH_ChlRes[chl].Seq_p->seq[idx].odd;
    //SrvB_SetBitField(seq, CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS, CDSHDG_GTMLIB_EVTDTA_PARAMETER_LEN, par);
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[idx].odd = seq;
}


/* Reset/set an event "skip" flag in the sequence buffer */
void IgnH_ChlSetEvtDo(const uint8 chl, const uint8 idx, const boolean doit)
{
    uint32 seq;

    seq = IgnH_ChlRes[chl].Seq_p->seq[idx].odd;
    //SrvB_PutBit(seq, CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_POS, doit);
    Bfx_PutBit_u32u8u8(&seq, CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_POS, doit);
    IgnH_ChlRes[chl].Seq_p->seq[idx].odd = seq;
}


/* Set an event mode mask in the sequence buffer */
void IgnH_ChlSetEvtMode(const uint8 chl, const uint8 idx, const uint8 mode)
{
    uint32 seq;

    seq = IgnH_ChlRes[chl].Seq_p->seq[idx].evn;
    /* MISRA RULE 12.8 VIOLATION:
       Want to shift a small width bitfield within a long. */
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, (((uint32)mode) << CDSHDG_GTMLIB_EVTDTA0_MODE_POS),
            CDSHDG_GTMLIB_EVTDTA0_MODE_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[idx].evn = seq;
}


/* Reset/set a sequence "stop" flag in the sequence buffer */
void IgnH_ChlSetEvtStop(const uint8 chl, const uint8 idx, const boolean doit)
{
    uint32 seq;

    seq = IgnH_ChlRes[chl].Seq_p->seq[idx].odd;
    //SrvB_PutBit(seq, CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_POS, doit);
    Bfx_PutBit_u32u8u8(&seq, CDSHDG_GTMLIB_EVTDTA1_PLSEND_POS, !doit);
    IgnH_ChlRes[chl].Seq_p->seq[idx].odd = seq;
}


/* Set a sequence "pin level" flag in the sequence buffer */
void IgnH_ChlSetEvtPinlvl(const uint8 chl, const uint8 idx, const boolean lvl)
{
    uint32 seq;

    seq = IgnH_ChlRes[chl].Seq_p->seq[idx].evn;
    Bfx_PutBit_u32u8u8(&seq, CDSHDG_GTMLIB_EVTDTA0_OUTLVL_POS, lvl);
    IgnH_ChlRes[chl].Seq_p->seq[idx].evn = seq;
}



/*
***************************************************************************************************
* Calculate expected start angle of a pulse of given end angle with a given lead time.
*
* Expected start angle is determined on assumption of constant angular speed.
* StartAngle = EndAngle - dwellangle with dwellangle = IncrAngle/factor * LeadTime.
* factor = time per angular sample increment (IncrAngle).
* Dwell angle is limited to maximum of 720 degCA (EPM_PHIMAX_SY in angle microticks).
*
* \param angle   End angle in units of angle ticks.
* \param time   Lead time in units of timer ticks.
* \param timeperincr   tooth time in timer ticks.
* \return Start angle in units of angle ticks.
* \seealso -
* \usedresources -
***************************************************************************************************
*/
uint32 IgnH_CalcStartAngle(const uint8 chl, const uint32 angle, const uint32 time, const uint32 timeperincr)
{
    uint32 dwellangle;
    uint32 retval;

    /* Increment time < 80us is equivalent to engine speed > 12500rpm.
       Depends on increment angle 6deg!!! */
    if (timeperincr < rba_Gtm_TbuTS0Us2Ticks(80u))
    {
        IgnH_ChlErrNo[chl] |= IGNH_TIINCPER_ERR;
        retval = angle;
    }
    else
    {
        /* IGNH_EPMPHIINC is angle of one increment in angle clock units */
        /* IGNORE RULE 2834: Division by zero prevented by calling instance. timeperincr never passed as 0,
       since this service is only called in Epm sync'ed state. */
        dwellangle = (IGNH_EPMPHIINC * time) / timeperincr;
        /* Dwell angle limitation to 720degCA */
        if (dwellangle < IGNH_EPM_PHIMAX)
        {
            retval = angle - dwellangle;
        }
        else
        {
            retval = angle - IGNH_EPM_PHIMAX;
        }
    }
    return(retval);
}


/* Set ATOM to SOMC mode with ARU and trigger a first MCS event to set output state "passive". */
void IgnH_ChlStartATOM(const uint8 chl)
{
    sint32 timeout;
    uint32 atom_ch_stat;
    uint8 ATOMNo;
    uint8 ATOMCh;
    boolean timeout_flg;

    /* prepare first ATOM immediate event in SOMC to set defined initial out state */
    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(MDG1_SYNOPSYS) && defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
    /* check register values */
    {
        uint32 tmp;
        tmp = RBA_CDD_ATOM_CHL_CTRL_SL(IGNH_PAS_OUTLVL);
        TspiHostPrintString("### IgnH_ChlStartATOM: RBA_CDD_ATOM_CHL_CTRL_SL(IGNH_PAS_OUTLVL) = 0x%x \n", tmp);
    }
#endif
    /* unlock ATOM CMx write access by reading one SR register */
    GTM.ATOM[ATOMNo].CH[ATOMCh].SR0; /* this makes a read access [side effect, since register declared volatile */

    /******************** to be executed in one indivisible block *************************/
    /* Set CH.CTRL and enable OUTEN need to be as close as possible to achieve only shortest
       glitch of OUT state [SL generates a short glitch, until OUTEN is set]. */
    IGNH_DI;  /* disable local IR to achieve determined upper bound of runtime for following sequence ... */
    GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL = RBA_CDD_ATOM_CHL_CTRL_SL(IGNH_PAS_OUTLVL);
    GTM.ATOM[ATOMNo].CH[ATOMCh].CM0 = rba_Gtm_GetTbuTs0();  /* set compare match value = "now" */

    /* prepare ATOM SOMC with ARU connect */
    timeout = (sint32)Mcu_Rb_GetSysTicks() + (sint32)MCU_RB_US_TO_TIM0TICKS(IGNH_TIMEOUT_WAITMCS);
    timeout_flg = TRUE;
    atom_ch_stat = GTM.ATOM[ATOMNo].CH[ATOMCh].STAT;
    /* wait for immediate match to occur */
    while (((atom_ch_stat & RBA_CDD_ATOM_CHL_STAT_ACBO_CCU0MATCH) != RBA_CDD_ATOM_CHL_STAT_ACBO_CCU0MATCH) &&
            timeout_flg)
    {
        uint32 i;
        /* Wait some nops to avoid heavy bus load by continuously polling system timer!
           [Recommended by CDG-SMT/ESA1 - Hartl] */
        for(i=0u; i<IGNH_WAITNOPS; i++)
        {
            RBA_BSWSRV_NOP();
        }
        timeout_flg = (boolean)(((sint32)Mcu_Rb_GetSysTicks() - timeout) < 0);
        atom_ch_stat = GTM.ATOM[ATOMNo].CH[ATOMCh].STAT;
    }
    /* init. sequence has finished; enable output: out now depends on CTRL */
    GTM.ATOM[ATOMNo].AGC.OUTEN_STAT = (RBA_CDD_ATOM_AGC_ENABLE << (ATOMCh<<1u));
    /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
       Works as intended. */
    IGNH_EI;  /* reenable local IR ... */

    if (!timeout_flg)
    {
        IgnH_ChlErrNo[chl] |= IGNH_STRTATOM_ERR;
    }

    /* unlock ATOM CMx write access by reading one SR register */
    GTM.ATOM[ATOMNo].CH[ATOMCh].SR0; /* this makes a read access [side effect, since register declared volatile */
    /* set ATOM CTRL with ARU enabled; do not touch SL! */
    /* MISRA RULE 12.1 VIOLATION: fix in cdshdg_gtmlib_prot.h. Works as intended. */
    GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL = RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0SL(IGNH_PAS_OUTLVL);
#ifdef MDG1_SYNOPSYS
    /* erratum GTM-RM-69: disable-enable ATOM to get ARU_EN */
    /* While this is necessary to let ATOM get ARU enabled, it lets SOU=SL [by ENDIS_STAT disabled], thus
       wrong output state! */
    GTM.ATOM[ATOMNo].AGC.ENDIS_STAT = (RBA_CDD_ATOM_AGC_DISABLE << (ATOMCh<<1u));  /* disable channel */
    GTM.ATOM[ATOMNo].AGC.ENDIS_STAT = (RBA_CDD_ATOM_AGC_ENABLE << (ATOMCh<<1u));   /* enable channel */
#endif

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(MDG1_SYNOPSYS) && defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
    /* check register values */
    {
        uint32 tmp;
        tmp = GTM.ATOM[ATOMNo].CH[ATOMCh].RDADDR;
        TspiHostPrintString("### IgnH_ChlStartATOM: GTM.ATOM[ATOMNo].CH[%i].RDADDR = 0x%x \n", ATOMCh, tmp);
        tmp = GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL;
        TspiHostPrintString("### IgnH_ChlStartATOM: GTM.ATOM[ATOMNo].CH[%i].CTRL = 0x%x \n", ATOMCh, tmp);
        tmp = GTM.ATOM[ATOMNo].CH[ATOMCh].STAT;
        TspiHostPrintString("### IgnH_ChlStartATOM: GTM.ATOM[ATOMNo].CH[%i].STAT = 0x%x \n", ATOMCh, tmp);
    }
#endif
}


/* Stop and reset all ATOM actions.
   Leave ATOM OUTEN disabled */
void IgnH_ChlResetATOM(const uint8 chl)
{
    uint8 ATOMNo;
    uint8 ATOMCh;

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;

    /******************** to be executed in one indivisible block *************************/
    /* disable OUTEN ... set CH.CTRL need to be as close as possible to achieve only shortest
       glitch of OUT state [SL is destroyed by ATOM reset]. */
    IGNH_DI;  /* disable local IR to achieve determined upper bound of runtime for following sequence ... */
    /* disable output: out = !SL */
    GTM.ATOM[ATOMNo].AGC.OUTEN_STAT = (RBA_CDD_ATOM_AGC_DISABLE << (ATOMCh<<1u));
    /* reset ATOM before setting SOMC ... */
    GTM.ATOM[ATOMNo].AGC.GLB_CTRL = 1u << (ATOMCh + RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_POS);

    /* disable ARU control [not touched by ATOM reset ...]; set mode = SOMC */
    GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL = RBA_CDD_ATOM_CHL_CTRL_SL(IGNH_ACT_OUTLVL);
    /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
       Works as intended. */
    IGNH_EI;  /* reenable local IR */
    /**************************************************************************************/
    /* set ATOM RDADDR */
    GTM.ATOM[ATOMNo].AGC.ENDIS_STAT = (RBA_CDD_ATOM_AGC_DISABLE << (ATOMCh<<1u));   /* disable channel */
    /* bit field RDADDR1 is only changeable, if the channel is disabled */
    /* set ATOM read address 0 and 1 */
    GTM.ATOM[ATOMNo].CH[ATOMCh].RDADDR = (IgnH_ChlRes[chl].MCS<<16u) | IgnH_ChlRes[chl].MCS;
    GTM.ATOM[ATOMNo].AGC.ENDIS_STAT = (RBA_CDD_ATOM_AGC_ENABLE << (ATOMCh<<1u));    /* reenable channel */
    /* cancel pending interrupts */
    GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
    /* disable ATOM CHL interrupt */
    GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_DIS_CCU0_1TC;

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(MDG1_SYNOPSYS) && defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
    /* check several mask values */
    {
        uint32 tmp;
        tmp = RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0;
        TspiHostPrintString("### IgnH_ResetATOM: RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0 = 0x%x \n", tmp);
        tmp = RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0SL(CDSHDG_GTMLIB_OUTLVL_LOW);
        TspiHostPrintString("### IgnH_ResetATOM: RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0S(LOW) = 0x%x \n", tmp);
        tmp = RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0SL(CDSHDG_GTMLIB_OUTLVL_HIGH);
        TspiHostPrintString("### IgnH_ResetATOM: RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0S(HIGH) = 0x%x \n", tmp);
        tmp = RBA_CDD_ATOM_CHL_CTRL_CPUSTOP;
        TspiHostPrintString("### IgnH_ResetATOM: RBA_CDD_ATOM_CHL_CTRL_CPUSTOP = 0x%x \n", tmp);
        tmp = RBA_CDD_ATOM_CHL_CTRL_SL(IGNH_PAS_OUTLVL);
        TspiHostPrintString("### IgnH_ResetATOM: RBA_CDD_ATOM_CHL_CTRL_SL(IGNH_PAS_OUTLVL) = 0x%x \n", tmp);
        tmp = GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL;
        TspiHostPrintString("### IgnH_ResetATOM: GTM.ATOM[ATOMNo].CH[%d].CTRL = 0x%x \n", ATOMCh, tmp);
    }
#endif
}



void IgnH_ChlStop(const uint8 chl)
{
    /* MISRA RULE 16.10 VIOLATION: Return value intentionally not used.
       IGNORE RULE 2996, 2992: Raised by common macro PARAM_UNUSED, works as intended. */
    PARAM_UNUSED(IgnH_ChlSetMode(chl, IGNH_DRV_STOPPED));
}


void IgnH_DrvStop(void)
{
    /* MISRA RULE 16.10 VIOLATION: Return value intentionally not used.
       IGNORE RULE 2996, 2992: Raised by common macro PARAM_UNUSED, works as intended. */
    PARAM_UNUSED(IgnH_DrvSetMode(IGNH_DRV_STOPPED));
}


void IgnH_ChlStopImm(const uint8 chl)
{
    uint8 ATOMNo;
    uint8 ATOMCh;
    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    /* to achieve quickest response, execute in one uninterruptible sequence */
    IGNH_DI;
    IGNH_CHLSTOP_SET(chl);
    /* force a CCU1 interrupt to do IgnH_ChlStopImmDo action from ISR */
    GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC;
#if (RBA_GTM_FORCINT == STD_OFF)
    /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
       Works as intended. */
    IGNH_EI;
    /* IgnH_ForceATOMInt uses a common lock. To avoid busy waiting for common lock under disabled IR, we reenable
       IR before IgnH_ForceATOMInt. */
    IgnH_ForceATOMInt(chl, RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC);
#else
    /* IgnH_ForceATOMInt does not use lock. */
    IgnH_ForceATOMInt(chl, RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC);
    /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
       Works as intended. */
    IGNH_EI;
#endif
}



/*
***************************************************************************************************
* Table look up to determine lead angle value from IgnH_DrvLeadAngleMap.
*
* Return table value. Input range is divided into bins: [0, 1*space] --> table[0],
* ]space, 2*space] --> table [1] etc.
* Small input values are assumed to be most likely.
* Index of input bin is searched such that input values most probable are handled with
* as least number of loops as possible.
*
* \param input
* \param table[] - start addr. of table
* \param space - space between adjacent table values in units of input bits. Width of input bins.
* \param maxidx - number of index values.
* \return table value connected with input.< * \seealso -
* \usedresources -
***************************************************************************************************
*/
/* Values to support access to Lead angle map. */
#define IGNH_NUM_LADTVALUES 6u      /* Number of table values */
#define IGNH_LABINWIDTH 5000        /* 2ms - space in dwelltime units between adjacent table values. */
/* angle [degCA] to angle clock ticks */
/* MISRA RULE 19.7 VIOLATION:
   Intentionally used macro. */
#define IGNH_EPMTBU1TICKS(x) (((x) * (EPM_PHIMAX_SY+1)) / 720)   /* 0 <= x <= 720 */

uint32 IgnH_TabLookUp(sint32 input)
{
    /* Lead angle map to correct for acceleration. Lead angle in angle clock ticks vs. dwell time,
       dwell time = 2ms ... 12ms in steps of 2ms --> dwell time {2ms, 4ms, 6ms, 8ms, 19ms, 12ms}. */
    static const uint32 IgnH_DrvLeadAngleMap[IGNH_NUM_LADTVALUES] = {IGNH_EPMTBU1TICKS(21), IGNH_EPMTBU1TICKS(30),
                                                                     IGNH_EPMTBU1TICKS(42), IGNH_EPMTBU1TICKS(49),
                                                                     IGNH_EPMTBU1TICKS(58), IGNH_EPMTBU1TICKS(70)};
    uint32 i;
    sint32 space = IGNH_LABINWIDTH;
    uint8 maxidx = IGNH_NUM_LADTVALUES;

    /* Small input values are assumed to be most likely.
       Search index of input bin such that input values most probable are handled with least number of loops. */
    i = 0u;
    do
    {
        /* Count, how many times we can subtract one space, until value becomes negative ... */
        input = input - space;
        i++;
    }
    while ((input > 0) && (i < maxidx));
    return(IgnH_DrvLeadAngleMap[i-1]);
}



boolean IgnH_getLock(uint8 chl)
{
    boolean retval;
    uint8 chl_msk = 1u << chl;
    retval = FALSE;

    /* Use common lock for short period:
     * test condition;
     * write private lock;
     * write retval;
     * definitely less than 2us ...
     * Mimic atomic test+set operation. */
    RBA_BSWSRV_GET_LOCK_COMMON();
    if ((IgnH_ChlLock & chl_msk) == 0)   /* <- read and test ... */
    {
        IgnH_ChlLock |= chl_msk;     /* <- set ... */
        retval = TRUE;
    }
    /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
       Works as intended. */
    RBA_BSWSRV_RELEASE_LOCK_COMMON();
    return(retval);
}

void IgnH_releaseLock(uint8 chl)
{
    uint8 chl_msk = 1u << chl;
    RBA_BSWSRV_GET_LOCK_COMMON();
    IgnH_ChlLock &= (uint8)(~chl_msk);   /* read/modify/write */
    /* IGNORE RULE 2743: Warning raised by Bsw public macro RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
       Works as intended. */
    RBA_BSWSRV_RELEASE_LOCK_COMMON();
}



#if 0
static boolean IgnH_Lock;
/* private lock */
{
    static boolean CDrv_Lock;

    /* individual lock: implement an atomic test+set function using the global common lock */
    boolean CDrv_getLock(boolean *Lock)
    {
        boolean retval;
        retval = FALSE;

        /* Use common lock for short period:
         * test condition;
         * write private lock;
         * write retval;
         * definitely less than 2us ... */
        RBA_BSWSRV_GET_LOCK_COMMON();
        if (!(*Lock))           /* <- read and test ... */
        {
            (*Lock) = TRUE;     /* <- set ... */
            retval = TRUE;
        }
        RBA_BSWSRV_RELEASE_LOCK_COMMON();
        return(retval);
    }

    void CDrv_releaseLock(boolean *Lock)
    {
        (*Lock) = FALSE;        /* atomic write action, so no common lock ... */
    }

#endif


#if 0
/* Copy measurement data from GTM addresses to normal RAM to allow for
   xcp measurement. To be called in 1ms task or in synchro task after igndd process.
   Uncommented for test only. */
void IgnH_CopyData(void);
void IgnH_CopyData(void)
{
#define __START_SECTION_IGNH_MEASRAM
    /* into header */
#if defined __START_SECTION_IGNH_MEASRAM
/* COMPILER INDEPENDENCY VIOLATION: pragma is necessary to locate the variables. */
#pragma section .bss.ram2 aw
#undef __START_SECTION_IGNH_MEASRAM
#endif
    static CDShdg_GTMLib_ChlMCSRam_t IgnH_ChlMCSRamCp[IGNH_NUM_CHLS];
    static IgnH_Sequence_t IgnH_ChlSequenceCp[IGNH_NUM_CHLS];
    static IgnH_TStmps_t IgnH_ChlTStmpsCp[IGNH_NUM_CHLS][IGNH_STMPBUF_LEN];
    static uint32 IgnH_MCSChlPCCp[IGNH_NUM_CHLS];
    static uint32 IgnH_TBU_Ch0Cp;
    static uint32 IgnH_TBU_Ch1Cp;
#define __STOP_SECTION_IGNH_MEASRAM
    /* into header */
/* COMPILER INDEPENDENCY VIOLATION: pragma is necessary to locate the variables. */
#pragma section
#undef __STOP_SECTION_IGNH_MEASRAM

    uint32 chl;

    IgnH_TBU_Ch0Cp = GTM.TBU_CH0_BASE;
    IgnH_TBU_Ch1Cp = GTM.TBU_CH1_BASE;

    IgnH_ChlMCSRamCp[0].Data.eventctr = IgnH_Chl0MCSRam.Data.eventctr;
    IgnH_ChlMCSRamCp[1].Data.eventctr = IgnH_Chl1MCSRam.Data.eventctr;
    IgnH_ChlMCSRamCp[2].Data.eventctr = IgnH_Chl2MCSRam.Data.eventctr;
    IgnH_ChlMCSRamCp[3].Data.eventctr = IgnH_Chl3MCSRam.Data.eventctr;
    IgnH_ChlMCSRamCp[4].Data.eventctr = IgnH_Chl4MCSRam.Data.eventctr;
    IgnH_ChlMCSRamCp[5].Data.eventctr = IgnH_Chl5MCSRam.Data.eventctr;

    IgnH_ChlMCSRamCp[0].Data.irstate = IgnH_Chl0MCSRam.Data.irstate;
    IgnH_ChlMCSRamCp[1].Data.irstate = IgnH_Chl1MCSRam.Data.irstate;
    IgnH_ChlMCSRamCp[2].Data.irstate = IgnH_Chl2MCSRam.Data.irstate;
    IgnH_ChlMCSRamCp[3].Data.irstate = IgnH_Chl3MCSRam.Data.irstate;
    IgnH_ChlMCSRamCp[4].Data.irstate = IgnH_Chl4MCSRam.Data.irstate;
    IgnH_ChlMCSRamCp[5].Data.irstate = IgnH_Chl5MCSRam.Data.irstate;

    IgnH_ChlMCSRamCp[0].Data.plsdata_p = IgnH_Chl0MCSRam.Data.plsdata_p;
    IgnH_ChlMCSRamCp[1].Data.plsdata_p = IgnH_Chl1MCSRam.Data.plsdata_p;
    IgnH_ChlMCSRamCp[2].Data.plsdata_p = IgnH_Chl2MCSRam.Data.plsdata_p;
    IgnH_ChlMCSRamCp[3].Data.plsdata_p = IgnH_Chl3MCSRam.Data.plsdata_p;
    IgnH_ChlMCSRamCp[4].Data.plsdata_p = IgnH_Chl4MCSRam.Data.plsdata_p;
    IgnH_ChlMCSRamCp[5].Data.plsdata_p = IgnH_Chl5MCSRam.Data.plsdata_p;

    IgnH_ChlMCSRamCp[0].MCSWrkData.storeactdata_p = IgnH_Chl0MCSRam.MCSWrkData.storeactdata_p;
    IgnH_ChlMCSRamCp[1].MCSWrkData.storeactdata_p = IgnH_Chl1MCSRam.MCSWrkData.storeactdata_p;
    IgnH_ChlMCSRamCp[2].MCSWrkData.storeactdata_p = IgnH_Chl2MCSRam.MCSWrkData.storeactdata_p;
    IgnH_ChlMCSRamCp[3].MCSWrkData.storeactdata_p = IgnH_Chl3MCSRam.MCSWrkData.storeactdata_p;
    IgnH_ChlMCSRamCp[4].MCSWrkData.storeactdata_p = IgnH_Chl4MCSRam.MCSWrkData.storeactdata_p;
    IgnH_ChlMCSRamCp[5].MCSWrkData.storeactdata_p = IgnH_Chl5MCSRam.MCSWrkData.storeactdata_p;

    for(chl=0; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        IgnH_MCSChlPCCp[chl] = GTM.MCS[IgnH_ChlRes[chl].MCSNo].CH[IgnH_ChlRes[chl].MCSCh].PC;
        IgnH_ChlSequenceCp[chl].seq[IGNH_WAITMOT].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_WAITMOT].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_STDWL].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_STDWL].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_DWLMIN].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_DWLMIN].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_IADWLMAX].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_IADWLMAX].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_FUPAUSE].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_FUPAUSE].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_FUDWL].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_FUDWL].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_RPT_FU].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_RPT_FU].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_RPT_FU].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_RPT_FU].odd;
        IgnH_ChlSequenceCp[chl].seq[IGNH_IAMAX].evn = IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].evn;
        IgnH_ChlSequenceCp[chl].seq[IGNH_IAMAX].odd = IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].odd;
    }

    for(chl=0; chl<IGNH_NUM_USED_CHLS; chl++)
    {
        uint32 i;
        for(i=0; i<IGNH_STMPBUF_LEN; i++)
        {
            IgnH_ChlTStmpsCp[chl][i].time = IgnH_ChlRes[chl].TStmps[i].time;
            IgnH_ChlTStmpsCp[chl][i].angle = IgnH_ChlRes[chl].TStmps[i].angle;
        }
    }
}
#endif
/* measurement */

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( defined(IGNH_TSTVP) && (IGNH_TSTVP == 1) )
/* This function is a container for tests of internal functions ...
   It is placed here, in module under test, to be able to call internal (static or inlined ) functions.
   Never define IGNH_TSTVP in productive code. */
void IgnH_Test(void)
{
    /***** PATCH TEST CODE HERE  *****/
}
#endif
