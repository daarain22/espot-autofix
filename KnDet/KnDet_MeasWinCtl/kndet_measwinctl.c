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
 * Includes (import needed interfaces)
 ***************************************************************************************************
 */

#include "kndet_measwinctl.h"
#include "kndet_measwinctl.d"
#include "KnDet_prot.h"  //confirm that implementation fits advertised user interface (API)
#include "rba_AdcDs.h"  /*include BSW-header for DS-converter*/
#include "rba_gtm.h"
#include "epm_pub.h"
#include "srvb.h"
#include "kndet_fadcctl.h"
#include "kndet_pubconf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* ++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of general sequencer setting +++ */
/* ++++++++++++++++++++++++++++++++++++++++++++ */

/* number of measurement windows */
/* gate window -> rba_Gtm_Mcs_KnDet_MeasWinCtl_Chl0 in BSW config*/
/* calbration window -> rba_Gtm_Mcs_KnDet_MeasWinCtl_Chl1 in BSW config */
#define KNDET_MEASWINCTL_WINCNT                         2u
/* Measurement window chain validation threshold */
#define KNDET_PLAUS_THRESH                              3u
/* Threshold for late measurement window detection - 1 increment equates to 0.0219 degrees or 23 increments equate to 0.5 degrees */
#define KNDET_MEASWIN_POSCHK_THRESH                     23u

#define KNDET_MEASWINCTL_AGCLK_MAX                      0x1000000u

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of sequencer settings for gate window +++ */
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/* Array ID for gate window start */
#define KNDET_MEASWINCTL_GATEWIN_STRT                   0
/* Array ID for gate window angle event */
#define KNDET_MEASWINCTL_GATEWIN_AGEND                  1
/* Array ID for gate window time extension event */
#define KNDET_MEASWINCTL_GATEWIN_TIEND                  2

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of sequencer data for gate window +++ */
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/* If KNDET_TWO_ISR is defined, there will be raised an interrupt on gate measurement window beginning additionally */
#ifdef KNDET_TWO_ISR

/* gate window start config macros*/
#define KNDET_MEASWINCTL_GATEWINAGEVTSEQSTRT_EVN             CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )
#define KNDET_MEASWINCTL_GATEWINAGEVTSEQSTRT_ODD             CDSHDG_GTMLIB_SEQUENCE_PART1(    CDSHDG_GTMLIB_PLSEND_NO, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_CCU1, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )
#endif

/* If KNDET_TWO_ISR is not defined, there will be no interrupt raised on gate measurement window beginning */
#ifndef KNDET_TWO_ISR

/* gate window start config macros*/
#define KNDET_MEASWINCTL_GATEWINAGEVTSEQSTRT_EVN             CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )
#define KNDET_MEASWINCTL_GATEWINAGEVTSEQSTRT_ODD             CDSHDG_GTMLIB_SEQUENCE_PART1(    CDSHDG_GTMLIB_PLSEND_NO, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_NO , \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )
#endif

/* gate window window angle event macros */
#define KNDET_MEASWINCTL_GATEWINAGEVT_EVN             CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )
#define KNDET_MEASWINCTL_GATEWINAGEVT_ODD             CDSHDG_GTMLIB_SEQUENCE_PART1(    CDSHDG_GTMLIB_PLSEND_NO, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_RELAG, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_NO, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )

/* gate window window angle event sequence stop macros */
#define KNDET_MEASWINCTL_GATEWINAGEVTSEQEND_EVN             CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )
#define KNDET_MEASWINCTL_GATEWINAGEVTSEQEND_ODD             CDSHDG_GTMLIB_SEQUENCE_PART1(    CDSHDG_GTMLIB_PLSEND_YES, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_RELAG, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_CCU1, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )
/* gate window window time extension event sequence stop macros */
#define KNDET_MEASWINCTL_GATEWINTIEVTSEQEND_EVN             CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_MCSASS_CMPABSREL_RELTI, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                                                        CDSHDG_GTMLIB_MODE_TI, \
                                                                                        0u )
#define KNDET_MEASWINCTL_GATEWINTIEVTSEQEND_ODD             CDSHDG_GTMLIB_SEQUENCE_PART1(    CDSHDG_GTMLIB_PLSEND_YES, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_CCU0, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of sequencer settings for calibration window +++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/* Array ID for calibration VE window start */
#define KNDET_MEASWINCTL_CALWIN1_STRT                   0
/* Array ID for calibration VE window end */
#define KNDET_MEASWINCTL_CALWIN1_END                    1
/* Array ID for calibration KR window start */
#define KNDET_MEASWINCTL_CALWIN2_STRT                   2
/* Array ID for calibration VE window start */
#define KNDET_MEASWINCTL_CALWIN2_END                    3

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of sequencer data for calibration window +++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/* macro for calibration window start */
#define KNDET_MEASWINCTL_CALWINEVTSTRT_EVN                CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_LOW, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )

