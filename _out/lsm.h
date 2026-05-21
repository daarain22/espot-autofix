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

#ifndef RBA_IOSIGIFADAPT_LSM_H
#define RBA_IOSIGIFADAPT_LSM_H

/**
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"

/**
 **********************************************************************************************************************
 * Macros / Defines
 **********************************************************************************************************************
 */

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/**************************************************************************************************/
/*                                                                                                */
/* Defines, Enumerators for Lsm working with device driver Cj135                                  */
/*                                                                                                */
/*                              CCC   JJJJJ    111   333   55555                                  */
/*                             C   C      J   11 1  3   3  5                                      */
/*                             C          J  1   1      3  5 55                                   */
/*                             C          J      1     3       5                                  */
/*                             C          J      1      3      5                                  */
/*                             C   C  J   J      1  3   3  5   5                                  */
/*                              CCC    JJJ       1   333    555                                   */
/*                                                                                                */
/**************************************************************************************************/

#define CJ135_MEAS_TIME                                 RBA_IOEXTCJ135_MEAS_TIME_E
#define CJ135_MEAS_PHI                                  RBA_IOEXTCJ135_MEAS_PHI_E
#define CJ135_MEAS_IP                                   RBA_IOEXTCJ135_MEAS_IP_E
#define CJ135_MEAS_IPOK                                 RBA_IOEXTCJ135_MEAS_IPOK_E
#define CJ135_MEAS_UN0                                  RBA_IOEXTCJ135_MEAS_UN0_E
#define CJ135_MEAS_URIE                                 RBA_IOEXTCJ135_MEAS_URIE_E
#define CJ135_MEAS_UGI                                  RBA_IOEXTCJ135_MEAS_UGI_E
#define CJ135_MEAS_UGA                                  RBA_IOEXTCJ135_MEAS_UGA_E
#define CJ135_MEAS_UG0                                  RBA_IOEXTCJ135_MEAS_UG0_E
#define CJ135_MEAS_URIA                                 RBA_IOEXTCJ135_MEAS_URIA_E
#define CJ135_MEAS_UAPE                                 RBA_IOEXTCJ135_MEAS_UAPE_E
#define CJ135_MEAS_UIPE                                 RBA_IOEXTCJ135_MEAS_UIPE_E
#define CJ135_MEAS_UOFFIPE1                             RBA_IOEXTCJ135_MEAS_UOFFIPE1_E
#define CJ135_MEAS_UOFFIPE2                             RBA_IOEXTCJ135_MEAS_UOFFIPE2_E
#define CJ135_MEAS_UP                                   RBA_IOEXTCJ135_MEAS_UP_E
#define CJ135_MEAS_UOFFVCCI1                            RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E
#define CJ135_MEAS_UOFFVCCI2                            RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E
#define CJ135_MEAS_UCAL                                 RBA_IOEXTCJ135_MEAS_UCAL_E
#define CJ135_MEAS_UGUI                                 RBA_IOEXTCJ135_MEAS_UGUI_E
#define CJ135_MEAS_UGUA                                 RBA_IOEXTCJ135_MEAS_UGUA_E
#define CJ135_MEAS_UP0                                  RBA_IOEXTCJ135_MEAS_UP0_E
#define CJ135_MEAS_UG0A                                 RBA_IOEXTCJ135_MEAS_UG0A_E
#define CJ135_MEAS_UG0I                                 RBA_IOEXTCJ135_MEAS_UG0I_E
#define CJ135_MEAS_UG0IEI                               RBA_IOEXTCJ135_MEAS_UG0IEI_E
#define CJ135_MEAS_UG0IAI                               RBA_IOEXTCJ135_MEAS_UG0IAI_E
#define CJ135_MEAS_UG0E                                 RBA_IOEXTCJ135_MEAS_UG0E_E
#define CJ135_MEAS_UOFFGND1                             RBA_IOEXTCJ135_MEAS_UOFFGND1_E
#define CJ135_MEAS_UREF1                                RBA_IOEXTCJ135_MEAS_UREF1_E
#define CJ135_MEAS_UOFFGND2                             RBA_IOEXTCJ135_MEAS_UOFFGND2_E
#define CJ135_MEAS_UREF21                               RBA_IOEXTCJ135_MEAS_UREF21_E
#define CJ135_MEAS_UREF22                               RBA_IOEXTCJ135_MEAS_UREF22_E
#define CJ135_MEAS_UOFFGND3                             RBA_IOEXTCJ135_MEAS_UOFFGND3_E
#define CJ135_MEAS_UREF3                                RBA_IOEXTCJ135_MEAS_UREF3_E
#define CJ135_MEAS_UOFFVCC1                             RBA_IOEXTCJ135_MEAS_UOFFVCC1_E
#define CJ135_MEAS_UOFFVCC2                             RBA_IOEXTCJ135_MEAS_UOFFVCC2_E
#define CJ135_MEAS_UOFFVCC3                             RBA_IOEXTCJ135_MEAS_UOFFVCC3_E
#define CJ135_MEAS_UOFFMES                              RBA_IOEXTCJ135_MEAS_UOFFMES_E
#define CJ135_MEAS_UGK                                  RBA_IOEXTCJ135_MEAS_UGK_E
#define CJ135_MEAS_UGKAV                                RBA_IOEXTCJ135_MEAS_UGKAV_E
#define CJ135_MEAS_UIPCAL                               RBA_IOEXTCJ135_MEAS_UIPCAL_E
#define CJ135_MEAS_UIPCALAV                             RBA_IOEXTCJ135_MEAS_UIPCALAV_E
#define CJ135_MEAS_MODE                                 RBA_IOEXTCJ135_MEAS_MODE_E
#define CJ135_MEAS_STWRD1                               RBA_IOEXTCJ135_MEAS_STWRD1_E
#define CJ135_MEAS_STWRD2                               RBA_IOEXTCJ135_MEAS_STWRD2_E
#define CJ135_MEAS_STWRD3                               RBA_IOEXTCJ135_MEAS_STWRD3_E
#define CJ135_MEAS_NUMFAILPOS                           RBA_IOEXTCJ135_MEAS_NUMFAILPOS_E
#define CJ135_MEAS_UI21                                 RBA_IOEXTCJ135_MEAS_UI21_E
#define CJ135_MEAS_UA2                                  RBA_IOEXTCJ135_MEAS_UA2_E
#define CJ135_MEAS_UA31                                 RBA_IOEXTCJ135_MEAS_UA31_E
#define CJ135_MEAS_UA32                                 RBA_IOEXTCJ135_MEAS_UA32_E
#define CJ135_MEAS_UA33                                 RBA_IOEXTCJ135_MEAS_UA33_E
#define CJ135_MEAS_UI22                                 RBA_IOEXTCJ135_MEAS_UI22_E
#define CJ135_MEAS_UI23                                 RBA_IOEXTCJ135_MEAS_UI23_E
#define CJ135_MEAS_UI24                                 RBA_IOEXTCJ135_MEAS_UI24_E
#define CJ135_MEAS_UI4                                  RBA_IOEXTCJ135_MEAS_UI4_E
#define CJ135_MEAS_NUM                                  RBA_IOEXTCJ135_MEAS_NUM_VALUES_E


#define CJ135_REG_CONFIGDSP                             RBA_IOEXTCJ135_CH_CONFDSP_E
#define CJ135_REG_IPOFF                                 RBA_IOEXTCJ135_CH_IPOFF_E
#define CJ135_REG_MODE                                  RBA_IOEXTCJ135_CH_MODE_E
#define CJ135_REG_REFPAT                                RBA_IOEXTCJ135_CH_REFPAT_E
#define CJ135_REG_STEERPAT                              RBA_IOEXTCJ135_CH_STEERPAT_E
#define CJ135_REG_TRIM                                  RBA_IOEXTCJ135_CH_TRIM_E
#define CJ135_REG_UNSET                                 RBA_IOEXTCJ135_CH_UNSET_E
#define CJ135_REG_UNB0                                  RBA_IOEXTCJ135_CH_UNB0_E
#define CJ135_REG_UNB1                                  RBA_IOEXTCJ135_CH_UNB1_E
#define CJ135_REG_UNB2                                  RBA_IOEXTCJ135_CH_UNB2_E
#define CJ135_REG_UP0LEAN                               RBA_IOEXTCJ135_CH_UP0LN_E
#define CJ135_REG_UP0RICH                               RBA_IOEXTCJ135_CH_UP0RCH_E
#define CJ135_REG_UPB0                                  RBA_IOEXTCJ135_CH_UPB0_E
#define CJ135_REG_UPB1                                  RBA_IOEXTCJ135_CH_UPB1_E
#define CJ135_REG_UPB2                                  RBA_IOEXTCJ135_CH_UPB2_E
#define CJ135_REG_ACTMODE                               RBA_IOEXTCJ135_REG_ACTMODE_E
#define CJ135_REG_VIRTUAL1                              RBA_IOEXTCJ135_REG_VIRTUAL1_E
#define CJ135_REGPART_MODE                              RBA_IOEXTCJ135_REGPART_MODE_E
#define CJ135_REGPART_TAKEDATA                          RBA_IOEXTCJ135_REGPART_TAKEDATA_E
#define CJ135_REGPART_OFF                               RBA_IOEXTCJ135_REGPART_OFF_E
#define CJ135_REGPART_LP                                RBA_IOEXTCJ135_REGPART_LP_E
#define CJ135_REGPART_LN                                RBA_IOEXTCJ135_REGPART_LN_E
#define CJ135_REGPART_REF                               RBA_IOEXTCJ135_REGPART_REF_E
#define CJ135_REGPART_OPT                               RBA_IOEXTCJ135_REGPART_OPT_E
#define CJ135_REGPART_URIA                              RBA_IOEXTCJ135_REGPART_URIA_E
#define CJ135_REGPART_MK                                RBA_IOEXTCJ135_REGPART_MK_E
#define CJ135_REGPART_FUSKS                             RBA_IOEXTCJ135_REGPART_FUSKS_E
#define CJ135_REGPART_FU0HYS                            RBA_IOEXTCJ135_REGPART_FU0HYS_E
#define CJ135_REGPART_RESDSP                            RBA_IOEXTCJ135_REGPART_RESDSP_E
#define CJ135_REGPART_RESUP                             RBA_IOEXTCJ135_REGPART_RESUP_E
#define CJ135_REGPART_RESUN                             RBA_IOEXTCJ135_REGPART_RESUN_E
#define CJ135_REGPART_A1UP                              RBA_IOEXTCJ135_REGPART_A1UP_E
#define CJ135_REGPART_A1UN                              RBA_IOEXTCJ135_REGPART_A1UN_E
#define CJ135_REGPART_EN_SP                             RBA_IOEXTCJ135_REGPART_EN_SP_E
#define CJ135_REGPART_TRIMSQR                           RBA_IOEXTCJ135_REGPART_TRIMSQR_E
#define CJ135_REGPART_TRIMSQ                            RBA_IOEXTCJ135_REGPART_TRIMSQ_E
#define CJ135_REGPART_DSPDIAGDIS                        RBA_IOEXTCJ135_REGPART_DSPDIAGDIS_E
#define CJ135_REGPART_IPSM                              RBA_IOEXTCJ135_REGPART_IPSM_E
#define CJ135_REGPART_PATTERN                           RBA_IOEXTCJ135_REGPART_PATTERN_E
#define CJ135_REG_PART                                  RBA_IOEXTCJ135_NUM_REG_VALUES_E
#define CJ135_REGPART_N3MEASACTV                        RBA_IOEXTCJ135_REGPART_N3MEASACTV_E
#define CJ135_REGPART_V1BIT1                            RBA_IOEXTCJ135_REGPART_V1BIT1_E
#define CJ135_REGPART_V1BIT2                            RBA_IOEXTCJ135_REGPART_V1BIT2_E
#define CJ135_REGPART_V1BIT3                            RBA_IOEXTCJ135_REGPART_V1BIT3_E
#define CJ135_REGPART_V1BIT4                            RBA_IOEXTCJ135_REGPART_V1BIT4_E
#define CJ135_REGPART_V1BIT5                            RBA_IOEXTCJ135_REGPART_V1BIT5_E
#define CJ135_REGPART_SWTONRCODMEASOFF                  RBA_IOEXTCJ135_REGPART_SWTONRCODMEASOFF_E
#define CJ135_REGPART_V1BF2                             RBA_IOEXTCJ135_REGPART_V1BF2_E
#define CJ135_REGPART_V1BF3                             RBA_IOEXTCJ135_REGPART_V1BF3_E
#define CJ135_REGPART_V1BF4                             RBA_IOEXTCJ135_REGPART_V1BF4_E

