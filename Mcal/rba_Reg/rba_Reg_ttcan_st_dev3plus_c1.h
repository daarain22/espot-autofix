/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_TTCAN_ST_DEV3PLUS_C1_H
#define RBA_TTCAN_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_TTCAN_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module TTCAN on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CREL;                                            //[0xF7EDC000] : Core Release Register
    volatile uint32 ENDN;                                            //[0xF7EDC004] : Endian Register
    volatile uint32 RESERVED0[1];                                    //[0xF7EDC008...0xF7EDC00B] : reserved space
    volatile uint32 FBTP;                                            //[0xF7EDC00C] : Fast Bit Timing and Prescaler register
    volatile uint32 TEST;                                            //[0xF7EDC010] : Test Register
    volatile uint32 RWD;                                             //[0xF7EDC014] : RAM Watchdog Register
    volatile uint32 CCCR;                                            //[0xF7EDC018] : CC Control Register
    volatile uint32 BTP;                                             //[0xF7EDC01C] : Bit Timing and Prescaler Register
    volatile uint32 TSCC;                                            //[0xF7EDC020] : Timestamp Counter Configuration Register
    volatile uint32 TSCV;                                            //[0xF7EDC024] : Timestamp Counter Value Register
    volatile uint32 TOCC;                                            //[0xF7EDC028] : Timeout Counter Configuration Register
    volatile uint32 TOCV;                                            //[0xF7EDC02C] : Timeout Counter Value Register
    volatile uint32 RESERVED1[4];                                    //[0xF7EDC030...0xF7EDC03F] : reserved space
    volatile uint32 ECR;                                             //[0xF7EDC040] : Error Counter Register
    volatile uint32 PSR;                                             //[0xF7EDC044] : Protocol Status Register
    volatile uint32 RESERVED2[2];                                    //[0xF7EDC048...0xF7EDC04F] : reserved space
    volatile uint32 IR;                                              //[0xF7EDC050] : Interrupt Register
    volatile uint32 IE;                                              //[0xF7EDC054] : Interrupt Enable Register
    volatile uint32 ILS;                                             //[0xF7EDC058] : Interrupt Line Select Register
    volatile uint32 ILE;                                             //[0xF7EDC05C] : Interrupt Line Enable Register
    volatile uint32 RESERVED3[8];                                    //[0xF7EDC060...0xF7EDC07F] : reserved space
    volatile uint32 GFC;                                             //[0xF7EDC080] : Global Filter Configuration Register
    volatile uint32 SIDFC;                                           //[0xF7EDC084] : Standard ID Filter Configuration Register
    volatile uint32 XIDFC;                                           //[0xF7EDC088] : Extended ID Filter Configuration Register
    volatile uint32 RESERVED4[1];                                    //[0xF7EDC08C...0xF7EDC08F] : reserved space
    volatile uint32 XIDAM;                                           //[0xF7EDC090] : Extended ID and Mask Register
    volatile uint32 HPMS;                                            //[0xF7EDC094] : High Priority Message Status Register
    volatile uint32 NDAT1;                                           //[0xF7EDC098] : New Data 1 Register
    volatile uint32 NDAT2;                                           //[0xF7EDC09C] : New Data 2 Register
    volatile uint32 RXF0C;                                           //[0xF7EDC0A0] : Rx FIFO 0 Configuration Register
    volatile uint32 RXF0S;                                           //[0xF7EDC0A4] : Rx FIFO 0 Status Register
    volatile uint32 RXF0A;                                           //[0xF7EDC0A8] : Rx FIFO 0 Acknowledge Register
    volatile uint32 RXBC;                                            //[0xF7EDC0AC] : Rx Buffer Configuration Register
    volatile uint32 RXF1C;                                           //[0xF7EDC0B0] : Rx FIFO 1 Configuration Register
    volatile uint32 RXF1S;                                           //[0xF7EDC0B4] : Rx FIFO 1 Status Register
    volatile uint32 RXF1A;                                           //[0xF7EDC0B8] : Rx FIFO 1 Acknowledge Register
    volatile uint32 RXESC;                                           //[0xF7EDC0BC] : Rx Buffer / FIFO element size configuration
    volatile uint32 TXBC;                                            //[0xF7EDC0C0] : Tx Buffer Configuration Register
    volatile uint32 TXFQS;                                           //[0xF7EDC0C4] : Tx FIFO/Queue Status Register
    volatile uint32 TXESC;                                           //[0xF7EDC0C8] : Tx buffer element size configuration
    volatile uint32 TXBRP;                                           //[0xF7EDC0CC] : Tx Buffer Request Pending Register
    volatile uint32 TXBAR;                                           //[0xF7EDC0D0] : Tx Buffer Add Request Register
    volatile uint32 TXBCR;                                           //[0xF7EDC0D4] : Tx Buffer Cancellation Request Register
    volatile uint32 TXBTO;                                           //[0xF7EDC0D8] : Tx Buffer Transmission Occurred Register
    volatile uint32 TXBCF;                                           //[0xF7EDC0DC] : Tx Buffer Cancellation Finished Register
    volatile uint32 TXBTIE;                                          //[0xF7EDC0E0] : Tx Buffer Transmission Interrupt Enable Register
    volatile uint32 TXBCIE;                                          //[0xF7EDC0E4] : Tx Buffer Cancellation Finished Interrupt Enable Register
    volatile uint32 RESERVED5[2];                                    //[0xF7EDC0E8...0xF7EDC0EF] : reserved space
    volatile uint32 TXEFC;                                           //[0xF7EDC0F0] : Tx Event FIFO Configuration Register
    volatile uint32 TXEFS;                                           //[0xF7EDC0F4] : Tx Event FIFO Status Register
    volatile uint32 TXEFA;                                           //[0xF7EDC0F8] : Tx Event FIFO Acknowledge Register
    volatile uint32 RESERVED6[1];                                    //[0xF7EDC0FC...0xF7EDC0FF] : reserved space
    volatile uint32 TTTMC;                                           //[0xF7EDC100] : TT Trigger Memory Configuration Register
    volatile uint32 TTRMC;                                           //[0xF7EDC104] : TT Reference Message Configuration Register
    volatile uint32 TTOCF;                                           //[0xF7EDC108] : TT Operation Configuration Register
    volatile uint32 TTMLM;                                           //[0xF7EDC10C] : TT Matrix Limits Register
    volatile uint32 TURCF;                                           //[0xF7EDC110] : TUR Configuration Register
    volatile uint32 TTOCN;                                           //[0xF7EDC114] : TT Operation Control Register
    volatile uint32 TTGTP;                                           //[0xF7EDC118] : TT Global Time Preset Register
    volatile uint32 TTTMK;                                           //[0xF7EDC11C] : TT Time Mark Register
    volatile uint32 TTIR;                                            //[0xF7EDC120] : TT Interrupt Register
    volatile uint32 TTIE;                                            //[0xF7EDC124] : TT Interrupt Enable Register
    volatile uint32 TTILS;                                           //[0xF7EDC128] : TT Interrupt Line Select Register
    volatile uint32 TTOST;                                           //[0xF7EDC12C] : TT Operation Status Register
    volatile uint32 TURNA;                                           //[0xF7EDC130] : TUR Numerator Actual Register
    volatile uint32 TTLGT;                                           //[0xF7EDC134] : TT Local and Global Time Register
    volatile uint32 TTCTC;                                           //[0xF7EDC138] : TT Cycle Time and Count Register
    volatile uint32 TTCPT;                                           //[0xF7EDC13C] : TT Capture Time Register
    volatile uint32 TTCSM;                                           //[0xF7EDC140] : TT Cycle Sync Mark Register
} rba_Reg_TTCAN_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_TTCAN_tst TTCAN          RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REG_TTCAN_CREL_DAY (RO) */
#define RBA_REG_TTCAN_CREL_DAY_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_CREL_DAY_LEN                                         RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_CREL_MON (RO) */
#define RBA_REG_TTCAN_CREL_MON_POS                                         RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_CREL_MON_LEN                                         RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_CREL_YEAR (RO) */
#define RBA_REG_TTCAN_CREL_YEAR_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_CREL_YEAR_LEN                                        RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_CREL_SUBSTEP (RO) */
#define RBA_REG_TTCAN_CREL_SUBSTEP_POS                                     RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_CREL_SUBSTEP_LEN                                     RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_CREL_STEP (RO) */
#define RBA_REG_TTCAN_CREL_STEP_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_CREL_STEP_LEN                                        RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_CREL_REL (RO) */
#define RBA_REG_TTCAN_CREL_REL_POS                                         RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_CREL_REL_LEN                                         RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_ENDN_ETV (RO) */
#define RBA_REG_TTCAN_ENDN_ETV_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_ENDN_ETV_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_FBTP_FSJW (RW) */
#define RBA_REG_TTCAN_FBTP_FSJW_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_FBTP_FSJW_LEN                                        RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_FBTP_FTSEG2 (RW) */
#define RBA_REG_TTCAN_FBTP_FTSEG2_POS                                      RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_FBTP_FTSEG2_LEN                                      RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_FBTP_FTSEG1 (RW) */
#define RBA_REG_TTCAN_FBTP_FTSEG1_POS                                      RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_FBTP_FTSEG1_LEN                                      RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_FBTP_FBRP (RW) */
#define RBA_REG_TTCAN_FBTP_FBRP_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_FBTP_FBRP_LEN                                        RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_FBTP_TDC (RW) */
#define RBA_REG_TTCAN_FBTP_TDC_POS                                         RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_FBTP_TDC_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_FBTP_TDCO (RW) */
#define RBA_REG_TTCAN_FBTP_TDCO_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_FBTP_TDCO_LEN                                        RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_TEST_TAM (RW) */
#define RBA_REG_TTCAN_TEST_TAM_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TEST_TAM_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TEST_TAT (RW) */
#define RBA_REG_TTCAN_TEST_TAT_POS                                         RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TEST_TAT_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TEST_CAM (RO) */
#define RBA_REG_TTCAN_TEST_CAM_POS                                         RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TEST_CAM_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TEST_CAT (RO) */
#define RBA_REG_TTCAN_TEST_CAT_POS                                         RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TEST_CAT_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TEST_LBCK (RW) */
#define RBA_REG_TTCAN_TEST_LBCK_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TEST_LBCK_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TEST_TX (RW) */
#define RBA_REG_TTCAN_TEST_TX_POS                                          RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TEST_TX_LEN                                          RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TEST_RX (RO) */
#define RBA_REG_TTCAN_TEST_RX_POS                                          RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TEST_RX_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TEST_TDCV (RW) */
#define RBA_REG_TTCAN_TEST_TDCV_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TEST_TDCV_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RWD_WDC (RW) */
#define RBA_REG_TTCAN_RWD_WDC_POS                                          RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_RWD_WDC_LEN                                          RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_RWD_WDV (RO) */
#define RBA_REG_TTCAN_RWD_WDV_POS                                          RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_RWD_WDV_LEN                                          RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_CCCR_INIT (RW) */
#define RBA_REG_TTCAN_CCCR_INIT_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_CCCR_INIT_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_CCE (RW) */
#define RBA_REG_TTCAN_CCCR_CCE_POS                                         RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_CCCR_CCE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_ASM (RW) */
#define RBA_REG_TTCAN_CCCR_ASM_POS                                         RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_CCCR_ASM_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_CSA (RO) */
#define RBA_REG_TTCAN_CCCR_CSA_POS                                         RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_CCCR_CSA_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_CSR (RW) */
#define RBA_REG_TTCAN_CCCR_CSR_POS                                         RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_CCCR_CSR_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_MON (RW) */
#define RBA_REG_TTCAN_CCCR_MON_POS                                         RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_CCCR_MON_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_DAR (RW) */
#define RBA_REG_TTCAN_CCCR_DAR_POS                                         RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_CCCR_DAR_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_TEST (RW) */
#define RBA_REG_TTCAN_CCCR_TEST_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_CCCR_TEST_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_CME (RW) */
#define RBA_REG_TTCAN_CCCR_CME_POS                                         RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_CCCR_CME_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_CCCR_CMR (RW) */
#define RBA_REG_TTCAN_CCCR_CMR_POS                                         RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_CCCR_CMR_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_CCCR_FDO (RO) */
#define RBA_REG_TTCAN_CCCR_FDO_POS                                         RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_CCCR_FDO_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_FDBS (RO) */
#define RBA_REG_TTCAN_CCCR_FDBS_POS                                        RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_CCCR_FDBS_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_CCCR_TXP (RW) */
#define RBA_REG_TTCAN_CCCR_TXP_POS                                         RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_CCCR_TXP_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_BTP_SJW (RW) */
#define RBA_REG_TTCAN_BTP_SJW_POS                                          RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_BTP_SJW_LEN                                          RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_BTP_TSEG2 (RW) */
#define RBA_REG_TTCAN_BTP_TSEG2_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_BTP_TSEG2_LEN                                        RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_BTP_TSEG1 (RW) */
#define RBA_REG_TTCAN_BTP_TSEG1_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_BTP_TSEG1_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_BTP_BRP (RW) */
#define RBA_REG_TTCAN_BTP_BRP_POS                                          RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_BTP_BRP_LEN                                          RBA_REG_TTCAN_UL(10)

