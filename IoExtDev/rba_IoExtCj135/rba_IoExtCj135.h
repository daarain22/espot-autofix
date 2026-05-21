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

#ifndef RBA_IOEXTCJ135_H
#define RBA_IOEXTCJ135_H

/* Module IDs */
#define RBA_IOEXTCJ135_VENDOR_ID   (6)
#define RBA_IOEXTCJ135_MODULE_ID   (254)
#define RBA_IOEXTCJ135_INSTANCE_ID (134)

/* AUTOSAR versions */
#define RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTCJ135_AR_RELEASE_REVISION_VERSION (2)

/* Software versions */
#define RBA_IOEXTCJ135_SW_MAJOR_VERSION (5)
#define RBA_IOEXTCJ135_SW_MINOR_VERSION (13)
#define RBA_IOEXTCJ135_SW_PATCH_VERSION (0)

/**
 **********************************************************************************************************************
 * include auto generated header
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135_Cfg.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

#include "rba_IoExtCj135_Cfg_SchM.h"

/**
 **********************************************************************************************************************
 * include Types header
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135_Types.h"

/* define for enabling the take data flag at register MODE of register bank */
#define RBA_IOEXTCJ135_TAKEDATA_SET                   0x01

/* Re-definition of register names for formerly UNB0, UNB1, UNB2 (necessary for NORMAL3/C1 ASIC step) */
#define     RBA_IOEXTCJ135_REG_KP                     RBA_IOEXTCJ135_REG_UNB0
#define     RBA_IOEXTCJ135_REG_KI                     RBA_IOEXTCJ135_REG_UNB1
#define     RBA_IOEXTCJ135_REG_KD                     RBA_IOEXTCJ135_REG_UNB2

/* Re-definition of register names for formerly UPB0, UPB1, UPB2 (necessary for NORMAL3/C1 ASIC step) */
#define     RBA_IOEXTCJ135_REG_IPSET                  RBA_IOEXTCJ135_REG_UPB0
#define     RBA_IOEXTCJ135_REG_IPBLACK                RBA_IOEXTCJ135_REG_UPB1
#define     RBA_IOEXTCJ135_REG_KRF                    RBA_IOEXTCJ135_REG_UPB2

/* Re-definition of register names for formerly A1UP, A1UN (necessary for NORMAL3/C1 ASIC step) */
#define     RBA_IOEXTCJ135_REGPART_IPSET              RBA_IOEXTCJ135_REGPART_A1UP_E
#define     RBA_IOEXTCJ135_REGPART_DSET               RBA_IOEXTCJ135_REGPART_A1UN_E

#define     RBA_IOEXTCJ135_REGPART_RESXDK             RBA_IOEXTCJ135_REGPART_RESUP_E

/* bit mask and bit position for return value of rba_IoExtCj135_GetRev interface */
#define     RBA_IOEXTCJ135_REV_MSK                    (uint32) 0x000000FF
#define     RBA_IOEXTCJ135_REV_POS                    (uint32) 0

#define     RBA_IOEXTCJ135_HWREV_MSK                  (uint32) 0x0000FF00
#define     RBA_IOEXTCJ135_HWREV_POS                  (uint32) 8

#define     RBA_IOEXTCJ135_CHIPID_MSK                 (uint32) 0x00FF0000
#define     RBA_IOEXTCJ135_CHIPID_POS                 (uint32) 16

/************************************************************************/
/* Defines for modes of RBA_IOEXTCJ135 prototype test board V3          */
/* - used by Lsm_Set when only a part of a register should be changed   */
/*   (e.g. RBA_IOEXTCJ135_REGPART_MODE_E)                               */
/*   also used for evaluation of MODE contents                          */
/************************************************************************/

/* defines for MODE register */
#define     RBA_IOEXTCJ135_TAKEDATA_REG_POS           (uint16) 0
#define     RBA_IOEXTCJ135_TAKEDATA_REG_BIT           (uint16) ((uint16)1 << RBA_IOEXTCJ135_TAKEDATA_REG_POS)

#define     RBA_IOEXTCJ135_TAKEDATA_MSK               (uint16) 0x0001