#define KNDET_MEASWINCTL_CALWINEVTSTRT_ODD                CDSHDG_GTMLIB_SEQUENCE_PART1(   CDSHDG_GTMLIB_PLSEND_NO, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_NO, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )

/* macro for calibration window end */
#define KNDET_MEASWINCTL_CALWINEVTEND_EVN                CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )

#define KNDET_MEASWINCTL_CALWINEVTEND_ODD                CDSHDG_GTMLIB_SEQUENCE_PART1(   CDSHDG_GTMLIB_PLSEND_NO, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_RELAG, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_NO, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )

/* macro for calibration window + sequence end */
#define KNDET_MEASWINCTL_CALWINSEQEND_EVN                CDSHDG_GTMLIB_SEQUENCE_PART0(   CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                                        CDSHDG_GTMLIB_OUTLVL_HIGH, \
                                                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                                                        0u )

#define KNDET_MEASWINCTL_CALWINSEQEND_ODD                CDSHDG_GTMLIB_SEQUENCE_PART1(   CDSHDG_GTMLIB_PLSEND_YES, \
                                                                                        CDSHDG_GTMLIB_CMPABSREL_RELAG, \
                                                                                        CDSHDG_GTMLIB_ENUPD_NO, \
                                                                                        CDSHDG_GTMLIB_ENIR_NO, \
                                                                                        CDSHDG_GTMLIB_PERFORMEVT, \
                                                                                        CDSHDG_GTMLIB_SAVECAPVAL_YES, \
                                                                                        0u )

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of atom channel configuration macros +++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

#define KNDET_MEASWINCTL_ATOMINIT_CFG ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB10_SL_CHGTO1                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_MODE_CCU0_TS0                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        (RBA_CDD_ATOM_CHL_SL_HIGH                          & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

#define KNDET_MEASWINCTL_ATOMMCSRUNNING_CFG ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_TRUE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        (RBA_CDD_ATOM_CHL_SL_HIGH                          & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables: declare/import public variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables: define globals and statics
 ***************************************************************************************************
 */

static boolean KnDet_bChkIntrChain;
static KnDet_MeasWinCfg_t KnDet_MeasWinCfg[KNDET_MEASWINCTL_WINCNT];

/*
 ***************************************************************************************************
 * Function declarations - inline
 ***************************************************************************************************
 */

LOCAL_INLINE void KnDet_MeasWinCtl_UpdateEvtParam(uint32* const SeqData, const uint32 ParamData);
LOCAL_INLINE void KnDet_MeasWinCtl_UpdateEvtFlag(uint32* const SeqData, const uint32 FlagData);
LOCAL_INLINE void KnDet_MeasWinCtl_RstMCSCh(const uint8 No, const uint8 Ch);
LOCAL_INLINE void KnDet_MeasWinCtl_StrtSeq(const KnDet_MesWinCtlWin_t window);

 /*
 ***************************************************************************************************
 * Function and process definitions - inline
 ***************************************************************************************************
 */

/* Updates the seqence buffer for MCS by merging copmare value and sequence configuration */
LOCAL_INLINE void KnDet_MeasWinCtl_UpdateEvtParam(uint32* const SeqData,const uint32 ParamData)
{
    /* IGNORE RULE 2814: Function will be never called with NULL pointer */
    *SeqData = ((*SeqData & ((uint32)CDSHDG_GTMLIB_EVTDTA_FLGS_MSK)) | (ParamData & ((uint32)CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK)));
}

LOCAL_INLINE void KnDet_MeasWinCtl_UpdateEvtFlag(uint32* const SeqData,const uint32 FlagData)
{
    /* IGNORE RULE 2814: Function will be never called with NULL pointer */
    *SeqData = ((*SeqData & ((uint32)CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK)) | (FlagData & ((uint32)CDSHDG_GTMLIB_EVTDTA_FLGS_MSK)));
}

LOCAL_INLINE void KnDet_MeasWinCtl_RstMCSCh(const uint8 No,const uint8 Ch)
{
    /* reset the choosen MCS channel */
#if(CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
    GTM.MCS[No].RST = (1u << Ch);
#else
    GTM.MCS[No].GC.RST  = (1u << Ch);
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        GTM.MCS[No].CH[Ch].IRQ_MODE = CDSHDG_GTMLIB_IRQMODE;
#endif

}