/* RBA_REG_TTCAN_TSCC_TSS (RW) */
#define RBA_REG_TTCAN_TSCC_TSS_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TSCC_TSS_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TSCC_TCP (RW) */
#define RBA_REG_TTCAN_TSCC_TCP_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TSCC_TCP_LEN                                         RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_TSCV_TSC (W1C) */
#define RBA_REG_TTCAN_TSCV_TSC_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TSCV_TSC_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TOCC_ETOC (RW) */
#define RBA_REG_TTCAN_TOCC_ETOC_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TOCC_ETOC_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TOCC_TOS (RW) */
#define RBA_REG_TTCAN_TOCC_TOS_POS                                         RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TOCC_TOS_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TOCC_TOP (RW) */
#define RBA_REG_TTCAN_TOCC_TOP_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TOCC_TOP_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TOCV_TOC (W1C) */
#define RBA_REG_TTCAN_TOCV_TOC_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TOCV_TOC_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_ECR_TEC (RO) */
#define RBA_REG_TTCAN_ECR_TEC_POS                                          RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_ECR_TEC_LEN                                          RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_ECR_REC (RO) */
#define RBA_REG_TTCAN_ECR_REC_POS                                          RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_ECR_REC_LEN                                          RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_ECR_RP (RO) */
#define RBA_REG_TTCAN_ECR_RP_POS                                           RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_ECR_RP_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ECR_CEL (RO) */
#define RBA_REG_TTCAN_ECR_CEL_POS                                          RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_ECR_CEL_LEN                                          RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_PSR_LEC (RO) */
#define RBA_REG_TTCAN_PSR_LEC_POS                                          RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_PSR_LEC_LEN                                          RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_PSR_ACT (RO) */
#define RBA_REG_TTCAN_PSR_ACT_POS                                          RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_PSR_ACT_LEN                                          RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_PSR_EP (RO) */
#define RBA_REG_TTCAN_PSR_EP_POS                                           RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_PSR_EP_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_PSR_EW (RO) */
#define RBA_REG_TTCAN_PSR_EW_POS                                           RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_PSR_EW_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_PSR_BO (RO) */
#define RBA_REG_TTCAN_PSR_BO_POS                                           RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_PSR_BO_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_PSR_FLEC (RO) */
#define RBA_REG_TTCAN_PSR_FLEC_POS                                         RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_PSR_FLEC_LEN                                         RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_PSR_RESI (RO) */
#define RBA_REG_TTCAN_PSR_RESI_POS                                         RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_PSR_RESI_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_PSR_RBRS (RO) */
#define RBA_REG_TTCAN_PSR_RBRS_POS                                         RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_PSR_RBRS_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_PSR_REDL (RO) */
#define RBA_REG_TTCAN_PSR_REDL_POS                                         RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_PSR_REDL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF0N (RW) */
#define RBA_REG_TTCAN_IR_RF0N_POS                                          RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_IR_RF0N_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF0W (RW) */
#define RBA_REG_TTCAN_IR_RF0W_POS                                          RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_IR_RF0W_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF0F (RW) */
#define RBA_REG_TTCAN_IR_RF0F_POS                                          RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_IR_RF0F_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF0L (RW) */
#define RBA_REG_TTCAN_IR_RF0L_POS                                          RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_IR_RF0L_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF1N (RW) */
#define RBA_REG_TTCAN_IR_RF1N_POS                                          RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_IR_RF1N_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF1W (RW) */
#define RBA_REG_TTCAN_IR_RF1W_POS                                          RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_IR_RF1W_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF1F (RW) */
#define RBA_REG_TTCAN_IR_RF1F_POS                                          RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_IR_RF1F_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_RF1L (RW) */
#define RBA_REG_TTCAN_IR_RF1L_POS                                          RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_IR_RF1L_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_HPM (RW) */
#define RBA_REG_TTCAN_IR_HPM_POS                                           RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_IR_HPM_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TC (RW) */
#define RBA_REG_TTCAN_IR_TC_POS                                            RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_IR_TC_LEN                                            RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TCF (RW) */
#define RBA_REG_TTCAN_IR_TCF_POS                                           RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_IR_TCF_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TFE (RW) */
#define RBA_REG_TTCAN_IR_TFE_POS                                           RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_IR_TFE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TEFN (RW) */
#define RBA_REG_TTCAN_IR_TEFN_POS                                          RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_IR_TEFN_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TEFW (RW) */
#define RBA_REG_TTCAN_IR_TEFW_POS                                          RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_IR_TEFW_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TEFF (RW) */
#define RBA_REG_TTCAN_IR_TEFF_POS                                          RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_IR_TEFF_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TEFL (RW) */
#define RBA_REG_TTCAN_IR_TEFL_POS                                          RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_IR_TEFL_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TSW (RW) */
#define RBA_REG_TTCAN_IR_TSW_POS                                           RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_IR_TSW_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_MRAF (RW) */
#define RBA_REG_TTCAN_IR_MRAF_POS                                          RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_IR_MRAF_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_TOO (RW) */
#define RBA_REG_TTCAN_IR_TOO_POS                                           RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_IR_TOO_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_DRX (RW) */
#define RBA_REG_TTCAN_IR_DRX_POS                                           RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_IR_DRX_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_BEC (RW) */
#define RBA_REG_TTCAN_IR_BEC_POS                                           RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_IR_BEC_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_BEU (RW) */
#define RBA_REG_TTCAN_IR_BEU_POS                                           RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_IR_BEU_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_ELO (RW) */
#define RBA_REG_TTCAN_IR_ELO_POS                                           RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_IR_ELO_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_EP (RW) */
#define RBA_REG_TTCAN_IR_EP_POS                                            RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_IR_EP_LEN                                            RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_EW (RW) */
#define RBA_REG_TTCAN_IR_EW_POS                                            RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_IR_EW_LEN                                            RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_BO (RW) */
#define RBA_REG_TTCAN_IR_BO_POS                                            RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_IR_BO_LEN                                            RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_WDI (RW) */
#define RBA_REG_TTCAN_IR_WDI_POS                                           RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_IR_WDI_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_CRCE (RW) */
#define RBA_REG_TTCAN_IR_CRCE_POS                                          RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_IR_CRCE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_BE (RW) */
#define RBA_REG_TTCAN_IR_BE_POS                                            RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_IR_BE_LEN                                            RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_ACKE (RW) */
#define RBA_REG_TTCAN_IR_ACKE_POS                                          RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_IR_ACKE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_FOE (RW) */
#define RBA_REG_TTCAN_IR_FOE_POS                                           RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_IR_FOE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_STE (RW) */
#define RBA_REG_TTCAN_IR_STE_POS                                           RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_IR_STE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF0NE (RW) */
#define RBA_REG_TTCAN_IE_RF0NE_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_IE_RF0NE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF0WE (RW) */
#define RBA_REG_TTCAN_IE_RF0WE_POS                                         RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_IE_RF0WE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF0FE (RW) */
#define RBA_REG_TTCAN_IE_RF0FE_POS                                         RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_IE_RF0FE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF0LE (RW) */
#define RBA_REG_TTCAN_IE_RF0LE_POS                                         RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_IE_RF0LE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF1NE (RW) */
#define RBA_REG_TTCAN_IE_RF1NE_POS                                         RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_IE_RF1NE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF1WE (RW) */
#define RBA_REG_TTCAN_IE_RF1WE_POS                                         RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_IE_RF1WE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF1FE (RW) */
#define RBA_REG_TTCAN_IE_RF1FE_POS                                         RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_IE_RF1FE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_RF1LE (RW) */
#define RBA_REG_TTCAN_IE_RF1LE_POS                                         RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_IE_RF1LE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_HPME (RW) */
#define RBA_REG_TTCAN_IE_HPME_POS                                          RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_IE_HPME_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TCE (RW) */
#define RBA_REG_TTCAN_IE_TCE_POS                                           RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_IE_TCE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TCFE (RW) */
#define RBA_REG_TTCAN_IE_TCFE_POS                                          RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_IE_TCFE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TFEE (RW) */
#define RBA_REG_TTCAN_IE_TFEE_POS                                          RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_IE_TFEE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TEFNE (RW) */
#define RBA_REG_TTCAN_IE_TEFNE_POS                                         RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_IE_TEFNE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TEFWE (RW) */
#define RBA_REG_TTCAN_IE_TEFWE_POS                                         RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_IE_TEFWE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TEFFE (RW) */
#define RBA_REG_TTCAN_IE_TEFFE_POS                                         RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_IE_TEFFE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TEFLE (RW) */
#define RBA_REG_TTCAN_IE_TEFLE_POS                                         RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_IE_TEFLE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TSWE (RW) */
#define RBA_REG_TTCAN_IE_TSWE_POS                                          RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_IE_TSWE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_MRAFE (RW) */
#define RBA_REG_TTCAN_IE_MRAFE_POS                                         RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_IE_MRAFE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_TOOE (RW) */
#define RBA_REG_TTCAN_IE_TOOE_POS                                          RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_IE_TOOE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_DRXE (RW) */
#define RBA_REG_TTCAN_IE_DRXE_POS                                          RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_IE_DRXE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_BECE (RW) */
#define RBA_REG_TTCAN_IE_BECE_POS                                          RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_IE_BECE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_BEUE (RW) */
#define RBA_REG_TTCAN_IE_BEUE_POS                                          RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_IE_BEUE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_ELOE (RW) */
#define RBA_REG_TTCAN_IE_ELOE_POS                                          RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_IE_ELOE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_EPE (RW) */
#define RBA_REG_TTCAN_IE_EPE_POS                                           RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_IE_EPE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_EWE (RW) */
#define RBA_REG_TTCAN_IE_EWE_POS                                           RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_IE_EWE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_BOE (RW) */
#define RBA_REG_TTCAN_IE_BOE_POS                                           RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_IE_BOE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_WDIE (RW) */
#define RBA_REG_TTCAN_IE_WDIE_POS                                          RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_IE_WDIE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_CRCEE (RW) */
#define RBA_REG_TTCAN_IE_CRCEE_POS                                         RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_IE_CRCEE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_BEE (RW) */
#define RBA_REG_TTCAN_IE_BEE_POS                                           RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_IE_BEE_LEN                                           RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_ACKEE (RW) */
#define RBA_REG_TTCAN_IE_ACKEE_POS                                         RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_IE_ACKEE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_FOEE (RW) */
#define RBA_REG_TTCAN_IE_FOEE_POS                                          RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_IE_FOEE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_STEE (RW) */
#define RBA_REG_TTCAN_IE_STEE_POS                                          RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_IE_STEE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF0NL (RW) */
#define RBA_REG_TTCAN_ILS_RF0NL_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_ILS_RF0NL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF0WL (RW) */
#define RBA_REG_TTCAN_ILS_RF0WL_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_ILS_RF0WL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF0FL (RW) */
#define RBA_REG_TTCAN_ILS_RF0FL_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_ILS_RF0FL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF0LL (RW) */
#define RBA_REG_TTCAN_ILS_RF0LL_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_ILS_RF0LL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF1NL (RW) */
#define RBA_REG_TTCAN_ILS_RF1NL_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_ILS_RF1NL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF1WL (RW) */
#define RBA_REG_TTCAN_ILS_RF1WL_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_ILS_RF1WL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF1FL (RW) */
#define RBA_REG_TTCAN_ILS_RF1FL_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_ILS_RF1FL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_RF1LL (RW) */
#define RBA_REG_TTCAN_ILS_RF1LL_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_ILS_RF1LL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_HPML (RW) */
#define RBA_REG_TTCAN_ILS_HPML_POS                                         RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_ILS_HPML_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TCL (RW) */
#define RBA_REG_TTCAN_ILS_TCL_POS                                          RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_ILS_TCL_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TCFL (RW) */
#define RBA_REG_TTCAN_ILS_TCFL_POS                                         RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_ILS_TCFL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TFEL (RW) */
#define RBA_REG_TTCAN_ILS_TFEL_POS                                         RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_ILS_TFEL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TEFNL (RW) */
#define RBA_REG_TTCAN_ILS_TEFNL_POS                                        RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_ILS_TEFNL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TEFWL (RW) */
#define RBA_REG_TTCAN_ILS_TEFWL_POS                                        RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_ILS_TEFWL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TEFFL (RW) */
#define RBA_REG_TTCAN_ILS_TEFFL_POS                                        RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_ILS_TEFFL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TEFLL (RW) */
#define RBA_REG_TTCAN_ILS_TEFLL_POS                                        RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_ILS_TEFLL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TSWL (RW) */
#define RBA_REG_TTCAN_ILS_TSWL_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_ILS_TSWL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_MRAFL (RW) */
#define RBA_REG_TTCAN_ILS_MRAFL_POS                                        RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_ILS_MRAFL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_TOOL (RW) */
#define RBA_REG_TTCAN_ILS_TOOL_POS                                         RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_ILS_TOOL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_DRXL (RW) */
#define RBA_REG_TTCAN_ILS_DRXL_POS                                         RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_ILS_DRXL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_BECL (RW) */
#define RBA_REG_TTCAN_ILS_BECL_POS                                         RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_ILS_BECL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_BEUL (RW) */
#define RBA_REG_TTCAN_ILS_BEUL_POS                                         RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_ILS_BEUL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_ELOL (RW) */
#define RBA_REG_TTCAN_ILS_ELOL_POS                                         RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_ILS_ELOL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_EPL (RW) */
#define RBA_REG_TTCAN_ILS_EPL_POS                                          RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_ILS_EPL_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_EWL (RW) */
#define RBA_REG_TTCAN_ILS_EWL_POS                                          RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_ILS_EWL_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_BOL (RW) */
#define RBA_REG_TTCAN_ILS_BOL_POS                                          RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_ILS_BOL_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_WDIL (RW) */
#define RBA_REG_TTCAN_ILS_WDIL_POS                                         RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_ILS_WDIL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_CRCEL (RW) */
#define RBA_REG_TTCAN_ILS_CRCEL_POS                                        RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_ILS_CRCEL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_BEL (RW) */
#define RBA_REG_TTCAN_ILS_BEL_POS                                          RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_ILS_BEL_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_ACKEL (RW) */
#define RBA_REG_TTCAN_ILS_ACKEL_POS                                        RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_ILS_ACKEL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_FOEL (RW) */
#define RBA_REG_TTCAN_ILS_FOEL_POS                                         RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_ILS_FOEL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILS_STEL (RW) */
#define RBA_REG_TTCAN_ILS_STEL_POS                                         RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_ILS_STEL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILE_EINT0 (RW) */
#define RBA_REG_TTCAN_ILE_EINT0_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_ILE_EINT0_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_ILE_EINT1 (RW) */
#define RBA_REG_TTCAN_ILE_EINT1_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_ILE_EINT1_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_GFC_RRFE (RW) */
#define RBA_REG_TTCAN_GFC_RRFE_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_GFC_RRFE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_GFC_RRFS (RW) */
#define RBA_REG_TTCAN_GFC_RRFS_POS                                         RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_GFC_RRFS_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_GFC_ANFE (RW) */
#define RBA_REG_TTCAN_GFC_ANFE_POS                                         RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_GFC_ANFE_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_GFC_ANFS (RW) */
#define RBA_REG_TTCAN_GFC_ANFS_POS                                         RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_GFC_ANFS_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_SIDFC_FLSSA (RW) */
#define RBA_REG_TTCAN_SIDFC_FLSSA_POS                                      RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_SIDFC_FLSSA_LEN                                      RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_SIDFC_LSS (RW) */
#define RBA_REG_TTCAN_SIDFC_LSS_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_SIDFC_LSS_LEN                                        RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_XIDFC_FLESA (RW) */
#define RBA_REG_TTCAN_XIDFC_FLESA_POS                                      RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_XIDFC_FLESA_LEN                                      RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_XIDFC_LSE (RW) */
#define RBA_REG_TTCAN_XIDFC_LSE_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_XIDFC_LSE_LEN                                        RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_XIDAM_EIDM (RW) */
#define RBA_REG_TTCAN_XIDAM_EIDM_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_XIDAM_EIDM_LEN                                       RBA_REG_TTCAN_UL(29)