/*------------------------------------------------------------------------------------------------*/
/* Signalnames used as parameters for interfaces Lsm_Get and Lsm_Set                              */
/*------------------------------------------------------------------------------------------------*/
/* Enumeration of CJ135 measurement signal names and CJ135 register names       */
/* These enumerators are used as parameters for Lsm_Get function by DE software */
/* when reading measurement data or register contents                           */
/* THIS ENUMERATOR MUST HAVE THE SAME ORDER AS CJ135_MEAS_VALS_E at cj135_pub.h */
typedef enum
{
    /* parameter for measurement values */
    LSM_MEAS_TIME                = CJ135_MEAS_TIME,                      /*  0 */
    LSM_MEAS_PHI                 = CJ135_MEAS_PHI,                       /*  1 */
    LSM_MEAS_IP                  = CJ135_MEAS_IP,                        /*  2 */
    LSM_MEAS_IPOK                = CJ135_MEAS_IPOK,                      /*  3 */
    LSM_MEAS_UN0                 = CJ135_MEAS_UN0,                       /*  4 */
    LSM_MEAS_URIE                = CJ135_MEAS_URIE,                      /*  5 */
    LSM_MEAS_UGI                 = CJ135_MEAS_UGI,                       /*  6 */
    LSM_MEAS_UGA                 = CJ135_MEAS_UGA,                       /*  7 */
    LSM_MEAS_UG0                 = CJ135_MEAS_UG0,                       /*  8 */
    LSM_MEAS_URIA                = CJ135_MEAS_URIA,                      /*  9 */
    LSM_MEAS_UAPE                = CJ135_MEAS_UAPE,                      /* 10 */
    LSM_MEAS_UIPE                = CJ135_MEAS_UIPE,                      /* 11 */
    LSM_MEAS_UOFFIPE1            = CJ135_MEAS_UOFFIPE1,                  /* 12 */
    LSM_MEAS_UOFFIPE2            = CJ135_MEAS_UOFFIPE2,                  /* 13 */
    LSM_MEAS_UP                  = CJ135_MEAS_UP,                        /* 14 */
    LSM_MEAS_UOFFVCCI1           = CJ135_MEAS_UOFFVCCI1,                 /* 15 */
    LSM_MEAS_UOFFVCCI2           = CJ135_MEAS_UOFFVCCI2,                 /* 16 */
    LSM_MEAS_UCAL                = CJ135_MEAS_UCAL,                      /* 17 */
    LSM_MEAS_UGUI                = CJ135_MEAS_UGUI,                      /* 18 */
    LSM_MEAS_UGUA                = CJ135_MEAS_UGUA,                      /* 19 */
    LSM_MEAS_UP0                 = CJ135_MEAS_UP0,                       /* 20 */
    LSM_MEAS_UG0A                = CJ135_MEAS_UG0A,                      /* 21 */
    LSM_MEAS_UG0I                = CJ135_MEAS_UG0I,                      /* 22 */
    LSM_MEAS_UG0IEI              = CJ135_MEAS_UG0IEI,                    /* 23 */
    LSM_MEAS_UG0IAI              = CJ135_MEAS_UG0IAI,                    /* 24 */
    LSM_MEAS_UG0E                = CJ135_MEAS_UG0E,                      /* 25 */
    LSM_MEAS_UOFFGND1            = CJ135_MEAS_UOFFGND1,                  /* 26 */
    LSM_MEAS_UREF1               = CJ135_MEAS_UREF1,                     /* 27 */
    LSM_MEAS_UOFFGND2            = CJ135_MEAS_UOFFGND2,                  /* 28 */
    LSM_MEAS_UREF21              = CJ135_MEAS_UREF21,                    /* 29 */
    LSM_MEAS_UREF22              = CJ135_MEAS_UREF22,                    /* 30 */
    LSM_MEAS_UOFFGND3            = CJ135_MEAS_UOFFGND3,                  /* 31 */
    LSM_MEAS_UREF3               = CJ135_MEAS_UREF3,                     /* 32 */
    LSM_MEAS_UOFFVCC1            = CJ135_MEAS_UOFFVCC1,                  /* 33 */
    LSM_MEAS_UOFFVCC2            = CJ135_MEAS_UOFFVCC2,                  /* 34 */
    LSM_MEAS_UOFFVCC3            = CJ135_MEAS_UOFFVCC3,                  /* 35 */
    LSM_MEAS_UOFFMES             = CJ135_MEAS_UOFFMES,                   /* 36 */
    LSM_MEAS_UGK                 = CJ135_MEAS_UGK,                       /* 37 */
    LSM_MEAS_UGKAV               = CJ135_MEAS_UGKAV,                     /* 38 */
    LSM_MEAS_UIPCAL              = CJ135_MEAS_UIPCAL,                    /* 39 */
    LSM_MEAS_UIPCALAV            = CJ135_MEAS_UIPCALAV,                  /* 40 */
    LSM_MEAS_MODE                = CJ135_MEAS_MODE,                      /* 41 */
    LSM_MEAS_STWRD1              = CJ135_MEAS_STWRD1,                    /* 42 */
    LSM_MEAS_STWRD2              = CJ135_MEAS_STWRD2,                    /* 43 */
    LSM_MEAS_STWRD3              = CJ135_MEAS_STWRD3,                    /* 44 */
    LSM_MEAS_NUMFAILPOS          = CJ135_MEAS_NUMFAILPOS,                /* 45 */
    LSM_MEAS_UI21                = CJ135_MEAS_UI21,                      /* 46  new at NORMAL3  */
    LSM_MEAS_UA2                 = CJ135_MEAS_UA2,                       /* 47 ,new at NORMAL3  */
    LSM_MEAS_UA31                = CJ135_MEAS_UA31,                      /* 48 ,new at NORMAL3  */
    LSM_MEAS_UA32                = CJ135_MEAS_UA32,                      /* 49 ,new at NORMAL3  */
    LSM_MEAS_UA33                = CJ135_MEAS_UA33,                      /* 50 ,new at NORMAL3  */
    LSM_MEAS_UI22                = CJ135_MEAS_UI22,                      /* 51 ,new at NORMAL3  */
    LSM_MEAS_UI23                = CJ135_MEAS_UI23,                      /* 52 ,new at NORMAL3  */
    LSM_MEAS_UI24                = CJ135_MEAS_UI24,                      /* 53 ,new at NORMAL3  */
    LSM_MEAS_UI4                 = CJ135_MEAS_UI4,                       /* 54 ,new at NORMAL3  */
    LSM_MEAS_NUM                 = CJ135_MEAS_NUM                        /* 55 */
}LSM_MEAS_VALS_E;

typedef enum
{ /* from here the parameters for registers at register bank are following */
   LSM_REG_CONFIGDSP             = CJ135_REG_CONFIGDSP,                  /* 0  ConfDsp SPI Channel  */
   LSM_REG_IPOFF                 = CJ135_REG_IPOFF,                      /* 1  IpOff SPI Channel    */
   LSM_REG_MODE                  = CJ135_REG_MODE,                       /* 2  Mode SPI Channel     */
   LSM_REG_REFPAT                = CJ135_REG_REFPAT,                     /* 3  RefPat SPI Channel   */
   LSM_REG_STEERPAT              = CJ135_REG_STEERPAT,                   /* 4  SteerPat SPI Channel */
   LSM_REG_TRIM                  = CJ135_REG_TRIM,                       /* 5  Trim SPI Channel     */
   LSM_REG_UNSET                 = CJ135_REG_UNSET,                      /* 6  UnSet SPI Channel    */
   LSM_REG_UNB0                  = CJ135_REG_UNB0,                       /* 7  Unb0 SPI Channel     */
   LSM_REG_UNB1                  = CJ135_REG_UNB1,                       /* 8  Unb1 SPI Channel     */
   LSM_REG_UNB2                  = CJ135_REG_UNB2,                       /* 9  Unb2 SPI Channel     */
   LSM_REG_UP0LEAN               = CJ135_REG_UP0LEAN,                    /* 10 Up0Ln SPI Channel    */
   LSM_REG_UP0RICH               = CJ135_REG_UP0RICH,                    /* 11 Up0Rch SPI Channel   */
   LSM_REG_UPB0                  = CJ135_REG_UPB0,                       /* 12 Upb0 SPI Channel     */
   LSM_REG_UPB1                  = CJ135_REG_UPB1,                       /* 13 Upb1 SPI Channel     */
   LSM_REG_UPB2                  = CJ135_REG_UPB2,                       /* 14 Upb2 SPI Channel     */
   LSM_REG_ACTMODE               = CJ135_REG_ACTMODE,                    /* 15 ACTMODE Register     */
   LSM_REG_VIRTUAL1              = CJ135_REG_VIRTUAL1,                   /* 16 ACTMODE Register     */
   /* from here the parameters for parts of registers at register bank are following            */
   LSM_REGPART_MODE              = CJ135_REGPART_MODE,                   /* 17  register MODE       */
   LSM_REGPART_TAKEDATA          = CJ135_REGPART_TAKEDATA,               /* 18  register MODE       */
   LSM_REGPART_OFF               = CJ135_REGPART_OFF,                    /* 19  register MODE       */
   LSM_REGPART_LP                = CJ135_REGPART_LP,                     /* 20  register MODE       */
   LSM_REGPART_LN                = CJ135_REGPART_LN,                     /* 21  register MODE       */
   LSM_REGPART_REF               = CJ135_REGPART_REF,                    /* 22  register MODE       */
   LSM_REGPART_OPT               = CJ135_REGPART_OPT,                    /* 23  register MODE       */
   LSM_REGPART_URIA              = CJ135_REGPART_URIA,                   /* 24  register MODE       */
   LSM_REGPART_MK                = CJ135_REGPART_MK,                     /* 25  register MODE       */
   LSM_REGPART_FUSKS             = CJ135_REGPART_FUSKS,                  /* 26  register CONFDSP    */
   LSM_REGPART_FU0HYS            = CJ135_REGPART_FU0HYS,                 /* 27  register CONFDSP    */
   LSM_REGPART_RESDSP            = CJ135_REGPART_RESDSP,                 /* 28  register CONFDSP    */
   LSM_REGPART_RESUP             = CJ135_REGPART_RESUP,                  /* 29  register CONFDSP    */
   LSM_REGPART_RESUN             = CJ135_REGPART_RESUN,                  /* 30  register CONFDSP    */
   LSM_REGPART_A1UP              = CJ135_REGPART_A1UP,                   /* 31  register CONFDSP    */
   LSM_REGPART_A1UN              = CJ135_REGPART_A1UN,                   /* 32  register CONFDSP    */
   LSM_REGPART_EN_SP             = CJ135_REGPART_EN_SP,                  /* 33  register CONFDSP    */
   LSM_REGPART_TRIMSQR           = CJ135_REGPART_TRIMSQR,                /* 34  register TRIM       */
   LSM_REGPART_TRIMSQ            = CJ135_REGPART_TRIMSQ,                 /* 35  register TRIM       */
   LSM_REGPART_DSPDIAGDIS        = CJ135_REGPART_DSPDIAGDIS,             /* 36  register TRIM       */
   LSM_REGPART_IPSM              = CJ135_REGPART_IPSM,                   /* 37  register STEERPAT   */
   LSM_REGPART_PATTERN           = CJ135_REGPART_PATTERN,                /* 38  register STEERPAT   */
   LSM_REGPART_N3MEASACTV        = CJ135_REGPART_N3MEASACTV,             /* 39  virtual register    */
   LSM_REGPART_V1BIT1            = CJ135_REGPART_V1BIT1,                 /* 40  virtual register    */
   LSM_REGPART_V1BIT2            = CJ135_REGPART_V1BIT2,                 /* 41  virtual register    */
   LSM_REGPART_V1BIT3            = CJ135_REGPART_V1BIT3,                 /* 42  virtual register    */
   LSM_REGPART_V1BIT4            = CJ135_REGPART_V1BIT4,                 /* 43  virtual register    */
   LSM_REGPART_V1BIT5            = CJ135_REGPART_V1BIT5,                 /* 44  virtual register    */
   LSM_REGPART_SWTONRCODMEASOFF  = CJ135_REGPART_SWTONRCODMEASOFF,       /* 45  virtual register    */
   LSM_REGPART_V1BF2             = CJ135_REGPART_V1BF2,                  /* 46  virtual register    */
   LSM_REGPART_V1BF3             = CJ135_REGPART_V1BF3,                  /* 47  virtual register    */
   LSM_REGPART_V1BF4             = CJ135_REGPART_V1BF4,                  /* 48  virtual register    */
   LSM_REG_PART                  = CJ135_REG_PART                        /* 49  Number of reg val   */
}LSM_REG_VAL_E;

/* Re-definition of register names for formerly UNB0, UNB1, UNB2 (necessary for NORMAL3/C1 ASIC step) */
#define LSM_REG_KP                                      LSM_REG_UNB0
#define LSM_REG_KI                                      LSM_REG_UNB1
#define LSM_REG_KD                                      LSM_REG_UNB2

/* Re-definition of register names for formerly UPB0, UPB1, UPB2 (necessary for NORMAL3/C1 ASIC step) */
#define LSM_REG_IPSET                                   LSM_REG_UPB0
#define LSM_REG_IPBLACK                                 LSM_REG_UPB1
#define LSM_REG_KRF                                     LSM_REG_UPB2

/* Re-definition of register names for formerly A1UP, A1UN (necessary for NORMAL3/C1 ASIC step) */
#define LSM_REGPART_IPSET                               LSM_REGPART_A1UP
#define LSM_REGPART_DSET                                LSM_REGPART_A1UN

#define LSM_REGPART_RESXDK                              LSM_REGPART_RESUP

/*------------------------------------------------------------------------------------------------*/
/* Defines for interface Lsm_Set (at CJ135)                                                       */
/*                                                                                                */
/*                      L      SSS   MM     MM         SSS   EEEEE  TTTTT                         */
/*                      L     S   S  M M   M M        S   S  E        T                           */
/*                      L     S      M  M M  M        S      E        T                           */
/*                      L      SSS   M   M   M         SSS   EEEE     T                           */
/*                      L         S  M       M            S  E        T                           */
/*                      L     S   S  M       M        S   S  E        T                           */
/*                      LLLLL  SSS   M       M  ____   SSS   EEEEE    T                           */
/*                                                                                                */
/*------------------------------------------------------------------------------------------------*/


/*                                                                                    */
/* Parameters for setting the operation mode of CJ135 with parameter LSM_REGPART_MODE */
/* ATTENTION: these parameters will NOT work with parameter LSM_REG_MODE !!!          */
/*                                                                                    */
/* example: Lsm_Set((uint32)LSM_REGPART_MODE, (uint16)LSM_MODE_SWTON, (uint32)LSM_1); */
/*                                                                                    */
#define CJ135_MODE_RST                                  RBA_IOEXTCJ135_MODE_RST_E
#define CJ135_MODE_IDLE                                 RBA_IOEXTCJ135_MODE_IDLE_E
#define CJ135_MODE_SWTON                                RBA_IOEXTCJ135_MODE_SWTON_E
#define CJ135_MODE_NORM1                                RBA_IOEXTCJ135_MODE_NORM1_E
#define CJ135_MODE_NORM2                                RBA_IOEXTCJ135_MODE_NORM2_E
#define CJ135_MODE_WRMUP                                RBA_IOEXTCJ135_MODE_WRMUP_E
#define CJ135_MODE_NORM3                                RBA_IOEXTCJ135_MODE_NORM3_E
#define CJ135_MODE_FAIL                                 RBA_IOEXTCJ135_MODE_FAIL_E
#define CJ135_MODE_UNUSED                               RBA_IOEXTCJ135_MODE_UNUSED_E