/* resets and configures the MCS for a new measurement window output */
LOCAL_INLINE void KnDet_MeasWinCtl_StrtSeq(const KnDet_MesWinCtlWin_t window)
{
    /* definition of local variables */
    uint8 MCSNo = KnDet_MeasWinCfg[window].MCSNo;
    uint8 MCSCh = KnDet_MeasWinCfg[window].MCSCh;

    KnDet_MeasWinCtl_RstMCSCh(MCSNo,MCSCh);

    /* set pointer to work data */
    /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
    KnDet_MeasWinCfg[window].ChlMCSRam_p->Data.plsdata_p = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)KnDet_MeasWinCfg[window].Seq_p, MCSNo);
    /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
    KnDet_MeasWinCfg[window].ChlMCSRam_p->Data.storedata_p = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(KnDet_MeasWinCfg[window].TStmps[0]), MCSNo);

    /* set r5 (channel data) and r7 pointer */
    /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
    GTM.MCS[MCSNo].CH[MCSCh].R5 = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)KnDet_MeasWinCfg[window].ChlMCSRam_p, MCSNo);
    /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
    GTM.MCS[MCSNo].CH[MCSCh].R7 = CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(KnDet_MeasWinCfg[window].ChlMCSRam_p->MCSWrkData.stack), MCSNo);

    /* Enable MCS IRQ */
    GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_EN_MCS;

    /* Enable the MCS channel - ready to match ... */
    GTM.MCS[MCSNo].CH[MCSCh].CTRL = RBA_CDD_MCS_CHL_EN;
}

/*
 ***************************************************************************************************
 * Function and process definitions - global
 ***************************************************************************************************
 */

void KnDet_IniMeasWinCtl(void)
{
    /* definition of local variables */
    uint8 ModNo;
    uint8 ModCh;
    uint8 i;
    void* TempPtrOut_pst;

    /* loop for init and configuration of all measurement windows */
    for (i=0;i < KnDet_WinEndMarker; i++)
    {
        /* Get pointer to MCS resources configured by BSW */
        if (rba_Gtm_GetMcsIdx((rba_Gtm_McsId_ten)(rba_Gtm_Mcs_KnDet_MeasWinCtl_Chl0+i), &ModNo, &ModCh) == E_OK)
        {
            KnDet_MeasWinCfg[i].MCSNo = ModNo;  /* MCS instance */
            KnDet_MeasWinCfg[i].MCSCh = ModCh;  /* MCS channel */

            /* Get pointer to MCS variables configured by BSW */
            if (rba_Gtm_GetPtrToMcsVars((rba_Gtm_McsId_ten)(rba_Gtm_Mcs_KnDet_MeasWinCtl_Chl0+i), (void*)&(TempPtrOut_pst)) == E_OK)
            {
                /* pointer to capture data */
                /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                KnDet_MeasWinCfg[i].TStmps = (KnDet_MeasWinCtl_TStmps_t *)
                /* IGNORE RULE 2814: If there is a NULL pointer, code is not executed (rba_Gtm_GetPtrToMcsVars == E_NOT_OK) */
                                                    &(((rba_Gtm_cdshdg_gtmlib_output_tst*)TempPtrOut_pst)->cdshdg_capBuf);
                /* pointer to sequence buffer */
                /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                KnDet_MeasWinCfg[i].Seq_p = (KnDet_MeasWinCtl_Sequence_t *)
                                                    &(((rba_Gtm_cdshdg_gtmlib_output_tst*)TempPtrOut_pst)->cdshdg_cmdBuf);
                /* pointer to MCS Ram */
                /* MISRA RULE 11.4 VIOLATION: Pointer cast is necessary to get the suitable MCS assembly code usable offset address. */
                KnDet_MeasWinCfg[i].ChlMCSRam_p = (CDShdg_GTMLib_ChlMCSRam_t *)
                                                    &(((rba_Gtm_cdshdg_gtmlib_output_tst*)TempPtrOut_pst)->cdshdg_chanData);

                /* pointer to MCS write address */
                KnDet_MeasWinCfg[i].MCS = (((rba_Gtm_cdshdg_gtmlib_output_tst*)TempPtrOut_pst)->cdshdg_WrAddr) >> 5;
                /* pointer to MCS write slot */
                KnDet_MeasWinCfg[i].MCSWrSlot = (uint8)((((rba_Gtm_cdshdg_gtmlib_output_tst*)TempPtrOut_pst)->cdshdg_WrAddr) & 0x1f);
                /* pointer to ATOM read address */
                KnDet_MeasWinCfg[i].ATOM = ((rba_Gtm_cdshdg_gtmlib_output_tst*)TempPtrOut_pst)->cdshdg_RdAddr;

                /* Get atom resources configured by BSW */
                if (rba_Gtm_GetAtomIdx((rba_Gtm_AtomId_ten)(rba_Gtm_Atom_KnDet_MeasWinCtl_Chl0+i), &ModNo, &ModCh) == E_OK)
                {
                    KnDet_MeasWinCfg[i].ATOMNo = ModNo; /* ATOM instance */
                    KnDet_MeasWinCfg[i].ATOMCh = ModCh; /* ATOM channel */

                    CLR_KnDet_bIniMeasWinErr;
                }
                else
                {
                    SET_KnDet_bIniMeasWinErr; /* Error */
                }
            }
            else
            {
                SET_KnDet_bIniMeasWinErr; /* Error */
            }
        }
        else
        {
            SET_KnDet_bIniMeasWinErr; /* Error */
        }
    }
}