/* RBA_REG_TTCAN_HPMS_BIDX (RO) */
#define RBA_REG_TTCAN_HPMS_BIDX_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_HPMS_BIDX_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_HPMS_MSI (RO) */
#define RBA_REG_TTCAN_HPMS_MSI_POS                                         RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_HPMS_MSI_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_HPMS_FIDX (RO) */
#define RBA_REG_TTCAN_HPMS_FIDX_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_HPMS_FIDX_LEN                                        RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_HPMS_FLST (RO) */
#define RBA_REG_TTCAN_HPMS_FLST_POS                                        RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_HPMS_FLST_LEN                                        RBA_REG_TTCAN_UL(1)

/* Compatibility macros */
/* RBA_REG_TTCAN_NDAT1_ND (RW) */
#define RBA_REG_TTCAN_NDAT1_ND_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_NDAT1_ND_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_NDAT2_ND (RW) */
#define RBA_REG_TTCAN_NDAT2_ND_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_NDAT2_ND_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_ILS_UMDL (RW) */
#define RBA_REG_TTCAN_ILS_UMDL_POS                                         RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_ILS_UMDL_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IE_UMDE (RW) */
#define RBA_REG_TTCAN_IE_UMDE_POS                                          RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_IE_UMDE_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_IR_UMD (RW) */
#define RBA_REG_TTCAN_IR_UMD_POS                                           RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_IR_UMD_LEN                                           RBA_REG_TTCAN_UL(1)