#define     RBA_IOEXTCJ135_MODE_REG_POS               (uint16) 1
#define     RBA_IOEXTCJ135_MODE_MSK                   (uint16) 0x000E

#define     RBA_IOEXTCJ135_MK_REG_POS                 (uint16) 14
#define     RBA_IOEXTCJ135_MK_MSK                     (uint16) 0xC000
#define     RBA_IOEXTCJ135_URIA_REG_POS               (uint16) 13
#define     RBA_IOEXTCJ135_URIA_MSK                   (uint16) 0x2000
#define     RBA_IOEXTCJ135_OPT_REG_POS                (uint16) 11
#define     RBA_IOEXTCJ135_OPT_MSK                    (uint16) 0x1800
#define     RBA_IOEXTCJ135_REF_REG_POS                (uint16) 9
#define     RBA_IOEXTCJ135_REF_MSK                    (uint16) 0x0600
#define     RBA_IOEXTCJ135_LN_REG_POS                 (uint16) 8
#define     RBA_IOEXTCJ135_LN_MSK                     (uint16) 0x0100
#define     RBA_IOEXTCJ135_LP_REG_POS                 (uint16) 7
#define     RBA_IOEXTCJ135_LP_MSK                     (uint16) 0x0080
#define     RBA_IOEXTCJ135_OFF_REG_POS                (uint16) 4
#define     RBA_IOEXTCJ135_OFF_MSK                    (uint16) 0x0070

/* value used for NORMAL3 */
#define     RBA_IOEXTCJ135_OPT_UI4_VAL                (uint16) 0x0

#define     RBA_IOEXTCJ135_OPT_UIPE_VAL               (uint16) 0x0
#define     RBA_IOEXTCJ135_OPT_UOFFIPE1_VAL           (uint16) 0x1
#define     RBA_IOEXTCJ135_OPT_UOFFIPE2_VAL           (uint16) 0x2

#define     RBA_IOEXTCJ135_OPT_UOFFVCCI1_VAL          (uint16) 0x1
#define     RBA_IOEXTCJ135_OPT_UOFFVCCI2_VAL          (uint16) 0x2

#define     RBA_IOEXTCJ135_OFF_UOFFGND1               (uint16) 0x0
#define     RBA_IOEXTCJ135_OFF_UOFFGND2               (uint16) 0x1
#define     RBA_IOEXTCJ135_OFF_UOFFGND3               (uint16) 0x2
#define     RBA_IOEXTCJ135_OFF_UOFFVCC1               (uint16) 0x3
#define     RBA_IOEXTCJ135_OFF_UOFFVCC2               (uint16) 0x4
#define     RBA_IOEXTCJ135_OFF_UOFFVCC3               (uint16) 0x5

#define     RBA_IOEXTCJ135_REF_UREF1                  (uint16) 0x0
#define     RBA_IOEXTCJ135_REF_UREF21                 (uint16) 0x1
#define     RBA_IOEXTCJ135_REF_UREF22                 (uint16) 0x2
#define     RBA_IOEXTCJ135_REF_UREF3                  (uint16) 0x3

/* defines for CONFIGDSP register */
#define     RBA_IOEXTCJ135_FUSKS_REG_POS              (uint16) 0
#define     RBA_IOEXTCJ135_FUSKS_MSK                  (uint16) 0x000F

#define     RBA_IOEXTCJ135_FU0HYS_REG_POS             (uint16) 4
#define     RBA_IOEXTCJ135_FU0HYS_MSK                 (uint16) 0x00F0

#define     RBA_IOEXTCJ135_RESDSP_REG_POS             (uint16) 8
#define     RBA_IOEXTCJ135_RESDSP_MSK                 (uint16) 0x0100

#define     RBA_IOEXTCJ135_RESUP_REG_POS              (uint16) 9
#define     RBA_IOEXTCJ135_RESUP_MSK                  (uint16) 0x0200
/* new name of bit RESUP -> RESxdk */
#define     RBA_IOEXTCJ135_RESXDK_REG_POS             (uint16) 9
#define     RBA_IOEXTCJ135_RESXDK_MSK                 (uint16) 0x0200

