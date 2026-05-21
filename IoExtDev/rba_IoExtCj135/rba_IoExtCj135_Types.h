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
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCJ135_TYPES_H
#define RBA_IOEXTCJ135_TYPES_H

/**
 ***************************************************************************************************
 * Data types used in CJ135
 ***************************************************************************************************
 */

#include "rba_IoExtCj135_Cfg.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/**
 **********************************************************************************************************************
 * Type definition
 **********************************************************************************************************************
 */

/* values for MODE bit field at register MODE of register bank */
typedef enum
{
    RBA_IOEXTCJ135_MODE_RST_E = 0,  /* 0 */  /* old C0 value  CJ135_DEV_MODE_RST,    */
    RBA_IOEXTCJ135_MODE_IDLE_E,     /* 1 */  /* old C0 value  CJ135_DEV_MODE_IDLE,   */
    RBA_IOEXTCJ135_MODE_SWTON_E,    /* 2 */  /* old C0 value  CJ135_DEV_MODE_SWTON,  */
    RBA_IOEXTCJ135_MODE_NORM1_E,    /* 3 */  /* old C0 value  CJ135_DEV_MODE_N1,     */
    RBA_IOEXTCJ135_MODE_NORM2_E,    /* 4 */  /* old C0 value  CJ135_DEV_MODE_N2,     */
    RBA_IOEXTCJ135_MODE_WRMUP_E,    /* 5 */  /* old C0 value  CJ135_DEV_MODE_WRMUP,  */
    RBA_IOEXTCJ135_MODE_NORM3_E,    /* 6 */  /* old C0 value  CJ135_DEV_MODE_UNUSED, */
    RBA_IOEXTCJ135_MODE_FAIL_E,     /* 7 */  /* old C0 value  CJ135_DEV_MODE_FAIL    */
    RBA_IOEXTCJ135_MODE_UNUSED_E    /* 8 */
} rba_IoExtCj135_Mode_ten;

/* Enumeration of RBA_IOEXTCJ135 measurement signal names and RBA_IOEXTCJ135 register names */
/* These enumerators are used as parameters for rba_IoExtCj135_Get function          */
/* by DE software when reading measurement data or register contents      */
/* RAM measurement values */
/* Order of measurement values shall not be changed ! */

