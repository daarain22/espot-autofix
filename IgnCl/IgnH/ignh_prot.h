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

#ifndef _IGNH_PROT_H
#define _IGNH_PROT_H

#include "Std_types.h"
#include "rba_Gtm.h"
#include "cdshdg_gtmlib.h"
#include "ignh_auxgtm.h"
#include "rba_BswSrv.h"

/* be aware, this must be include after ignh.d in ignh.c ... */
#ifndef SY_ZNDAUS
#error >>>> 'SY_ZNDAUS' undefined!
#endif

#ifndef NUMCYLMAX_SY
#error >>>> 'NUMCYLMAX_SY' undefined!
#endif

#define IGNH_24BITS_MSK 0x00ffffff
#define IGNH_24BITS_POS 24u
#define IGNH_24BITS_SIGNBIT_POS 23u
#define IGNH_24BITS_SIGNBIT_MSK 0x00800000

/* length of sequence buffer */
#define IGNH_SEQLENGTH 9
/* the sequence buffer:
   even index holds time, odd index holds angle */
typedef struct
{
    uint32 evn;
    uint32 odd;
} IgnH_Event_t;

typedef struct
{
    IgnH_Event_t seq[IGNH_SEQLENGTH];
} IgnH_Sequence_t;


typedef struct
{
    uint32 time;
    uint32 angle;
} IgnH_TStmps_t;


/* IgnH channel resources table */
typedef struct {
    CDShdg_GTMLib_ChlMCSRam_t *ChlMCSRam_p;  /* ptr to channel work data in MCSRam */
    IgnH_Sequence_t *Seq_p;                  /* ptr to sequence array in MCSRam */
    IgnH_TStmps_t *TStmps;                   /* ptr to timestamp buffer in MCSRam */
    uint32 *MCSIR;    /* &(host MCS channel interrupt control register [SRN on IFX] */
    uint32 *ATOMIR;   /* &(host ATOM channel interrupt control register [SRN on IFX] */
    uint32 ATOM;      /* # ATOMxWRADDRy that is assigned to IgnH channel */
    uint32 MCS;       /* # MCSxWRADDRy that is assigned to IgnH channel */
    uint8 MCSWrSlot;  /* # MCS channel ARU write slot */
    uint8 ATOMNo;     /* # ATOM instance */
    uint8 ATOMCh;     /* # ATOM channel */
    uint8 MCSNo;      /* # MCS instance */
    uint8 MCSCh;      /* # MCS channel */
} IgnH_ChlRes_t;

extern IgnH_ChlRes_t IgnH_ChlRes[IGNH_NUM_CHLS];

/* dummy value for the match parameter that is currently not used */
#define IGNH_DUMMY_TIAG 100
#define IGNH_AG_SYNC2TDC 4095  /* ~90deg. in DPLL ticks */

/* state names vs. sequence index */
#define IGNH_WAITMOT    0    /* wait for end of min. off time */
#define IGNH_ITERAG     1    /* wait for next iteration ATOM interrupt */
#define IGNH_STDWL      2    /* wait for start dwell angle and min.-off time */
#define IGNH_DWLMIN     3    /* wait for min. dwell time */
#define IGNH_IADWLMAX   4    /* wait for ign. angle or max. dwell time */
#define IGNH_FUPAUSE    5    /* wait for end of follow-up pause time or max. ign. angle */
#define IGNH_FUDWL      6    /* wait for end of follow-up dwell time or max. ign. angle */
#define IGNH_RPT_FU     7    /* follow-up repeat marker */
#define IGNH_IAMAX      8    /* wait for max. ign. angle */

#define IGNH_UPDATE 0

/* Match end of min. off time */
#define IGNH_EVT_WAITMOT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           IGNH_DUMMY_TIAG )
#if (IGNH_UPDATE == 1)
/* with update */
#define IGNH_EVT_WAITMOT_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                           CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                           CDSHDG_GTMLIB_ENUPD_YES, \
                                                           CDSHDG_GTMLIB_ENIR_NO, \
                                                           CDSHDG_GTMLIB_PERFORMEVT, \
                                                           CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                           IGNH_AG_SYNC2TDC )
