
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

#ifndef RBA_IOSIGFSC_CFG_H
#define RBA_IOSIGFSC_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Enables/disables the whole module
#define RBA_IOSIGFSC_CFG_MODULE_ACTIVE STD_ON

// Enables/disables the development error detection functionality
#define RBA_IOSIGFSC_CFG_DEV_ERROR_DETECT STD_OFF

// Enables/disables the version info API
#define RBA_IOSIGFSC_CFG_VERSION_INFO_API STD_ON

// internal id defines
#define RBA_IOSIGFSC_PRV_ID_DCDC_NR_SIGNALS                          0
#define RBA_IOSIGFSC_PRV_ID_DOSVLV_NR_SIGNALS                        1
#define RBA_IOSIGFSC_PRV_ID_HLFBR_NR_SIGNALS                         2
#define RBA_IOSIGFSC_PRV_ID_INJ_NR_SIGNALS                           3
#define RBA_IOSIGFSC_PRV_ID_NR_DEVICES                               4
#define RBA_IOSIGFSC_PRV_ID_PROVLV_NR_SIGNALS                        5
#define RBA_IOSIGFSC_PRV_ID_QCV_NR_SIGNALS                           6
#define RBA_IOSIGFSC_PRV_ID_SPS_NR_SIGNALS                           7


// maximum defines
#define RBA_IOSIGFSC_DCDC_MAX_NR_SIGNALS                             1
#define RBA_IOSIGFSC_DOSVLV_MAX_NR_SIGNALS                           0
#define RBA_IOSIGFSC_HLFBR_MAX_NR_SIGNALS                            0
#define RBA_IOSIGFSC_INJS_MAX_NR_SIGNALS                             4
#define RBA_IOSIGFSC_PROVLV_MAX_NR_SIGNALS                           0
#define RBA_IOSIGFSC_QCV_MAX_NR_SIGNALS                              1
#define RBA_IOSIGFSC_SPS_MAX_NR_SIGNALS                              0
#define RBA_IOSIGFSC_MAX_NR_DEVICES                                  1


// dynamic inclusion of submodule headers
#include "rba_IoExtFscDcdc.h"
#include "rba_IoExtFscInjS.h"
#include "rba_IoExtFscQcv.h"


// Defines from subcomponents


// Hardware
// COMMENT OUT REASON: HWCONFIG INTERFACE NOT YET PUBLISHED
// BEGIN
// <RBA_IOSIGFSC_CFG_HARDWARE_NAMES>
// END

