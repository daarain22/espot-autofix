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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *************************************************************************
 * Points to be taken into consideration when/if the H-module is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef _CDSHDG_GTMLIB_PROT
#define _CDSHDG_GTMLIB_PROT

#include "rba_Reg.h"
#include "cdshdg_gtmlib.h"
#include "cdshdg_gtmlib_priv.h"

/* Dh: workaround for ClrIRRqst function */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SRC_H
#endif

/* cdshdg_gtmlib interrupt types */
#define RBA_CDD_IRTYPE_ATOMCCU0     0x1
#define RBA_CDD_IRTYPE_ATOMCCU1     0x2
#define RBA_CDD_IRTYPE_ATOMCCU01    0x3
#define RBA_CDD_IRTYPE_MCS          0x3

/* ATOM modes */
#define RBA_CDD_ATOM_CHL_MODE_SOMI              (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS)
#define RBA_CDD_ATOM_CHL_MODE_SOMC              (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS)
#define RBA_CDD_ATOM_CHL_MODE_SOMP              (2u << RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS)
#define RBA_CDD_ATOM_CHL_MODE_SOMS              (3u << RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS)

/* ATOM TB12 clock select */
#define RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1   (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_POS)  /* select TBU_TS1 */
#define RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS2   (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_POS)  /* select TBU_TS2 */
#define RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT    (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)

/* ATOM ARU enable */
#define RBA_CDD_ATOM_CHL_ARU_EN_TRUE            (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS)
#define RBA_CDD_ATOM_CHL_ARU_EN_FALSE           (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS)

/* Auxiliary ATOM ACB register position macros */
#define RBA_CDD_ATOM_CHL_ACB_ACB10_POS  0u
#define RBA_CDD_ATOM_CHL_ACB_ACB42_POS  2u

/* ATOM ACB definded modes */
#define RBA_CDD_ATOM_MODE_SRVFIRST0        0u
#define RBA_CDD_ATOM_MODE_SRVFIRST1        1u
#define RBA_CDD_ATOM_MODE_CCU0_TS0         2u
#define RBA_CDD_ATOM_MODE_CCU1_TS12        3u
#define RBA_CDD_ATOM_MODE_SRVLST_TS0       4u
#define RBA_CDD_ATOM_MODE_SRVLST_TS12      5u
#define RBA_CDD_ATOM_MODE_SRVLST_TS012     6u

/* ATOM signal level change modes */
#define RBA_CDD_ATOM_SL_NOCHG              0u
#define RBA_CDD_ATOM_SL_CHGTO1             1u
#define RBA_CDD_ATOM_SL_CHGTO0             2u
#define RBA_CDD_ATOM_SL_TOG                3u

/* ATOM ACB10 signal level control bits */
#define RBA_CDD_ATOM_CHL_ACB10_SL_NOCHG       ((RBA_CDD_ATOM_SL_NOCHG << RBA_CDD_ATOM_CHL_ACB_ACB10_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB10_SL_CHGTO1      ((RBA_CDD_ATOM_SL_CHGTO1 << RBA_CDD_ATOM_CHL_ACB_ACB10_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB10_SL_CHGTO0      ((RBA_CDD_ATOM_SL_CHGTO0 << RBA_CDD_ATOM_CHL_ACB_ACB10_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB10_SL_TOG         ((RBA_CDD_ATOM_SL_TOG << RBA_CDD_ATOM_CHL_ACB_ACB10_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB10_SL_NOTRELEVANT ((0u << RBA_CDD_ATOM_CHL_ACB_ACB10_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)

/* +OBSOLETE+ ATOM output polarity SL */
#define RBA_CDD_ATOM_CHL_ACB_SLINV (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)  /* SOMI output = SL inverted */