#define     RBA_IOEXTCJ135_RESUN_REG_POS              (uint16) 10
#define     RBA_IOEXTCJ135_RESUN_MSK                  (uint16) 0x0400

#define     RBA_IOEXTCJ135_A1UP_REG_POS               (uint16) 11
#define     RBA_IOEXTCJ135_A1UP_MSK                   (uint16) 0x0800
/* new name of bit A1UP -> IP_SET */
#define     RBA_IOEXTCJ135_IPSET_REG_POS              (uint16) 11
#define     RBA_IOEXTCJ135_IPSET_MSK                  (uint16) 0x0800

#define     RBA_IOEXTCJ135_A1UN_REG_POS               (uint16) 12
#define     RBA_IOEXTCJ135_A1UN_MSK                   (uint16) 0x1000
/* new name of bit A1UN -> D_SET */
#define     RBA_IOEXTCJ135_DSET_REG_POS               (uint16) 12
#define     RBA_IOEXTCJ135_DSET_MSK                   (uint16) 0x1000

#define     RBA_IOEXTCJ135_ENSP_REG_POS               (uint16) 14
#define     RBA_IOEXTCJ135_ENSP_MSK                   (uint16) 0xC000

/* defines for TRIM register */
#define     RBA_IOEXTCJ135_TRIMSQR_REG_POS            (uint16) 0
#define     RBA_IOEXTCJ135_TRIMSQR_MSK                (uint16) 0x007F

#define     RBA_IOEXTCJ135_TRIMSQ_REG_POS             (uint16) 7
#define     RBA_IOEXTCJ135_TRIMSQ_MSK                 (uint16) 0x3F80

#define     RBA_IOEXTCJ135_DSPDIAGDIS_REG_POS         (uint16) 14
#define     RBA_IOEXTCJ135_DSPDIAGDIS_MSK             (uint16) 0x4000

/* #defines for STEERPAT register */
#define     RBA_IOEXTCJ135_IPSM_REG_POS               (uint16) 15
#define     RBA_IOEXTCJ135_IPSM_MSK                   (uint16) 0x8000

#define     RBA_IOEXTCJ135_PATTERN_REG_POS            (uint16) 0
#define     RBA_IOEXTCJ135_PATTERN_MSK                (uint16) 0x7FFF

#define     RBA_IOEXTCJ135_DUMMY_MSK                  (uint16) 0xFFFF
#define     RBA_IOEXTCJ135_DUMMY_BP                   (uint16) 0x00

/* defines for status words */
#define     RBA_IOEXTCJ135_STW3_ACTBNK_REG_POS        (uint16) 6
#define     RBA_IOEXTCJ135_STW3_ACTBNK_MSK            (uint16) 0x0040

/* defines for virtual register */
#define     RBA_IOEXTCJ135_N3MEASACTV_VREG_POS        (uint16) 0
#define     RBA_IOEXTCJ135_N3MEASACTV_MSK             (uint16) 0x0001
#define     RBA_IOEXTCJ135_V1BIT1_VREG_POS            (uint16) 1
#define     RBA_IOEXTCJ135_V1BIT1_MSK                 (uint16) 0x0002
#define     RBA_IOEXTCJ135_V1BIT2_VREG_POS            (uint16) 2
#define     RBA_IOEXTCJ135_V1BIT2_MSK                 (uint16) 0x0004
#define     RBA_IOEXTCJ135_V1BIT3_VREG_POS            (uint16) 3
#define     RBA_IOEXTCJ135_V1BIT3_MSK                 (uint16) 0x0008
#define     RBA_IOEXTCJ135_V1BIT4_VREG_POS            (uint16) 4
#define     RBA_IOEXTCJ135_V1BIT4_MSK                 (uint16) 0x0010
#define     RBA_IOEXTCJ135_V1BIT5_VREG_POS            (uint16) 5
#define     RBA_IOEXTCJ135_V1BIT5_MSK                 (uint16) 0x0020
#define     RBA_IOEXTCJ135_SWTONRCODMEASOFF_VREG_POS  (uint16) 6
#define     RBA_IOEXTCJ135_SWTONRCODMEASOFF_MSK       (uint16) 0x0040
#define     RBA_IOEXTCJ135_V1BF2_VREG_POS             (uint16) 7
#define     RBA_IOEXTCJ135_V1BF2_MSK                  (uint16) 0x0180
#define     RBA_IOEXTCJ135_V1BF3_VREG_POS             (uint16) 9
#define     RBA_IOEXTCJ135_V1BF3_MSK                  (uint16) 0x0E00
#define     RBA_IOEXTCJ135_V1BF4_VREG_POS             (uint16) 12
#define     RBA_IOEXTCJ135_V1BF4_MSK                  (uint16) 0xF000