// Signals
//=====================================================================================================================
typedef enum
{
    RBA_IOSIGFSC_C_0_DRVEN,
    RBA_IOSIGFSC_C_0_ERR,
    RBA_IOSIGFSC_C_0_VER_HW,
    RBA_IOSIGFSC_C_0_VER_SW,
    RBA_IOSIGFSC_DCDC_0_CERR,
    RBA_IOSIGFSC_DCDC_0_DIAG,
    RBA_IOSIGFSC_DCDC_ACT,
    RBA_IOSIGFSC_DCDC_ACT_0,
    RBA_IOSIGFSC_DCDC_BMFTIM,
    RBA_IOSIGFSC_DCDC_BMFTIM_0,
    RBA_IOSIGFSC_DCDC_BMFTYPE,
    RBA_IOSIGFSC_DCDC_BMFTYPE_0,
    RBA_IOSIGFSC_DCDC_BSTCURMAX1,
    RBA_IOSIGFSC_DCDC_BSTCURMAX1_0,
    RBA_IOSIGFSC_DCDC_BSTCURMAX2,
    RBA_IOSIGFSC_DCDC_BSTCURMAX2_0,
    RBA_IOSIGFSC_DCDC_CERR,
    RBA_IOSIGFSC_DCDC_CHRGCURRH,
    RBA_IOSIGFSC_DCDC_CHRGCURRH_0,
    RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR,
    RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR_0,
    RBA_IOSIGFSC_DCDC_CHRGCURRL,
    RBA_IOSIGFSC_DCDC_CHRGCURRL_0,
    RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR,
    RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR_0,
    RBA_IOSIGFSC_DCDC_DIAG,
    RBA_IOSIGFSC_DCDC_DRVENCTRL,
    RBA_IOSIGFSC_DCDC_DRVENCTRL_0,
    RBA_IOSIGFSC_DCDC_FIXCHRGTMACT,
    RBA_IOSIGFSC_DCDC_FIXCHRGTMACT_0,
    RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT,
    RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT_0,
    RBA_IOSIGFSC_DCDC_NR_SIGNALS,
    RBA_IOSIGFSC_DCDC_PWMMODE,
    RBA_IOSIGFSC_DCDC_PWMMODE_0,
    RBA_IOSIGFSC_DCDC_PWRUPTIMEMAX,
    RBA_IOSIGFSC_DCDC_PWRUPTIMEMAX_0,
    RBA_IOSIGFSC_DCDC_SETPNTVOLT,
    RBA_IOSIGFSC_DCDC_SETPNTVOLT_0,
    RBA_IOSIGFSC_DCDC_SETPNTVOLT_TOLR,
    RBA_IOSIGFSC_DCDC_SETPNTVOLT_TOLR_0,
    RBA_IOSIGFSC_DCDC_SLEWRLSOFF,
    RBA_IOSIGFSC_DCDC_SLEWRLSOFF_0,
    RBA_IOSIGFSC_DCDC_SLEWRLSON,
    RBA_IOSIGFSC_DCDC_SLEWRLSON_0,
    RBA_IOSIGFSC_DOSVLV_NR_SIGNALS,
    RBA_IOSIGFSC_HLFBR_NR_SIGNALS,
    RBA_IOSIGFSC_INJ_0_CERR,
    RBA_IOSIGFSC_INJ_ACT,
    RBA_IOSIGFSC_INJ_ACTDLYHSBS,
    RBA_IOSIGFSC_INJ_ALLINJ_BANK0,
    RBA_IOSIGFSC_INJ_ALLINJ_BANK1,
    RBA_IOSIGFSC_INJ_BANK_INJ0,
    RBA_IOSIGFSC_INJ_BANK_INJ1,
    RBA_IOSIGFSC_INJ_BANK_INJ2,
    RBA_IOSIGFSC_INJ_BANK_INJ3,
    RBA_IOSIGFSC_INJ_DACTDLYHSLS,
    RBA_IOSIGFSC_INJ_DEV_NUM_INJ0,
    RBA_IOSIGFSC_INJ_DEV_NUM_INJ1,
    RBA_IOSIGFSC_INJ_DEV_NUM_INJ2,
    RBA_IOSIGFSC_INJ_DEV_NUM_INJ3,
    RBA_IOSIGFSC_INJ_DIAG_0,
    RBA_IOSIGFSC_INJ_DIAG_1,
    RBA_IOSIGFSC_INJ_DIAG_2,
    RBA_IOSIGFSC_INJ_DIAG_3,
    RBA_IOSIGFSC_INJ_DIAG_ACT,
    RBA_IOSIGFSC_INJ_DSETSEL,
    RBA_IOSIGFSC_INJ_DSET_0,
    RBA_IOSIGFSC_INJ_DSET_1,
    RBA_IOSIGFSC_INJ_DSET_2,
    RBA_IOSIGFSC_INJ_DSET_3,
    RBA_IOSIGFSC_INJ_FD1ACTMEASDLY,
    RBA_IOSIGFSC_INJ_FD1ACTMEASDLY_TOLR,
    RBA_IOSIGFSC_INJ_FD1MEASDLY,
    RBA_IOSIGFSC_INJ_FD1MEASDLY_TOLR,
    RBA_IOSIGFSC_INJ_FD1MEASLSOFF,
    RBA_IOSIGFSC_INJ_FD1MEASLSOFF_TOLR,
    RBA_IOSIGFSC_INJ_FD1SKIP,
    RBA_IOSIGFSC_INJ_FD2LNGTH,
    RBA_IOSIGFSC_INJ_FD2LNGTH_TOLR,
    RBA_IOSIGFSC_INJ_FD2LSOFF,
    RBA_IOSIGFSC_INJ_IBOOSTMAX_TOLR,
    RBA_IOSIGFSC_INJ_IBOOSTMIN_TOLR,
    RBA_IOSIGFSC_INJ_IHOLDMAX_TOLR,
    RBA_IOSIGFSC_INJ_IHOLDMIN_TOLR,
    RBA_IOSIGFSC_INJ_IPULLMAX_TOLR,
    RBA_IOSIGFSC_INJ_IPULLMIN_TOLR,
    RBA_IOSIGFSC_INJ_MEASLNGTH,
    RBA_IOSIGFSC_INJ_MEASLNGTH_TOLR,
    RBA_IOSIGFSC_INJ_MEASSMPL,
    RBA_IOSIGFSC_INJ_NR_SIGNALS,
    RBA_IOSIGFSC_INJ_PRETIM,
    RBA_IOSIGFSC_INJ_PRSMPL1,
    RBA_IOSIGFSC_INJ_PRSMPL2,
    RBA_IOSIGFSC_INJ_TIBOOST_TOLR,
    RBA_IOSIGFSC_INJ_TICOUNTER,
    RBA_IOSIGFSC_INJ_TIPULL_TOLR,
    RBA_IOSIGFSC_NR_DEVICES,
    RBA_IOSIGFSC_PROVLV_NR_SIGNALS,
    RBA_IOSIGFSC_QCV_0_CERR,
    RBA_IOSIGFSC_QCV_0_DIAG,
    RBA_IOSIGFSC_QCV_0_DSET_NORM,
    RBA_IOSIGFSC_QCV_0_DSET_RECAP,
    RBA_IOSIGFSC_QCV_ACT,
    RBA_IOSIGFSC_QCV_ACTDLYLSHS_TOLR,
    RBA_IOSIGFSC_QCV_CURRISEMAX_TOLR,
    RBA_IOSIGFSC_QCV_CURRISEMIN_TOLR,
    RBA_IOSIGFSC_QCV_CURR_TOLR,
    RBA_IOSIGFSC_QCV_FWLNGTH,
    RBA_IOSIGFSC_QCV_FWLNGTH_TOLR,
    RBA_IOSIGFSC_QCV_HCURH_TOLR,
    RBA_IOSIGFSC_QCV_HCURL_TOLR,
    RBA_IOSIGFSC_QCV_NR_SIGNALS,
    RBA_IOSIGFSC_QCV_PCURH_TOLR,
    RBA_IOSIGFSC_QCV_PCURL_TOLR,
    RBA_IOSIGFSC_QCV_PLNGTH_TOLR,
    RBA_IOSIGFSC_QCV_PRETIM,
    RBA_IOSIGFSC_QCV_PRLNGTH_TOLR,
    RBA_IOSIGFSC_QCV_PRSMPL1_TOLR,
    RBA_IOSIGFSC_QCV_PSLNGTH_TOLR,
    RBA_IOSIGFSC_QCV_PWM1HT_TOLR,
    RBA_IOSIGFSC_QCV_PWM1PER_TOLR,
    RBA_IOSIGFSC_QCV_PWM2HT_TOLR,
    RBA_IOSIGFSC_QCV_PWM2PER_TOLR,
    RBA_IOSIGFSC_QCV_PWM3HT_TOLR,
    RBA_IOSIGFSC_QCV_PWM3PER_TOLR,
    RBA_IOSIGFSC_QCV_SDLNGTH,
    RBA_IOSIGFSC_QCV_SDLNGTH_TOLR,
    RBA_IOSIGFSC_QCV_TIME_TOLR,
    RBA_IOSIGFSC_SPS_NR_SIGNALS
} rba_IoSigFsc_Signal_ten;





#endif