/* End of compatibility */

/* RBA_REG_TTCAN_NDAT1_ND0 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND0_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_NDAT1_ND0_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND1 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND1_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_NDAT1_ND1_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND2 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND2_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_NDAT1_ND2_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND3 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND3_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_NDAT1_ND3_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND4 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND4_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_NDAT1_ND4_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND5 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND5_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_NDAT1_ND5_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND6 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND6_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_NDAT1_ND6_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND7 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND7_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_NDAT1_ND7_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND8 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND8_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_NDAT1_ND8_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND9 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND9_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_NDAT1_ND9_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND10 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND10_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_NDAT1_ND10_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND11 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND11_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_NDAT1_ND11_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND12 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND12_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_NDAT1_ND12_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND13 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND13_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_NDAT1_ND13_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND14 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND14_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_NDAT1_ND14_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND15 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND15_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_NDAT1_ND15_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND16 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND16_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_NDAT1_ND16_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND17 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND17_POS                                       RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_NDAT1_ND17_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND18 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND18_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_NDAT1_ND18_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND19 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND19_POS                                       RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_NDAT1_ND19_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND20 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND20_POS                                       RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_NDAT1_ND20_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND21 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND21_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_NDAT1_ND21_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND22 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND22_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_NDAT1_ND22_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND23 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND23_POS                                       RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_NDAT1_ND23_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND24 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND24_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_NDAT1_ND24_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND25 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND25_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_NDAT1_ND25_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND26 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND26_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_NDAT1_ND26_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND27 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND27_POS                                       RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_NDAT1_ND27_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND28 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND28_POS                                       RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_NDAT1_ND28_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND29 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND29_POS                                       RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_NDAT1_ND29_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND30 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND30_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_NDAT1_ND30_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT1_ND31 (RW) */
#define RBA_REG_TTCAN_NDAT1_ND31_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_NDAT1_ND31_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND32 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND32_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_NDAT2_ND32_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND33 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND33_POS                                       RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_NDAT2_ND33_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND34 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND34_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_NDAT2_ND34_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND35 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND35_POS                                       RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_NDAT2_ND35_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND36 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND36_POS                                       RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_NDAT2_ND36_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND37 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND37_POS                                       RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_NDAT2_ND37_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND38 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND38_POS                                       RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_NDAT2_ND38_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND39 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND39_POS                                       RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_NDAT2_ND39_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND40 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND40_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_NDAT2_ND40_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND41 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND41_POS                                       RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_NDAT2_ND41_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND42 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND42_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_NDAT2_ND42_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND43 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND43_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_NDAT2_ND43_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND44 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND44_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_NDAT2_ND44_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND45 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND45_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_NDAT2_ND45_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND46 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND46_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_NDAT2_ND46_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND47 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND47_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_NDAT2_ND47_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND48 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND48_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_NDAT2_ND48_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND49 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND49_POS                                       RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_NDAT2_ND49_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND50 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND50_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_NDAT2_ND50_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND51 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND51_POS                                       RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_NDAT2_ND51_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND52 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND52_POS                                       RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_NDAT2_ND52_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND53 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND53_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_NDAT2_ND53_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND54 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND54_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_NDAT2_ND54_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND55 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND55_POS                                       RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_NDAT2_ND55_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND56 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND56_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_NDAT2_ND56_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND57 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND57_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_NDAT2_ND57_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND58 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND58_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_NDAT2_ND58_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND59 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND59_POS                                       RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_NDAT2_ND59_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND60 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND60_POS                                       RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_NDAT2_ND60_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND61 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND61_POS                                       RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_NDAT2_ND61_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND62 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND62_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_NDAT2_ND62_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_NDAT2_ND63 (RW) */
#define RBA_REG_TTCAN_NDAT2_ND63_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_NDAT2_ND63_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_RXF0C_FOSA (RW) */
#define RBA_REG_TTCAN_RXF0C_FOSA_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_RXF0C_FOSA_LEN                                       RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_RXF0C_F0S (RW) */
#define RBA_REG_TTCAN_RXF0C_F0S_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_RXF0C_F0S_LEN                                        RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_RXF0C_F0WM (RW) */
#define RBA_REG_TTCAN_RXF0C_F0WM_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_RXF0C_F0WM_LEN                                       RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_RXF0S_F0FL (RO) */
#define RBA_REG_TTCAN_RXF0S_F0FL_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_RXF0S_F0FL_LEN                                       RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_RXF0S_F0GI (RO) */
#define RBA_REG_TTCAN_RXF0S_F0GI_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_RXF0S_F0GI_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RXF0S_F0PI (RO) */
#define RBA_REG_TTCAN_RXF0S_F0PI_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_RXF0S_F0PI_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RXF0S_F0F (RO) */
#define RBA_REG_TTCAN_RXF0S_F0F_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_RXF0S_F0F_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_RXF0S_RF0L (RO) */
#define RBA_REG_TTCAN_RXF0S_RF0L_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_RXF0S_RF0L_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_RXF0A_F0AI (RW) */
#define RBA_REG_TTCAN_RXF0A_F0AI_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_RXF0A_F0AI_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RXBC_RBSA (RW) */
#define RBA_REG_TTCAN_RXBC_RBSA_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_RXBC_RBSA_LEN                                        RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_RXF1C_F1SA (RW) */
#define RBA_REG_TTCAN_RXF1C_F1SA_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_RXF1C_F1SA_LEN                                       RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_RXF1C_F1S (RW) */
#define RBA_REG_TTCAN_RXF1C_F1S_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_RXF1C_F1S_LEN                                        RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_RXF1C_F1WM (RW) */
#define RBA_REG_TTCAN_RXF1C_F1WM_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_RXF1C_F1WM_LEN                                       RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_RXF1S_F1FL (RO) */
#define RBA_REG_TTCAN_RXF1S_F1FL_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_RXF1S_F1FL_LEN                                       RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_RXF1S_F1GI (RO) */
#define RBA_REG_TTCAN_RXF1S_F1GI_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_RXF1S_F1GI_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RXF1S_F1PI (RO) */
#define RBA_REG_TTCAN_RXF1S_F1PI_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_RXF1S_F1PI_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RXF1S_F1F (RO) */
#define RBA_REG_TTCAN_RXF1S_F1F_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_RXF1S_F1F_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_RXF1S_RF1L (RO) */
#define RBA_REG_TTCAN_RXF1S_RF1L_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_RXF1S_RF1L_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_RXF1S_DMS (RO) */
#define RBA_REG_TTCAN_RXF1S_DMS_POS                                        RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_RXF1S_DMS_LEN                                        RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_RXF1A_F1A1 (RW) */
#define RBA_REG_TTCAN_RXF1A_F1A1_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_RXF1A_F1A1_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_RXESC_F0DS (RW) */
#define RBA_REG_TTCAN_RXESC_F0DS_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_RXESC_F0DS_LEN                                       RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_RXESC_F1DS (RW) */
#define RBA_REG_TTCAN_RXESC_F1DS_POS                                       RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_RXESC_F1DS_LEN                                       RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_RXESC_RBDS (RW) */
#define RBA_REG_TTCAN_RXESC_RBDS_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_RXESC_RBDS_LEN                                       RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_TXBC_TBSA (RW) */
#define RBA_REG_TTCAN_TXBC_TBSA_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBC_TBSA_LEN                                        RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_TXBC_NDTB (RW) */
#define RBA_REG_TTCAN_TXBC_NDTB_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBC_NDTB_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TXBC_TFQS (RW) */
#define RBA_REG_TTCAN_TXBC_TFQS_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBC_TFQS_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TXBC_TFQM (RW) */
#define RBA_REG_TTCAN_TXBC_TFQM_POS                                        RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBC_TFQM_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXFQS_TFFL (RO) */
#define RBA_REG_TTCAN_TXFQS_TFFL_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXFQS_TFFL_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TXFQS_TFGI (RO) */
#define RBA_REG_TTCAN_TXFQS_TFGI_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXFQS_TFGI_LEN                                       RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_TXFQS_TFQPI (RO) */
#define RBA_REG_TTCAN_TXFQS_TFQPI_POS                                      RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXFQS_TFQPI_LEN                                      RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_TXFQS_TFQF (RO) */
#define RBA_REG_TTCAN_TXFQS_TFQF_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXFQS_TFQF_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXESC_TBDS (RW) */
#define RBA_REG_TTCAN_TXESC_TBDS_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXESC_TBDS_LEN                                       RBA_REG_TTCAN_UL(3)