/* Bit values of return value of rba_IoExtCj135_Get_RamMeas() (Lsm_Get())*/

/* BIT 0 */
#define RBA_IOEXTCJ135_RAMBNK_STMODEREAD_BP           (uint8) 0
#define RBA_IOEXTCJ135_RAMBNK_STMODEREAD              (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STMODEREAD_BP)
#define RBA_IOEXTCJ135_RAMBNK_STMODEREAD_SET          (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STMODEREAD_BP)

/* BIT 1 */
#define RBA_IOEXTCJ135_RAMBNK_STVALIDITY_BP           (uint8) 1
#define RBA_IOEXTCJ135_RAMBNK_STVALIDITY              (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STVALIDITY_BP)
/* BIT 2 */
#define RBA_IOEXTCJ135_RAMBNK_STSPIERROR_BP           (uint8) 2
#define RBA_IOEXTCJ135_RAMBNK_STSPIERROR              (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STSPIERROR_BP)
/* BIT 3 */
#define RBA_IOEXTCJ135_RAMBNK_STFAILURE_BP            (uint8) 3
#define RBA_IOEXTCJ135_RAMBNK_STFAILURE               (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STFAILURE_BP)
/* BIT 4 */
#define RBA_IOEXTCJ135_RAMBNK_STDATALOST_BP           (uint8) 4
#define RBA_IOEXTCJ135_RAMBNK_STDATALOST              (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STDATALOST_BP)
/* BIT 5 */
#define RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA_BP         (uint8) 5
#define RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA            (uint8) ((uint8)1 << RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA_BP)
/* BIT 0 - BIT 4 */
#define RBA_IOEXTCJ135_RAMBNK_STATUS_MSK              (uint8)(  RBA_IOEXTCJ135_RAMBNK_STMODEREAD \
                                                              | RBA_IOEXTCJ135_RAMBNK_STVALIDITY \
                                                              | RBA_IOEXTCJ135_RAMBNK_STSPIERROR \
                                                              | RBA_IOEXTCJ135_RAMBNK_STFAILURE  \
                                                              | RBA_IOEXTCJ135_RAMBNK_STDATALOST \
                                                             )

#define RBA_IOEXTCJ135_RAMBNK_NUMMEASVAL_BP           (uint32) 24
#define RBA_IOEXTCJ135_RAMBNK_NUMMEASVAL_MSK          (uint32) ((uint32) 0x0000000F << RBA_IOEXTCJ135_RAMBNK_NUMMEASVAL_BP)

/* Bit values of return value of rba_IoExtCj135_Get_RamMeas() for Time Stamp (Lsm_Get())*/
#define RBA_IOEXTCJ135_TIMESTAMP_NODATA_SET           (uint8) 0
#define RBA_IOEXTCJ135_TIMESTAMP_STREAD_BP            (uint8) 0
#define RBA_IOEXTCJ135_TIMESTAMP_STREAD_MSK           (uint8) ((uint8)1 << RBA_IOEXTCJ135_TIMESTAMP_STREAD_BP)
#define RBA_IOEXTCJ135_TIMESTAMP_STREAD_SET           (uint8) ((uint8)1 << RBA_IOEXTCJ135_TIMESTAMP_STREAD_BP)
#define RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_BP        (uint8) 1
#define RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_SET       (uint8) ((uint8)1 << RBA_IOEXTCJ135_TIMESTAMP_STVALIDITY_BP)