/* ATOM ACB42 control bits */
#define RBA_CDD_ATOM_CHL_ACB42_SRVFIRST0    ((RBA_CDD_ATOM_MODE_SRVFIRST0 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_SRVFIRST1    ((RBA_CDD_ATOM_MODE_SRVFIRST1 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_CCU0_TS0     ((RBA_CDD_ATOM_MODE_CCU0_TS0 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_CCU1_TS12    ((RBA_CDD_ATOM_MODE_CCU1_TS12 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_SRVLST_TS0   ((RBA_CDD_ATOM_MODE_SRVLST_TS0 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_SRVLST_TS12  ((RBA_CDD_ATOM_MODE_SRVLST_TS12 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_SRVLST_TS012 ((RBA_CDD_ATOM_MODE_SRVLST_TS012 << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_CHGARURADDR  ((7u << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)
#define RBA_CDD_ATOM_CHL_ACB42_NOTRELEVANT  ((0u << RBA_CDD_ATOM_CHL_ACB_ACB42_POS) << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)

/*OBSOLETE*/
#define RBA_CDD_ATOM_CHL_ACB_SL (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)     /* SOMI output = SL */
#define RBA_CDD_ATOM_CHL_ACB_NOTRELEVANT (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)

/* ATOM greater/equal or less/equal compare select */
#define RBA_CDD_ATOM_CHL_CMP_CTRL_GE (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_POS)
#define RBA_CDD_ATOM_CHL_CMP_CTRL_LE (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_POS)
#define RBA_CDD_ATOM_CHL_CMP_CTRL_NOTRELEVANT (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_POS)

/* ATOM SL control bit */
#define RBA_CDD_ATOM_CHL_SL_LOW                 (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS)
#define RBA_CDD_ATOM_CHL_SL_HIGH                (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS)

