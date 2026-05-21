/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/

#ifndef RBA_IOEXTFSCINJS_CFG_H
#define RBA_IOEXTFSCINJS_CFG_H

/*
 ***************************************************************************************************
 * Generated includes for user callback functions
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Common defines
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT                          STD_ON
#define RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE                             STD_ON
#define RBA_IOEXTFSCINJS_CFG_VERSION_INFO_API                          STD_ON
#define RBA_IOEXTFSCINJS_NUM_DEVS                                      1
#define RBA_IOEXTFSCINJS_NUM_DRAMINITWORDS                             47
#define RBA_IOEXTFSCINJS_NUM_USED_CHANNELS                             1
#define RBA_IOEXTFSCINJS_NUM_INJECTORS                                 4
#define RBA_IOEXTFSCINJS_NUM_BANKS                                     2
#define RBA_IOEXTFSCINJS_BANK0                                         0u
#define RBA_IOEXTFSCINJS_DRAMINST0                                     0u
#define RBA_IOEXTFSCINJS_INJ0                                          0u
#define RBA_IOEXTFSCINJS_NUM_DRAMINSTS                                 1
#define RBA_IOEXTFSCINJS_ACTDLYLSHS_EOC                                58
#define RBA_IOEXTFSCINJS_BLNGTH_C_OFFSET                               1
#define RBA_IOEXTFSCINJS_COUNTER3_PRESCALER                            16
#define RBA_IOEXTFSCINJS_COUNTER4_PRESCALER                            1
#define RBA_IOEXTFSCINJS_CURRISEMIN_EOC                                49
#define RBA_IOEXTFSCINJS_DACTDLYBSHS_EOC                               1
#define RBA_IOEXTFSCINJS_DIAG_TESTID_AUTODIAG                          16
#define RBA_IOEXTFSCINJS_DIAG_TESTID_BOOSTGRAD                         32
#define RBA_IOEXTFSCINJS_DIAG_TESTID_DCDC                              48
#define RBA_IOEXTFSCINJS_DIAG_TESTID_OL                                112
#define RBA_IOEXTFSCINJS_DIAG_TESTID_PREDIAG                           8
#define RBA_IOEXTFSCINJS_DIAG_TESTID_SCBAT                             80
#define RBA_IOEXTFSCINJS_DIAG_TESTID_SCGND                             64
#define RBA_IOEXTFSCINJS_DIAG_TESTID_SCHSLS                            96
#define RBA_IOEXTFSCINJS_FD2ENDVSRCDELAY_EOC                           62
#define RBA_IOEXTFSCINJS_GAINBOOST_C_FACTOR                            8680
#define RBA_IOEXTFSCINJS_GAINHOLD_C_FACTOR                             19250
#define RBA_IOEXTFSCINJS_GAINPULL_C_FACTOR                             8680
#define RBA_IOEXTFSCINJS_PLNGTH_C_OFFSET                               17
#define RBA_IOEXTFSCINJS_PRLNGTH_EOC                                   4
#define RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR                               15

/*
 ***************************************************************************************************
 * DRAM structs for accessing groups
 ***************************************************************************************************
 */
typedef struct {
    sint32 iBoostMin_s32;       /* Boost phase current limit for 2 point governor                                   */
    sint32 iBoostMax_s32;       /* Boost phase current limit for 2 point governor                                   */
    uint32 tiBoost_u32;         /* Duration of boost phase                                                          */
    sint32 iHoldMin_s32;        /* Hold phase current limit for 2 point governor                                    */
    sint32 iHoldMax_s32;        /* Hold phase current limit for 2 point governor                                    */
    uint8  numBoost_u8;         /* Number of boost cycles, or 0 if the boost phase is time controlled               */
    sint32 iPullMin_s32;        /* Pull phase current limit for 2 point governor                                    */
    sint32 iPullMax_s32;        /* Pull phase current limit for 2 point governor                                    */
    uint32 tiPull_u32;          /* Duration of pull phase                                                           */
} rba_IoExtFscInjS_xDatasetPhys_tst;

typedef struct {
    uint16 iBoostMaxMin_u16;    /* Boost phase current limit for 2 point governor                                   */
    uint16 tiBoost_u16;         /* Duration of boost phase                                                          */
    uint16 iHoldMaxMin_u16;     /* Hold phase current limit for 2 point governor                                    */
    uint16 numBoost_u16;        /* Number of boost cycles, or 0 if the boost phase is time controlled               */
    uint16 iPullMaxMin_u16;     /* Pull phase current limit for 2 point governor                                    */
    uint16 tiPull_u16;          /* Duration of pull phase                                                           */
} rba_IoExtFscInjS_xDatasetHex_tst;