#define LSM_MODE_IDLE                                   CJ135_MODE_IDLE
#define LSM_MODE_SWTON                                  CJ135_MODE_SWTON
#define LSM_MODE_NORM1                                  CJ135_MODE_NORM1
#define LSM_MODE_NORM2                                  CJ135_MODE_NORM2
#define LSM_MODE_WRMUP                                  CJ135_MODE_WRMUP
#define LSM_MODE_NORM3                                  CJ135_MODE_NORM3
#define LSM_MODE_FAIL                                   CJ135_MODE_FAIL

/* define for enabling the takedata flag at register MODE of register bank */
#define CJ135_TAKEDATA_SET                              RBA_IOEXTCJ135_TAKEDATA_SET
#define LSM_TAKEDATA_SET                                CJ135_TAKEDATA_SET

/* defines for different values to be written to register parts of MODE register */
#define CJ135_OPT_UIPE_VAL                              RBA_IOEXTCJ135_OPT_UIPE_VAL
#define CJ135_OPT_UOFFIPE1_VAL                          RBA_IOEXTCJ135_OPT_UOFFIPE1_VAL
#define CJ135_OPT_UOFFIPE2_VAL                          RBA_IOEXTCJ135_OPT_UOFFIPE2_VAL

#define CJ135_OPT_UOFFVCCI1_VAL                         RBA_IOEXTCJ135_OPT_UOFFVCCI1_VAL
#define CJ135_OPT_UOFFVCCI2_VAL                         RBA_IOEXTCJ135_OPT_UOFFVCCI2_VAL

#define CJ135_OFF_UOFFGND1                              RBA_IOEXTCJ135_OFF_UOFFGND1
#define CJ135_OFF_UOFFGND2                              RBA_IOEXTCJ135_OFF_UOFFGND2
#define CJ135_OFF_UOFFGND3                              RBA_IOEXTCJ135_OFF_UOFFGND3
#define CJ135_OFF_UOFFVCC1                              RBA_IOEXTCJ135_OFF_UOFFVCC1
#define CJ135_OFF_UOFFVCC2                              RBA_IOEXTCJ135_OFF_UOFFVCC2
#define CJ135_OFF_UOFFVCC3                              RBA_IOEXTCJ135_OFF_UOFFVCC3

#define CJ135_REF_UREF1                                 RBA_IOEXTCJ135_REF_UREF1
#define CJ135_REF_UREF21                                RBA_IOEXTCJ135_REF_UREF21
#define CJ135_REF_UREF22                                RBA_IOEXTCJ135_REF_UREF22
#define CJ135_REF_UREF3                                 RBA_IOEXTCJ135_REF_UREF3

#define LSM_OPT_UIPE_VAL                                CJ135_OPT_UIPE_VAL
#define LSM_OPT_UOFFIPE1_VAL                            CJ135_OPT_UOFFIPE1_VAL
#define LSM_OPT_UOFFIPE2_VAL                            CJ135_OPT_UOFFIPE2_VAL

#define LSM_OPT_UOFFVCCI1_VAL                           CJ135_OPT_UOFFVCCI1_VAL
#define LSM_OPT_UOFFVCCI2_VAL                           CJ135_OPT_UOFFVCCI2_VAL

#define LSM_OFF_UOFFGND1                                CJ135_OFF_UOFFGND1
#define LSM_OFF_UOFFGND2                                CJ135_OFF_UOFFGND2
#define LSM_OFF_UOFFGND3                                CJ135_OFF_UOFFGND3
#define LSM_OFF_UOFFVCC1                                CJ135_OFF_UOFFVCC1
#define LSM_OFF_UOFFVCC2                                CJ135_OFF_UOFFVCC2
#define LSM_OFF_UOFFVCC3                                CJ135_OFF_UOFFVCC3

#define LSM_REF_UREF1                                   CJ135_REF_UREF1
#define LSM_REF_UREF21                                  CJ135_REF_UREF21
#define LSM_REF_UREF22                                  CJ135_REF_UREF22
#define LSM_REF_UREF3                                   CJ135_REF_UREF3

/* Defines for evaluation of return values of Lsm_Set interface                                   */
/* These defines can be used for clearing all other bits and comparing the result                 */
/*                                                                                                */
/* LSM_WR_REQ_ACCPT   - write order accepted                                                      */
/* LSM_WR_REQ_TDBSY   - register takedata cycle busy, write order rejected                        */
/* LSM_WR_REQ_MODEERR - Invalid mode requested.                                                   */

/* Bit values of return value used in Cj135_Set() (Lsm_Set()) */
#define CJ135_WR_REQ_ACCPT                              RBA_IOEXTCJ135_WR_REQ_ACCPT
#define CJ135_WR_REQ_MODEERR                            RBA_IOEXTCJ135_WR_REQ_MODEERR
#define CJ135_WR_REQ_TDBSY                              RBA_IOEXTCJ135_WR_REQ_TDBSY

#define LSM_WR_REQ_ACCPT                                CJ135_WR_REQ_ACCPT
#define LSM_WR_REQ_MODEERR                              CJ135_WR_REQ_MODEERR
#define LSM_WR_REQ_TDBSY                                CJ135_WR_REQ_TDBSY

/*------------------------------------------------------------------------------------------------*/
/* Defines for interface Lsm_Get (at CJ135)                                                       */
/*                                                                                                */
/*                      L      SSS   MM     MM         GGG   EEEEE  TTTTT                         */
/*                      L     S   S  M M   M M        G   G  E        T                           */
/*                      L     S      M  M M  M        G      E        T                           */
/*                      L      SSS   M   M   M        G GGG  EEEE     T                           */
/*                      L         S  M       M        G   G  E        T                           */
/*                      L     S   S  M       M        G   G  E        T                           */
/*                      LLLLL  SSS   M       M  ____   GGG   EEEEE    T                           */
/*                                                                                                */
/*------------------------------------------------------------------------------------------------*/

/* Defines for evaluation of return values of Lsm_Get interface when reading MEASUREMENT value    */
/* These defines can be used for clearing all other bits and comparing the result                 */

/* Bit values of return value Return Value of Cj135_Get_RamMeas() (Lsm_Get())*/
/* BIT0: Bit value for the read status of Mode. If the mode of the RAM bank is already requested by the
   higher layer software, then this bit is set to ONE.*/
#define CJ135_RAMBNK_STMODEREAD_SET         (uint32)RBA_IOEXTCJ135_RAMBNK_STMODEREAD
#define CJ135_RAMBNK_STMODEREAD_BP          (uint32)RBA_IOEXTCJ135_RAMBNK_STMODEREAD_BP

#define LSM_RAMBNK_STMODEREAD_BP                    CJ135_RAMBNK_STMODEREAD_BP
#define LSM_MEASVAL_STMODEREAD_SET                  CJ135_RAMBNK_STMODEREAD_SET
#define LSM_MEASVAL_STMODEREAD_BP                   CJ135_RAMBNK_STMODEREAD_BP
/* BIT1: Validity of the measurement value requested.
   The requested measurement value is invalid
        1. if the RAM is not read even once.
        2. if the measurement value does not belong to the mode of the ram bank read */
#define CJ135_RAMBNK_STVALIDITY_SET         (uint32)RBA_IOEXTCJ135_RAMBNK_STVALIDITY
#define CJ135_RAMBNK_STVALIDITY_BP          (uint32)RBA_IOEXTCJ135_RAMBNK_STVALIDITY_BP

#define LSM_RAMBNK_STVALIDITY_BP                    CJ135_RAMBNK_STVALIDITY_BP
#define LSM_MEASVAL_VALID_SET                       CJ135_RAMBNK_STVALIDITY_SET
#define LSM_MEASVAL_VALID_BP                        CJ135_RAMBNK_STVALIDITY_BP

/* BIT2: If a Spi error was seen in atleast one read of the ram bank. In this case the whole RAM is set
   as SPI error. Do not evaluate the data returned. */
#define CJ135_RAMBNK_STSPIERROR_SET         (uint32)RBA_IOEXTCJ135_RAMBNK_STSPIERROR
#define CJ135_RAMBNK_STSPIERROR_BP          (uint32)RBA_IOEXTCJ135_RAMBNK_STSPIERROR_BP

#define LSM_RAMBNK_STSPIERROR_BP                    CJ135_RAMBNK_STSPIERROR_BP
#define LSM_MEASVAL_SPIERR_SET                      CJ135_RAMBNK_STSPIERROR_SET
#define LSM_MEASVAL_SPIERR_BP                       CJ135_RAMBNK_STSPIERROR_BP

/* BIT3: The presence of a RAM failure is indicated by this bit*/
#define CJ135_RAMBNK_STFAILURE_SET          (uint32)RBA_IOEXTCJ135_RAMBNK_STFAILURE
#define CJ135_RAMBNK_STFAILURE_BP           (uint32)RBA_IOEXTCJ135_RAMBNK_STFAILURE_BP

#define LSM_RAMBNK_STFAILURE_BP                     CJ135_RAMBNK_STFAILURE_BP
#define LSM_MEASVAL_STFAILURE_SET                   CJ135_RAMBNK_STFAILURE_SET
#define LSM_MEASVAL_STFAILURE_BP                    CJ135_RAMBNK_STFAILURE_BP

/* BIT4: If the previously read RAM bank was not read by the higher software layers, and a new read of RAM
  bank has taken place, then the Data lost bit is set.*/
#define CJ135_RAMBNK_STDATALOST_SET         (uint32)RBA_IOEXTCJ135_RAMBNK_STDATALOST
#define CJ135_RAMBNK_STDATALOST_BP          (uint32)RBA_IOEXTCJ135_RAMBNK_STDATALOST_BP

#define LSM_RAMBNK_STDATALOST_BP                    CJ135_RAMBNK_STDATALOST_BP
#define LSM_MEASVAL_LOST_SET                        CJ135_RAMBNK_STDATALOST_SET
#define LSM_MEASVAL_LOST_BP                         CJ135_RAMBNK_STDATALOST_BP

/* BITs 24 to 27: Number of values copied for the requested Measurement value. Max of 16values*/
#define CJ135_RAMBNK_NUMMEASVAL_BP                  RBA_IOEXTCJ135_RAMBNK_NUMMEASVAL_BP
#define CJ135_RAMBNK_NUMMEASVAL_MSK         (uint32)RBA_IOEXTCJ135_RAMBNK_NUMMEASVAL_MSK

#define LSM_MEASVAL_NUMVALS_BP                      CJ135_RAMBNK_NUMMEASVAL_BP
#define LSM_MEASVAL_NUMVALS_MSK                     CJ135_RAMBNK_NUMMEASVAL_MSK

/*Bit values of return value Return Value of Cj135_Get_RamMeas() for TimeStamp (Lsm_Get())*/
#define CJ135_TIMESTAMP_STREAD_BP                   RBA_IOEXTCJ135_TIMESTAMP_STREAD_BP
#define CJ135_TIMESTAMP_STREAD_SET                  RBA_IOEXTCJ135_TIMESTAMP_STREAD_SET
#define CJ135_TIMESTAMP_STVALIDITY_BP               RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_BP
#define CJ135_TIMESTAMP_STVALIDITY_SET              RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_SET

#define LSM_TIMESTAMP_STREAD_BP                     CJ135_TIMESTAMP_STREAD_BP
#define LSM_TIMESTAMP_STREAD_SET                    CJ135_TIMESTAMP_STREAD_SET
#define LSM_TIMESTAMP_STVALIDITY_BP                 CJ135_TIMESTAMP_STVALIDITY_BP
#define LSM_TIMESTAMP_STVALIDITY_SET                CJ135_TIMESTAMP_STVALIDITY_SET

/*Bit values of return value Return Value of Cj135_Get_RamMeas() for engine position (PHI) (Lsm_Get())*/
#define CJ135_PHISTAMP_STREAD_BP                    RBA_IOEXTCJ135_PHISTAMP_STREAD_BP
#define CJ135_PHISTAMP_STREAD_SET                   RBA_IOEXTCJ135_PHISTAMP_STREAD_SET
#define CJ135_PHISTAMP_STVALIDITY_BP                RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_BP
#define CJ135_PHISTAMP_STVALIDITY_SET               RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_SET

#define LSM_PHISTAMP_STREAD_BP                      CJ135_PHISTAMP_STREAD_BP
#define LSM_PHISTAMP_STREAD_SET                     CJ135_PHISTAMP_STREAD_SET
#define LSM_PHISTAMP_STVALIDITY_BP                  CJ135_PHISTAMP_STVALIDITY_BP
#define LSM_PHISTAMP_STVALIDITY_SET                 CJ135_PHISTAMP_STVALIDITY_SET

/* Defines for evaluation of return values of Lsm_Get interface when reading REGISTER value       */
/* These defines can be used for clearing all other bits and comparing the result                 */

/*Bit values of return value used in Cj135_GetRegVal() (Lsm_Get())*/

#define CJ135_REGBNK_STREQ_BP                       RBA_IOEXTCJ135_REGBNK_STREQ_BP

/*BIT1: Validity of the value asked and passed. - The value is read atleast once */
#define CJ135_REGBNK_STVALIDITY_SET         (uint32)RBA_IOEXTCJ135_REGBNK_STVALIDITY_SET
#define CJ135_REGBNK_STVALIDITY_BP          (uint32)RBA_IOEXTCJ135_REGBNK_STVALIDITY_BP