/* Compatibility macros */

/* RBA_REG_TTCAN_TXBRP_TRP (RO) */
#define RBA_REG_TTCAN_TXBRP_TRP_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBRP_TRP_LEN                                        RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_TXBAR_AR (RW) */
#define RBA_REG_TTCAN_TXBAR_AR_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBAR_AR_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_TXBCR_CR (RW) */
#define RBA_REG_TTCAN_TXBCR_CR_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBCR_CR_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_TXBTO_TO (RO) */
#define RBA_REG_TTCAN_TXBTO_TO_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBTO_TO_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_TXBCF_CF (RO) */
#define RBA_REG_TTCAN_TXBCF_CF_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBCF_CF_LEN                                         RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_TXBTIE_TIE (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBTIE_TIE_LEN                                       RBA_REG_TTCAN_UL(32)

/* RBA_REG_TTCAN_TXBCIE_CFIE (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE_POS                                      RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBCIE_CFIE_LEN                                      RBA_REG_TTCAN_UL(32)

/* End of compatibility */

/* RBA_REG_TTCAN_TXBRP_TRP0 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP0_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBRP_TRP0_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP1 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP1_POS                                       RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBRP_TRP1_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP2 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP2_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBRP_TRP2_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP3 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP3_POS                                       RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBRP_TRP3_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP4 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP4_POS                                       RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBRP_TRP4_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP5 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP5_POS                                       RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBRP_TRP5_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP6 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP6_POS                                       RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBRP_TRP6_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP7 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP7_POS                                       RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBRP_TRP7_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP8 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP8_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBRP_TRP8_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP9 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP9_POS                                       RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBRP_TRP9_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP10 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP10_POS                                      RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBRP_TRP10_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP11 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP11_POS                                      RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBRP_TRP11_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP12 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP12_POS                                      RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBRP_TRP12_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP13 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP13_POS                                      RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBRP_TRP13_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP14 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP14_POS                                      RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBRP_TRP14_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP15 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP15_POS                                      RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBRP_TRP15_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP16 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP16_POS                                      RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBRP_TRP16_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP17 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP17_POS                                      RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBRP_TRP17_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP18 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP18_POS                                      RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBRP_TRP18_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP19 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP19_POS                                      RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBRP_TRP19_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP20 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP20_POS                                      RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBRP_TRP20_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP21 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP21_POS                                      RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBRP_TRP21_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP22 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP22_POS                                      RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBRP_TRP22_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP23 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP23_POS                                      RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBRP_TRP23_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP24 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP24_POS                                      RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBRP_TRP24_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP25 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP25_POS                                      RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBRP_TRP25_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP26 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP26_POS                                      RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBRP_TRP26_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP27 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP27_POS                                      RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBRP_TRP27_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP28 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP28_POS                                      RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBRP_TRP28_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP29 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP29_POS                                      RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBRP_TRP29_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP30 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP30_POS                                      RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBRP_TRP30_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBRP_TRP31 (RW) */
#define RBA_REG_TTCAN_TXBRP_TRP31_POS                                      RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBRP_TRP31_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR0 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR0_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBAR_AR0_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR1 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR1_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBAR_AR1_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR2 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR2_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBAR_AR2_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR3 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR3_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBAR_AR3_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR4 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR4_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBAR_AR4_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR5 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR5_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBAR_AR5_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR6 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR6_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBAR_AR6_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR7 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR7_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBAR_AR7_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR8 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR8_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBAR_AR8_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR9 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR9_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBAR_AR9_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR10 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR10_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBAR_AR10_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR11 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR11_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBAR_AR11_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR12 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR12_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBAR_AR12_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR13 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR13_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBAR_AR13_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR14 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR14_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBAR_AR14_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR15 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR15_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBAR_AR15_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR16 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR16_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBAR_AR16_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR17 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR17_POS                                       RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBAR_AR17_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR18 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR18_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBAR_AR18_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR19 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR19_POS                                       RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBAR_AR19_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR20 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR20_POS                                       RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBAR_AR20_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR21 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR21_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBAR_AR21_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR22 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR22_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBAR_AR22_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR23 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR23_POS                                       RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBAR_AR23_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR24 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR24_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBAR_AR24_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR25 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR25_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBAR_AR25_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR26 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR26_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBAR_AR26_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR27 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR27_POS                                       RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBAR_AR27_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR28 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR28_POS                                       RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBAR_AR28_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR29 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR29_POS                                       RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBAR_AR29_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR30 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR30_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBAR_AR30_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBAR_AR31 (RW) */
#define RBA_REG_TTCAN_TXBAR_AR31_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBAR_AR31_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR0 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR0_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBCR_CR0_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR1 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR1_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBCR_CR1_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR2 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR2_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBCR_CR2_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR3 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR3_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBCR_CR3_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR4 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR4_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBCR_CR4_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR5 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR5_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBCR_CR5_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR6 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR6_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBCR_CR6_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR7 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR7_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBCR_CR7_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR8 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR8_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBCR_CR8_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR9 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR9_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBCR_CR9_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR10 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR10_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBCR_CR10_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR11 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR11_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBCR_CR11_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR12 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR12_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBCR_CR12_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR13 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR13_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBCR_CR13_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR14 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR14_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBCR_CR14_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR15 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR15_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBCR_CR15_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR16 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR16_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBCR_CR16_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR17 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR17_POS                                       RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBCR_CR17_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR18 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR18_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBCR_CR18_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR19 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR19_POS                                       RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBCR_CR19_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR20 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR20_POS                                       RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBCR_CR20_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR21 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR21_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBCR_CR21_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR22 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR22_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBCR_CR22_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR23 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR23_POS                                       RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBCR_CR23_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR24 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR24_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBCR_CR24_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR25 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR25_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBCR_CR25_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR26 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR26_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBCR_CR26_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR27 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR27_POS                                       RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBCR_CR27_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR28 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR28_POS                                       RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBCR_CR28_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR29 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR29_POS                                       RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBCR_CR29_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR30 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR30_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBCR_CR30_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCR_CR31 (RW) */
#define RBA_REG_TTCAN_TXBCR_CR31_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBCR_CR31_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO0 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO0_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBTO_TO0_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO1 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO1_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBTO_TO1_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO2 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO2_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBTO_TO2_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO3 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO3_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBTO_TO3_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO4 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO4_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBTO_TO4_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO5 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO5_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBTO_TO5_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO6 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO6_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBTO_TO6_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO7 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO7_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBTO_TO7_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO8 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO8_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBTO_TO8_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO9 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO9_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBTO_TO9_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO10 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO10_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBTO_TO10_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO11 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO11_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBTO_TO11_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO12 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO12_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBTO_TO12_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO13 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO13_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBTO_TO13_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO14 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO14_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBTO_TO14_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO15 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO15_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBTO_TO15_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO16 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO16_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBTO_TO16_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO17 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO17_POS                                       RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBTO_TO17_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO18 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO18_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBTO_TO18_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO19 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO19_POS                                       RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBTO_TO19_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO20 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO20_POS                                       RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBTO_TO20_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO21 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO21_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBTO_TO21_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO22 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO22_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBTO_TO22_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO23 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO23_POS                                       RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBTO_TO23_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO24 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO24_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBTO_TO24_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO25 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO25_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBTO_TO25_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO26 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO26_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBTO_TO26_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO27 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO27_POS                                       RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBTO_TO27_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO28 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO28_POS                                       RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBTO_TO28_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO29 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO29_POS                                       RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBTO_TO29_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO30 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO30_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBTO_TO30_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTO_TO31 (RW) */
#define RBA_REG_TTCAN_TXBTO_TO31_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBTO_TO31_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF0 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF0_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBCF_CF0_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF1 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF1_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBCF_CF1_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF2 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF2_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBCF_CF2_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF3 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF3_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBCF_CF3_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF4 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF4_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBCF_CF4_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF5 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF5_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBCF_CF5_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF6 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF6_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBCF_CF6_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF7 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF7_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBCF_CF7_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF8 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF8_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBCF_CF8_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF9 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF9_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBCF_CF9_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF10 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF10_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBCF_CF10_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF11 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF11_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBCF_CF11_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF12 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF12_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBCF_CF12_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF13 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF13_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBCF_CF13_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF14 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF14_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBCF_CF14_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF15 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF15_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBCF_CF15_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF16 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF16_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBCF_CF16_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF17 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF17_POS                                       RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBCF_CF17_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF18 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF18_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBCF_CF18_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF19 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF19_POS                                       RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBCF_CF19_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF20 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF20_POS                                       RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBCF_CF20_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF21 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF21_POS                                       RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBCF_CF21_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF22 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF22_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBCF_CF22_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF23 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF23_POS                                       RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBCF_CF23_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF24 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF24_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBCF_CF24_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF25 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF25_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBCF_CF25_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF26 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF26_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBCF_CF26_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF27 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF27_POS                                       RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBCF_CF27_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF28 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF28_POS                                       RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBCF_CF28_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF29 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF29_POS                                       RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBCF_CF29_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF30 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF30_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBCF_CF30_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCF_CF31 (RW) */
#define RBA_REG_TTCAN_TXBCF_CF31_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBCF_CF31_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE0 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE0_POS                                      RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBTIE_TIE0_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE1 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE1_POS                                      RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBTIE_TIE1_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE2 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE2_POS                                      RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBTIE_TIE2_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE3 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE3_POS                                      RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBTIE_TIE3_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE4 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE4_POS                                      RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBTIE_TIE4_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE5 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE5_POS                                      RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBTIE_TIE5_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE6 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE6_POS                                      RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBTIE_TIE6_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE7 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE7_POS                                      RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBTIE_TIE7_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE8 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE8_POS                                      RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBTIE_TIE8_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE9 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE9_POS                                      RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBTIE_TIE9_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE10 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE10_POS                                     RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBTIE_TIE10_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE11 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE11_POS                                     RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBTIE_TIE11_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE12 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE12_POS                                     RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBTIE_TIE12_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE13 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE13_POS                                     RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBTIE_TIE13_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE14 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE14_POS                                     RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBTIE_TIE14_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE15 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE15_POS                                     RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBTIE_TIE15_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE16 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE16_POS                                     RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBTIE_TIE16_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE17 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE17_POS                                     RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBTIE_TIE17_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE18 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE18_POS                                     RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBTIE_TIE18_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE19 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE19_POS                                     RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBTIE_TIE19_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE20 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE20_POS                                     RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBTIE_TIE20_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE21 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE21_POS                                     RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBTIE_TIE21_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE22 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE22_POS                                     RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBTIE_TIE22_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE23 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE23_POS                                     RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBTIE_TIE23_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE24 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE24_POS                                     RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBTIE_TIE24_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE25 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE25_POS                                     RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBTIE_TIE25_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE26 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE26_POS                                     RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBTIE_TIE26_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE27 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE27_POS                                     RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBTIE_TIE27_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE28 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE28_POS                                     RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBTIE_TIE28_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE29 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE29_POS                                     RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBTIE_TIE29_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE30 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE30_POS                                     RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBTIE_TIE30_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBTIE_TIE31 (RW) */
#define RBA_REG_TTCAN_TXBTIE_TIE31_POS                                     RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBTIE_TIE31_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE0 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE0_POS                                     RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXBCIE_CFIE0_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE1 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE1_POS                                     RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TXBCIE_CFIE1_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE2 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE2_POS                                     RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXBCIE_CFIE2_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE3 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE3_POS                                     RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TXBCIE_CFIE3_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE4 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE4_POS                                     RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TXBCIE_CFIE4_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE5 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE5_POS                                     RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TXBCIE_CFIE5_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE6 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE6_POS                                     RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TXBCIE_CFIE6_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE7 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE7_POS                                     RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TXBCIE_CFIE7_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE8 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE8_POS                                     RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXBCIE_CFIE8_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE9 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE9_POS                                     RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TXBCIE_CFIE9_LEN                                     RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE10 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE10_POS                                    RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TXBCIE_CFIE10_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE11 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE11_POS                                    RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TXBCIE_CFIE11_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE12 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE12_POS                                    RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TXBCIE_CFIE12_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE13 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE13_POS                                    RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TXBCIE_CFIE13_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE14 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE14_POS                                    RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TXBCIE_CFIE14_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE15 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE15_POS                                    RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TXBCIE_CFIE15_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE16 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE16_POS                                    RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXBCIE_CFIE16_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE17 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE17_POS                                    RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TXBCIE_CFIE17_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE18 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE18_POS                                    RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TXBCIE_CFIE18_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE19 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE19_POS                                    RBA_REG_TTCAN_UL(19)
#define RBA_REG_TTCAN_TXBCIE_CFIE19_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE20 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE20_POS                                    RBA_REG_TTCAN_UL(20)
#define RBA_REG_TTCAN_TXBCIE_CFIE20_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE21 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE21_POS                                    RBA_REG_TTCAN_UL(21)
#define RBA_REG_TTCAN_TXBCIE_CFIE21_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE22 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE22_POS                                    RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TXBCIE_CFIE22_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE23 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE23_POS                                    RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TXBCIE_CFIE23_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE24 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE24_POS                                    RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXBCIE_CFIE24_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE25 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE25_POS                                    RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXBCIE_CFIE25_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE26 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE26_POS                                    RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TXBCIE_CFIE26_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE27 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE27_POS                                    RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TXBCIE_CFIE27_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE28 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE28_POS                                    RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TXBCIE_CFIE28_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE29 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE29_POS                                    RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TXBCIE_CFIE29_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE30 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE30_POS                                    RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TXBCIE_CFIE30_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXBCIE_CFIE31 (RW) */
#define RBA_REG_TTCAN_TXBCIE_CFIE31_POS                                    RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TXBCIE_CFIE31_LEN                                    RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXEFC_EFSA (RW) */
#define RBA_REG_TTCAN_TXEFC_EFSA_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TXEFC_EFSA_LEN                                       RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_TXEFC_EFS (RW) */
#define RBA_REG_TTCAN_TXEFC_EFS_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXEFC_EFS_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TXEFC_EFWM (RW) */
#define RBA_REG_TTCAN_TXEFC_EFWM_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXEFC_EFWM_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TXEFS_EFFL (RO) */
#define RBA_REG_TTCAN_TXEFS_EFFL_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXEFS_EFFL_LEN                                       RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TXEFS_EFGI (RO) */
#define RBA_REG_TTCAN_TXEFS_EFGI_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TXEFS_EFGI_LEN                                       RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_TXEFS_EFPI (RO) */
#define RBA_REG_TTCAN_TXEFS_EFPI_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TXEFS_EFPI_LEN                                       RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_TXEFS_EFF (RO) */
#define RBA_REG_TTCAN_TXEFS_EFF_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TXEFS_EFF_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXEFS_TEFL (RO) */
#define RBA_REG_TTCAN_TXEFS_TEFL_POS                                       RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TXEFS_TEFL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TXEFA_EFAI (RW) */
#define RBA_REG_TTCAN_TXEFA_EFAI_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TXEFA_EFAI_LEN                                       RBA_REG_TTCAN_UL(5)

