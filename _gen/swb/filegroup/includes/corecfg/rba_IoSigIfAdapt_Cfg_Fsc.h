/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGIFADAPT_CFG_FSC_H
#define RBA_IOSIGIFADAPT_CFG_FSC_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

#define RBA_IOSIGIFADAPT_FSC_CFG_MODULE_ACTIVE STD_ON

#if (defined(RBA_IOSIGIFADAPT_FSC_CFG_MODULE_ACTIVE) && (RBA_IOSIGIFADAPT_FSC_CFG_MODULE_ACTIVE == STD_ON))

#include "rba_IoSigFsc.h"
#if (!defined(RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#endif

// Signal names
typedef enum
{
    C_0_DRVEN                                          = RBA_IOSIGFSC_C_0_DRVEN,
    C_0_ERR                                            = RBA_IOSIGFSC_C_0_ERR,
    C_0_VER_HW                                         = RBA_IOSIGFSC_C_0_VER_HW,
    C_0_VER_SW                                         = RBA_IOSIGFSC_C_0_VER_SW,
    DCDC_0_CERR                                        = RBA_IOSIGFSC_DCDC_0_CERR,
    DCDC_0_DIAG                                        = RBA_IOSIGFSC_DCDC_0_DIAG,
    DCDC_ACT                                           = RBA_IOSIGFSC_DCDC_ACT,
    DCDC_ACT_0                                         = RBA_IOSIGFSC_DCDC_ACT_0,
    DCDC_BMFTIM                                        = RBA_IOSIGFSC_DCDC_BMFTIM,
    DCDC_BMFTIM_0                                      = RBA_IOSIGFSC_DCDC_BMFTIM_0,
    DCDC_BMFTYPE                                       = RBA_IOSIGFSC_DCDC_BMFTYPE,
    DCDC_BMFTYPE_0                                     = RBA_IOSIGFSC_DCDC_BMFTYPE_0,
    DCDC_BSTCURMAX1                                    = RBA_IOSIGFSC_DCDC_BSTCURMAX1,
    DCDC_BSTCURMAX1_0                                  = RBA_IOSIGFSC_DCDC_BSTCURMAX1_0,
    DCDC_BSTCURMAX2                                    = RBA_IOSIGFSC_DCDC_BSTCURMAX2,
    DCDC_BSTCURMAX2_0                                  = RBA_IOSIGFSC_DCDC_BSTCURMAX2_0,
    DCDC_CERR                                          = RBA_IOSIGFSC_DCDC_CERR,
    DCDC_CHRGCURRH                                     = RBA_IOSIGFSC_DCDC_CHRGCURRH,
    DCDC_CHRGCURRH_0                                   = RBA_IOSIGFSC_DCDC_CHRGCURRH_0,
    DCDC_CHRGCURRH_TOLR                                = RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR,
    DCDC_CHRGCURRH_TOLR_0                              = RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR_0,
    DCDC_CHRGCURRL                                     = RBA_IOSIGFSC_DCDC_CHRGCURRL,
    DCDC_CHRGCURRL_0                                   = RBA_IOSIGFSC_DCDC_CHRGCURRL_0,
    DCDC_CHRGCURRL_TOLR                                = RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR,
    DCDC_CHRGCURRL_TOLR_0                              = RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR_0,
    DCDC_DIAG                                          = RBA_IOSIGFSC_DCDC_DIAG,
    DCDC_DRVENCTRL                                     = RBA_IOSIGFSC_DCDC_DRVENCTRL,
    DCDC_DRVENCTRL_0                                   = RBA_IOSIGFSC_DCDC_DRVENCTRL_0,
    DCDC_FIXCHRGTMACT                                  = RBA_IOSIGFSC_DCDC_FIXCHRGTMACT,
    DCDC_FIXCHRGTMACT_0                                = RBA_IOSIGFSC_DCDC_FIXCHRGTMACT_0,
    DCDC_FIXCHRGTMDEACT                                = RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT,
    DCDC_FIXCHRGTMDEACT_0                              = RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT_0,
    DCDC_NR_SIGNALS                                    = RBA_IOSIGFSC_DCDC_NR_SIGNALS,
    DCDC_PWMMODE                                       = RBA_IOSIGFSC_DCDC_PWMMODE,
    DCDC_PWMMODE_0                                     = RBA_IOSIGFSC_DCDC_PWMMODE_0,
    DCDC_PWRUPTIMEMAX                                  = RBA_IOSIGFSC_DCDC_PWRUPTIMEMAX,
    DCDC_PWRUPTIMEMAX_0                                = RBA_IOSIGFSC_DCDC_PWRUPTIMEMAX_0,
    DCDC_SETPNTVOLT                                    = RBA_IOSIGFSC_DCDC_SETPNTVOLT,
    DCDC_SETPNTVOLT_0                                  = RBA_IOSIGFSC_DCDC_SETPNTVOLT_0,
    DCDC_SETPNTVOLT_TOLR                               = RBA_IOSIGFSC_DCDC_SETPNTVOLT_TOLR,
    DCDC_SETPNTVOLT_TOLR_0                             = RBA_IOSIGFSC_DCDC_SETPNTVOLT_TOLR_0,
    DCDC_SLEWRLSOFF                                    = RBA_IOSIGFSC_DCDC_SLEWRLSOFF,
    DCDC_SLEWRLSOFF_0                                  = RBA_IOSIGFSC_DCDC_SLEWRLSOFF_0,
    DCDC_SLEWRLSON                                     = RBA_IOSIGFSC_DCDC_SLEWRLSON,
    DCDC_SLEWRLSON_0                                   = RBA_IOSIGFSC_DCDC_SLEWRLSON_0,
    DOSVLV_NR_SIGNALS                                  = RBA_IOSIGFSC_DOSVLV_NR_SIGNALS,
    FSCHAL_NR_DEVICES                                  = RBA_IOSIGFSC_NR_DEVICES,
    HLFBR_NR_SIGNALS                                   = RBA_IOSIGFSC_HLFBR_NR_SIGNALS,
    INJ_0_CERR                                         = RBA_IOSIGFSC_INJ_0_CERR,
    INJ_ACT                                            = RBA_IOSIGFSC_INJ_ACT,
    INJ_ACTDLYHSBS                                     = RBA_IOSIGFSC_INJ_ACTDLYHSBS,
    INJ_ALLINJ_BANK0                                   = RBA_IOSIGFSC_INJ_ALLINJ_BANK0,
    INJ_ALLINJ_BANK1                                   = RBA_IOSIGFSC_INJ_ALLINJ_BANK1,
    INJ_BANK_INJ0                                      = RBA_IOSIGFSC_INJ_BANK_INJ0,
    INJ_BANK_INJ1                                      = RBA_IOSIGFSC_INJ_BANK_INJ1,
    INJ_BANK_INJ2                                      = RBA_IOSIGFSC_INJ_BANK_INJ2,
    INJ_BANK_INJ3                                      = RBA_IOSIGFSC_INJ_BANK_INJ3,
    INJ_DACTDLYHSLS                                    = RBA_IOSIGFSC_INJ_DACTDLYHSLS,
    INJ_DEV_NUM_INJ0                                   = RBA_IOSIGFSC_INJ_DEV_NUM_INJ0,
    INJ_DEV_NUM_INJ1                                   = RBA_IOSIGFSC_INJ_DEV_NUM_INJ1,
    INJ_DEV_NUM_INJ2                                   = RBA_IOSIGFSC_INJ_DEV_NUM_INJ2,
    INJ_DEV_NUM_INJ3                                   = RBA_IOSIGFSC_INJ_DEV_NUM_INJ3,
    INJ_DIAG_0                                         = RBA_IOSIGFSC_INJ_DIAG_0,
    INJ_DIAG_1                                         = RBA_IOSIGFSC_INJ_DIAG_1,
    INJ_DIAG_2                                         = RBA_IOSIGFSC_INJ_DIAG_2,
    INJ_DIAG_3                                         = RBA_IOSIGFSC_INJ_DIAG_3,
    INJ_DIAG_ACT                                       = RBA_IOSIGFSC_INJ_DIAG_ACT,
    INJ_DSETSEL                                        = RBA_IOSIGFSC_INJ_DSETSEL,
    INJ_DSET_0                                         = RBA_IOSIGFSC_INJ_DSET_0,
    INJ_DSET_1                                         = RBA_IOSIGFSC_INJ_DSET_1,
    INJ_DSET_2                                         = RBA_IOSIGFSC_INJ_DSET_2,
    INJ_DSET_3                                         = RBA_IOSIGFSC_INJ_DSET_3,
    INJ_FD1ACTMEASDLY                                  = RBA_IOSIGFSC_INJ_FD1ACTMEASDLY,
    INJ_FD1ACTMEASDLY_TOLR                             = RBA_IOSIGFSC_INJ_FD1ACTMEASDLY_TOLR,
    INJ_FD1MEASDLY                                     = RBA_IOSIGFSC_INJ_FD1MEASDLY,
    INJ_FD1MEASDLY_TOLR                                = RBA_IOSIGFSC_INJ_FD1MEASDLY_TOLR,
    INJ_FD1MEASLSOFF                                   = RBA_IOSIGFSC_INJ_FD1MEASLSOFF,
    INJ_FD1MEASLSOFF_TOLR                              = RBA_IOSIGFSC_INJ_FD1MEASLSOFF_TOLR,
    INJ_FD1SKIP                                        = RBA_IOSIGFSC_INJ_FD1SKIP,
    INJ_FD2LNGTH                                       = RBA_IOSIGFSC_INJ_FD2LNGTH,
    INJ_FD2LNGTH_TOLR                                  = RBA_IOSIGFSC_INJ_FD2LNGTH_TOLR,
    INJ_FD2LSOFF                                       = RBA_IOSIGFSC_INJ_FD2LSOFF,
    INJ_IBOOSTMAX_TOLR                                 = RBA_IOSIGFSC_INJ_IBOOSTMAX_TOLR,
    INJ_IBOOSTMIN_TOLR                                 = RBA_IOSIGFSC_INJ_IBOOSTMIN_TOLR,
    INJ_IHOLDMAX_TOLR                                  = RBA_IOSIGFSC_INJ_IHOLDMAX_TOLR,
    INJ_IHOLDMIN_TOLR                                  = RBA_IOSIGFSC_INJ_IHOLDMIN_TOLR,
    INJ_IPULLMAX_TOLR                                  = RBA_IOSIGFSC_INJ_IPULLMAX_TOLR,
    INJ_IPULLMIN_TOLR                                  = RBA_IOSIGFSC_INJ_IPULLMIN_TOLR,
    INJ_MEASLNGTH                                      = RBA_IOSIGFSC_INJ_MEASLNGTH,
    INJ_MEASLNGTH_TOLR                                 = RBA_IOSIGFSC_INJ_MEASLNGTH_TOLR,
    INJ_MEASSMPL                                       = RBA_IOSIGFSC_INJ_MEASSMPL,
    INJ_NR_SIGNALS                                     = RBA_IOSIGFSC_INJ_NR_SIGNALS,
    INJ_PRETIM                                         = RBA_IOSIGFSC_INJ_PRETIM,
    INJ_PRSMPL1                                        = RBA_IOSIGFSC_INJ_PRSMPL1,
    INJ_PRSMPL2                                        = RBA_IOSIGFSC_INJ_PRSMPL2,
    INJ_TIBOOST_TOLR                                   = RBA_IOSIGFSC_INJ_TIBOOST_TOLR,
    INJ_TICOUNTER                                      = RBA_IOSIGFSC_INJ_TICOUNTER,
    INJ_TIPULL_TOLR                                    = RBA_IOSIGFSC_INJ_TIPULL_TOLR,
    PROVLV_NR_SIGNALS                                  = RBA_IOSIGFSC_PROVLV_NR_SIGNALS,
    QCV_0_CERR                                         = RBA_IOSIGFSC_QCV_0_CERR,
    QCV_0_DIAG                                         = RBA_IOSIGFSC_QCV_0_DIAG,
    QCV_0_DSET_NORM                                    = RBA_IOSIGFSC_QCV_0_DSET_NORM,
    QCV_0_DSET_RECAP                                   = RBA_IOSIGFSC_QCV_0_DSET_RECAP,
    QCV_ACT                                            = RBA_IOSIGFSC_QCV_ACT,
    QCV_ACTDLYLSHS_TOLR                                = RBA_IOSIGFSC_QCV_ACTDLYLSHS_TOLR,
    QCV_CURRISEMAX_TOLR                                = RBA_IOSIGFSC_QCV_CURRISEMAX_TOLR,
    QCV_CURRISEMIN_TOLR                                = RBA_IOSIGFSC_QCV_CURRISEMIN_TOLR,
    QCV_CURR_TOLR                                      = RBA_IOSIGFSC_QCV_CURR_TOLR,
    QCV_FWLNGTH                                        = RBA_IOSIGFSC_QCV_FWLNGTH,
    QCV_FWLNGTH_TOLR                                   = RBA_IOSIGFSC_QCV_FWLNGTH_TOLR,
    QCV_HCURH_TOLR                                     = RBA_IOSIGFSC_QCV_HCURH_TOLR,
    QCV_HCURL_TOLR                                     = RBA_IOSIGFSC_QCV_HCURL_TOLR,
    QCV_NR_SIGNALS                                     = RBA_IOSIGFSC_QCV_NR_SIGNALS,
    QCV_PCURH_TOLR                                     = RBA_IOSIGFSC_QCV_PCURH_TOLR,
    QCV_PCURL_TOLR                                     = RBA_IOSIGFSC_QCV_PCURL_TOLR,
    QCV_PLNGTH_TOLR                                    = RBA_IOSIGFSC_QCV_PLNGTH_TOLR,
    QCV_PRETIM                                         = RBA_IOSIGFSC_QCV_PRETIM,
    QCV_PRLNGTH_TOLR                                   = RBA_IOSIGFSC_QCV_PRLNGTH_TOLR,
    QCV_PRSMPL1_TOLR                                   = RBA_IOSIGFSC_QCV_PRSMPL1_TOLR,
    QCV_PSLNGTH_TOLR                                   = RBA_IOSIGFSC_QCV_PSLNGTH_TOLR,
    QCV_PWM1HT_TOLR                                    = RBA_IOSIGFSC_QCV_PWM1HT_TOLR,
    QCV_PWM1PER_TOLR                                   = RBA_IOSIGFSC_QCV_PWM1PER_TOLR,
    QCV_PWM2HT_TOLR                                    = RBA_IOSIGFSC_QCV_PWM2HT_TOLR,
    QCV_PWM2PER_TOLR                                   = RBA_IOSIGFSC_QCV_PWM2PER_TOLR,
    QCV_PWM3HT_TOLR                                    = RBA_IOSIGFSC_QCV_PWM3HT_TOLR,
    QCV_PWM3PER_TOLR                                   = RBA_IOSIGFSC_QCV_PWM3PER_TOLR,
    QCV_SDLNGTH                                        = RBA_IOSIGFSC_QCV_SDLNGTH,
    QCV_SDLNGTH_TOLR                                   = RBA_IOSIGFSC_QCV_SDLNGTH_TOLR,
    QCV_TIME_TOLR                                      = RBA_IOSIGFSC_QCV_TIME_TOLR,
    SPS_NR_SIGNALS                                     = RBA_IOSIGFSC_SPS_NR_SIGNALS
} Fsc_Signal_t;

#endif