/* Bit values of return value of rba_IoExtCj135_Get_RamMeas() for Phi (Lsm_Get())*/
#define RBA_IOEXTCJ135_PHISTAMP_NODATA_SET            (uint8) 0
#define RBA_IOEXTCJ135_PHISTAMP_STREAD_BP             (uint8) 0
#define RBA_IOEXTCJ135_PHISTAMP_STREAD_MSK            (uint8) ((uint8)1 << RBA_IOEXTCJ135_PHISTAMP_STREAD_BP)
#define RBA_IOEXTCJ135_PHISTAMP_STREAD_SET            (uint8) ((uint8)1 << RBA_IOEXTCJ135_PHISTAMP_STREAD_BP)
#define RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_BP         (uint8) 1
#define RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_SET        (uint8) ((uint8)1 << RBA_IOEXTCJ135_PHISTAMP_STVALIDITY_BP)

/*Bit values of return value used in rba_IoExtCj135_Get_RegVal() (Lsm_Get())*/
#define RBA_IOEXTCJ135_REGBNK_STVALIDITY_BP           (uint32) 0x00000001
#define RBA_IOEXTCJ135_REGBNK_STVALIDITY_SET          (uint32) ((uint32)1 << RBA_IOEXTCJ135_REGBNK_STVALIDITY_BP)
#define RBA_IOEXTCJ135_REGBNK_STVALIDITY_MSK          (uint32) RBA_IOEXTCJ135_REGBNK_STVALIDITY_SET
#define RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_BP    (uint32) 0x00000002
#define RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_MSK   (uint32) ((uint32)1 << RBA_IOEXTCJ135_REGBNK_STSPIERROR_REQREG_BP)

#define RBA_IOEXTCJ135_REGBNK_STSPIERROR_ALLREG_BP    (uint32) 0x00000008
#define RBA_IOEXTCJ135_REGBNK_STSPIERROR_ALLREG_MSK   (uint32) ((uint32)0x0000FFFF << RBA_IOEXTCJ135_REGBNK_STSPIERROR_ALLREG_BP)

/*Bit values of return value used in rba_IoExtCj135_Set() (internal used 16 bit ist cast to 32 bit in return value)*/
#define RBA_IOEXTCJ135_WR_REQ_NEW                     (uint16) 0x0000
#define RBA_IOEXTCJ135_REGBNK_STREQ_BP                (uint16) 0x0000
#define RBA_IOEXTCJ135_WR_REQ_ACCPT                   (uint16) 0x0001
#define RBA_IOEXTCJ135_REGBNK_MODEERR_BP              (uint16) 0x0001
#define RBA_IOEXTCJ135_WR_REQ_MODEERR                 (uint16) 0x0002
#define RBA_IOEXTCJ135_REGBNK_STTDBIT_BP              (uint16) 0x0002
#define RBA_IOEXTCJ135_WR_REQ_TDBSY                   (uint16) 0x0004
#define RBA_IOEXTCJ135_REGBNK_VIRTUAL_BP              (uint16) 0x0003
#define RBA_IOEXTCJ135_WR_REQ_VIRTUAL                 (uint16) 0x0008
#define RBA_IOEXTCJ135_REGBNK_REJECTED_BP             (uint16) 0x0004
#define RBA_IOEXTCJ135_WR_REQ_REJECTED                (uint16) 0x0010

/* Bit values of Chip Error */
#define RBA_IOEXTCJ135_CHIPERR_INITFAIL_BP            (uint8) 0x00
#define RBA_IOEXTCJ135_CHIPERR_INITFAIL_VAL           (uint8) ((uint8)1 << RBA_IOEXTCJ135_CHIPERR_INITFAIL_BP)
#define RBA_IOEXTCJ135_CHIPERR_MODEFAIL_BP            (uint8) 0x01
#define RBA_IOEXTCJ135_CHIPERR_MODEFAIL_VAL           (uint8) ((uint8)1 << RBA_IOEXTCJ135_CHIPERR_MODEFAIL_BP)
#define RBA_IOEXTCJ135_CHIPERR_BNKSWT_BP              (uint8) 0x02
#define RBA_IOEXTCJ135_CHIPERR_BNKSWT_VAL             (uint8) ((uint8)1 << RBA_IOEXTCJ135_CHIPERR_BNKSWT_BP)
#define RBA_IOEXTCJ135_CHIPERR_SPIERR_BP              (uint8) 0x03
#define RBA_IOEXTCJ135_CHIPERR_SPIERR_VAL             (uint8) ((uint8)1 << RBA_IOEXTCJ135_CHIPERR_SPIERR_BP)
#define RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_BP           (uint8) 0x04
#define RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_VAL          (uint8) ((uint8)1 << RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_BP)