void KnDet_StrtMeasWin(void)
{
    /* definition of local variables */
    uint32 tmptstmp;
    uint8 ATOMNo;
    uint8 ATOMCh;
    uint8 i;

    if(!GET_KnDet_bIniMeasWinErr)
    {
        /* get and calculate the gate window time extension - conversion from us to ticks */
        KnDet_MeasWinGateValTiExtn = rba_Gtm_Tbu0Us2Ticks(KnDet_GetGateTiExtn());

        /* loop for start of all measurement windows */
        for (i=0;i < KnDet_WinEndMarker; i++)
        {
            /* read the ATOM resources */
            ATOMNo = KnDet_MeasWinCfg[i].ATOMNo;
            ATOMCh = KnDet_MeasWinCfg[i].ATOMCh;

            /* get current TBU time counter for init + match */
            tmptstmp = rba_Gtm_GetTbuTs0();

            /* disable Atom channel */
            GTM.ATOM[ATOMNo].AGC.ENDIS_STAT = ( RBA_CDD_ATOM_AGC_DISABLE << (ATOMCh<<1u));

            /* desired passive signal level is low - set the ATOM Init CTRL register macro for first match */
            /* MISRA RULE 12.1 VIOLATION:  Shift is done in Macro from CDShdG_GTMLib */
            GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL = KNDET_MEASWINCTL_ATOMINIT_CFG;

            /* Set RDADDR of ATOM for MCS usage */
            GTM.ATOM[ATOMNo].CH[ATOMCh].RDADDR = ((KnDet_MeasWinCfg[i].MCS)<<RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_POS) | ((KnDet_MeasWinCfg[i].MCS)<<RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_POS);

            /* read SR0/SR1 to prevent ATOM blocking */
            GTM.ATOM[ATOMNo].CH[ATOMCh].SR0;
            GTM.ATOM[ATOMNo].CH[ATOMCh].SR1;

            /* now set the compare registers for a first init match with disabled output */
            GTM.ATOM[ATOMNo].CH[ATOMCh].CM0 = tmptstmp;
            GTM.ATOM[ATOMNo].CH[ATOMCh].CM1 = 0;

            /* enable Atom channel - channel will match immidiately (output is still disabled) */
            GTM.ATOM[ATOMNo].AGC.ENDIS_STAT = ( RBA_CDD_ATOM_AGC_ENABLE << (ATOMCh<<1u));

            /* set MCS write and ATOM ARU adress again */
            KnDet_MeasWinCfg[i].ChlMCSRam_p->Data.MCSWrSlot = KnDet_MeasWinCfg[i].MCSWrSlot;
            KnDet_MeasWinCfg[i].ChlMCSRam_p->Data.ATOMARUWr_p = KnDet_MeasWinCfg[i].ATOM;

            /* do nothing - ATOM IRQs stay disabled */
            GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN = RBA_CDD_ATOM_CHL_IRQ_DIS_CCU0_1TC;

            /* ATOM Start by setting final CTRL register and enable output */
            GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL = KNDET_MEASWINCTL_ATOMMCSRUNNING_CFG;
            GTM.ATOM[ATOMNo].AGC.OUTEN_STAT = ( RBA_CDD_ATOM_AGC_ENABLE << (ATOMCh<<1u));

            /* read SR0/SR1 to prevent ATOM blocking */
            GTM.ATOM[ATOMNo].CH[ATOMCh].SR0;
            GTM.ATOM[ATOMNo].CH[ATOMCh].SR1;
        }
    }

    /* Disable evaluation of time between measurement windows */
    CLR_KnDet_bEnaGateWinEval;
    CLR_KnDet_bEnaCalWinEval;
}