#define LSM_REGVAL_VALID                            CJ135_REGBNK_STVALIDITY_SET
#define LSM_REGBNK_STVALIDITY_BP                    CJ135_REGBNK_STVALIDITY_BP

/*BIT2: Spi error info for the register value requested.*/
#define CJ135_REGBNK_STSPIERROR_REQREG_MSK  (uint32)RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_MSK
#define CJ135_REGBNK_STSPIERROR_REQREG_BP   (uint32)RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_BP

#define LSM_REGVAL_SPIERR_REQREG_MSK                CJ135_REGBNK_STSPIERROR_REQREG_MSK
#define LSM_REGVAL_SPIERR_REQREG_BP                 CJ135_REGBNK_STSPIERROR_REQREG_BP

/* BITs 8 to 23 - SPI error information of all the 15 registers.
   (SPI error for ACTMODE register can not be validated)
   This information can be used to debounce the spi error during register read.*/
#define CJ135_REGBNK_STSPIERROR_ALLREG_MSK  (uint32)RBA_IOEXTCJ135_REGBNK_STSPIERROR_ALLREG_MSK
#define CJ135_REGBNK_STSPIERROR_ALLREG_BP   (uint32)RBA_IOEXTCJ135_REGBNK_STSPIERROR_ALLREG_BP

#define LSM_REGVAL_SPIERR_ALLREG_MSK                CJ135_REGBNK_STSPIERROR_ALLREG_MSK
#define LSM_REGVAL_SPIERR_ALLREG_BP                 CJ135_REGBNK_STSPIERROR_ALLREG_BP

/* Defines for evaluating the results from Lsm_Get interface for REGISTER PART        */
/* These defines can be used for clearing all other bits or bitfields of the returned */
/* register value (LSM_xxx_MSK). After masking the not interesting part of the value  */
/* another define can be used for shifting the interesting part to the LSB position   */
/* (LSM_xxx_POS).                                                                     */
/* defines for bitfields at MODE registers of register bank at CJ135 */

#define CJ135_TAKEDATA_REG_POS                      RBA_IOEXTCJ135_TAKEDATA_REG_POS
#define CJ135_TAKEDATA_MSK                          RBA_IOEXTCJ135_TAKEDATA_MSK

#define LSM_TAKEDATA_POS                            CJ135_TAKEDATA_REG_POS
#define LSM_TAKEDATA_MSK                            CJ135_TAKEDATA_MSK


#define CJ135_MODE_REG_POS                          RBA_IOEXTCJ135_MODE_REG_POS
#define CJ135_MODE_MSK                              RBA_IOEXTCJ135_MODE_MSK

#define LSM_MODE_POS                                CJ135_MODE_REG_POS
#define LSM_MODE_MSK                                CJ135_MODE_MSK


#define CJ135_MK_REG_POS                            RBA_IOEXTCJ135_MK_REG_POS
#define CJ135_MK_MSK                                RBA_IOEXTCJ135_MK_MSK

#define LSM_MK_POS                                  CJ135_MK_REG_POS
#define LSM_MK_MSK                                  CJ135_MK_MSK


#define CJ135_URIA_REG_POS                          RBA_IOEXTCJ135_URIA_REG_POS
#define CJ135_URIA_MSK                              RBA_IOEXTCJ135_URIA_MSK

#define LSM_URIA_POS                                CJ135_URIA_REG_POS
#define LSM_URIA_MSK                                CJ135_URIA_MSK


#define CJ135_OPT_REG_POS                           RBA_IOEXTCJ135_OPT_REG_POS
#define CJ135_OPT_MSK                               RBA_IOEXTCJ135_OPT_MSK

#define LSM_OPT_POS                                 CJ135_OPT_REG_POS
#define LSM_OPT_MSK                                 CJ135_OPT_MSK


#define CJ135_REF_REG_POS                           RBA_IOEXTCJ135_REF_REG_POS
#define CJ135_REF_MSK                               RBA_IOEXTCJ135_REF_MSK

#define LSM_REF_POS                                 CJ135_REF_REG_POS
#define LSM_REF_MSK                                 CJ135_REF_MSK


#define CJ135_LN_REG_POS                            RBA_IOEXTCJ135_LN_REG_POS
#define CJ135_LN_MSK                                RBA_IOEXTCJ135_LN_MSK

#define LSM_LN_POS                                  CJ135_LN_REG_POS
#define LSM_LN_MSK                                  CJ135_LN_MSK


#define CJ135_LP_REG_POS                            RBA_IOEXTCJ135_LP_REG_POS
#define CJ135_LP_MSK                                RBA_IOEXTCJ135_LP_MSK

#define LSM_LP_POS                                  CJ135_LP_REG_POS
#define LSM_LP_MSK                                  CJ135_LP_MSK


#define CJ135_OFF_REG_POS                           RBA_IOEXTCJ135_OFF_REG_POS
#define CJ135_OFF_MSK                               RBA_IOEXTCJ135_OFF_MSK

#define LSM_OFF_POS                                 CJ135_OFF_REG_POS
#define LSM_OFF_MSK                                 CJ135_OFF_MSK

/* defines for CONFIGDSP register */

#define CJ135_FUSKS_REG_POS                         RBA_IOEXTCJ135_FUSKS_REG_POS
#define CJ135_FUSKS_MSK                             RBA_IOEXTCJ135_FUSKS_MSK

#define LSM_FUSKS_POS                               CJ135_FUSKS_REG_POS
#define LSM_FUSKS_MSK                               CJ135_FUSKS_MSK


#define CJ135_FU0HYS_REG_POS                        RBA_IOEXTCJ135_FU0HYS_REG_POS
#define CJ135_FU0HYS_MSK                            RBA_IOEXTCJ135_FU0HYS_MSK

#define LSM_FU0HYS_POS                              CJ135_FU0HYS_REG_POS
#define LSM_FU0HYS_MSK                              CJ135_FU0HYS_MSK


#define CJ135_RESDSP_REG_POS                        RBA_IOEXTCJ135_RESDSP_REG_POS
#define CJ135_RESDSP_MSK                            RBA_IOEXTCJ135_RESDSP_MSK

#define LSM_RESDSP_POS                              CJ135_RESDSP_REG_POS
#define LSM_RESDSP_MSK                              CJ135_RESDSP_MSK


#define CJ135_RESUP_REG_POS                         RBA_IOEXTCJ135_RESUP_REG_POS
#define CJ135_RESUP_MSK                             RBA_IOEXTCJ135_RESUP_MSK

#define LSM_RESUP_POS                               CJ135_RESUP_REG_POS
#define LSM_RESUP_MSK                               CJ135_RESUP_MSK

/* new name of bit RESUP -> RESxdk */

#define CJ135_RESXDK_REG_POS                        RBA_IOEXTCJ135_RESXDK_REG_POS
#define CJ135_RESXDK_MSK                            RBA_IOEXTCJ135_RESXDK_MSK

#define LSM_RESXDK_REG_POS                          CJ135_RESXDK_REG_POS
#define LSM_RESXDK_MSK                              CJ135_RESXDK_MSK


#define CJ135_RESUN_REG_POS                         RBA_IOEXTCJ135_RESUN_REG_POS
#define CJ135_RESUN_MSK                             RBA_IOEXTCJ135_RESUN_MSK

#define LSM_RESUN_POS                               CJ135_RESUN_REG_POS
#define LSM_RESUN_MSK                               CJ135_RESUN_MSK


#define CJ135_A1UP_REG_POS                          RBA_IOEXTCJ135_A1UP_REG_POS
#define CJ135_A1UP_MSK                              RBA_IOEXTCJ135_A1UP_MSK

#define LSM_A1UP_POS                                CJ135_A1UP_REG_POS
#define LSM_A1UP_MSK                                CJ135_A1UP_MSK


#define CJ135_A1UN_REG_POS                          RBA_IOEXTCJ135_A1UN_REG_POS
#define CJ135_A1UN_MSK                              RBA_IOEXTCJ135_A1UN_MSK

#define LSM_A1UN_POS                                CJ135_A1UN_REG_POS
#define LSM_A1UN_MSK                                CJ135_A1UN_MSK

/* new name of bit A1UN -> D_SET */

#define CJ135_DSET_REG_POS                          RBA_IOEXTCJ135_DSET_REG_POS
#define CJ135_DSET_MSK                              RBA_IOEXTCJ135_DSET_MSK

#define LSM_DSET_REG_POS                            CJ135_DSET_REG_POS
#define LSM_DSET_MSK                                CJ135_DSET_MSK


#define CJ135_ENSP_REG_POS                          RBA_IOEXTCJ135_ENSP_REG_POS
#define CJ135_ENSP_MSK                              RBA_IOEXTCJ135_ENSP_MSK

#define LSM_ENSP_REG_POS                            CJ135_ENSP_REG_POS
#define LSM_ENSP_MSK                                CJ135_ENSP_MSK

/* defines for TRIM register */

#define CJ135_TRIMSQR_REG_POS                       RBA_IOEXTCJ135_TRIMSQR_REG_POS
#define CJ135_TRIMSQR_MSK                           RBA_IOEXTCJ135_TRIMSQR_MSK

#define LSM_TRIMSQR_POS                             CJ135_TRIMSQR_REG_POS
#define LSM_TRIMSQR_MSK                             CJ135_TRIMSQR_MSK


#define CJ135_TRIMSQ_REG_POS                        RBA_IOEXTCJ135_TRIMSQ_REG_POS
#define CJ135_TRIMSQ_MSK                            RBA_IOEXTCJ135_TRIMSQ_MSK

#define LSM_TRIMSQ_POS                              CJ135_TRIMSQ_REG_POS
#define LSM_TRIMSQ_MSK                              CJ135_TRIMSQ_MSK


#define CJ135_DSPDIAGDIS_REG_POS                    RBA_IOEXTCJ135_DSPDIAGDIS_REG_POS
#define CJ135_DSPDIAGDIS_MSK                        RBA_IOEXTCJ135_DSPDIAGDIS_MSK

#define LSM_DSPDIAGDIS_POS                          CJ135_DSPDIAGDIS_REG_POS
#define LSM_DSPDIAGDIS_MSK                          CJ135_DSPDIAGDIS_MSK

/* #defines for STEERPAT register */

#define CJ135_IPSM_REG_POS                          RBA_IOEXTCJ135_IPSM_REG_POS
#define CJ135_IPSM_MSK                              RBA_IOEXTCJ135_IPSM_MSK

#define LSM_IPSM_REG_POS                            CJ135_IPSM_REG_POS
#define LSM_IPSM_MSK                                CJ135_IPSM_MSK


#define CJ135_PATTERN_REG_POS                       RBA_IOEXTCJ135_PATTERN_REG_POS
#define CJ135_PATTERN_MSK                           RBA_IOEXTCJ135_PATTERN_MSK

#define LSM_PATTERN_REG_POS                         CJ135_PATTERN_REG_POS
#define LSM_PATTERN_MSK                             CJ135_PATTERN_MSK

/* defines for virtual register */

#define CJ135_N3MEASACTV_VREG_POS                   RBA_IOEXTCJ135_N3MEASACTV_VREG_POS
#define CJ135_N3MEASACTV_MSK                        RBA_IOEXTCJ135_N3MEASACTV_MSK

#define LSM_N3MEASACTV_VREG_POS                     CJ135_N3MEASACTV_VREG_POS
#define LSM_N3MEASACTV_MSK                          CJ135_N3MEASACTV_MSK


#define CJ135_V1BIT1_VREG_POS                       RBA_IOEXTCJ135_V1BIT1_VREG_POS
#define CJ135_V1BIT1_MSK                            RBA_IOEXTCJ135_V1BIT1_MSK

#define LSM_V1BIT1_VREG_POS                         CJ135_V1BIT1_VREG_POS
#define LSM_V1BIT1_MSK                              CJ135_V1BIT1_MSK


#define CJ135_V1BIT2_VREG_POS                       RBA_IOEXTCJ135_V1BIT2_VREG_POS
#define CJ135_V1BIT2_MSK                            RBA_IOEXTCJ135_V1BIT2_MSK

#define LSM_V1BIT2_VREG_POS                         CJ135_V1BIT2_VREG_POS
#define LSM_V1BIT2_MSK                              CJ135_V1BIT2_MSK


#define CJ135_V1BIT3_VREG_POS                       RBA_IOEXTCJ135_V1BIT3_VREG_POS
#define CJ135_V1BIT3_MSK                            RBA_IOEXTCJ135_V1BIT3_MSK

#define LSM_V1BIT3_VREG_POS                         CJ135_V1BIT3_VREG_POS
#define LSM_V1BIT3_MSK                              CJ135_V1BIT3_MSK


#define CJ135_V1BIT4_VREG_POS                       RBA_IOEXTCJ135_V1BIT4_VREG_POS
#define CJ135_V1BIT4_MSK                            RBA_IOEXTCJ135_V1BIT4_MSK

#define LSM_V1BIT4_VREG_POS                         CJ135_V1BIT4_VREG_POS
#define LSM_V1BIT4_MSK                              CJ135_V1BIT4_MSK


#define CJ135_V1BIT5_VREG_POS                       RBA_IOEXTCJ135_V1BIT5_VREG_POS
#define CJ135_V1BIT5_MSK                            RBA_IOEXTCJ135_V1BIT5_MSK

#define LSM_V1BIT5_VREG_POS                         CJ135_V1BIT5_VREG_POS
#define LSM_V1BIT5_MSK                              CJ135_V1BIT5_MSK


#define CJ135_SWTONRCODMEASOFF_VREG_POS             RBA_IOEXTCJ135_SWTONRCODMEASOFF_VREG_POS
#define CJ135_SWTONRCODMEASOFF_MSK                  RBA_IOEXTCJ135_SWTONRCODMEASOFF_MSK

#define LSM_SWTONRCODMEASOFF_VREG_POS               CJ135_SWTONRCODMEASOFF_VREG_POS
#define LSM_SWTONRCODMEASOFF_MSK                    CJ135_SWTONRCODMEASOFF_MSK