/* Mask for copy error information (except SPI error!)*/
#define RBA_IOEXTCJ135_CHIPERR_MSK                    (uint8)(  RBA_IOEXTCJ135_CHIPERR_INITFAIL_VAL  \
                                                              | RBA_IOEXTCJ135_CHIPERR_MODEFAIL_VAL  \
                                                              | RBA_IOEXTCJ135_CHIPERR_BNKSWT_VAL    \
                                                              | RBA_IOEXTCJ135_CHIPERR_WRONGCHIP_VAL \
                                                             )

/* Bit values for IRQ error => Errors in interrupt signal. */
#define RBA_IOEXTCJ135_IRQErr_STSYS_BP                (uint8) 0x00
#define RBA_IOEXTCJ135_IRQErr_STSYS_VAL               (uint8) ((uint8)1 << RBA_IOEXTCJ135_IRQErr_STSYS_BP)
#define RBA_IOEXTCJ135_IRQErr_INTSLOW_BP              (uint8) 0x01
#define RBA_IOEXTCJ135_IRQErr_INTSLOW_VAL             (uint8) ((uint8)1 << RBA_IOEXTCJ135_IRQErr_INTSLOW_BP)
#define RBA_IOEXTCJ135_IRQErr_INTFAST_BP              (uint8) 0x02
#define RBA_IOEXTCJ135_IRQErr_INTFAST_VAL             (uint8) ((uint8)1 << RBA_IOEXTCJ135_IRQErr_INTFAST_BP)
#define RBA_IOEXTCJ135_IRQErr_NOINT_BP                (uint8) 0x03
#define RBA_IOEXTCJ135_IRQErr_NOINT_VAL               (uint8) ((uint8)1 << RBA_IOEXTCJ135_IRQErr_NOINT_BP)

#define RBA_IOEXTCJ135_IRQErr_MSK                     (uint8)(  RBA_IOEXTCJ135_IRQErr_STSYS_VAL   \
                                                              | RBA_IOEXTCJ135_IRQErr_INTSLOW_VAL \
                                                              | RBA_IOEXTCJ135_IRQErr_INTFAST_VAL \
                                                              | RBA_IOEXTCJ135_IRQErr_NOINT_VAL   \
                                                             )

/* Bit values of return value used in rba_IoExtCj135_GetErrStatInfo() */
#define RBA_IOEXTCJ135_GETERRSTAT_SPIERR_BP           (uint32) 0x00000003
#define RBA_IOEXTCJ135_GETERRSTAT_SPIERR_MSK          (uint32) ((uint32)1 << RBA_IOEXTCJ135_GETERRSTAT_SPIERR_BP)
#define RBA_IOEXTCJ135_GETERRSTAT_NEWINFO_BP          (uint32) 0x00000000
#define RBA_IOEXTCJ135_GETERRSTAT_NEWINFO_MSK         (uint32) ((uint32)1 << RBA_IOEXTCJ135_GETERRSTAT_NEWINFO_BP)

/**
 **********************************************************************************************************************
 * Extern declarations - public functions
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE_SLOW
#include RBA_IOEXTCJ135_MEMMAP_H

/* Init process for set up of post build data set */
extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Init(P2CONST(  rba_IoExtCj135_ConfigType
                                                                   , AUTOMATIC
                                                                   , RBA_IOEXTCJ135_APPL_CONST
                                                                  ) PBidx_pcu32);

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_MoInitCheck(P2CONST(  rba_IoExtCj135_ConfigType
                                                                                    , AUTOMATIC
                                                                                    , RBA_IOEXTCJ135_APPL_CONST
                                                                                   ) PBidx_pcu32);