void KnDet_StopMeasWin(void)
{
    /* Definition of local variables */
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 ATOMNo;
    uint8 ATOMCh;
    uint8 i;

    /* Stop gate for DMA transfer by hand */
#ifdef KNDET_IFXDEV3A_WO
    uint8 AdcDsCh;
    rba_AdcDs_GetUnit(rba_AdcDs_KnDet_AdcDs_Chn1, &AdcDsCh);
    ADCDS.UNIT[AdcDsCh].FCFGC |= 0xC000;
#endif

    if(!GET_KnDet_bIniMeasWinErr)
    {
        /* Loop for stop of all measurement windows */
        for (i=0;i < KnDet_WinEndMarker; i++)
        {
            /* read the MCS and ATOM resources */
            MCSNo = KnDet_MeasWinCfg[i].MCSNo;
            MCSCh = KnDet_MeasWinCfg[i].MCSCh;
            ATOMNo = KnDet_MeasWinCfg[i].ATOMNo;
            ATOMCh = KnDet_MeasWinCfg[i].ATOMCh;

            /* Disable MCS interrupts */
            GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN = RBA_CDD_MCS_CHL_IRQ_DIS_MCS;

            /* Cancel pending interrupts by notify */
            GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;

            KnDet_MeasWinCtl_RstMCSCh(MCSNo,MCSCh);

            /* Disable ATOM output */
            GTM.ATOM[ATOMNo].AGC.OUTEN_STAT = ( RBA_CDD_ATOM_AGC_DISABLE << (ATOMCh<<1u));

            /* Disconnect MCS from ATOM by writing new CTRL register set (NO ARU) */
            /* MISRA RULE 12.1 VIOLATION:  Shift is done in Macro from CDShdG_GTMLib */
            GTM.ATOM[ATOMNo].CH[ATOMCh].CTRL = KNDET_MEASWINCTL_ATOMINIT_CFG;
        }
    }
}

uint8 KnDet_SetGateMeasWin(const KnDet_SetGateMeasWinData_t *SGMWData)
{
    /* Definition of local sequences */
    uint32 tmpGateWinEvn1 = (uint32) KNDET_MEASWINCTL_GATEWINAGEVTSEQSTRT_EVN;
    uint32 tmpGateWinOdd1 = (uint32) KNDET_MEASWINCTL_GATEWINAGEVTSEQSTRT_ODD;
    uint32 tmpGateWinEvn2 = (uint32) KNDET_MEASWINCTL_GATEWINAGEVT_EVN;
    uint32 tmpGateWinOdd2 = (uint32) KNDET_MEASWINCTL_GATEWINAGEVT_ODD;
    uint32 tmpGateWinEvn3 = (uint32) KNDET_MEASWINCTL_GATEWINTIEVTSEQEND_EVN;
    uint32 tmpGateWinOdd3 = (uint32) KNDET_MEASWINCTL_GATEWINTIEVTSEQEND_ODD;

    /* Definition of local variables */
    sint16 tmpTDC;
    uint8 tmpReturn = 0;

    if(!GET_KnDet_bIniMeasWinErr)
    {
        if (GET_KnDet_bEnaGateWinEval)
        {
            if(KnDet_MeasWinGateBgnAgStmp < KnDet_MeasWinGateBgnAgBuf)
            {
                /* angle counter overflow */

                if(((KNDET_MEASWINCTL_AGCLK_MAX - KnDet_MeasWinGateBgnAgBuf) + KnDet_MeasWinGateBgnAgStmp) >= KNDET_MEASWIN_POSCHK_THRESH)
                {
                    SrvB_SetBit(tmpReturn,0);
                }
            }
            else
            {
                if ((KnDet_MeasWinGateBgnAgStmp - KnDet_MeasWinGateBgnAgBuf) >= KNDET_MEASWIN_POSCHK_THRESH)
                {
                    SrvB_SetBit(tmpReturn,0);
                }
            }
        }

        /* Get TDC angle from EPM for current cylinder */
        /* IGNORE RULE 2814: KnDet_SetGateMeasWin will be never called with NULL pointer */
        tmpTDC = EpmSrv_GetAgCyl(SGMWData->MeasWinCyl);

        /* Calculate the beginning of the measurement window with conversation to angle-ticks and set the MCS sequence for absolute match */
        KnDet_MeasWinGateBgnAgBuf = (uint32)EpmHCrS_CnvAgCor((sint32)(tmpTDC+(SGMWData->MeasWinStrt)),(sint32)EPMHCRS_AGCNT_MSK);

        /* update MCS sequence event parameters */
        KnDet_MeasWinCtl_UpdateEvtParam(&tmpGateWinOdd1, KnDet_MeasWinGateBgnAgBuf);
        KnDet_MeasWinCtl_UpdateEvtParam(&tmpGateWinOdd2, (uint32) SGMWData->MeasWinLen);
        KnDet_MeasWinCtl_UpdateEvtParam(&tmpGateWinEvn3, KnDet_MeasWinGateValTiExtn);

        /* copy the created MCS sequences to sequence buffer */
        KnDet_MeasWinCfg[KnDet_GateWindow].Seq_p->seq[KNDET_MEASWINCTL_GATEWIN_STRT].evn = tmpGateWinEvn1;
        KnDet_MeasWinCfg[KnDet_GateWindow].Seq_p->seq[KNDET_MEASWINCTL_GATEWIN_STRT].odd = tmpGateWinOdd1;
        KnDet_MeasWinCfg[KnDet_GateWindow].Seq_p->seq[KNDET_MEASWINCTL_GATEWIN_AGEND].evn = tmpGateWinEvn2;
        KnDet_MeasWinCfg[KnDet_GateWindow].Seq_p->seq[KNDET_MEASWINCTL_GATEWIN_AGEND].odd = tmpGateWinOdd2;
        KnDet_MeasWinCfg[KnDet_GateWindow].Seq_p->seq[KNDET_MEASWINCTL_GATEWIN_TIEND].evn = tmpGateWinEvn3;
        KnDet_MeasWinCfg[KnDet_GateWindow].Seq_p->seq[KNDET_MEASWINCTL_GATEWIN_TIEND].odd = tmpGateWinOdd3;

        /* Start the MCS */
        KnDet_MeasWinCtl_StrtSeq(KnDet_GateWindow);
    }
    else
    {
        SrvB_SetBit(tmpReturn,1);
    }

    /* marker for start of IRQ chain */
    KnDet_bChkIntrChain = TRUE;

    /* obsolete return value: will be void in the future */
    return tmpReturn;
}