#define CJ135_V1BF2_VREG_POS                        RBA_IOEXTCJ135_V1BF2_VREG_POS
#define CJ135_V1BF2_MSK                             RBA_IOEXTCJ135_V1BF2_MSK

#define LSM_V1BF2_VREG_POS                          CJ135_V1BF2_VREG_POS
#define LSM_V1BF2_MSK                               CJ135_V1BF2_MSK


#define CJ135_V1BF3_VREG_POS                        RBA_IOEXTCJ135_V1BF3_VREG_POS
#define CJ135_V1BF3_MSK                             RBA_IOEXTCJ135_V1BF3_MSK

#define LSM_V1BF3_VREG_POS                          CJ135_V1BF3_VREG_POS
#define LSM_V1BF3_MSK                               CJ135_V1BF3_MSK


#define CJ135_V1BF4_VREG_POS                        RBA_IOEXTCJ135_V1BF4_VREG_POS
#define CJ135_V1BF4_MSK                             RBA_IOEXTCJ135_V1BF4_MSK

#define LSM_V1BF4_VREG_POS                          CJ135_V1BF4_VREG_POS
#define LSM_V1BF4_MSK                               CJ135_V1BF4_MSK

/* Defines of index for diagnostic registers at the pointer variable *adr_u8 of Cj135_GetErrStat_Info() */

#define CJ135_DIAG0_INDEX                           RBA_IOEXTCJ135_DIAG0_INDEX_E
#define CJ135_DIAG1_INDEX                           RBA_IOEXTCJ135_DIAG1_INDEX_E
#define CJ135_CHIPSTAT_INDEX                        RBA_IOEXTCJ135_CHIPSTAT_INDEX_E
#define CJ135_DSPSTAT_INDEX                         RBA_IOEXTCJ135_DSPSTAT_INDEX_E
#define CJ135_CHIPERR_INDEX                         RBA_IOEXTCJ135_CHIPERR_INDEX_E
#define CJ135_IRQERR_INDEX                          RBA_IOEXTCJ135_IRQERR_INDEX_E

#define LSM_DIAG0_INDEX                             CJ135_DIAG0_INDEX
#define LSM_DIAG1_INDEX                             CJ135_DIAG1_INDEX
#define LSM_CHIPSTAT_INDEX                          CJ135_CHIPSTAT_INDEX
#define LSM_DSPSTAT_INDEX                           CJ135_DSPSTAT_INDEX
#define LSM_CHIPERR_INDEX                           CJ135_CHIPERR_INDEX
#define LSM_IRQERR_INDEX                            CJ135_IRQERR_INDEX

#define Lsm_DIAG0_INDEX                             CJ135_DIAG0_INDEX
#define Lsm_DIAG1_INDEX                             CJ135_DIAG1_INDEX
#define Lsm_CHIPSTAT_INDEX                          CJ135_CHIPSTAT_INDEX
#define Lsm_DSPSTAT_INDEX                           CJ135_DSPSTAT_INDEX
#define Lsm_CHIPERR_INDEX                           CJ135_CHIPERR_INDEX
#define Lsm_IRQERR_INDEX                            CJ135_IRQERR_INDEX

/* Bit values of Chip Error */

#define CJ135_CHIPERR_INITFAIL_BP                   RBA_IOEXTCJ135_CHIPERR_INITFAIL_BP
#define CJ135_CHIPERR_INITFAIL_VAL                  RBA_IOEXTCJ135_CHIPERR_INITFAIL_VAL
#define CJ135_CHIPERR_MODEFAIL_BP                   RBA_IOEXTCJ135_CHIPERR_MODEFAIL_BP
#define CJ135_CHIPERR_MODEFAIL_VAL                  RBA_IOEXTCJ135_CHIPERR_MODEFAIL_VAL
#define CJ135_CHIPERR_BNKSWT_BP                     RBA_IOEXTCJ135_CHIPERR_BNKSWT_BP
#define CJ135_CHIPERR_BNKSWT_VAL                    RBA_IOEXTCJ135_CHIPERR_BNKSWT_VAL
#define CJ135_CHIPERR_WRONGCHIP_BP                  RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_BP
#define CJ135_CHIPERR_WRONGCHIP_VAL                 RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_VAL


#define LSM_CHIPERR_INITFAIL_BP                     CJ135_CHIPERR_INITFAIL_BP
#define LSM_CHIPERR_INITFAIL_VAL                    CJ135_CHIPERR_INITFAIL_VAL
#define LSM_CHIPERR_MODEFAIL_BP                     CJ135_CHIPERR_MODEFAIL_BP
#define LSM_CHIPERR_MODEFAIL_VAL                    CJ135_CHIPERR_MODEFAIL_VAL
#define LSM_CHIPERR_BNKSWT_BP                       CJ135_CHIPERR_BNKSWT_BP
#define LSM_CHIPERR_BNKSWT_VAL                      CJ135_CHIPERR_BNKSWT_VAL
#define LSM_CHIPERR_WRONGCHIP_BP                    CJ135_CHIPERR_WRONGCHIP_BP
#define LSM_CHIPERR_WRONGCHIP_VAL                   CJ135_CHIPERR_WRONGCHIP_VAL

#define CJ135_CHIPERR_MSK                           RBA_IOEXTCJ135_CHIPERR_MSK
#define LSM_CHIPERR_MSK                             CJ135_CHIPERR_MSK

/* Bit values for IRQ error => Errors in interrupt signal. */

#define CJ135_IRQErr_STSYS_BP                       RBA_IOEXTCJ135_IRQErr_STSYS_BP
#define CJ135_IRQErr_STSYS_VAL                      RBA_IOEXTCJ135_IRQErr_STSYS_VAL
#define CJ135_IRQErr_INTSLOW_BP                     RBA_IOEXTCJ135_IRQErr_INTSLOW_BP
#define CJ135_IRQErr_INTSLOW_VAL                    RBA_IOEXTCJ135_IRQErr_INTSLOW_VAL
#define CJ135_IRQErr_INTFAST_BP                     RBA_IOEXTCJ135_IRQErr_INTFAST_BP
#define CJ135_IRQErr_INTFAST_VAL                    RBA_IOEXTCJ135_IRQErr_INTFAST_VAL
#define CJ135_IRQErr_NOINT_BP                       RBA_IOEXTCJ135_IRQErr_NOINT_BP
#define CJ135_IRQErr_NOINT_VAL                      RBA_IOEXTCJ135_IRQErr_NOINT_VAL

#define LSM_IRQErr_STSYS_BP                         CJ135_IRQErr_STSYS_BP
#define LSM_IRQErr_STSYS_VAL                        CJ135_IRQErr_STSYS_VAL
#define LSM_IRQErr_INTSLOW_BP                       CJ135_IRQErr_INTSLOW_BP
#define LSM_IRQErr_INTSLOW_VAL                      CJ135_IRQErr_INTSLOW_VAL
#define LSM_IRQErr_INTFAST_BP                       CJ135_IRQErr_INTFAST_BP
#define LSM_IRQErr_INTFAST_VAL                      CJ135_IRQErr_INTFAST_VAL
#define LSM_IRQErr_NOINT_BP                         CJ135_IRQErr_NOINT_BP
#define LSM_IRQErr_NOINT_VAL                        CJ135_IRQErr_NOINT_VAL

#define CJ135_IRQErr_MSK                            RBA_IOEXTCJ135_IRQErr_MSK
#define LSM_IRQErr_MSK                              CJ135_IRQErr_MSK

/* Bit values of return value used in Cj135_GetErrStatInfo() */

#define CJ135_GETERRSTAT_SPIERR_BP                  RBA_IOEXTCJ135_GETERRSTAT_SPIERR_BP
#define CJ135_GETERRSTAT_SPIERR_MSK                 RBA_IOEXTCJ135_GETERRSTAT_SPIERR_MSK

#define LSM_GETERRSTAT_SPIERR_BP                    CJ135_GETERRSTAT_SPIERR_BP
#define LSM_GETERRSTAT_SPIERR_MSK                   CJ135_GETERRSTAT_SPIERR_MSK


#define CJ135_GETERRSTAT_NEWINFO_BP                 RBA_IOEXTCJ135_GETERRSTAT_NEWINFO_BP
#define CJ135_GETERRSTAT_NEWINFO_MSK                RBA_IOEXTCJ135_GETERRSTAT_NEWINFO_MSK

#define LSM_GETERRSTAT_NEWINFO_BP                   CJ135_GETERRSTAT_NEWINFO_BP
#define LSM_GETERRSTAT_NEWINFO_MSK                  CJ135_GETERRSTAT_NEWINFO_MSK

/**
 **********************************************************************************************************************
 * Function like Macros
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Redefines of interface names for the device driver Cj135
 *
 * #define     Lsm_Get                                         Cj135_Get
 * #define     Lsm_Set                                         Cj135_Set
 * interface renaming for set-interfaces (writing registers or set heater signal)
 **********************************************************************************************************************
 */

/*#######################################rba_IoExtCj135_Set_################################################*/

#define Lsm_Set(par, val, chip)                     Lsm_Set_##par((val), (chip))

/* write registers of CJ135 register bank */

#define Lsm_Set_LSM_REG_CONFIGDSP                   Lsm_Set_CJ135_REG_CONFIGDSP
#define Lsm_Set_CJ135_REG_CONFIGDSP(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

#define Lsm_Set_LSM_REG_IPOFF                       Lsm_Set_CJ135_REG_IPOFF
#define Lsm_Set_CJ135_REG_IPOFF(val, chip)          rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_IPOFF_E              \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_IPOFF_E              \
                                                                             )

#define Lsm_Set_LSM_REG_MODE                        Lsm_Set_CJ135_REG_MODE
#define Lsm_Set_CJ135_REG_MODE(val, chip)           rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_MODE_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REG_REFPAT                      Lsm_Set_CJ135_REG_REFPAT
#define Lsm_Set_CJ135_REG_REFPAT(val, chip)         rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_REFPAT_E             \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_REFPAT_E             \
                                                                             )

#define Lsm_Set_LSM_REG_STEERPAT                    Lsm_Set_CJ135_REG_STEERPAT
#define Lsm_Set_CJ135_REG_STEERPAT(val, chip)       rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_STEERPAT_E           \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_STEERPAT_E           \
                                                                             )

#define Lsm_Set_LSM_REG_TRIM                        Lsm_Set_CJ135_REG_TRIM
#define Lsm_Set_CJ135_REG_TRIM(val, chip)           rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_TRIM_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_TRIM_E               \
                                                                             )

#define Lsm_Set_LSM_REG_UNSET                       Lsm_Set_CJ135_REG_UNSET
#define Lsm_Set_CJ135_REG_UNSET(val, chip)          rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UNSET_E              \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UNSET_E              \
                                                                             )

/* New register names for CJ135 C1 step (formerly UNB0, UNB1, UNB2) */
#define Lsm_Set_LSM_REG_UNB0                        Lsm_Set_CJ135_REG_UNB0
#define Lsm_Set_CJ135_REG_UNB0                      Lsm_Set_LSM_REG_KP
#define Lsm_Set_LSM_REG_KP                          Lsm_Set_CJ135_REG_KP
#define Lsm_Set_CJ135_REG_KP(val, chip)             rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UNB0_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UNB0_E               \
                                                                             )

#define Lsm_Set_LSM_REG_UNB1                        Lsm_Set_CJ135_REG_UNB1
#define Lsm_Set_CJ135_REG_UNB1                      Lsm_Set_LSM_REG_KI
#define Lsm_Set_LSM_REG_KI                          Lsm_Set_CJ135_REG_KI
#define Lsm_Set_CJ135_REG_KI(val, chip)             rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UNB1_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UNB1_E               \
                                                                             )

#define Lsm_Set_LSM_REG_UNB2                        Lsm_Set_CJ135_REG_UNB2
#define Lsm_Set_CJ135_REG_UNB2                      Lsm_Set_LSM_REG_KD
#define Lsm_Set_LSM_REG_KD                          Lsm_Set_CJ135_REG_KD
#define Lsm_Set_CJ135_REG_KD(val, chip)             rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UNB2_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UNB2_E               \
                                                                             )

#define Lsm_Set_LSM_REG_UP0LEAN                     Lsm_Set_CJ135_REG_UP0LEAN
#define Lsm_Set_CJ135_REG_UP0LEAN(val, chip)        rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UP0LN_E              \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UP0LN_E              \
                                                                             )

#define Lsm_Set_LSM_REG_UP0RICH                     Lsm_Set_CJ135_REG_UP0RICH
#define Lsm_Set_CJ135_REG_UP0RICH(val, chip)        rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UP0RCH_E             \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UP0RCH_E             \
                                                                             )

/* New register names for CJ135 C1 step (formerly UPB0, UPB1, UPB2) */
#define Lsm_Set_LSM_REG_UPB0                        Lsm_Set_CJ135_REG_UPB0
#define Lsm_Set_CJ135_REG_UPB0                      Lsm_Set_LSM_REG_IPSET
#define Lsm_Set_LSM_REG_IPSET                       Lsm_Set_CJ135_REG_IPSET
#define Lsm_Set_CJ135_REG_IPSET(val, chip)          rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UPB0_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UPB0_E               \
                                                                             )

#define Lsm_Set_LSM_REG_UPB1                        Lsm_Set_CJ135_REG_UPB1
#define Lsm_Set_CJ135_REG_UPB1                      Lsm_Set_LSM_REG_IPBLACK
#define Lsm_Set_LSM_REG_IPBLACK                     Lsm_Set_CJ135_REG_IPBLACK
#define Lsm_Set_CJ135_REG_IPBLACK(val, chip)        rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UPB1_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UPB1_E               \
                                                                             )