typedef enum
{
    /* parameter for measurement values */
    RBA_IOEXTCJ135_MEAS_TIME_E = 0,              /*  0 */
    RBA_IOEXTCJ135_MEAS_PHI_E,                   /*  1 */
    RBA_IOEXTCJ135_MEAS_IP_E,                    /*  2 */
    RBA_IOEXTCJ135_MEAS_IPOK_E,                  /*  3 */
    RBA_IOEXTCJ135_MEAS_UN0_E,                   /*  4 */
    RBA_IOEXTCJ135_MEAS_URIE_E,                  /*  5 */
    RBA_IOEXTCJ135_MEAS_UGI_E,                   /*  6 */
    RBA_IOEXTCJ135_MEAS_UGA_E,                   /*  7 */
    RBA_IOEXTCJ135_MEAS_UG0_E,                   /*  8 */
    RBA_IOEXTCJ135_MEAS_URIA_E,                  /*  9 */
    RBA_IOEXTCJ135_MEAS_UAPE_E,                  /* 10 */
    RBA_IOEXTCJ135_MEAS_UIPE_E,                  /* 11 */
    RBA_IOEXTCJ135_MEAS_UOFFIPE1_E,              /* 12 */
    RBA_IOEXTCJ135_MEAS_UOFFIPE2_E,              /* 13 */
    RBA_IOEXTCJ135_MEAS_UP_E,                    /* 14 */
    RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E,             /* 15 */
    RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E,             /* 16 */
    RBA_IOEXTCJ135_MEAS_UCAL_E,                  /* 17 */
    RBA_IOEXTCJ135_MEAS_UGUI_E,                  /* 18 */
    RBA_IOEXTCJ135_MEAS_UGUA_E,                  /* 19 */
    RBA_IOEXTCJ135_MEAS_UP0_E,                   /* 20 */
    RBA_IOEXTCJ135_MEAS_UG0A_E,                  /* 21 */
    RBA_IOEXTCJ135_MEAS_UG0I_E,                  /* 22 */
    RBA_IOEXTCJ135_MEAS_UG0IEI_E,                /* 23 */
    RBA_IOEXTCJ135_MEAS_UG0IAI_E,                /* 24 */
    RBA_IOEXTCJ135_MEAS_UG0E_E,                  /* 25 */
    RBA_IOEXTCJ135_MEAS_UOFFGND1_E,              /* 26 */
    RBA_IOEXTCJ135_MEAS_UREF1_E,                 /* 27 */
    RBA_IOEXTCJ135_MEAS_UOFFGND2_E,              /* 28 */
    RBA_IOEXTCJ135_MEAS_UREF21_E,                /* 29 */
    RBA_IOEXTCJ135_MEAS_UREF22_E,                /* 30 */
    RBA_IOEXTCJ135_MEAS_UOFFGND3_E,              /* 31 */
    RBA_IOEXTCJ135_MEAS_UREF3_E,                 /* 32 */
    RBA_IOEXTCJ135_MEAS_UOFFVCC1_E,              /* 33 */
    RBA_IOEXTCJ135_MEAS_UOFFVCC2_E,              /* 34 */
    RBA_IOEXTCJ135_MEAS_UOFFVCC3_E,              /* 35 */
    RBA_IOEXTCJ135_MEAS_UOFFMES_E,               /* 36 */
    RBA_IOEXTCJ135_MEAS_UGK_E,                   /* 37 */
    RBA_IOEXTCJ135_MEAS_UGKAV_E,                 /* 38 */
    RBA_IOEXTCJ135_MEAS_UIPCAL_E,                /* 39 */
    RBA_IOEXTCJ135_MEAS_UIPCALAV_E,              /* 40 */
    RBA_IOEXTCJ135_MEAS_MODE_E,                  /* 41 */
    RBA_IOEXTCJ135_MEAS_STWRD1_E,                /* 42 */
    RBA_IOEXTCJ135_MEAS_STWRD2_E,                /* 43 */
    RBA_IOEXTCJ135_MEAS_STWRD3_E,                /* 44 */
    RBA_IOEXTCJ135_MEAS_NUMFAILPOS_E,            /* 45 */
    RBA_IOEXTCJ135_MEAS_UI21_E,                  /* 46  new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UA2_E,                   /* 47 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UA31_E,                  /* 48 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UA32_E,                  /* 49 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UA33_E,                  /* 50 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UI22_E,                  /* 51 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UI23_E,                  /* 52 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UI24_E,                  /* 53 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_UI4_E,                   /* 54 ,new at NORMAL3  */
    RBA_IOEXTCJ135_MEAS_NUM_VALUES_E             /* 55 */
} rba_IoExtCj135_MeasVal_ten;