uint8 KnDet_SetCalMeasWin(const KnDet_SetCalMeasWinData_t *SCMWData)
{
    /* definition of local variables */
    uint32 tmpCalWinEvn1 = (uint32) KNDET_MEASWINCTL_CALWINEVTSTRT_EVN;
    uint32 tmpCalWinOdd1 = (uint32) KNDET_MEASWINCTL_CALWINEVTSTRT_ODD;
    uint32 tmpCalWinEvn2 = (uint32) KNDET_MEASWINCTL_CALWINEVTEND_EVN;
    uint32 tmpCalWinOdd2 = (uint32) KNDET_MEASWINCTL_CALWINEVTEND_ODD;
    uint32 tmpCalWinEvn3 = (uint32) KNDET_MEASWINCTL_CALWINEVTSTRT_EVN;
    uint32 tmpCalWinOdd3 = (uint32) KNDET_MEASWINCTL_CALWINEVTSTRT_ODD;
    uint32 tmpCalWinEvn4 = (uint32) KNDET_MEASWINCTL_CALWINSEQEND_EVN;
    uint32 tmpCalWinOdd4 = (uint32) KNDET_MEASWINCTL_CALWINSEQEND_ODD;

    uint32 tmpCalParamLen1;
    uint32 tmpCalParamStrt2;
    sint16 tmpTDC;
    uint8 tmpReturn = 0;

    if(!GET_KnDet_bIniMeasWinErr)
    {
        if (GET_KnDet_bEnaCalWinEval)
        {
            if(KnDet_MeasWinCalBgnAgStmp < KnDet_MeasWinCalBgnAgBuf)
            {
                /* angle counter overflow */

                if(((KNDET_MEASWINCTL_AGCLK_MAX - KnDet_MeasWinCalBgnAgBuf) + KnDet_MeasWinCalBgnAgStmp) >= KNDET_MEASWIN_POSCHK_THRESH)
                {
                    SrvB_SetBit(tmpReturn,0);
                }
            }
            else
            {
                if ((KnDet_MeasWinCalBgnAgStmp - KnDet_MeasWinCalBgnAgBuf) >= KNDET_MEASWIN_POSCHK_THRESH)
                {
                    SrvB_SetBit(tmpReturn,0);
                }
            }
        }

        /* Get TDC angle from EPM for current cylinder */
        /* IGNORE RULE 2814: KnDet_SetCalMeasWin will be never called with NULL pointer */
        tmpTDC = EpmSrv_GetAgCyl(SCMWData->MeasWinCyl);

        /* Calculate the beginning of the calibration window with conversation to angle-ticks and set the MCS sequence for absolute match */
        KnDet_MeasWinCalBgnAgBuf = (uint32)EpmHCrS_CnvAgCor((sint32)(tmpTDC+(SCMWData->MeasWinStrt_1)),(sint32)EPMHCRS_AGCNT_MSK);
        KnDet_MeasWinCtl_UpdateEvtParam(&tmpCalWinOdd1, KnDet_MeasWinCalBgnAgBuf);

        /* choosing the desired measurement window mode */
        if ((SCMWData->MeasWinStrt_2 == 0) && (SCMWData->MeasWinLen_2 == 0)) /* VE or KE - one measurement window only ... */
        {
            /* Get the length of the calibration window in angle-ticks and set the MCS sequence for relative match */
            KnDet_MeasWinCtl_UpdateEvtParam(&tmpCalWinOdd2, (uint32) SCMWData->MeasWinLen_1);
            KnDet_MeasWinCtl_UpdateEvtFlag(&tmpCalWinOdd2, (uint32) KNDET_MEASWINCTL_CALWINSEQEND_ODD);
        }

        else if (((SCMWData->MeasWinStrt_1)+(SCMWData->MeasWinLen_1)) >= SCMWData->MeasWinStrt_2) /* VE and KE - one overlapping window ... */
        {
            /* Get and calculate the length of the calibration window in angle-ticks and set the MCS sequence for relative match */
            tmpCalParamLen1 = (uint32) ((SCMWData->MeasWinStrt_2-SCMWData->MeasWinStrt_1)+SCMWData->MeasWinLen_2);
            KnDet_MeasWinCtl_UpdateEvtParam(&tmpCalWinOdd2, tmpCalParamLen1);
            KnDet_MeasWinCtl_UpdateEvtFlag(&tmpCalWinOdd2, (uint32) KNDET_MEASWINCTL_CALWINSEQEND_ODD);
        }

        else /* VE and KE - two measurement windows ... */
        {
            /* Get and calculate the length of the first calibration window in angle-ticks and set the MCS sequence for relative match */
            KnDet_MeasWinCtl_UpdateEvtParam(&tmpCalWinOdd2, (uint32) SCMWData->MeasWinLen_1);

            /* Calculate the beginning of the secound calibration window with conversation to angle-ticks and set the MCS sequence for absolute match */
            tmpCalParamStrt2 = (uint32)EpmHCrS_CnvAgCor((sint32)(tmpTDC+(SCMWData->MeasWinStrt_2)),(sint32)EPMHCRS_AGCNT_MSK);
            KnDet_MeasWinCtl_UpdateEvtParam(&tmpCalWinOdd3, tmpCalParamStrt2);

            /* Get and calculate the length of the secound calibration window in angle-ticks and set the MCS sequence for relative match */
            KnDet_MeasWinCtl_UpdateEvtParam(&tmpCalWinOdd4, (uint32) SCMWData->MeasWinLen_2);

            /* copy the created MCS sequences to sequence buffer */
            KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN2_STRT].evn = tmpCalWinEvn3;
            KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN2_STRT].odd = tmpCalWinOdd3;
            KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN2_END].evn = tmpCalWinEvn4;
            KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN2_END].odd = tmpCalWinOdd4;
        }

        /* copy the created MCS sequences to sequence buffer */
        KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN1_STRT].evn = tmpCalWinEvn1;
        KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN1_STRT].odd = tmpCalWinOdd1;
        KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN1_END].evn = tmpCalWinEvn2;
        KnDet_MeasWinCfg[KnDet_CalWindow].Seq_p->seq[KNDET_MEASWINCTL_CALWIN1_END].odd = tmpCalWinOdd2;

        /* Start the MCS */
        KnDet_MeasWinCtl_StrtSeq(KnDet_CalWindow);
    }
    else
    {
        SrvB_SetBit(tmpReturn,1);
    }

    SET_KnDet_bCalWinOut;

    /* obsolete return value: will be void in the future */
    return tmpReturn;
}