#define Lsm_Set_LSM_REG_UPB2                        Lsm_Set_CJ135_REG_UPB2
#define Lsm_Set_CJ135_REG_UPB2                      Lsm_Set_LSM_REG_KRF
#define Lsm_Set_LSM_REG_KRF                         Lsm_Set_CJ135_REG_KRF
#define Lsm_Set_CJ135_REG_KRF(val, chip)            rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_CH_UPB2_E               \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_UPB2_E               \
                                                                             )

#define Lsm_Set_LSM_REG_VIRTUAL1                    Lsm_Set_CJ135_REG_VIRTUAL1
#define Lsm_Set_CJ135_REG_VIRTUAL1(val, chip)       rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E          \
                                                                              ,RBA_IOEXTCJ135_DUMMY_MSK               \
                                                                              ,(val)                                  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E          \
                                                                             )

#define Lsm_Set_LSM_REGPART_MODE                    Lsm_Set_CJ135_REGPART_MODE
#define Lsm_Set_CJ135_REGPART_MODE(val, chip)       rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_MODE_E          \
                                                                              ,RBA_IOEXTCJ135_MODE_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_MODE_REG_POS) \
                                                                              ,(chip)                                 \
                                                                              , RBA_IOEXTCJ135_CH_MODE_E              \
                                                                             )

#define Lsm_Set_LSM_REGPART_TAKEDATA                Lsm_Set_CJ135_REGPART_TAKEDATA
#define Lsm_Set_CJ135_REGPART_TAKEDATA(val, chip)   rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_TAKEDATA_E         \
                                                                              ,RBA_IOEXTCJ135_TAKEDATA_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_TAKEDATA_REG_POS)\
                                                                              ,(chip)                                    \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E                  \
                                                                             )

#define Lsm_Set_LSM_REGPART_OFF                     Lsm_Set_CJ135_REGPART_OFF
#define Lsm_Set_CJ135_REGPART_OFF(val, chip)        rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_OFF_E           \
                                                                              ,RBA_IOEXTCJ135_OFF_MSK                 \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_OFF_REG_POS)  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_LP                      Lsm_Set_CJ135_REGPART_LP
#define Lsm_Set_CJ135_REGPART_LP(val, chip)         rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_LP_E            \
                                                                              ,RBA_IOEXTCJ135_LP_MSK                  \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_LP_REG_POS)   \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_LN                      Lsm_Set_CJ135_REGPART_LN
#define Lsm_Set_CJ135_REGPART_LN(val, chip)         rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_LN_E            \
                                                                              ,RBA_IOEXTCJ135_LN_MSK                  \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_LN_REG_POS)   \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_REF                     Lsm_Set_CJ135_REGPART_REF
#define Lsm_Set_CJ135_REGPART_REF(val, chip)        rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_REF_E           \
                                                                              ,RBA_IOEXTCJ135_REF_MSK                 \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_REF_REG_POS)  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_OPT                     Lsm_Set_CJ135_REGPART_OPT
#define Lsm_Set_CJ135_REGPART_OPT(val, chip)        rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_OPT_E           \
                                                                              ,RBA_IOEXTCJ135_OPT_MSK                 \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_OPT_REG_POS)  \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_URIA                    Lsm_Set_CJ135_REGPART_URIA
#define Lsm_Set_CJ135_REGPART_URIA(val, chip)       rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_URIA_E          \
                                                                              ,RBA_IOEXTCJ135_URIA_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_URIA_REG_POS) \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_MK                      Lsm_Set_CJ135_REGPART_MK
#define Lsm_Set_CJ135_REGPART_MK(val, chip)         rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_MK_E            \
                                                                              ,RBA_IOEXTCJ135_MK_MSK                  \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_MK_REG_POS)   \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_MODE_E               \
                                                                             )

#define Lsm_Set_LSM_REGPART_FUSKS                   Lsm_Set_CJ135_REGPART_FUSKS
#define Lsm_Set_CJ135_REGPART_FUSKS(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_FUSKS_E         \
                                                                              ,RBA_IOEXTCJ135_FUSKS_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_FUSKS_REG_POS)\
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_FU0HYS                  Lsm_Set_CJ135_REGPART_FU0HYS
#define Lsm_Set_CJ135_REGPART_FU0HYS(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_FU0HYS_E         \
                                                                              ,RBA_IOEXTCJ135_FU0HYS_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_FU0HYS_REG_POS)\
                                                                              ,(chip)                                  \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E             \
                                                                             )

#define Lsm_Set_LSM_REGPART_RESDSP                  Lsm_Set_CJ135_REGPART_RESDSP
#define Lsm_Set_CJ135_REGPART_RESDSP(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_RESDSP_E         \
                                                                              ,RBA_IOEXTCJ135_RESDSP_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_RESDSP_REG_POS)\
                                                                              ,(chip)                                  \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E             \
                                                                             )

#define Lsm_Set_LSM_REGPART_RESXDK                  Lsm_Set_CJ135_REGPART_RESXDK
#define Lsm_Set_CJ135_REGPART_RESXDK                Lsm_Set_LSM_REGPART_RESUP
#define Lsm_Set_LSM_REGPART_RESUP                   Lsm_Set_CJ135_REGPART_RESUP
#define Lsm_Set_CJ135_REGPART_RESUP(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_RESUP_E         \
                                                                              ,RBA_IOEXTCJ135_RESUP_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_RESUP_REG_POS)\
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_RESUN                   Lsm_Set_CJ135_REGPART_RESUN
#define Lsm_Set_CJ135_REGPART_RESUN(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_RESUN_E         \
                                                                              ,RBA_IOEXTCJ135_RESUN_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_RESUN_REG_POS)\
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

/* New register part names for CJ135 C1 step (formerly A1UP, A1UN) */

#define Lsm_Set_LSM_REGPART_A1UP                    Lsm_Set_CJ135_REGPART_A1UP
#define Lsm_Set_CJ135_REGPART_A1UP                  Lsm_Set_LSM_REGPART_IPSET
#define Lsm_Set_LSM_REGPART_IPSET                   Lsm_Set_CJ135_REGPART_IPSET
#define Lsm_Set_CJ135_REGPART_IPSET(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_A1UP_E          \
                                                                              ,RBA_IOEXTCJ135_A1UP_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_A1UP_REG_POS) \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_A1UN                    Lsm_Set_CJ135_REGPART_A1UN
#define Lsm_Set_CJ135_REGPART_A1UN                  Lsm_Set_LSM_REGPART_DSET
#define Lsm_Set_LSM_REGPART_DSET                    Lsm_Set_CJ135_REGPART_DSET
#define Lsm_Set_CJ135_REGPART_DSET(val, chip)       rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_A1UN_E          \
                                                                              ,RBA_IOEXTCJ135_A1UN_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_A1UN_REG_POS) \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_EN_SP                   Lsm_Set_CJ135_REGPART_EN_SP
#define Lsm_Set_CJ135_REGPART_EN_SP(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_EN_SP_E         \
                                                                              ,RBA_IOEXTCJ135_ENSP_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_ENSP_REG_POS) \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_CONFDSP_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_TRIMSQR                 Lsm_Set_CJ135_REGPART_TRIMSQR
#define Lsm_Set_CJ135_REGPART_TRIMSQR(val, chip)    rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_TRIMSQR_E         \
                                                                              ,RBA_IOEXTCJ135_TRIMSQR_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_TRIMSQR_REG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_CH_TRIM_E                 \
                                                                             )

#define Lsm_Set_LSM_REGPART_TRIMSQ                  Lsm_Set_CJ135_REGPART_TRIMSQ
#define Lsm_Set_CJ135_REGPART_TRIMSQ(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_TRIMSQ_E         \
                                                                              ,RBA_IOEXTCJ135_TRIMSQ_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_TRIMSQ_REG_POS)\
                                                                              ,(chip)                                  \
                                                                              ,RBA_IOEXTCJ135_CH_TRIM_E                \
                                                                             )

#define Lsm_Set_LSM_REGPART_DSPDIAGDIS              Lsm_Set_CJ135_REGPART_DSPDIAGDIS
#define Lsm_Set_CJ135_REGPART_DSPDIAGDIS(val, chip) rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_DSPDIAGDIS_E         \
                                                                              ,RBA_IOEXTCJ135_DSPDIAGDIS_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_DSPDIAGDIS_REG_POS)\
                                                                              ,(chip)                                      \
                                                                              ,RBA_IOEXTCJ135_CH_TRIM_E                    \
                                                                             )

#define Lsm_Set_LSM_REGPART_IPSM                    Lsm_Set_CJ135_REGPART_IPSM
#define Lsm_Set_CJ135_REGPART_IPSM(val, chip)       rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_IPSM_E          \
                                                                              ,RBA_IOEXTCJ135_IPSM_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_IPSM_REG_POS) \
                                                                              ,(chip)                                 \
                                                                              ,RBA_IOEXTCJ135_CH_STEERPAT_E           \
                                                                             )

#define Lsm_Set_LSM_REGPART_PATTERN                 Lsm_Set_CJ135_REGPART_PATTERN
#define Lsm_Set_CJ135_REGPART_PATTERN(val, chip)    rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_PATTERN_E         \
                                                                              ,RBA_IOEXTCJ135_PATTERN_MSK               \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_PATTERN_REG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_CH_STEERPAT_E             \
                                                                             )

#define Lsm_Set_LSM_REGPART_N3MEASACTV              Lsm_Set_CJ135_REGPART_N3MEASACTV
#define Lsm_Set_CJ135_REGPART_N3MEASACTV(val, chip) rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_N3MEASACTV_E          \
                                                                              ,RBA_IOEXTCJ135_N3MEASACTV_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_N3MEASACTV_VREG_POS)\
                                                                              ,(chip)                                       \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E                \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BIT1                  Lsm_Set_CJ135_REGPART_V1BIT1
#define Lsm_Set_CJ135_REGPART_V1BIT1(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BIT1_E          \
                                                                              ,RBA_IOEXTCJ135_V1BIT1_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BIT1_VREG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BIT2                  Lsm_Set_CJ135_REGPART_V1BIT2
#define Lsm_Set_CJ135_REGPART_V1BIT2(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BIT2_E          \
                                                                              ,RBA_IOEXTCJ135_V1BIT2_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BIT2_VREG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BIT3                  Lsm_Set_CJ135_REGPART_V1BIT3
#define Lsm_Set_CJ135_REGPART_V1BIT3(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BIT3_E          \
                                                                              ,RBA_IOEXTCJ135_V1BIT3_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BIT3_VREG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BIT4                  Lsm_Set_CJ135_REGPART_V1BIT4
#define Lsm_Set_CJ135_REGPART_V1BIT4(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BIT4_E          \
                                                                              ,RBA_IOEXTCJ135_V1BIT4_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BIT4_VREG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BIT5                  Lsm_Set_CJ135_REGPART_V1BIT5
#define Lsm_Set_CJ135_REGPART_V1BIT5(val, chip)     rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BIT5_E          \
                                                                              ,RBA_IOEXTCJ135_V1BIT5_MSK                \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BIT5_VREG_POS)\
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_SWTONRCODMEASOFF              Lsm_Set_CJ135_REGPART_SWTONRCODMEASOFF
#define Lsm_Set_CJ135_REGPART_SWTONRCODMEASOFF(val, chip) rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_SWTONRCODMEASOFF_E          \
                                                                                    ,RBA_IOEXTCJ135_SWTONRCODMEASOFF_MSK                \
                                                                                    ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_SWTONRCODMEASOFF_VREG_POS)\
                                                                                    ,(chip)                                             \
                                                                                    ,RBA_IOEXTCJ135_REG_VIRTUAL1_E                      \
                                                                                   )

#define Lsm_Set_LSM_REGPART_V1BF2                   Lsm_Set_CJ135_REGPART_V1BF2
#define Lsm_Set_CJ135_REGPART_V1BF2(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BF2_E           \
                                                                              ,RBA_IOEXTCJ135_V1BF2_MSK                 \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BF2_VREG_POS) \
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BF3                   Lsm_Set_CJ135_REGPART_V1BF3
#define Lsm_Set_CJ135_REGPART_V1BF3(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BF3_E           \
                                                                              ,RBA_IOEXTCJ135_V1BF3_MSK                 \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BF3_VREG_POS) \
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

#define Lsm_Set_LSM_REGPART_V1BF4                   Lsm_Set_CJ135_REGPART_V1BF4
#define Lsm_Set_CJ135_REGPART_V1BF4(val, chip)      rba_IoExtCj135_Set_Legacy( RBA_IOEXTCJ135_REGPART_V1BF4_E           \
                                                                              ,RBA_IOEXTCJ135_V1BF4_MSK                 \
                                                                              ,(uint16)(((uint16)(val)) << RBA_IOEXTCJ135_V1BF4_VREG_POS) \
                                                                              ,(chip)                                   \
                                                                              ,RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                             )

/* heater signal of Cj135 */
#define Lsm_Set_LSM_HTR_DTY                         Lsm_Set_CJ135_HTR_DTY
#define Lsm_Set_CJ135_HTR_DTY(val,chip)             rba_IoExtCj135_SetHtrDty_Legacy(val, chip)

#define Lsm_Set_LSM_HTR_PER                         Lsm_Set_CJ135_HTR_PER
#define Lsm_Set_CJ135_HTR_PER(val,chip)             rba_IoExtCj135_SetHtrPer_Legacy(val, chip)

#define Lsm_SetHtrPer                               rba_IoExtCj135_SetHtrPer_Legacy
#define Lsm_SetHtrDty                               rba_IoExtCj135_SetHtrDty_Legacy

/*#######################################rba_IoExtCj135_Get_################################################*/
/* interface renaming for set-interfaces (writing registers or set heater signal) */
#define Lsm_Get(par, adr, chip)                     Lsm_Get_##par((adr), (chip))