#else
/* without update */
#define IGNH_EVT_WAITMOT_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                           CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                           CDSHDG_GTMLIB_ENUPD_NO, \
                                                           CDSHDG_GTMLIB_ENIR_NO, \
                                                           CDSHDG_GTMLIB_PERFORMEVT, \
                                                           CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                           IGNH_AG_SYNC2TDC )
#endif

/* Match start dwell angle */
#define IGNH_EVT_ITERAG_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                          CDSHDG_GTMLIB_MODE_AG, \
                                                          IGNH_DUMMY_TIAG )
#if (IGNH_UPDATE ==  1)
/* with update; run on hardware or on simulator w/o GTM "info" tracing */
#define IGNH_EVT_ITERAG_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_YES, \
                                                          CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          CDSHDG_GTMLIB_ENUPD_YES, \
                                                          CDSHDG_GTMLIB_ENIR_NO, \
                                                          CDSHDG_GTMLIB_PERFORMEVT, \
                                                          CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                          IGNH_AG_SYNC2TDC )

#define IGNH_EVT_ITERAG_SKIP_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_YES, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_SKIPEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               IGNH_AG_SYNC2TDC )
#else
/* without update; run on simulator w/ GTM "info" tracing */
#define IGNH_EVT_ITERAG_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_YES, \
                                                          CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          CDSHDG_GTMLIB_ENUPD_NO, \
                                                          CDSHDG_GTMLIB_ENIR_NO, \
                                                          CDSHDG_GTMLIB_PERFORMEVT, \
                                                          CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                          IGNH_AG_SYNC2TDC )

#define IGNH_EVT_ITERAG_SKIP_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_SKIPEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               IGNH_AG_SYNC2TDC )
#endif

#define IGNH_EVT_STDWL_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                         CDSHDG_GTMLIB_MODE_AG, \
                                                         IGNH_DUMMY_TIAG )

#define IGNH_EVT_STDWLDIRECT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                               CDSHDG_GTMLIB_MODE_TI, \
                                                               IGNH_DUMMY_TIAG )

#if (IGNH_UPDATE ==  1)
/* with update; run on hardware or on simulator w/o GTM "info" tracing */
/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( ((!defined(IGNARCDURMONI_SY)) || ((defined(IGNARCDURMONI_SY)) && (IGNARCDURMONI_SY == 0))) && \
      ((!defined(IGNCLMPVLTGDURMON_SC)) || ((defined(IGNCLMPVLTGDURMON_SC)) && (IGNCLMPVLTGDURMON_SC == 0))) && \
      ((!defined(SY_DIGBT)) || ((defined(SY_DIGBT)) && (SY_DIGBT != 5u))) )
#define IGNH_EVT_STDWL_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_ENUPD_YES, \
                                                         CDSHDG_GTMLIB_ENIR_NO, \
                                                         CDSHDG_GTMLIB_PERFORMEVT, \
                                                         CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                         IGNH_AG_SYNC2TDC )
#else
#define IGNH_EVT_STDWL_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_ENUPD_YES, \
                                                         CDSHDG_GTMLIB_ENIR_CCU0AND1, \
                                                         CDSHDG_GTMLIB_PERFORMEVT, \
                                                         CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                         IGNH_AG_SYNC2TDC )
#endif
#else
/* without update; run on simulator w/ GTM "info" tracing */

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition (should be detected by MISRA checker...) */
#if ( ((!defined(IGNARCDURMONI_SY)) || ((defined(IGNARCDURMONI_SY)) && (IGNARCDURMONI_SY == 0))) && \
      ((!defined(IGNCLMPVLTGDURMON_SC)) || ((defined(IGNCLMPVLTGDURMON_SC)) && (IGNCLMPVLTGDURMON_SC == 0))) && \
      ((!defined(SY_DIGBT)) || ((defined(SY_DIGBT)) && (SY_DIGBT != 5u))) )