/* ATOM shadow register for CMU CLK source selection */
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK0       (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK1       (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK2       (2u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK3       (3u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK4       (4u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK5       (5u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK6       (6u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_CMU_CLK7       (7u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)
#define RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT    (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS)

/* ATOM CPU write request bit */
#define RBA_CDD_ATOM_CHL_WR_REQ_FALSE           (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS)
#define RBA_CDD_ATOM_CHL_WR_REQ_TRUE            (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS)
#define RBA_CDD_ATOM_CHL_WR_REQ_NOTRELEVANT     (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS)

/* ATOM CCU0 reset source */
#define RBA_CDD_ATOM_CHL_RST_CCU0_CM0           (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS)
#define RBA_CDD_ATOM_CHL_RST_CCU0_TRIG          (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS)
#define RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT   (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS)

/* ATOM trigger output selection */
#define RBA_CDD_ATOM_CHL_TRIGOUT_TRIG           (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_POS)
#define RBA_CDD_ATOM_CHL_TRIGOUT_CCU0           (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_POS)

/* ATOM ARU serve last communication strategy */
#define RBA_CDD_ATOM_CHL_SLA_FALSE              (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS)
#define RBA_CDD_ATOM_CHL_SLA_TRUE               (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS)
#define RBA_CDD_ATOM_CHL_SLA_NOTRELEVANT        (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS)

/* ATOM One-Shoot mode */
#define RBA_CDD_ATOM_CHL_OSM_FALSE              (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_POS)
#define RBA_CDD_ATOM_CHL_OSM_TRUE               (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_POS)
#define RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT        (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_POS)


/* ATOM ARU blocking mode bit */
#define RBA_CDD_ATOM_CHL_ABM_FALSE              (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_POS)
#define RBA_CDD_ATOM_CHL_ABM_TRUE               (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_POS)
#define RBA_CDD_ATOM_CHL_ABM_NOTRELEVANT        (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_POS)

/* ATOM output polarity SL - FIXME: THIS WILL NOT CHANGE THE SL BIT BUT ACB */
#define RBA_CDD_ATOM_CHL_ACB_SLINV              (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)  /* SOMI output = SL inverted */
#define RBA_CDD_ATOM_CHL_ACB_SL                 (1u << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)     /* SOMI output = SL */
#define RBA_CDD_ATOM_CHL_ACB_NOTRELEVANT        (0u << RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS)

#define RBA_REG_GTM_ATOM0_CH0_CTRL_SLA_POS RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS
#define RBA_REG_GTM_ATOM0_CH0_CTRL_SLA_LEN RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_LEN

/* ATOM register masks for BSW-independent usage */
#define ATOM_CH_CTRL_MODE   ATOMx_CHy_CTRL_MODE
#define ATOM_CH_CTRL_TB12_SEL   ATOMx_CHy_CTRL_TB12_SEL
#define ATOM_CH_CTRL_ARU_EN   ATOMx_CHy_CTRL_ARU_EN
#define ATOM_CH_CTRL_ACB   ATOMx_CHy_CTRL_ACB
#define ATOM_CH_CTRL_CMP_CTRL   ATOMx_CHy_CTRL_CMP_CTRL
#define ATOM_CH_CTRL_SL   ATOMx_CHy_CTRL_SL
#define ATOM_CH_CTRL_CLK_SRC   ATOMx_CHy_CTRL_CLK_SRC
#define ATOM_CH_CTRL_WR_REQ  ATOMx_CHy_CTRL_WR_REQ
#define ATOM_CH_CTRL_RST_CCU0  ATOMx_CHy_CTRL_RST_CCU0
#define ATOM_CH_CTRL_TRIGOUT  ATOMx_CHy_CTRL_TRIGOUT
#define ATOM_CH_CTRL_SLA  ATOMx_CHy_CTRL_SLA
#define ATOM_CH_CTRL_OSM  ATOMx_CHy_CTRL_OSM
#define ATOM_CH_CTRL_ABM  ATOMx_CHy_CTRL_ABM

/* Special ATOM register masks */
/* ATOM CHL_CTRL register mask for operation with MCS sequencer across ARU */
#define RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0 ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_TRUE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB10_SL_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        (RBA_CDD_ATOM_CHL_SL_LOW                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

/* ATOM CHL_CTRL register mask for operation with MCS sequencer across ARU */
#define RBA_CDD_ATOM_CHL_CTRL_MCSSEQ0SL(sl) (								\
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_TRUE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB10_SL_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        (((sl) << RBA_REG_GTM_ATOM0_CH0_CTRL_SL_POS)       & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

/* ATOM CHL_CTRL register mask to stop further ATOM events by CPU intervention */
#define RBA_CDD_ATOM_CHL_CTRL_CPUSTOP ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMI                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB_SL                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        (RBA_CDD_ATOM_CHL_SL_LOW                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_NOTRELEVANT               & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

/* ATOM CHL_CTRL register mask to stop further ATOM events by CPU intervention */
#define RBA_CDD_ATOM_CHL_CTRL_CPUSTOP_SL(sl) (							\
        (RBA_CDD_ATOM_CHL_MODE_SOMI                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB_SL                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        (((sl) << RBA_REG_GTM_ATOM0_CH0_CTRL_SL_POS)       & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_NOTRELEVANT               & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

#define RBA_CDD_ATOM_CHL_CTRL_ATOMINIT(SL,ACB10) ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
		((ACB10)                                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_ACB42_SRVLST_TS0                 & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        ((SL)                                              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

#define RBA_CDD_ATOM_CHL_CTRL_MCSATOMUSE(SL) ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_TRUE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
        (RBA_CDD_ATOM_CHL_ACB10_SL_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        ((SL)                                              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))

#define RBA_CDD_ATOM_CHL_CTRL_SNGATOMUSE(SL,ACB10,ACB42) ( \
        (RBA_CDD_ATOM_CHL_MODE_SOMC                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_MODE)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_TB12_SEL_TS1             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TB12_SEL)) | \
        (RBA_CDD_ATOM_CHL_ARU_EN_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ARU_EN)) | \
		((ACB10)                                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
		((ACB42)                                           & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ACB)) | \
        (RBA_CDD_ATOM_CHL_CMP_CTRL_GE                      & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CMP_CTRL)) | \
        ((SL)                                              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SL)) | \
        (RBA_CDD_ATOM_CHL_CLK_SRC_NOTRELEVANT              & rba_Reg_MSK(GTM, ATOM_CH_CTRL_CLK_SRC)) | \
        (RBA_CDD_ATOM_CHL_WR_REQ_FALSE                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_WR_REQ)) | \
        (RBA_CDD_ATOM_CHL_RST_CCU0_NOTRELEVANT             & rba_Reg_MSK(GTM, ATOM_CH_CTRL_RST_CCU0)) | \
        (RBA_CDD_ATOM_CHL_TRIGOUT_TRIG                     & rba_Reg_MSK(GTM, ATOM_CH_CTRL_TRIGOUT)) | \
        (RBA_CDD_ATOM_CHL_SLA_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_SLA)) | \
        (RBA_CDD_ATOM_CHL_OSM_NOTRELEVANT                  & rba_Reg_MSK(GTM, ATOM_CH_CTRL_OSM)) | \
        (RBA_CDD_ATOM_CHL_ABM_FALSE                        & rba_Reg_MSK(GTM, ATOM_CH_CTRL_ABM)))


/* ATOM CHL_IRQ_NOTIFY and _IRQ_EN register masks to acknowledge and enable/disable CCU0/CCU1 IRs */
#define RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_NOTIFY_CCU0TC)) /* ackn. CCU0 IR */
#define RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU1TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_NOTIFY_CCU1TC)) /* ackn. CCU1 IR */
 /* ackn. CCU0 and CCU1 IR */
#define RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC (RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0TC | RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU1TC)
#define RBA_CDD_ATOM_CHL_IRQ_EN_CCU0TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN))  /* enable CCU0 IR */
#define RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN))  /* enable CCU1 IR */

#define RBA_CDD_ATOM_CHL_IRQ_EN_CCU0_1TC (RBA_CDD_ATOM_CHL_IRQ_EN_CCU0TC | RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC)
#define RBA_CDD_ATOM_CHL_IRQ_DIS_CCU0TC RBA_CDD_ATOM_CHL_IRQ_EN_CCU1TC                     /* disable CCU0 IR */
#define RBA_CDD_ATOM_CHL_IRQ_DIS_CCU1TC RBA_CDD_ATOM_CHL_IRQ_EN_CCU0TC                     /* disable CCU1 IR */
#define RBA_CDD_ATOM_CHL_IRQ_DIS_CCU0_1TC 0u                                     /* disable CCU0 and CCU1 IRs */
/* MCS CHL_IRQ_NOTIFY and _IRQ_EN register masks to acknowledge and enable/disable MCS channel IRs */
    #define RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS (rba_Reg_MSK(GTM, MCSx_CHy_IRQ_NOTIFY_MCS_IRQ)) /* ackn. MCS chl IR */
    #define RBA_CDD_MCS_CHL_IRQ_EN_MCS (rba_Reg_MSK(GTM, MCSx_CHy_IRQ_EN_MCS_IRQ_EN))      /* enable MCS chl IR */
    #define RBA_CDD_MCS_CHL_IRQ_DIS_MCS 0u                                                 /* disable MCS chl IR */
    /* MCS CHL_CTRL_EN register mask */
    #define RBA_CDD_MCS_CHL_EN (rba_Reg_MSK(GTM, MCSx_CHy_CTRL_EN))               /* enable/start MCS chl action */
    #define RBA_CDD_MCS_CTRL_RST (rba_Reg_MSK(GTM, MCSx_CTRL_RAM_RST))            /* MCS RAM reset active */

/* ATOMx_AGC_GLB_CTRL; ATOMx_AGC_ENDIS_CTRL masks to enable or disable */
#define RBA_CDD_ATOM_AGC_ENABLE                         2u
#define RBA_CDD_ATOM_AGC_DISABLE                        1u
#define RBA_CDD_ATOM_AGC_DONTCARE                       3u

/* Daemmrich: preliminary solution to clear IR requests on the hst IR line ... [IFX only] */
/*!
 ***************************************************************************************************
 * \brief Clear interrupt request of an interrupt service request node.
 *
 * \param[in]   SRC_REGISTER    Service request control register of SRN
 *
 * \return      void
 *
 * This macro clears the "request set bit" of a specific SRN.
 * The "memory" clobber in the asm statement inserts a sequence point into the code and prevents
 * the compiler from re-ordering memory accesses in a unwanted manner.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *       Mcu_ClrIntReq(ASC0.TSRC);
 * }
 * \endcode
 ***************************************************************************************************
 */
#define cdshdg_gtmlib_Mcu_Rb_ClrIntReq(SRC_REGISTER)      asm volatile ("":::"memory"); \
                                                                       ((SRC_REGISTER) |= RBA_REG_SRC_CLRR_MSK); \
                                                          asm volatile ("":::"memory")

/**
 * Set all channel related registers to their reset values and stop the channel operation.
 */
void cdshdg_gtmlib_reset_mcs_channel (uint8 mcs, uint8 channel);

#endif