/* read registers of CJ135 register bank */
#define Lsm_Get_LSM_REG_CONFIGDSP                   Lsm_Get_CJ135_REG_CONFIGDSP
#define Lsm_Get_CJ135_REG_CONFIGDSP(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_IPOFF                       Lsm_Get_CJ135_REG_IPOFF
#define Lsm_Get_CJ135_REG_IPOFF(adr, chip)          rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_IPOFF_E       \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_MODE                        Lsm_Get_CJ135_REG_MODE
#define Lsm_Get_CJ135_REG_MODE(adr, chip)           rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_REFPAT                      Lsm_Get_CJ135_REG_REFPAT
#define Lsm_Get_CJ135_REG_REFPAT(adr, chip)         rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_REFPAT_E      \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_STEERPAT                    Lsm_Get_CJ135_REG_STEERPAT
#define Lsm_Get_CJ135_REG_STEERPAT(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_STEERPAT_E    \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_TRIM                        Lsm_Get_CJ135_REG_TRIM
#define Lsm_Get_CJ135_REG_TRIM(adr, chip)           rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_TRIM_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UNSET                       Lsm_Get_CJ135_REG_UNSET
#define Lsm_Get_CJ135_REG_UNSET(adr, chip)          rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UNSET_E       \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

/* Re-definition of register names for formerly UNB0, UNB1, UNB2 (necessary for NORMAL3/C1 ASIC step) */
#define Lsm_Get_LSM_REG_UNB0                        Lsm_Get_CJ135_REG_UNB0
#define Lsm_Get_CJ135_REG_UNB0                      Lsm_Get_LSM_REG_KP
#define Lsm_Get_LSM_REG_KP                          Lsm_Get_CJ135_REG_KP
#define Lsm_Get_CJ135_REG_KP(adr, chip)             rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UNB0_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UNB1                        Lsm_Get_CJ135_REG_UNB1
#define Lsm_Get_CJ135_REG_UNB1                      Lsm_Get_LSM_REG_KI
#define Lsm_Get_LSM_REG_KI                          Lsm_Get_CJ135_REG_KI
#define Lsm_Get_CJ135_REG_KI(adr, chip)             rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UNB1_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UNB2                        Lsm_Get_CJ135_REG_UNB2
#define Lsm_Get_CJ135_REG_UNB2                      Lsm_Get_LSM_REG_KD
#define Lsm_Get_LSM_REG_KD                          Lsm_Get_CJ135_REG_KD
#define Lsm_Get_CJ135_REG_KD(adr, chip)             rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UNB2_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UP0LEAN                     Lsm_Get_CJ135_REG_UP0LEAN
#define Lsm_Get_CJ135_REG_UP0LEAN(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UP0LN_E       \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UP0RICH                     Lsm_Get_CJ135_REG_UP0RICH
#define Lsm_Get_CJ135_REG_UP0RICH(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UP0RCH_E      \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

/* Re-definition of register names for formerly UPB0, UPB1, UPB2 (necessary for NORMAL3/C1 ASIC step) */

#define Lsm_Get_LSM_REG_UPB0                        Lsm_Get_CJ135_REG_UPB0
#define Lsm_Get_CJ135_REG_UPB0                      Lsm_Get_LSM_REG_IPSET
#define Lsm_Get_LSM_REG_IPSET                       Lsm_Get_CJ135_REG_IPSET
#define Lsm_Get_CJ135_REG_IPSET(adr, chip)          rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UPB0_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UPB1                        Lsm_Get_CJ135_REG_UPB1
#define Lsm_Get_CJ135_REG_UPB1                      Lsm_Get_LSM_REG_IPBLACK
#define Lsm_Get_LSM_REG_IPBLACK                     Lsm_Get_CJ135_REG_IPBLACK
#define Lsm_Get_CJ135_REG_IPBLACK(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UPB1_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_UPB2                        Lsm_Get_CJ135_REG_UPB2
#define Lsm_Get_CJ135_REG_UPB2                      Lsm_Get_LSM_REG_KRF
#define Lsm_Get_LSM_REG_KRF                         Lsm_Get_CJ135_REG_KRF
#define Lsm_Get_CJ135_REG_KRF(adr, chip)            rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_UPB2_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_ACTMODE                     Lsm_Get_CJ135_REG_ACTMODE
#define Lsm_Get_CJ135_REG_ACTMODE(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_ACTMODE_E    \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REG_VIRTUAL1                    Lsm_Get_CJ135_REG_VIRTUAL1
#define Lsm_Get_CJ135_REG_VIRTUAL1(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_MSK        \
                                                                                     ,RBA_IOEXTCJ135_DUMMY_BP         \
                                                                                    )

#define Lsm_Get_LSM_REGPART_MODE                    Lsm_Get_CJ135_REGPART_MODE
#define Lsm_Get_CJ135_REGPART_MODE(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_MODE_MSK         \
                                                                                     ,RBA_IOEXTCJ135_MODE_REG_POS     \
                                                                                    )

#define Lsm_Get_LSM_REGPART_TAKEDATA                Lsm_Get_CJ135_REGPART_TAKEDATA
#define Lsm_Get_CJ135_REGPART_TAKEDATA(adr, chip)   rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_TAKEDATA_MSK     \
                                                                                     ,RBA_IOEXTCJ135_TAKEDATA_REG_POS \
                                                                                    )

#define Lsm_Get_LSM_REGPART_OFF                     Lsm_Get_CJ135_REGPART_OFF
#define Lsm_Get_CJ135_REGPART_OFF(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_OFF_MSK          \
                                                                                     ,RBA_IOEXTCJ135_OFF_REG_POS      \
                                                                                    )

#define Lsm_Get_LSM_REGPART_LP                      Lsm_Get_CJ135_REGPART_LP
#define Lsm_Get_CJ135_REGPART_LP(adr, chip)         rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_LP_MSK           \
                                                                                     ,RBA_IOEXTCJ135_LP_REG_POS       \
                                                                                    )

#define Lsm_Get_LSM_REGPART_LN                      Lsm_Get_CJ135_REGPART_LN
#define Lsm_Get_CJ135_REGPART_LN(adr, chip)         rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_LN_MSK           \
                                                                                     ,RBA_IOEXTCJ135_LN_REG_POS       \
                                                                                    )

#define Lsm_Get_LSM_REGPART_REF                     Lsm_Get_CJ135_REGPART_REF
#define Lsm_Get_CJ135_REGPART_REF(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_REF_MSK          \
                                                                                     ,RBA_IOEXTCJ135_REF_REG_POS      \
                                                                                    )

#define Lsm_Get_LSM_REGPART_OPT                     Lsm_Get_CJ135_REGPART_OPT
#define Lsm_Get_CJ135_REGPART_OPT(adr, chip)        rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_OPT_MSK          \
                                                                                     ,RBA_IOEXTCJ135_OPT_REG_POS      \
                                                                                    )

#define Lsm_Get_LSM_REGPART_URIA                    Lsm_Get_CJ135_REGPART_URIA
#define Lsm_Get_CJ135_REGPART_URIA(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_URIA_MSK         \
                                                                                     ,RBA_IOEXTCJ135_URIA_REG_POS     \
                                                                                    )

#define Lsm_Get_LSM_REGPART_MK                      Lsm_Get_CJ135_REGPART_MK
#define Lsm_Get_CJ135_REGPART_MK(adr, chip)         rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_MODE_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_MK_MSK           \
                                                                                     ,RBA_IOEXTCJ135_MK_REG_POS       \
                                                                                    )

#define Lsm_Get_LSM_REGPART_FUSKS                   Lsm_Get_CJ135_REGPART_FUSKS
#define Lsm_Get_CJ135_REGPART_FUSKS(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_FUSKS_MSK        \
                                                                                     ,RBA_IOEXTCJ135_FUSKS_REG_POS    \
                                                                                    )

#define Lsm_Get_LSM_REGPART_FU0HYS                  Lsm_Get_CJ135_REGPART_FU0HYS
#define Lsm_Get_CJ135_REGPART_FU0HYS(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_FU0HYS_MSK       \
                                                                                     ,RBA_IOEXTCJ135_FU0HYS_REG_POS   \
                                                                                    )

#define Lsm_Get_LSM_REGPART_RESDSP                  Lsm_Get_CJ135_REGPART_RESDSP
#define Lsm_Get_CJ135_REGPART_RESDSP(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_RESDSP_MSK       \
                                                                                     ,RBA_IOEXTCJ135_RESDSP_REG_POS   \
                                                                                    )

#define Lsm_Get_LSM_REGPART_RESUP                   Lsm_Get_CJ135_REGPART_RESUP
#define Lsm_Get_CJ135_REGPART_RESUP(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_RESUP_MSK        \
                                                                                     ,RBA_IOEXTCJ135_RESUP_REG_POS    \
                                                                                    )

#define Lsm_Get_LSM_REGPART_RESUN                   Lsm_Get_CJ135_REGPART_RESUN
#define Lsm_Get_CJ135_REGPART_RESUN(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_RESUN_MSK        \
                                                                                     ,RBA_IOEXTCJ135_RESUN_REG_POS    \
                                                                                    )

#define Lsm_Get_LSM_REGPART_A1UP                    Lsm_Get_CJ135_REGPART_A1UP
#define Lsm_Get_CJ135_REGPART_A1UP(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_A1UP_MSK         \
                                                                                     ,RBA_IOEXTCJ135_A1UP_REG_POS     \
                                                                                    )

#define Lsm_Get_LSM_REGPART_A1UN                    Lsm_Get_CJ135_REGPART_A1UN
#define Lsm_Get_CJ135_REGPART_A1UN(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_A1UN_MSK         \
                                                                                     ,RBA_IOEXTCJ135_A1UN_REG_POS     \
                                                                                    )

#define Lsm_Get_LSM_REGPART_EN_SP                   Lsm_Get_CJ135_REGPART_EN_SP
#define Lsm_Get_CJ135_REGPART_EN_SP(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_CONFDSP_E     \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_ENSP_MSK         \
                                                                                     ,RBA_IOEXTCJ135_ENSP_REG_POS     \
                                                                                    )

#define Lsm_Get_LSM_REGPART_TRIMSQR                 Lsm_Get_CJ135_REGPART_TRIMSQR
#define Lsm_Get_CJ135_REGPART_TRIMSQR(adr, chip)    rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_TRIM_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_TRIMSQR_MSK      \
                                                                                     ,RBA_IOEXTCJ135_TRIMSQR_REG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_TRIMSQ                  Lsm_Get_CJ135_REGPART_TRIMSQ
#define Lsm_Get_CJ135_REGPART_TRIMSQ(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_TRIM_E        \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_TRIMSQ_MSK       \
                                                                                     ,RBA_IOEXTCJ135_TRIMSQ_REG_POS   \
                                                                                    )

#define Lsm_Get_LSM_REGPART_DSPDIAGDIS              Lsm_Get_CJ135_REGPART_DSPDIAGDIS
#define Lsm_Get_CJ135_REGPART_DSPDIAGDIS(adr, chip) rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_TRIM_E         \
                                                                                     ,(adr)                            \
                                                                                     ,(chip)                           \
                                                                                     ,RBA_IOEXTCJ135_DSPDIAGDIS_MSK    \
                                                                                     ,RBA_IOEXTCJ135_DSPDIAGDIS_REG_POS\
                                                                                    )

#define Lsm_Get_LSM_REGPART_IPSM                    Lsm_Get_CJ135_REGPART_IPSM
#define Lsm_Get_CJ135_REGPART_IPSM(adr, chip)       rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_STEERPAT_E    \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_IPSM_MSK         \
                                                                                     ,RBA_IOEXTCJ135_IPSM_REG_POS     \
                                                                                    )

#define Lsm_Get_LSM_REGPART_PATTERN                 Lsm_Get_CJ135_REGPART_PATTERN
#define Lsm_Get_CJ135_REGPART_PATTERN(adr, chip)    rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_CH_STEERPAT_E    \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_PATTERN_MSK      \
                                                                                     ,RBA_IOEXTCJ135_PATTERN_REG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_N3MEASACTV              Lsm_Get_CJ135_REGPART_N3MEASACTV
#define Lsm_Get_CJ135_REGPART_N3MEASACTV(adr, chip) rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E      \
                                                                                     ,(adr)                              \
                                                                                     ,(chip)                             \
                                                                                     ,RBA_IOEXTCJ135_N3MEASACTV_MSK      \
                                                                                     ,RBA_IOEXTCJ135_N3MEASACTV_VREG_POS \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BIT1                  Lsm_Get_CJ135_REGPART_V1BIT1
#define Lsm_Get_CJ135_REGPART_V1BIT1(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BIT1_MSK       \
                                                                                     ,RBA_IOEXTCJ135_V1BIT1_VREG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BIT2                  Lsm_Get_CJ135_REGPART_V1BIT2
#define Lsm_Get_CJ135_REGPART_V1BIT2(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BIT2_MSK       \
                                                                                     ,RBA_IOEXTCJ135_V1BIT2_VREG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BIT3                  Lsm_Get_CJ135_REGPART_V1BIT3
#define Lsm_Get_CJ135_REGPART_V1BIT3(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BIT3_MSK       \
                                                                                     ,RBA_IOEXTCJ135_V1BIT3_VREG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BIT4                  Lsm_Get_CJ135_REGPART_V1BIT4
#define Lsm_Get_CJ135_REGPART_V1BIT4(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BIT4_MSK       \
                                                                                     ,RBA_IOEXTCJ135_V1BIT4_VREG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BIT5                  Lsm_Get_CJ135_REGPART_V1BIT5
#define Lsm_Get_CJ135_REGPART_V1BIT5(adr, chip)     rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BIT5_MSK       \
                                                                                     ,RBA_IOEXTCJ135_V1BIT5_VREG_POS  \
                                                                                    )

#define Lsm_Get_LSM_REGPART_SWTONRCODMEASOFF              Lsm_Get_CJ135_REGPART_SWTONRCODMEASOFF
#define Lsm_Get_CJ135_REGPART_SWTONRCODMEASOFF(adr, chip) rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E            \
                                                                                           ,(adr)                                    \
                                                                                           ,(chip)                                   \
                                                                                           ,RBA_IOEXTCJ135_SWTONRCODMEASOFF_MSK      \
                                                                                           ,RBA_IOEXTCJ135_SWTONRCODMEASOFF_VREG_POS \
                                                                                          )