/* Notification of gate measurement window IR - returns if the IR has occured at the beginning, the end of compare-angle or the end of the time extension */
KnDet_MeasWinCtlGateIR_t KnDet_MeasWinCtl_CheckGateIR(void)
{
	/* Notify */
    GTM.MCS[KnDet_MeasWinCfg[KnDet_GateWindow].MCSNo].CH[KnDet_MeasWinCfg[KnDet_GateWindow].MCSCh].IRQ_NOTIFY =
						RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;

#ifdef KNDET_TWO_ISR
	/* Definition of local variables */
	uint32 KnDet_MeasWinEventCtr;
    KnDet_MeasWinCtlGateIR_t returnVal;

	/* Get the sequence event counter */
    KnDet_MeasWinEventCtr = KnDet_MeasWinCfg[KnDet_GateWindow].ChlMCSRam_p->Data.eventctr;

    /* Path for measurement window begin*/
    if (KnDet_MeasWinEventCtr == 1)
    {
        returnVal = KnDet_GateIRWinBgn;
    }

    /* Path for measurement window end after angle event*/
    else if (KnDet_MeasWinEventCtr == 2)
    {
        returnVal = KnDet_GateIRWinAgEnd;
    }

    /* Path for measurement window end after time extension event*/
    else if (KnDet_MeasWinEventCtr == 3)
    {
#endif
        KnDet_MeasWinGateBgnAgStmp =
                        CdShdg_GtmLib_Get24(KnDet_MeasWinCfg[KnDet_GateWindow].TStmps[KNDET_MEASWINCTL_GATEWIN_STRT].angle);
        KnDet_MeasWinGateBgnTstmp =
                        CdShdg_GtmLib_Get24(KnDet_MeasWinCfg[KnDet_GateWindow].TStmps[KNDET_MEASWINCTL_GATEWIN_STRT].time);
        KnDet_MeasWinGateEndTstmp =
                        CdShdg_GtmLib_Get24(KnDet_MeasWinCfg[KnDet_GateWindow].TStmps[KNDET_MEASWINCTL_GATEWIN_TIEND].time);

        if(GET_KnDet_bCalWinOut)
        {
            KnDet_MeasWinCalBgnAgStmp =
                                    CdShdg_GtmLib_Get24(KnDet_MeasWinCfg[KnDet_CalWindow].TStmps[KNDET_MEASWINCTL_CALWIN1_STRT].angle);

            SET_KnDet_bEnaCalWinEval;
            CLR_KnDet_bCalWinOut;
        }
#ifdef KNDET_TWO_ISR
        returnVal = KnDet_GateIRWinTiEnd;
    }

    /* Error path */
    else
    {
        returnVal = KnDet_GateIRError;
    }

    return returnVal;
#else
	return KnDet_GateIRWinTiEnd;
#endif
}