#define  RBA_IOEXTCJ135_STOP_SEC_CODE_SLOW
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* Ini process (since this function can be called for reset the function is not located to the slow code section) */
extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Proc_Ini(void);

/* 10 ms process for diagnostic and idle functions */
extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Proc_10ms(void);

/* general process called by 10 ms process and Interrupt function  */
extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Ctrl(void);

/* Keep alive API declaration */
extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb);

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_KeepAliveErrorRun(uint32 idxDev_u32, boolean* isAliveErr_pb);

/* service functions */
extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SoftRst(const uint8 numChip_cu8);

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SoftRstGetInfo(const uint8 numChip_cu8);

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Set( CONSTP2VAR(  uint32
                                                                                , AUTOMATIC
                                                                                , RBA_IOEXTCJ135_APPL_DATA
                                                                               ) retVal_cpu32
                                                                    ,const  uint16 bitMsk_cu16
                                                                    ,const  uint16 val_cu16
                                                                    ,const  uint8  idxSpiCha_cu8
                                                                    ,const  uint8  regIdx_cu8
                                                                    ,const  uint8  numChip_cu8
                                                                   );

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RegVal( CONSTP2VAR(  uint32
                                                                                       , AUTOMATIC
                                                                                       , RBA_IOEXTCJ135_APPL_DATA
                                                                                      ) retVal_cpu32
                                                                           ,CONSTP2VAR(  uint16
                                                                                       , AUTOMATIC
                                                                                       , RBA_IOEXTRBA_IOEXTCJ135_APPL_DATACJ135_VAR
                                                                                      ) addr_cpu16
                                                                           ,const  uint16 bitMsk_cu16
                                                                           ,const  uint16 bitPos_u16
                                                                           ,const  uint8  regIdx_cu8
                                                                           ,const  uint8  numChip_cu8
                                                                          );

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RamMeas( CONSTP2VAR(  uint32
                                                                                        , AUTOMATIC
                                                                                        , RBA_IOEXTCJ135_APPL_DATA
                                                                                       ) retVal_cpu32
                                                                            ,CONSTP2VAR(  uint16
                                                                                        , AUTOMATIC
                                                                                        , RBA_IOEXTCJ135_APPL_DATA
                                                                                       ) addr_cpu16
                                                                            ,const  rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                            ,const  uint8 numChip_cu8
                                                                           );

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SetHtrDty( const uint16 rDty_cu16
                                                                          ,const uint8  numChip_cu8
                                                                         );

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetErrStat_Info( CONSTP2VAR(  uint32
                                                                                            , AUTOMATIC
                                                                                            , RBA_IOEXTCJ135_APPL_DATA
                                                                                           ) retVal_cpu32
                                                                                ,CONSTP2VAR(  uint8
                                                                                            , AUTOMATIC
                                                                                            , RBA_IOEXTCJ135_APPL_DATA
                                                                                           )  addr_cpu8
                                                                                ,const  uint8  numChip_cu8
                                                                               );

extern FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRev( CONSTP2VAR(  uint32
                                                                                   , AUTOMATIC
                                                                                   , RBA_IOEXTCJ135_APPL_DATA
                                                                                  ) retVal_cpu32
                                                                       ,const  uint8 numChip_cu8
                                                                      );

#if ( RBA_IOEXTCJ135_CFG_VERSION_INFO_API == STD_ON )

extern FUNC(void, RBA_IOEXTCJ135_CODE)           rba_IoExtCj135_GetVersionInfo( CONSTP2VAR(  Std_VersionInfoType
                                                                                           , AUTOMATIC
                                                                                           , RBA_IOEXTCJ135_APPL_DATA
                                                                                          ) VersionInfo_cpst);

#endif

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG

/* Discrete heater power stage diagnosis Interrupt, called in case of failure suspicion */
extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagHtrStg_ISR(void);

#endif

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#endif
/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */

#endif
/* #endif #ifndef RBA_IOEXTCJ135_H */