/* RBA_REG_TTCAN_TTTMC_TMSA (RW) */
#define RBA_REG_TTCAN_TTTMC_TMSA_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TTTMC_TMSA_LEN                                       RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_TTTMC_TME (RW) */
#define RBA_REG_TTCAN_TTTMC_TME_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTTMC_TME_LEN                                        RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_TTRMC_RID (RW) */
#define RBA_REG_TTCAN_TTRMC_RID_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTRMC_RID_LEN                                        RBA_REG_TTCAN_UL(29)

/* RBA_REG_TTCAN_TTRMC_XTD (RW) */
#define RBA_REG_TTCAN_TTRMC_XTD_POS                                        RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TTRMC_XTD_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTRMC_RMPS (RW) */
#define RBA_REG_TTCAN_TTRMC_RMPS_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TTRMC_RMPS_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCF_OM (RW) */
#define RBA_REG_TTCAN_TTOCF_OM_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTOCF_OM_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTOCF_GEN (RW) */
#define RBA_REG_TTCAN_TTOCF_GEN_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TTOCF_GEN_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCF_TM (RW) */
#define RBA_REG_TTCAN_TTOCF_TM_POS                                         RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TTOCF_TM_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCF_LDSDL (RW) */
#define RBA_REG_TTCAN_TTOCF_LDSDL_POS                                      RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TTOCF_LDSDL_LEN                                      RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_TTOCF_IRTO (RW) */
#define RBA_REG_TTCAN_TTOCF_IRTO_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTOCF_IRTO_LEN                                       RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_TTOCF_EECS (RW) */
#define RBA_REG_TTCAN_TTOCF_EECS_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TTOCF_EECS_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCF_AWL (RW) */
#define RBA_REG_TTCAN_TTOCF_AWL_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTOCF_AWL_LEN                                        RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_TTOCF_EGTF (RW) */
#define RBA_REG_TTCAN_TTOCF_EGTF_POS                                       RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TTOCF_EGTF_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCF_ECC (RW) */
#define RBA_REG_TTCAN_TTOCF_ECC_POS                                        RBA_REG_TTCAN_UL(25)
#define RBA_REG_TTCAN_TTOCF_ECC_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCF_EVTP (RW) */
#define RBA_REG_TTCAN_TTOCF_EVTP_POS                                       RBA_REG_TTCAN_UL(26)
#define RBA_REG_TTCAN_TTOCF_EVTP_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTMLM_CCM (RW) */
#define RBA_REG_TTCAN_TTMLM_CCM_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTMLM_CCM_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TTMLM_CSS (RW) */
#define RBA_REG_TTCAN_TTMLM_CSS_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TTMLM_CSS_LEN                                        RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTMLM_TXEW (RW) */
#define RBA_REG_TTCAN_TTMLM_TXEW_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTMLM_TXEW_LEN                                       RBA_REG_TTCAN_UL(4)