#define IGNH_EVT_STDWL_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_ENUPD_NO, \
                                                         CDSHDG_GTMLIB_ENIR_NO, \
                                                         CDSHDG_GTMLIB_PERFORMEVT, \
                                                         CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                         IGNH_AG_SYNC2TDC )
#else
#define IGNH_EVT_STDWL_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_ENUPD_NO, \
                                                         CDSHDG_GTMLIB_ENIR_CCU0AND1, \
                                                         CDSHDG_GTMLIB_PERFORMEVT, \
                                                         CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                         IGNH_AG_SYNC2TDC )
#endif
#define IGNH_EVT_STDWLDIRECT_ODD IGNH_EVT_STDWL_ODD

#endif

/* Match minimum dwell time */
#define IGNH_EVT_DWLMIN_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                          CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                          CDSHDG_GTMLIB_MODE_TI_OR_AG, \
                                                          IGNH_DUMMY_TIAG )

#define IGNH_EVT_DWLMINDIRECT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                                CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                                CDSHDG_GTMLIB_MODE_TI, \
                                                                IGNH_DUMMY_TIAG )

#define IGNH_EVT_DWLMIN_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                          CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          CDSHDG_GTMLIB_ENUPD_NO, \
                                                          CDSHDG_GTMLIB_ENIR_NO, \
                                                          CDSHDG_GTMLIB_PERFORMEVT, \
                                                          CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                          IGNH_DUMMY_TIAG )


/* Match ignition angle or maximum dwell time */
#define IGNH_EVT_IADWLMAX_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                            CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                            CDSHDG_GTMLIB_MODE_TI_OR_AG, \
                                                            IGNH_DUMMY_TIAG )

#define IGNH_EVT_IADWLMAXDIRECT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                                  CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                                  CDSHDG_GTMLIB_MODE_TI, \
                                                                  IGNH_DUMMY_TIAG )

#define IGNH_EVT_IADWLMAX_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                            CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                            CDSHDG_GTMLIB_ENUPD_NO, \
                                                            CDSHDG_GTMLIB_ENIR_CCU0AND1, \
                                                            CDSHDG_GTMLIB_PERFORMEVT, \
                                                            CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                            IGNH_DUMMY_TIAG )


/* Match maximum ignition angle or follow-up pulse pause time - no capture values within repeated part */
#define IGNH_EVT_FUPAUSE_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                           CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                           CDSHDG_GTMLIB_MODE_TI_OR_AG, \
                                                           IGNH_DUMMY_TIAG )

#define IGNH_EVT_FUPAUSEDIRECT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                                 CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                                 CDSHDG_GTMLIB_MODE_TI, \
                                                                 IGNH_DUMMY_TIAG )

#define IGNH_EVT_FUPAUSE_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                           CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           CDSHDG_GTMLIB_ENUPD_NO, \
                                                           CDSHDG_GTMLIB_ENIR_CCU1, \
                                                           CDSHDG_GTMLIB_SKIPEVT, \
                                                           CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                           IGNH_DUMMY_TIAG )


/* Match maximum ignition angle or follow-up pulse dwell time - no capture values within repeated part */
#define IGNH_EVT_FUDWL_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                         CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                         CDSHDG_GTMLIB_MODE_TI_OR_AG, \
                                                         IGNH_DUMMY_TIAG )

#define IGNH_EVT_FUDWLDIRECT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                               CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                               CDSHDG_GTMLIB_MODE_TI, \
                                                               IGNH_DUMMY_TIAG )

#define IGNH_EVT_FUDWL_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, \
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_ENUPD_NO, \
                                                         CDSHDG_GTMLIB_ENIR_CCU1, \
                                                         CDSHDG_GTMLIB_SKIPEVT, \
                                                         CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                         IGNH_DUMMY_TIAG )


/* Follow-up pulse repeat marker */
#define IGNH_RPT_FU_EVN CDSHDG_GTMLIB_RPT_SEQUENCE_PART0( 0 )