/* Calculation of the time between two following gate windows - returns the time in us */
/* Has to be executed in ISR before call of KnDet_SetGateMeasWin */
uint32 KnDet_GetMeasWinTiDiff(void)
{
    uint32 tmpWinTiDiff;

    /* Measurement window length evaluation is enabled when ... */
    if(GET_KnDet_bEnaGateWinEval)
    {
        /* Calculate the difference */
        if (KnDet_MeasWinGateBgnTstmp >= KnDet_MeasWinGateEndTstmpOld)
        {
            tmpWinTiDiff = rba_Gtm_TbuTS0Ticks2Us(KnDet_MeasWinGateBgnTstmp - KnDet_MeasWinGateEndTstmpOld);
        }
        else
        {
            tmpWinTiDiff = rba_Gtm_TbuTS0Ticks2Us((KNDET_MEASWINCTL_AGCLK_MAX - KnDet_MeasWinGateEndTstmpOld) + KnDet_MeasWinGateBgnTstmp);
        }
    }
    else
    {
        tmpWinTiDiff = 0;
    }

    KnDet_MeasWinGateEndTstmpOld = KnDet_MeasWinGateEndTstmp;

    /* enable evaluation of time between measurement windows */
    SET_KnDet_bEnaGateWinEval;

    return tmpWinTiDiff;
}

boolean KnDet_MFIntPlaus(void)
{
    static uint32 KnDet_CntPlaus = 0, KnDet_CntPlausheal = 0;
    boolean tmpReturn = FALSE;

	/* hint for multicore: KnDet_bChkIntrChain write access may be from different cores
	KnDet_MFIntPlaus --> 100 ms / KnDet_SetGateMeasWin --> MeasWin_ISR
	Uncritical because KnDet_bChkIntrChain is always set in ISR more than once before reset in 100 ms. */

    if ( KnDet_bChkIntrChain )
    {  //yes, MFInthandler has been processed meanwhile
        KnDet_bChkIntrChain = FALSE;    /*acknowledge (flag was set in interr. handler)*/
        if (KnDet_CntPlausheal > 0)
        {
            KnDet_CntPlausheal--;	    /* debounce for healing*/
            tmpReturn = TRUE;
        }
        else
        {
            KnDet_CntPlaus = 0;  		/*reset plausibility counter*/
        }
    }
    else
    {  /*no, MFInthandler has not been processed since last check*/
        KnDet_CntPlaus++;  				/*count plausibility counter*/

        if ( (KnDet_CntPlaus > KNDET_PLAUS_THRESH) || (KnDet_CntPlausheal > 0) )
        {
            KnDet_CntPlaus = 0;  		/*reset plausibility counter*/
            KnDet_CntPlausheal = KNDET_PLAUS_THRESH;
            KnDet_StopMeasWin();        /* STOP the measurement windows */
            KnDet_IniMeasWinCtl();   /*reinitializeantion of GTM*/
            tmpReturn = TRUE;
        }
    }

    return tmpReturn;
}