/* RBA_REG_TTCAN_TTMLM_ENTT (RW) */
#define RBA_REG_TTCAN_TTMLM_ENTT_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTMLM_ENTT_LEN                                       RBA_REG_TTCAN_UL(12)

/* RBA_REG_TTCAN_TURCF_NCL (RW) */
#define RBA_REG_TTCAN_TURCF_NCL_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TURCF_NCL_LEN                                        RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TURCF_DC (RW) */
#define RBA_REG_TTCAN_TURCF_DC_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TURCF_DC_LEN                                         RBA_REG_TTCAN_UL(14)

/* RBA_REG_TTCAN_TURCF_ELT (RW) */
#define RBA_REG_TTCAN_TURCF_ELT_POS                                        RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TURCF_ELT_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_SGT (RW) */
#define RBA_REG_TTCAN_TTOCN_SGT_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTOCN_SGT_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_ECS (RW) */
#define RBA_REG_TTCAN_TTOCN_ECS_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TTOCN_ECS_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_SWP (RW) */
#define RBA_REG_TTCAN_TTOCN_SWP_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TTOCN_SWP_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_SWS (RW) */
#define RBA_REG_TTCAN_TTOCN_SWS_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TTOCN_SWS_LEN                                        RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTOCN_RTIE (RW) */
#define RBA_REG_TTCAN_TTOCN_RTIE_POS                                       RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TTOCN_RTIE_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_TMC (RW) */
#define RBA_REG_TTCAN_TTOCN_TMC_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TTOCN_TMC_LEN                                        RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTOCN_TTIE (RW) */
#define RBA_REG_TTCAN_TTOCN_TTIE_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTOCN_TTIE_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_GCS (RW) */
#define RBA_REG_TTCAN_TTOCN_GCS_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TTOCN_GCS_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_FGP (RW) */
#define RBA_REG_TTCAN_TTOCN_FGP_POS                                        RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TTOCN_FGP_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_TMG (RW) */
#define RBA_REG_TTCAN_TTOCN_TMG_POS                                        RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TTOCN_TMG_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_NIG (RW) */
#define RBA_REG_TTCAN_TTOCN_NIG_POS                                        RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TTOCN_NIG_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_ESCN (RW) */
#define RBA_REG_TTCAN_TTOCN_ESCN_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TTOCN_ESCN_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOCN_LCKC (RO) */
#define RBA_REG_TTCAN_TTOCN_LCKC_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TTOCN_LCKC_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTGTP_TP (RW) */
#define RBA_REG_TTCAN_TTGTP_TP_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTGTP_TP_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTGTP_CTP (RW) */
#define RBA_REG_TTCAN_TTGTP_CTP_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTGTP_CTP_LEN                                        RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTTMK_TM (RW) */
#define RBA_REG_TTCAN_TTTMK_TM_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTTMK_TM_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTTMK_TICC (RW) */
#define RBA_REG_TTCAN_TTTMK_TICC_POS                                       RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTTMK_TICC_LEN                                       RBA_REG_TTCAN_UL(7)