#define Lsm_Get_LSM_REGPART_V1BF2                   Lsm_Get_CJ135_REGPART_V1BF2
#define Lsm_Get_CJ135_REGPART_V1BF2(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BF2_MSK        \
                                                                                     ,RBA_IOEXTCJ135_V1BF2_VREG_POS   \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BF3                   Lsm_Get_CJ135_REGPART_V1BF3
#define Lsm_Get_CJ135_REGPART_V1BF3(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BF3_MSK        \
                                                                                     ,RBA_IOEXTCJ135_V1BF3_VREG_POS   \
                                                                                    )

#define Lsm_Get_LSM_REGPART_V1BF4                   Lsm_Get_CJ135_REGPART_V1BF4
#define Lsm_Get_CJ135_REGPART_V1BF4(adr, chip)      rba_IoExtCj135_Get_RegVal_Legacy( RBA_IOEXTCJ135_REG_VIRTUAL1_E   \
                                                                                     ,(adr)                           \
                                                                                     ,(chip)                          \
                                                                                     ,RBA_IOEXTCJ135_V1BF4_MSK        \
                                                                                     ,RBA_IOEXTCJ135_V1BF4_VREG_POS   \
                                                                                    )

/* read measurement values of CJ135 register bank */

#define Lsm_Get_LSM_MEAS_TIME                       Lsm_Get_CJ135_MEAS_TIME
#define Lsm_Get_CJ135_MEAS_TIME(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_TIME_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_PHI                        Lsm_Get_CJ135_MEAS_PHI
#define Lsm_Get_CJ135_MEAS_PHI(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_PHI_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_IP                         Lsm_Get_CJ135_MEAS_IP
#define Lsm_Get_CJ135_MEAS_IP(adr, chip)            rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_IP_E       \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_IPOK                       Lsm_Get_CJ135_MEAS_IPOK
#define Lsm_Get_CJ135_MEAS_IPOK(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_IPOK_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UN0                        Lsm_Get_CJ135_MEAS_UN0
#define Lsm_Get_CJ135_MEAS_UN0(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UN0_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_URIE                       Lsm_Get_CJ135_MEAS_URIE
#define Lsm_Get_CJ135_MEAS_URIE(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_URIE_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UGI                        Lsm_Get_CJ135_MEAS_UGI
#define Lsm_Get_CJ135_MEAS_UGI(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UGI_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UGA                        Lsm_Get_CJ135_MEAS_UGA
#define Lsm_Get_CJ135_MEAS_UGA(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UGA_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UG0                        Lsm_Get_CJ135_MEAS_UG0
#define Lsm_Get_CJ135_MEAS_UG0(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UG0_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_URIA                       Lsm_Get_CJ135_MEAS_URIA
#define Lsm_Get_CJ135_MEAS_URIA(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_URIA_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UAPE                       Lsm_Get_CJ135_MEAS_UAPE
#define Lsm_Get_CJ135_MEAS_UAPE(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UAPE_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UIPE                       Lsm_Get_CJ135_MEAS_UIPE
#define Lsm_Get_CJ135_MEAS_UIPE(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UIPE_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFIPE1                   Lsm_Get_CJ135_MEAS_UOFFIPE1
#define Lsm_Get_CJ135_MEAS_UOFFIPE1(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFIPE1_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFIPE2                   Lsm_Get_CJ135_MEAS_UOFFIPE2
#define Lsm_Get_CJ135_MEAS_UOFFIPE2(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFIPE2_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UP                         Lsm_Get_CJ135_MEAS_UP
#define Lsm_Get_CJ135_MEAS_UP(adr, chip)            rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UP_E       \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFVCCI1                  Lsm_Get_CJ135_MEAS_UOFFVCCI1
#define Lsm_Get_CJ135_MEAS_UOFFVCCI1(adr, chip)     rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E\
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFVCCI2                  Lsm_Get_CJ135_MEAS_UOFFVCCI2
#define Lsm_Get_CJ135_MEAS_UOFFVCCI2(adr, chip)     rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E\
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UCAL                       Lsm_Get_CJ135_MEAS_UCAL
#define Lsm_Get_CJ135_MEAS_UCAL(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UCAL_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UGUI                       Lsm_Get_CJ135_MEAS_UGUI
#define Lsm_Get_CJ135_MEAS_UGUI(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UGUI_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UGUA                       Lsm_Get_CJ135_MEAS_UGUA
#define Lsm_Get_CJ135_MEAS_UGUA(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UGUA_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UP0                        Lsm_Get_CJ135_MEAS_UP0
#define Lsm_Get_CJ135_MEAS_UP0(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UP0_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UG0A                       Lsm_Get_CJ135_MEAS_UG0A
#define Lsm_Get_CJ135_MEAS_UG0A(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UG0A_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UG0I                       Lsm_Get_CJ135_MEAS_UG0I
#define Lsm_Get_CJ135_MEAS_UG0I(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UG0I_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UG0IEI                     Lsm_Get_CJ135_MEAS_UG0IEI
#define Lsm_Get_CJ135_MEAS_UG0IEI(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UG0IEI_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UG0IAI                     Lsm_Get_CJ135_MEAS_UG0IAI
#define Lsm_Get_CJ135_MEAS_UG0IAI(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UG0IAI_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UG0E                       Lsm_Get_CJ135_MEAS_UG0E
#define Lsm_Get_CJ135_MEAS_UG0E(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UG0E_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFGND1                   Lsm_Get_CJ135_MEAS_UOFFGND1
#define Lsm_Get_CJ135_MEAS_UOFFGND1(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFGND1_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UREF1                      Lsm_Get_CJ135_MEAS_UREF1
#define Lsm_Get_CJ135_MEAS_UREF1(adr, chip)         rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UREF1_E    \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFGND2                   Lsm_Get_CJ135_MEAS_UOFFGND2
#define Lsm_Get_CJ135_MEAS_UOFFGND2(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFGND2_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UREF21                     Lsm_Get_CJ135_MEAS_UREF21
#define Lsm_Get_CJ135_MEAS_UREF21(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UREF21_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UREF22                     Lsm_Get_CJ135_MEAS_UREF22
#define Lsm_Get_CJ135_MEAS_UREF22(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UREF22_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFGND3                   Lsm_Get_CJ135_MEAS_UOFFGND3
#define Lsm_Get_CJ135_MEAS_UOFFGND3(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFGND3_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UREF3                      Lsm_Get_CJ135_MEAS_UREF3
#define Lsm_Get_CJ135_MEAS_UREF3(adr, chip)         rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UREF3_E    \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFVCC1                   Lsm_Get_CJ135_MEAS_UOFFVCC1
#define Lsm_Get_CJ135_MEAS_UOFFVCC1(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFVCC1_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFVCC2                   Lsm_Get_CJ135_MEAS_UOFFVCC2
#define Lsm_Get_CJ135_MEAS_UOFFVCC2(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFVCC2_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFVCC3                   Lsm_Get_CJ135_MEAS_UOFFVCC3
#define Lsm_Get_CJ135_MEAS_UOFFVCC3(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFVCC3_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UOFFMES                    Lsm_Get_CJ135_MEAS_UOFFMES
#define Lsm_Get_CJ135_MEAS_UOFFMES(adr, chip)       rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UOFFMES_E  \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UGK                        Lsm_Get_CJ135_MEAS_UGK
#define Lsm_Get_CJ135_MEAS_UGK(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UGK_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UGKAV                      Lsm_Get_CJ135_MEAS_UGKAV
#define Lsm_Get_CJ135_MEAS_UGKAV(adr, chip)         rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UGKAV_E    \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UIPCAL                     Lsm_Get_CJ135_MEAS_UIPCAL
#define Lsm_Get_CJ135_MEAS_UIPCAL(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UIPCAL_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UIPCALAV                   Lsm_Get_CJ135_MEAS_UIPCALAV
#define Lsm_Get_CJ135_MEAS_UIPCALAV(adr, chip)      rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UIPCALAV_E \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_MODE                       Lsm_Get_CJ135_MEAS_MODE
#define Lsm_Get_CJ135_MEAS_MODE(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_MODE_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_STWRD1                     Lsm_Get_CJ135_MEAS_STWRD1
#define Lsm_Get_CJ135_MEAS_STWRD1(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_STWRD1_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_STWRD2                     Lsm_Get_CJ135_MEAS_STWRD2
#define Lsm_Get_CJ135_MEAS_STWRD2(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_STWRD2_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_STWRD3                     Lsm_Get_CJ135_MEAS_STWRD3
#define Lsm_Get_CJ135_MEAS_STWRD3(adr, chip)        rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_STWRD3_E   \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_NUMFAILPOS                 Lsm_Get_CJ135_MEAS_NUMFAILPOS
#define Lsm_Get_CJ135_MEAS_NUMFAILPOS(adr, chip)    rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_NUMFAILPOS_E \
                                                                                      ,(adr)                            \
                                                                                      ,(chip)                           \
                                                                                     )

/* New measurement values at operation mode NORMAL3 */
#define Lsm_Get_LSM_MEAS_UI21                       Lsm_Get_CJ135_MEAS_UI21
#define Lsm_Get_CJ135_MEAS_UI21(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UI21_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UA2                        Lsm_Get_CJ135_MEAS_UA2
#define Lsm_Get_CJ135_MEAS_UA2(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UA2_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UA31                       Lsm_Get_CJ135_MEAS_UA31
#define Lsm_Get_CJ135_MEAS_UA31(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UA31_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UA32                       Lsm_Get_CJ135_MEAS_UA32
#define Lsm_Get_CJ135_MEAS_UA32(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UA32_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UA33                       Lsm_Get_CJ135_MEAS_UA33
#define Lsm_Get_CJ135_MEAS_UA33(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UA33_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UI22                       Lsm_Get_CJ135_MEAS_UI22
#define Lsm_Get_CJ135_MEAS_UI22(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UI22_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UI23                       Lsm_Get_CJ135_MEAS_UI23
#define Lsm_Get_CJ135_MEAS_UI23(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UI23_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UI24                       Lsm_Get_CJ135_MEAS_UI24
#define Lsm_Get_CJ135_MEAS_UI24(adr, chip)          rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UI24_E     \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

#define Lsm_Get_LSM_MEAS_UI4                        Lsm_Get_CJ135_MEAS_UI4
#define Lsm_Get_CJ135_MEAS_UI4(adr, chip)           rba_IoExtCj135_Get_RamMeas_Legacy( RBA_IOEXTCJ135_MEAS_UI4_E      \
                                                                                      ,(adr)                          \
                                                                                      ,(chip)                         \
                                                                                     )

/* interface for reading error information from device driver */
#define Lsm_GetErrStatInfo                          Lsm_GetErrorStatInfo
#define Lsm_GetErrorStatInfo                        rba_IoExtCj135_GetErrStat_Info_Legacy

/* Interface for getting revision information of CJ135 */
#define Lsm_GetRev                                  rba_IoExtCj135_GetRev_Legacy

/* bit mask and bit position for return value of Cj135_GetRev interface */

#define CJ135_REV_MSK                               RBA_IOEXTCJ135_REV_MSK
#define CJ135_REV_POS                               RBA_IOEXTCJ135_REV_POS
#define LSM_REV_MSK                                 CJ135_REV_MSK
#define LSM_REV_POS                                 CJ135_REV_POS

#define CJ135_HWREV_MSK                             RBA_IOEXTCJ135_HWREV_MSK
#define CJ135_HWREV_POS                             RBA_IOEXTCJ135_HWREV_POS
#define LSM_HWREV_MSK                               CJ135_HWREV_MSK
#define LSM_HWREV_POS                               CJ135_HWREV_POS

#define CJ135_CHIPID_MSK                            RBA_IOEXTCJ135_CHIPID_MSK
#define CJ135_CHIPID_POS                            RBA_IOEXTCJ135_CHIPID_POS
#define LSM_CHIPID_MSK                              CJ135_CHIPID_MSK
#define LSM_CHIPID_POS                              CJ135_CHIPID_POS

/**
 **********************************************************************************************************************
 * Extern declarations - public functions
 **********************************************************************************************************************
 */

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_Set_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_Set.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Set_Legacy( const uint32 regIdx_u32
                                                                   ,const uint16 bitMsk_cu16
                                                                   ,const uint16 val_cu16
                                                                   ,const uint32 numChip_u32
                                                                   ,const uint8  idxSpiCha_cu8
                                                                  );

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_Get_RegVal_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_Get_RegVal.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RegVal_Legacy( const uint32 regIdx_u32
                                                                          ,CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                          ,const uint32 numChip_u32
                                                                          ,const uint16 bitMsk_cu16
                                                                          ,const uint8  bitpos_u8
                                                                         );

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_Get_RamMeas_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_Get_RamMeas.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RamMeas_Legacy( const uint32 ramIdx_u32
                                                                           ,CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                           ,const uint32 numChip_u32
                                                                          );

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_SetHtrDty_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_SetHtrDty.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SetHtrDty_Legacy( const uint16 val_cu16
                                                                         ,const uint32 numChip_u32
                                                                        );

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_SetHtrPer_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_SetHtrPer.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SetHtrPer_Legacy( const uint16 val_cu16
                                                                         ,const uint32 numChip_u32
                                                                        );

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_GetErrStat_Info_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_GetErrStat_Info.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetErrStat_Info_Legacy( CONSTP2VAR(uint8, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA)  addr_cpu8
                                                                               ,const uint32 numChip_u32
                                                                              );

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_GetRev_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_GetRev.
 *
 **********************************************************************************************************************
 */
extern FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRev_Legacy(const uint32 numChip_u32);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/* RBA_IOSIGIFADAPT_LSM_H */
#endif