#define IGNH_RPT_FU_ODD CDSHDG_GTMLIB_RPT_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_NO, 2 )


/* Match maximum ignition angle */
#define IGNH_EVT_IAMAX_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                         CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                         CDSHDG_GTMLIB_MODE_AG, \
                                                         0u )

#define IGNH_EVT_IAMAX_ODD CDSHDG_GTMLIB_SEQUENCE_PART1( CDSHDG_GTMLIB_PLSEND_YES, \
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                         CDSHDG_GTMLIB_ENUPD_NO, \
                                                         CDSHDG_GTMLIB_ENIR_CCU0AND1, \
                                                         CDSHDG_GTMLIB_PERFORMEVT, \
                                                         CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                         IGNH_DUMMY_TIAG )


/* end sequence in DIRECT mode to generate final event with interrupt */
#define IGNH_EVT_ENDDIRECT_EVN CDSHDG_GTMLIB_SEQUENCE_PART0( CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                             CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                             CDSHDG_GTMLIB_MODE_TI, \
                                                             0u )


/* Replacement for an ill Bfx function ...
   Put bit field under Mask with value Pattern. Bit field does not need to be connected. */
LOCAL_INLINE void IgnH_Bfx_PutBitsMask_u32u32u32_inl(uint32* const Data, uint32 Pattern, uint32 Mask);
LOCAL_INLINE void IgnH_Bfx_PutBitsMask_u32u32u32_inl(uint32* const Data, uint32 Pattern, uint32 Mask)
{
    /* IGNORE RULE 2814: NULL pointer dereference prevented by calling instance. */
    *Data = ((*Data & ((uint32)~(Mask))) | (Pattern & Mask));
}