typedef struct {
    uint16 stTestAct_u16;       /* Seq0 Diag Status word                                                            */
    uint16 xTestResult1_u16;    /* Seq0 Diag Timstamp 1                                                             */
    uint16 xTestResult2_u16;    /* Seq0 Diag Timstamp 2                                                             */
    uint16 xTestResult3_u16;    /* Seq0 Diag Timstamp 3                                                             */
} rba_IoExtFscInjS_xDiagData_tst;

/*
 ***************************************************************************************************
 * Diagnostic configuration defines
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_DIAG_SCBAT1_CURRISETIMMAX_SCHS                85
#define RBA_IOEXTFSCINJS_DIAG_SCBAT1_CURRISETIMMAX_SCLS                85
#define RBA_IOEXTFSCINJS_DIAG_SCBAT1_CURRISETIMMIN_SCHS                85
#define RBA_IOEXTFSCINJS_DIAG_SCBAT2_CURRISETIMMIN_SCHS                0
#define RBA_IOEXTFSCINJS_DIAG_SCGND1_TIMMIN_SCLS                       90
#define RBA_IOEXTFSCINJS_DIAG_SCGND2_TIMMAX_SCHS                       0
#define RBA_IOEXTFSCINJS_DIAG_UPDPERFLT                                2
#define RBA_IOEXTFSCINJS_DIAG_UPDPEROK                                 10

/*
 ***************************************************************************************************
 * Parameter interface index defines
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_NUM_PARA                                      44
#define RBA_IOEXTFSCINJS_NUM_PARA_CBK                                  1
#define RBA_IOEXTFSCINJS_NUM_PARA_CONST                                30
#define RBA_IOEXTFSCINJS_NUM_PARA_VAR                                  5
#define RBA_IOEXTFSCINJS_NUM_PARA_VARGRP                               4
#define RBA_IOEXTFSCINJS_PARA_IDX_ACT                                  40
#define RBA_IOEXTFSCINJS_PARA_IDX_ACTDLYHSBS_EOC                       10
#define RBA_IOEXTFSCINJS_PARA_IDX_ALLINJ_BANK0                         11
#define RBA_IOEXTFSCINJS_PARA_IDX_ALLINJ_BANK1                         12
#define RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ0                            13
#define RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ1                            14
#define RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ2                            15
#define RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ3                            16
#define RBA_IOEXTFSCINJS_PARA_IDX_DACTDLYHSLS_EOC                      17
#define RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ0                         18
#define RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ1                         19
#define RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ2                         20
#define RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ3                         21
#define RBA_IOEXTFSCINJS_PARA_IDX_DIAG_ACT                             41
#define RBA_IOEXTFSCINJS_PARA_IDX_DSET0                                1
#define RBA_IOEXTFSCINJS_PARA_IDX_DSET1                                2
#define RBA_IOEXTFSCINJS_PARA_IDX_DSET2                                3
#define RBA_IOEXTFSCINJS_PARA_IDX_DSET3                                4
#define RBA_IOEXTFSCINJS_PARA_IDX_DSETSEL                              42
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1ACTMEASDLY_EOC                    5
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1ACTMEASDLY_TOLR                   22
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASDLY_EOC                       6
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASDLY_TOLR                      23
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASLSOFF_EOC                     7
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASLSOFF_TOLR                    24
#define RBA_IOEXTFSCINJS_PARA_IDX_FD1SKIP                              8
#define RBA_IOEXTFSCINJS_PARA_IDX_FD2LNGTH_EOC                         9
#define RBA_IOEXTFSCINJS_PARA_IDX_FD2LNGTH_TOLR                        25
#define RBA_IOEXTFSCINJS_PARA_IDX_FD2LSOFF                             26
#define RBA_IOEXTFSCINJS_PARA_IDX_IBOOSTMAX_TOLR                       27
#define RBA_IOEXTFSCINJS_PARA_IDX_IBOOSTMIN_TOLR                       28
#define RBA_IOEXTFSCINJS_PARA_IDX_IHOLDMAX_TOLR                        29
#define RBA_IOEXTFSCINJS_PARA_IDX_IHOLDMIN_TOLR                        30
#define RBA_IOEXTFSCINJS_PARA_IDX_INVALID                              0
#define RBA_IOEXTFSCINJS_PARA_IDX_IPULLMAX_TOLR                        31
#define RBA_IOEXTFSCINJS_PARA_IDX_IPULLMIN_TOLR                        32
#define RBA_IOEXTFSCINJS_PARA_IDX_MEASLNGTH_TOLR                       33
#define RBA_IOEXTFSCINJS_PARA_IDX_MEASSMPL                             34
#define RBA_IOEXTFSCINJS_PARA_IDX_PRETIM                               35
#define RBA_IOEXTFSCINJS_PARA_IDX_PRSMPL1                              36
#define RBA_IOEXTFSCINJS_PARA_IDX_PRSMPL2                              37
#define RBA_IOEXTFSCINJS_PARA_IDX_TIBOOST_TOLR                         38
#define RBA_IOEXTFSCINJS_PARA_IDX_TICOUNTER                            43
#define RBA_IOEXTFSCINJS_PARA_IDX_TIPULL_TOLR                          39

/*
 ***************************************************************************************************
 * Parameter interfaces
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_GETCONFIG_ALLINJ_BANK0(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_ALLINJ_BANK0, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_ALLINJ_BANK1(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_ALLINJ_BANK1, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_BANK_INJ0(XDEST_PS32)               rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ0, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_BANK_INJ1(XDEST_PS32)               rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ1, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_BANK_INJ2(XDEST_PS32)               rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ2, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_BANK_INJ3(XDEST_PS32)               rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_BANK_INJ3, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_DEV_NUM_INJ0(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ0, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_DEV_NUM_INJ1(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ1, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_DEV_NUM_INJ2(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ2, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_DEV_NUM_INJ3(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DEV_NUM_INJ3, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_FD1ACTMEASDLY_TOLR(XDEST_PS32)      rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1ACTMEASDLY_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_FD1MEASDLY_TOLR(XDEST_PS32)         rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASDLY_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_FD1MEASLSOFF_TOLR(XDEST_PS32)       rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASLSOFF_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_FD2LNGTH_TOLR(XDEST_PS32)           rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD2LNGTH_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_FD2LSOFF(XDEST_PS32)                rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD2LSOFF, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_IBOOSTMAX_TOLR(XDEST_PS32)          rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_IBOOSTMAX_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_IBOOSTMIN_TOLR(XDEST_PS32)          rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_IBOOSTMIN_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_IHOLDMAX_TOLR(XDEST_PS32)           rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_IHOLDMAX_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_IHOLDMIN_TOLR(XDEST_PS32)           rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_IHOLDMIN_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_IPULLMAX_TOLR(XDEST_PS32)           rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_IPULLMAX_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_IPULLMIN_TOLR(XDEST_PS32)           rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_IPULLMIN_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_MEASLNGTH_TOLR(XDEST_PS32)          rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_MEASLNGTH_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_MEASSMPL(XDEST_PS32)                rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_MEASSMPL, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_PRETIM(XDEST_PS32)                  rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_PRETIM, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_PRSMPL1(XDEST_PS32)                 rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_PRSMPL1, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_PRSMPL2(XDEST_PS32)                 rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_PRSMPL2, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_TIBOOST_TOLR(XDEST_PS32)            rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_TIBOOST_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETCONFIG_TIPULL_TOLR(XDEST_PS32)             rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_TIPULL_TOLR, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETDSET_DSET_0(XDEST_PST)                     rba_IoExtFscInjS_GetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET0, XDEST_PST)
#define RBA_IOEXTFSCINJS_GETDSET_DSET_1(XDEST_PST)                     rba_IoExtFscInjS_GetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET1, XDEST_PST)
#define RBA_IOEXTFSCINJS_GETDSET_DSET_2(XDEST_PST)                     rba_IoExtFscInjS_GetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET2, XDEST_PST)
#define RBA_IOEXTFSCINJS_GETDSET_DSET_3(XDEST_PST)                     rba_IoExtFscInjS_GetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET3, XDEST_PST)
#define RBA_IOEXTFSCINJS_GETVAR_ACT(XDEST_PS32)                        rba_IoExtFscInjS_GetAct( XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_ACTDLYHSBS(XDEST_PS32)                 rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_ACTDLYHSBS_EOC, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_DACTDLYHSLS(XDEST_PS32)                rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DACTDLYHSLS_EOC, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_DIAG_ACT(XDEST_PS32)                   rba_IoExtFscInjS_GetDiagAct( XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_DSETSEL(XDEST_PS32)                    rba_IoExtFscInjS_GetGlobDSetSel( XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_FD1ACTMEASDLY(XDEST_PS32)              rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1ACTMEASDLY_EOC, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_FD1MEASDLY(XDEST_PS32)                 rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASDLY_EOC, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_FD1MEASLSOFF(XDEST_PS32)               rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASLSOFF_EOC, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_FD1SKIP(XDEST_PS32)                    rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1SKIP, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_FD2LNGTH(XDEST_PS32)                   rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD2LNGTH_EOC, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_MEASLNGTH(XDEST_PS32)                  rba_IoExtFscInjS_GetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_INVALID, XDEST_PS32)
#define RBA_IOEXTFSCINJS_GETVAR_TICOUNTER(XDEST_PS32)                  rba_IoExtFscInjS_GetTiCounter( XDEST_PS32)
#define RBA_IOEXTFSCINJS_INITDSET_DSET_0(XVALUE_ST)                    rba_IoExtFscInjS_InitGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET0, XVALUE_ST)
#define RBA_IOEXTFSCINJS_INITDSET_DSET_1(XVALUE_ST)                    rba_IoExtFscInjS_InitGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET1, XVALUE_ST)
#define RBA_IOEXTFSCINJS_INITDSET_DSET_2(XVALUE_ST)                    rba_IoExtFscInjS_InitGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET2, XVALUE_ST)
#define RBA_IOEXTFSCINJS_INITDSET_DSET_3(XVALUE_ST)                    rba_IoExtFscInjS_InitGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET3, XVALUE_ST)
#define RBA_IOEXTFSCINJS_INITVAR_ACT(XVALUE_S32)                       rba_IoExtFscInjS_InitAct( XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_ACTDLYHSBS(XVALUE_S32)                rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_ACTDLYHSBS_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_DACTDLYHSLS(XVALUE_S32)               rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DACTDLYHSLS_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_DIAG_ACT(XVALUE_S32)                  rba_IoExtFscInjS_InitDiagAct( XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_DSETSEL(XVALUE_S32)                   rba_IoExtFscInjS_InitGlobDSetSel( XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_FD1ACTMEASDLY(XVALUE_S32)             rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1ACTMEASDLY_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_FD1MEASDLY(XVALUE_S32)                rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASDLY_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_FD1MEASLSOFF(XVALUE_S32)              rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASLSOFF_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_FD1SKIP(XVALUE_S32)                   rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1SKIP, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_FD2LNGTH(XVALUE_S32)                  rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD2LNGTH_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_MEASLNGTH(XVALUE_S32)                 rba_IoExtFscInjS_InitGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_INVALID, XVALUE_S32)
#define RBA_IOEXTFSCINJS_INITVAR_TICOUNTER(XVALUE_S32)                 rba_IoExtFscInjS_InitTiCounter( XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETDSET_DSET_0(XVALUE_ST)                     rba_IoExtFscInjS_SetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET0, XVALUE_ST)
#define RBA_IOEXTFSCINJS_SETDSET_DSET_1(XVALUE_ST)                     rba_IoExtFscInjS_SetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET1, XVALUE_ST)
#define RBA_IOEXTFSCINJS_SETDSET_DSET_2(XVALUE_ST)                     rba_IoExtFscInjS_SetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET2, XVALUE_ST)
#define RBA_IOEXTFSCINJS_SETDSET_DSET_3(XVALUE_ST)                     rba_IoExtFscInjS_SetGlobalDataset((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DSET3, XVALUE_ST)
#define RBA_IOEXTFSCINJS_SETVAR_ACT(XVALUE_S32)                        rba_IoExtFscInjS_SetAct( XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_ACTDLYHSBS(XVALUE_S32)                 rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_ACTDLYHSBS_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_DACTDLYHSLS(XVALUE_S32)                rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_DACTDLYHSLS_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_DIAG_ACT(XVALUE_S32)                   rba_IoExtFscInjS_SetDiagAct( XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_DSETSEL(XVALUE_S32)                    rba_IoExtFscInjS_SetGlobDSetSel( XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_FD1ACTMEASDLY(XVALUE_S32)              rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1ACTMEASDLY_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_FD1MEASDLY(XVALUE_S32)                 rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASDLY_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_FD1MEASLSOFF(XVALUE_S32)               rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1MEASLSOFF_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_FD1SKIP(XVALUE_S32)                    rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD1SKIP, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_FD2LNGTH(XVALUE_S32)                   rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_FD2LNGTH_EOC, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_MEASLNGTH(XVALUE_S32)                  rba_IoExtFscInjS_SetGlobalParameter((uint8)RBA_IOEXTFSCINJS_PARA_IDX_INVALID, XVALUE_S32)
#define RBA_IOEXTFSCINJS_SETVAR_TICOUNTER(XVALUE_S32)                  rba_IoExtFscInjS_SetTiCounter( XVALUE_S32)
#define rba_IoExtFscInjS_GetConfig(para_e, XDEST_PS32)                 RBA_IOEXTFSCINJS_GETCONFIG_##para_e(XDEST_PS32)
#define rba_IoExtFscInjS_GetDSet(signal_e, XDEST_PS32)                 RBA_IOEXTFSCINJS_GETDSET_##signal_e(XDEST_PS32)
#define rba_IoExtFscInjS_GetVar(signal_e, XDEST_PS32)                  RBA_IOEXTFSCINJS_GETVAR_##signal_e(XDEST_PS32)
#define rba_IoExtFscInjS_InitDSet(signal_e, XVALUE_S32)                RBA_IOEXTFSCINJS_INITDSET_##signal_e(XVALUE_S32)
#define rba_IoExtFscInjS_InitVar(signal_e, XVALUE_S32)                 RBA_IOEXTFSCINJS_INITVAR_##signal_e(XVALUE_S32)
#define rba_IoExtFscInjS_SetDSet(signal_e, XVALUE_S32)                 RBA_IOEXTFSCINJS_SETDSET_##signal_e(XVALUE_S32)
#define rba_IoExtFscInjS_SetVar(signal_e, XVALUE_S32)                  RBA_IOEXTFSCINJS_SETVAR_##signal_e(XVALUE_S32)
/*
 ***************************************************************************************************
 * Injector interfaces
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_GETDIAG_CERR_0(XDEST_PU32)                    rba_IoExtFscInjS_GetCErr(0, XDEST_PU32) /* chip specific common error, e.g SPI transmission error */
#define RBA_IOEXTFSCINJS_GETDIAG_DIAG_0(XDEST_PU32)                    rba_IoExtFscInjS_GetInjDiag(0, XDEST_PU32) /* cylinder specific diagnostic information  */
#define RBA_IOEXTFSCINJS_GETDIAG_DIAG_1(XDEST_PU32)                    rba_IoExtFscInjS_GetInjDiag(1, XDEST_PU32) /* cylinder specific diagnostic information  */
#define RBA_IOEXTFSCINJS_GETDIAG_DIAG_2(XDEST_PU32)                    rba_IoExtFscInjS_GetInjDiag(2, XDEST_PU32) /* cylinder specific diagnostic information  */
#define RBA_IOEXTFSCINJS_GETDIAG_DIAG_3(XDEST_PU32)                    rba_IoExtFscInjS_GetInjDiag(3, XDEST_PU32) /* cylinder specific diagnostic information  */
#define rba_IoExtFscInjS_GetDiag(signal_e, XDEST_PU32)                 RBA_IOEXTFSCINJS_GETDIAG_##signal_e(XDEST_PU32)

/*
 ***************************************************************************************************
 * PBS array pointers to be initialized at startup
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
extern const rba_IoExtFscInjS_xBankInfo_tst * rba_IoExtFscInjS_xBankInfo_cast;
extern const rba_IoExtFscInjS_xDRamInstInfo_tst * rba_IoExtFscInjS_xDRamInstInfo_cast;
extern const rba_IoExtFscInjS_xInjectorInfo_tst * rba_IoExtFscInjS_xInjectorInfo_cast;
extern const rba_IoExtFscInjS_ParaCbk_tpfct * rba_IoExtFscInjS_xParaCbk_catpfct;
extern const sint32 * rba_IoExtFscInjS_xParaConst_cas32;
extern const rba_IoExtFscInjS_ParaInfo_tst * rba_IoExtFscInjS_xParaInfo_cast;
extern const rba_IoExtFscInjS_xUsedChannelInfo_tst * rba_IoExtFscInjS_xUsedChannelInfo_cast;
#define RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_H */