/* RBA_REG_TTCAN_TTTMK_LCKM (RO) */
#define RBA_REG_TTCAN_TTTMK_LCKM_POS                                       RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TTTMK_LCKM_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_SBC (RW) */
#define RBA_REG_TTCAN_TTIR_SBC_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTIR_SBC_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_SMC (RW) */
#define RBA_REG_TTCAN_TTIR_SMC_POS                                         RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TTIR_SMC_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_CSM (RW) */
#define RBA_REG_TTCAN_TTIR_CSM_POS                                         RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TTIR_CSM_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_SOG (RW) */
#define RBA_REG_TTCAN_TTIR_SOG_POS                                         RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TTIR_SOG_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_RTMI (RW) */
#define RBA_REG_TTCAN_TTIR_RTMI_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TTIR_RTMI_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_TTMI (RW) */
#define RBA_REG_TTCAN_TTIR_TTMI_POS                                        RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TTIR_TTMI_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_SWE (RW) */
#define RBA_REG_TTCAN_TTIR_SWE_POS                                         RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TTIR_SWE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_GTW (RW) */
#define RBA_REG_TTCAN_TTIR_GTW_POS                                         RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TTIR_GTW_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_GTD (RW) */
#define RBA_REG_TTCAN_TTIR_GTD_POS                                         RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTIR_GTD_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_GTE (RW) */
#define RBA_REG_TTCAN_TTIR_GTE_POS                                         RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TTIR_GTE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_TXU (RW) */
#define RBA_REG_TTCAN_TTIR_TXU_POS                                         RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TTIR_TXU_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_TXO (RW) */
#define RBA_REG_TTCAN_TTIR_TXO_POS                                         RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TTIR_TXO_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_SE1 (RW) */
#define RBA_REG_TTCAN_TTIR_SE1_POS                                         RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TTIR_SE1_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_SE2 (RW) */
#define RBA_REG_TTCAN_TTIR_SE2_POS                                         RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TTIR_SE2_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_ELC (RW) */
#define RBA_REG_TTCAN_TTIR_ELC_POS                                         RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TTIR_ELC_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_IWT (RW) */
#define RBA_REG_TTCAN_TTIR_IWT_POS                                         RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TTIR_IWT_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_WT (RW) */
#define RBA_REG_TTCAN_TTIR_WT_POS                                          RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTIR_WT_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_AW (RW) */
#define RBA_REG_TTCAN_TTIR_AW_POS                                          RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TTIR_AW_LEN                                          RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIR_CER (RW) */
#define RBA_REG_TTCAN_TTIR_CER_POS                                         RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TTIR_CER_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_SBCE (RW) */
#define RBA_REG_TTCAN_TTIE_SBCE_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTIE_SBCE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_SMCE (RW) */
#define RBA_REG_TTCAN_TTIE_SMCE_POS                                        RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TTIE_SMCE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_CSME (RW) */
#define RBA_REG_TTCAN_TTIE_CSME_POS                                        RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TTIE_CSME_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_SOGE (RW) */
#define RBA_REG_TTCAN_TTIE_SOGE_POS                                        RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TTIE_SOGE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_RTMIE (RW) */
#define RBA_REG_TTCAN_TTIE_RTMIE_POS                                       RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TTIE_RTMIE_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_TTMIE (RW) */
#define RBA_REG_TTCAN_TTIE_TTMIE_POS                                       RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TTIE_TTMIE_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_SWEE (RW) */
#define RBA_REG_TTCAN_TTIE_SWEE_POS                                        RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TTIE_SWEE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_GTWE (RW) */
#define RBA_REG_TTCAN_TTIE_GTWE_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TTIE_GTWE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_GTDE (RW) */
#define RBA_REG_TTCAN_TTIE_GTDE_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTIE_GTDE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_GTEE (RW) */
#define RBA_REG_TTCAN_TTIE_GTEE_POS                                        RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TTIE_GTEE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_TXUE (RW) */
#define RBA_REG_TTCAN_TTIE_TXUE_POS                                        RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TTIE_TXUE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_TXOE (RW) */
#define RBA_REG_TTCAN_TTIE_TXOE_POS                                        RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TTIE_TXOE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_SE1E (RW) */
#define RBA_REG_TTCAN_TTIE_SE1E_POS                                        RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TTIE_SE1E_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_SE2E (RW) */
#define RBA_REG_TTCAN_TTIE_SE2E_POS                                        RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TTIE_SE2E_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_ELCE (RW) */
#define RBA_REG_TTCAN_TTIE_ELCE_POS                                        RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TTIE_ELCE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_IWTE (RW) */
#define RBA_REG_TTCAN_TTIE_IWTE_POS                                        RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TTIE_IWTE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_WTE (RW) */
#define RBA_REG_TTCAN_TTIE_WTE_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTIE_WTE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_AWE (RW) */
#define RBA_REG_TTCAN_TTIE_AWE_POS                                         RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TTIE_AWE_LEN                                         RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTIE_CERE (RW) */
#define RBA_REG_TTCAN_TTIE_CERE_POS                                        RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TTIE_CERE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_SBCL (RW) */
#define RBA_REG_TTCAN_TTILS_SBCL_POS                                       RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTILS_SBCL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_SMCL (RW) */
#define RBA_REG_TTCAN_TTILS_SMCL_POS                                       RBA_REG_TTCAN_UL(1)
#define RBA_REG_TTCAN_TTILS_SMCL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_CSML (RW) */
#define RBA_REG_TTCAN_TTILS_CSML_POS                                       RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TTILS_CSML_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_SOGL (RW) */
#define RBA_REG_TTCAN_TTILS_SOGL_POS                                       RBA_REG_TTCAN_UL(3)
#define RBA_REG_TTCAN_TTILS_SOGL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_RTMIL (RW) */
#define RBA_REG_TTCAN_TTILS_RTMIL_POS                                      RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TTILS_RTMIL_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_TTMIL (RW) */
#define RBA_REG_TTCAN_TTILS_TTMIL_POS                                      RBA_REG_TTCAN_UL(5)
#define RBA_REG_TTCAN_TTILS_TTMIL_LEN                                      RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_SWEL (RW) */
#define RBA_REG_TTCAN_TTILS_SWEL_POS                                       RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TTILS_SWEL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_GTWE (RW) */
#define RBA_REG_TTCAN_TTILS_GTWE_POS                                       RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TTILS_GTWE_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_GTDL (RW) */
#define RBA_REG_TTCAN_TTILS_GTDL_POS                                       RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTILS_GTDL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_GTEL (RW) */
#define RBA_REG_TTCAN_TTILS_GTEL_POS                                       RBA_REG_TTCAN_UL(9)
#define RBA_REG_TTCAN_TTILS_GTEL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_TXUL (RW) */
#define RBA_REG_TTCAN_TTILS_TXUL_POS                                       RBA_REG_TTCAN_UL(10)
#define RBA_REG_TTCAN_TTILS_TXUL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_TXOL (RW) */
#define RBA_REG_TTCAN_TTILS_TXOL_POS                                       RBA_REG_TTCAN_UL(11)
#define RBA_REG_TTCAN_TTILS_TXOL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_SE1L (RW) */
#define RBA_REG_TTCAN_TTILS_SE1L_POS                                       RBA_REG_TTCAN_UL(12)
#define RBA_REG_TTCAN_TTILS_SE1L_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_SE2L (RW) */
#define RBA_REG_TTCAN_TTILS_SE2L_POS                                       RBA_REG_TTCAN_UL(13)
#define RBA_REG_TTCAN_TTILS_SE2L_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_ELCL (RW) */
#define RBA_REG_TTCAN_TTILS_ELCL_POS                                       RBA_REG_TTCAN_UL(14)
#define RBA_REG_TTCAN_TTILS_ELCL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_IWTL (RW) */
#define RBA_REG_TTCAN_TTILS_IWTL_POS                                       RBA_REG_TTCAN_UL(15)
#define RBA_REG_TTCAN_TTILS_IWTL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_WTL (RW) */
#define RBA_REG_TTCAN_TTILS_WTL_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTILS_WTL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_AWL (RW) */
#define RBA_REG_TTCAN_TTILS_AWL_POS                                        RBA_REG_TTCAN_UL(17)
#define RBA_REG_TTCAN_TTILS_AWL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTILS_CERL (RW) */
#define RBA_REG_TTCAN_TTILS_CERL_POS                                       RBA_REG_TTCAN_UL(18)
#define RBA_REG_TTCAN_TTILS_CERL_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_EL (RO) */
#define RBA_REG_TTCAN_TTOST_EL_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTOST_EL_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTOST_MS (RO) */
#define RBA_REG_TTCAN_TTOST_MS_POS                                         RBA_REG_TTCAN_UL(2)
#define RBA_REG_TTCAN_TTOST_MS_LEN                                         RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTOST_SYS (RO) */
#define RBA_REG_TTCAN_TTOST_SYS_POS                                        RBA_REG_TTCAN_UL(4)
#define RBA_REG_TTCAN_TTOST_SYS_LEN                                        RBA_REG_TTCAN_UL(2)

/* RBA_REG_TTCAN_TTOST_QGTP (RO) */
#define RBA_REG_TTCAN_TTOST_QGTP_POS                                       RBA_REG_TTCAN_UL(6)
#define RBA_REG_TTCAN_TTOST_QGTP_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_QCS (RO) */
#define RBA_REG_TTCAN_TTOST_QCS_POS                                        RBA_REG_TTCAN_UL(7)
#define RBA_REG_TTCAN_TTOST_QCS_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_RTO (RO) */
#define RBA_REG_TTCAN_TTOST_RTO_POS                                        RBA_REG_TTCAN_UL(8)
#define RBA_REG_TTCAN_TTOST_RTO_LEN                                        RBA_REG_TTCAN_UL(8)

/* RBA_REG_TTCAN_TTOST_WGTD (RO) */
#define RBA_REG_TTCAN_TTOST_WGTD_POS                                       RBA_REG_TTCAN_UL(22)
#define RBA_REG_TTCAN_TTOST_WGTD_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_GFI (RO) */
#define RBA_REG_TTCAN_TTOST_GFI_POS                                        RBA_REG_TTCAN_UL(23)
#define RBA_REG_TTCAN_TTOST_GFI_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_TMP (RO) */
#define RBA_REG_TTCAN_TTOST_TMP_POS                                        RBA_REG_TTCAN_UL(24)
#define RBA_REG_TTCAN_TTOST_TMP_LEN                                        RBA_REG_TTCAN_UL(3)

/* RBA_REG_TTCAN_TTOST_GSI (RO) */
#define RBA_REG_TTCAN_TTOST_GSI_POS                                        RBA_REG_TTCAN_UL(27)
#define RBA_REG_TTCAN_TTOST_GSI_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_WFE (RO) */
#define RBA_REG_TTCAN_TTOST_WFE_POS                                        RBA_REG_TTCAN_UL(28)
#define RBA_REG_TTCAN_TTOST_WFE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_AWE (RO) */
#define RBA_REG_TTCAN_TTOST_AWE_POS                                        RBA_REG_TTCAN_UL(29)
#define RBA_REG_TTCAN_TTOST_AWE_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_WECS (RO) */
#define RBA_REG_TTCAN_TTOST_WECS_POS                                       RBA_REG_TTCAN_UL(30)
#define RBA_REG_TTCAN_TTOST_WECS_LEN                                       RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TTOST_SPL (RO) */
#define RBA_REG_TTCAN_TTOST_SPL_POS                                        RBA_REG_TTCAN_UL(31)
#define RBA_REG_TTCAN_TTOST_SPL_LEN                                        RBA_REG_TTCAN_UL(1)

/* RBA_REG_TTCAN_TURNA_NAV (RO) */
#define RBA_REG_TTCAN_TURNA_NAV_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TURNA_NAV_LEN                                        RBA_REG_TTCAN_UL(18)

/* RBA_REG_TTCAN_TTLGT_LT (RO) */
#define RBA_REG_TTCAN_TTLGT_LT_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTLGT_LT_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTLGT_GT (RO) */
#define RBA_REG_TTCAN_TTLGT_GT_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTLGT_GT_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTCTC_CT (RO) */
#define RBA_REG_TTCAN_TTCTC_CT_POS                                         RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTCTC_CT_LEN                                         RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTCTC_CC (RO) */
#define RBA_REG_TTCAN_TTCTC_CC_POS                                         RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTCTC_CC_LEN                                         RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TTCPT_CCV (RO) */
#define RBA_REG_TTCAN_TTCPT_CCV_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTCPT_CCV_LEN                                        RBA_REG_TTCAN_UL(6)

/* RBA_REG_TTCAN_TTCPT_SWV (RO) */
#define RBA_REG_TTCAN_TTCPT_SWV_POS                                        RBA_REG_TTCAN_UL(16)
#define RBA_REG_TTCAN_TTCPT_SWV_LEN                                        RBA_REG_TTCAN_UL(16)

/* RBA_REG_TTCAN_TTCSM_CSM (RO) */
#define RBA_REG_TTCAN_TTCSM_CSM_POS                                        RBA_REG_TTCAN_UL(0)
#define RBA_REG_TTCAN_TTCSM_CSM_LEN                                        RBA_REG_TTCAN_UL(16)

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