/* Set of functions to change event parameters in the sequence buffer */
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_WAITMOT(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_WAITMOT(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_WAITMOT_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_WAITMOT(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_WAITMOT(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_WAITMOT_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_WAITMOT].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_ITERAG(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_ITERAG(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_ITERAG_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_ITERAG(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_ITERAG(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_ITERAG_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_ITERAG].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_STDWL(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_STDWL(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_STDWL_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_STDWLDIRECT(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_STDWLDIRECT(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_STDWLDIRECT_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_STDWL(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_STDWL(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_STDWL_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_STDWL].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_DWLMIN(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_DWLMIN(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_DWLMIN_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_DWLMINDIRECT(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_DWLMINDIRECT(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_DWLMINDIRECT_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_DWLMIN(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_DWLMIN(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_DWLMIN_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_DWLMIN].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_IADWLMAX(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_IADWLMAX(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_IADWLMAX_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_IADWLMAXDIRECT(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_IADWLMAXDIRECT(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_IADWLMAXDIRECT_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_IADWLMAX(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_IADWLMAX(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_IADWLMAX_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_IADWLMAX].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_FUPAUSE(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_FUPAUSE(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_FUPAUSE_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_FUPAUSE(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_FUPAUSE(const uint8 chl, const uint32 par)
{
    uint32 seq;
    seq = IGNH_EVT_FUPAUSE_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUPAUSE].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_FUDWL(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_FUDWL(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_FUDWL_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_FUDWLDIRECT(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_FUDWLDIRECT(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_FUDWLDIRECT_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_FUDWL(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_FUDWL(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_FUDWL_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_FUDWL].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_IAMAX(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_IAMAX(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_IAMAX_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].evn = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_IAMAX(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParOdd_IAMAX(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_EVT_IAMAX_ODD;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_IAMAX].odd = seq;
}
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_RPT_FU(const uint8 chl, const uint32 par);
LOCAL_INLINE void IgnH_ChlSetEvtParEvn_RPT_FU(const uint8 chl, const uint32 par)
{
    uint32 seq = IGNH_RPT_FU_EVN;
    IgnH_Bfx_PutBitsMask_u32u32u32_inl(&seq, par, CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    IgnH_ChlRes[chl].Seq_p->seq[IGNH_RPT_FU].evn = seq;
}



/* Macros for multicore locks ... */
#if 0

#ifndef MDG1_SYNOPSYS
#define IGNH_GET_LOCK RBA_BSWSRV_GET_LOCK_COMMON()
#else
#define IGNH_GET_LOCK \
    CDrvTst_TogglePortMeas();\
    RBA_BSWSRV_GET_LOCK_COMMON();\
    CDrvTst_TogglePortMeas();
#endif

#ifndef MDG1_SYNOPSYS
#define IGNH_RELEASE_LOCK RBA_BSWSRV_RELEASE_LOCK_COMMON()
#else
#define IGNH_RELEASE_LOCK \
    RBA_BSWSRV_RELEASE_LOCK_COMMON();\
    CDrvTst_TogglePortMeas();
#endif

#endif

#ifndef MDG1_SYNOPSYS
#define IGNH_GET_LOCK IgnH_getLock(chl)
#else
#define IGNH_GET_LOCK \
    CDrvTst_TogglePortMeas();\
    got_lock = IgnH_getLock(chl);\
    CDrvTst_TogglePortMeas();
#endif
#ifndef MDG1_SYNOPSYS
#define IGNH_RELEASE_LOCK IgnH_releaseLock(chl)
#else
#define IGNH_RELEASE_LOCK \
    IgnH_releaseLock(chl);\
    CDrvTst_TogglePortMeas();
#endif



/* Macros for local core interrupt disable */
#define IGNH_DI RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT()
#define IGNH_EI RBA_BSWSRV_RESUME_CORE_LOCAL_INT()




/* Missing defines from mcal/regdef and from CDShdG_GTMLib...
   To be added in gtmlib or mcal/regdef. */
/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_LEN                    RBA_REG_GTM_UL(1)

#define RBA_CDD_ATOM_CHL_ACB_CCU0_SLINV (0x9 << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB_CCU0_SLNOTINV (0xa << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)

/* ATOM CHL_CTRL register mask for operation with MCS sequencer across ARU and with WR_REQ */
/* MISRA RULE 19.7 VIOLATION: Intentionally used macro. */
#define RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0SL_WRREQ(sl) (                               \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_TB12_SEL)) | \
        ((1u << RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS)     & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_CMP_CTRL)) | \
        (((sl) << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS)       & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_CLK_SRC)) | \
        ((1u << RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS)     & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_WR_REQ)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_RST_CCU0)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_TRIGOUT)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_SLA)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_OSM)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_ABM)))


/* ATOM CHL_CTRL register mask for operation without MCS/ARU */
/* MISRA RULE 19.7 VIOLATION: Intentionally used macro. */
#define RBA_CDD_ATOM_CHL_CTRL_SL(sl) (                              \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_TB12_SEL)) | \
        ((0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS)     & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB_CCU0_SLNOTINV                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_CMP_CTRL)) | \
        (((sl) << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS)       & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_CLK_SRC)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_WR_REQ)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_RST_CCU0)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_TRIGOUT)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_SLA)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_OSM)) | \
        (0u                                                & rba_Reg_MSK(GTM, ATOMx_CHy_CTRL_ABM)))


/* ATOM CHL_STAT register mask to check for CCU0 or CCU1 match */
#define RBA_CDD_ATOM_CHL_STAT_ACBO_CCU0MATCH (                           \
		((8u << RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_POS)       &  rba_Reg_MSK(GTM, ATOMx_CHy_STAT_ACBO)))
#define RBA_CDD_ATOM_CHL_STAT_ACBO_CCU1MATCH (                           \
	    ((16u << RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_POS)      &  rba_Reg_MSK(GTM, ATOMx_CHy_STAT_ACBO)))

#define RBA_CDD_ATOM_CHL_STAT_WRF_FAIL (rba_Reg_MSK(GTM, ATOMx_CHy_STAT_WRF))

#endif
/* _IGNH_PROT_H */
