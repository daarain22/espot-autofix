
#ifndef _SIGNALS_AUTO_CONFPRIV_H
#define _SIGNALS_AUTO_CONFPRIV_H

/**
 ***************************************************************************************************
 * \moduledescription
 * Automatically generated configuration headerfile of SIGNALS module.
 *
 * \scope          CONF
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * External declarations
 ***************************************************************************************************
 */
/**
    External declarations of all used messages
*/
extern sint16    APP1_uRaw;
extern sint16    APP_rUnFlt;
extern uint16    BattU_uPID42;
extern sint16    BattU_uRaw;
extern sint16    BrkP_uRaw;
extern sint16    CEngDsT_tSnsrTstr;
extern uint32    CoEng_tiNormalOBD;
extern uint16    DFES_numDFC[];
extern uint8     DFES_stChk[];
extern uint8     DSMAUX_ctWUC;
extern uint32    DSMDur_ctPID21h;
extern uint32    DSMDur_ctPID31h;
extern uint32    DSMRdy_xPId1;
extern uint32    DSMRdy_xPId41;
extern sint16    EngDa_tEng;
extern uint8     EnvT_tSigVal;
extern sint16    EnvT_uRaw;
extern sint16    EpmCaS_phiDiffCal2AdapEqAvg[];
extern sint16    EpmCaS_phiOfsCorr[];
extern sint16    Epm_nEng;
extern sint16    Epm_nEngRaw;
extern uint8     Epm_stOpMode;
extern uint8     Epm_stSync;
extern sint32    Epm_tiSegRaw_mp;
extern uint16    Epm_tiSpd2Zero;
extern uint8     ExhCo_Idx1d;
extern sint16    ExhMod_tCat1B1;
extern uint8     HEGO_uS2B1Tstr;
extern sint8     Ign_ia_cyl1;
extern sint16    IntkAirT_tSnsrTstr;
extern sint16    OilP_p;
extern uint16    PEnv_pRaw;
extern uint8     PID51_stFuTyp;
extern uint16    PIntkVUs_pRawObd;
extern sint32    Signals_Default;
extern uint8     Signals_FillSigMess_u8;
extern uint32    Signals_FillSigNonZero_u32;
extern uint8     SyC_stPostDrv;
extern uint8     SyC_stPreDrv;
extern uint8     SyC_stSub;
extern uint32    SyC_tiBoot_mp;
extern uint32    SyC_tiDrv;
extern uint16    SyC_tiIniEnd_mp;
extern uint32    SyC_tiPreDrv;
extern sint16    TECU_t;
extern sint8     TWCC_PIDPriB1;
extern uint8     ThrVlv_ratActSens1AbsltB1_u8;
extern uint8     ThrVlv_ratActSens1RelB1_u8;
extern uint8     ThrVlv_ratActSens2AbsltB1_u8;
extern sint16    UEGO_iIPmpSrv1S1B1;
extern uint16    UEGO_ratLamSrv1S1B1;
extern sint16    VehV_vSensOBD;
extern uint8     alchpct_msg;
extern uint8     bpcs2sva_msg;
extern uint16    bpcs2svbc_w_msg;
extern uint16    bpcs2svde_w_msg;
extern uint16    bpcs2svfg_w_msg;
extern uint16    bpcs2svhi_w_msg;
extern uint8     bpcs2svj_msg;
extern uint8     flglrs2_msg;
extern uint8     flglrs_msg;
extern uint16    frm_w_msg;
extern uint16    lamsobd_w_msg;
extern uint16    longft1_w_msg;
extern uint16    rlabs_w_msg;
extern uint8     rml_msg;
extern uint8     s1fl2p49_msg;
extern uint8     s1fl2p4a_msg;
extern sint16    s1ltsft_w;
extern uint16    tatesoll_w_msg;
extern uint8     tcas2sva_msg;
extern uint8     tcas2svb_msg;
extern uint8     tcas2svc_msg;
extern uint16    tcas2svde_w_msg;
extern uint16    tcas2svfg_w_msg;
extern uint8     tcbs2sva_msg;
extern uint8     tcbs2svb_msg;
extern uint8     tcbs2svc_msg;
extern uint16    tcbs2svde_w_msg;
extern uint16    tcbs2svfg_w_msg;
extern uint8     vfzg;

/**
    External declarations of all used functions for array signals
*/
uint8 Signals_Callback_ArrMapCur(Signals_Num_t SigNum, uint16 sizeinbytes, uint8 *dest_arr);

/**
    External declarations of all used functions for virtual signals
*/
uint32 bitfield_1003_func(sint32 param_s32);

/**
    External declarations of all used functions for bit signals
*/


/*
 ***************************************************************************************************
 * External declarations for all the DID Data functions
 ***************************************************************************************************
 */
/*DID Support from Signals is not enabled in the project
*/

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define NUM_SIGNALS_EXT  4

/*_SIGNALS_AUTO_CONFPRIV_H */
#endif