/* Register Bank */
/* Order of registers shall not be changed.*/
typedef enum
{
    /******************************************************************************************/
    /* NOTE: This is part is generated as Macro RBA_IOEXTCJ135_REG_CHS                        */
    /*                                                                                        */
    /* (This part is generated in rba_IoExtCj135_Cfg.h)                                       */
    /* do not change anything here                                                            */
    /* #define RBA_IOEXTCJ135_REG_CHS                                                         */
    /*         RBA_IOEXTCJ135_CH_CONFDSP_E,                      0  ConfDsp SPI Channel       */
    /*         RBA_IOEXTCJ135_CH_IPOFF_E,                        1  IpOff SPI Channel         */
    /*         RBA_IOEXTCJ135_CH_MODE_E,                         2  Mode SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_REFPAT_E,                       3  RefPat SPI Channel        */
    /*         RBA_IOEXTCJ135_CH_STEERPAT_E,                     4  SteerPat SPI Channel      */
    /*         RBA_IOEXTCJ135_CH_TRIM_E,                         5  Trim SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_UNSET_E,                        6  UnSet SPI Channel         */
    /*         RBA_IOEXTCJ135_CH_UNB0_E,                         7  Unb0 SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_UNB1_E,                         8  Unb1 SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_UNB2_E,                         9  Unb2 SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_UP0LN_E,                        10 Up0Ln SPI Channel         */
    /*         RBA_IOEXTCJ135_CH_UP0RCH_E,                       11 Up0Rch SPI Channel        */
    /*         RBA_IOEXTCJ135_CH_UPB0_E,                         12 Upb0 SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_UPB1_E,                         13 Upb1 SPI Channel          */
    /*         RBA_IOEXTCJ135_CH_UPB2_E,                         14 Upb2 SPI Channel          */
    /*         RBA_IOEXTCJ135_REG_ACTMODE_E                      15 ACTMODE Register          */
    /******************************************************************************************/

    RBA_IOEXTCJ135_REG_CHS,                                   /* ! generated define ! 0 - 15  */
    RBA_IOEXTCJ135_REG_VIRTUAL1_E,                            /* 16  virtual register         */

    /* from here the parameters for part of registers at register bank are following          */

    RBA_IOEXTCJ135_REGPART_MODE_E,                            /* 17  register MODE            */
    RBA_IOEXTCJ135_REGPART_TAKEDATA_E,                        /* 18  register MODE            */
    RBA_IOEXTCJ135_REGPART_OFF_E,                             /* 19  register MODE            */
    RBA_IOEXTCJ135_REGPART_LP_E,                              /* 20  register MODE            */
    RBA_IOEXTCJ135_REGPART_LN_E,                              /* 21  register MODE            */
    RBA_IOEXTCJ135_REGPART_REF_E,                             /* 22  register MODE            */
    RBA_IOEXTCJ135_REGPART_OPT_E,                             /* 23  register MODE            */
    RBA_IOEXTCJ135_REGPART_URIA_E,                            /* 24  register MODE            */
    RBA_IOEXTCJ135_REGPART_MK_E,                              /* 25  register MODE            */
    RBA_IOEXTCJ135_REGPART_FUSKS_E,                           /* 26  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_FU0HYS_E,                          /* 27  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_RESDSP_E,                          /* 28  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_RESUP_E,                           /* 29  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_RESUN_E,                           /* 30  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_A1UP_E,                            /* 31  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_A1UN_E,                            /* 32  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_EN_SP_E,                           /* 33  register CONFDSP         */
    RBA_IOEXTCJ135_REGPART_TRIMSQR_E,                         /* 34  register TRIM            */
    RBA_IOEXTCJ135_REGPART_TRIMSQ_E,                          /* 35  register TRIM            */
    RBA_IOEXTCJ135_REGPART_DSPDIAGDIS_E,                      /* 36  register TRIM            */
    RBA_IOEXTCJ135_REGPART_IPSM_E,                            /* 37  register STEERPAT        */
    RBA_IOEXTCJ135_REGPART_PATTERN_E,                         /* 38  register STEERPAT        */
    /* attention ! the following values need to be at the end of this enumerator              */
    RBA_IOEXTCJ135_REGPART_N3MEASACTV_E,                      /* 39  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BIT1_E,                          /* 40  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BIT2_E,                          /* 41  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BIT3_E,                          /* 42  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BIT4_E,                          /* 43  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BIT5_E,                          /* 44  virtual register         */
    RBA_IOEXTCJ135_REGPART_SWTONRCODMEASOFF_E,                /* 45  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BF2_E,                           /* 46  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BF3_E,                           /* 47  virtual register         */
    RBA_IOEXTCJ135_REGPART_V1BF4_E,                           /* 48  virtual register         */
    RBA_IOEXTCJ135_NUM_REG_VALUES_E                           /* 49  Number of reg access val */
} rba_IoExtCj135_RegVal_ten;

/* Defines of index for diagnostic registers at the pointer variable *adr_u8 of rba_IoExtCj135_GetErrStat_Info() */
typedef enum
{
    RBA_IOEXTCJ135_DIAG0_INDEX_E = 0,
    RBA_IOEXTCJ135_DIAG1_INDEX_E,
    RBA_IOEXTCJ135_CHIPSTAT_INDEX_E,
    RBA_IOEXTCJ135_DSPSTAT_INDEX_E,
    RBA_IOEXTCJ135_CHIPERR_INDEX_E,
    RBA_IOEXTCJ135_IRQERR_INDEX_E,
    RBA_IOEXTCJ135_NUM_ERRSTATINFO_IDX_E
} rba_IoExtCj135_ErrStatInfo_ten;

#endif
/* #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */

#endif
/* #if RBA_IOEXTCJ135_TYPES_H */
