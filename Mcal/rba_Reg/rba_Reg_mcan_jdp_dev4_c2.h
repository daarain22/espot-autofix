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

 #ifndef RBA_MCAN_JDP_DEV4_C2_H
 #define RBA_MCAN_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MCAN_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MCAN on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CREL;                                            //[0xFFEE4000] : Core Release Register
    volatile uint32 ENDN;                                            //[0xFFEE4004] : Endian Register
    volatile uint32 RESERVED0[1];                                    //[0xFFEE4008...0xFFEE400B] : reserved space
    volatile uint32 FBTP;                                            //[0xFFEE400C] : Fast Bit Timing and Prescaler Register
    volatile uint32 TEST;                                            //[0xFFEE4010] : Test Register
    volatile uint32 RWD;                                             //[0xFFEE4014] : RAM Watchdog Register
    volatile uint32 CCCR;                                            //[0xFFEE4018] : CC Control Register
    volatile uint32 BTP;                                             //[0xFFEE401C] : Bit Timing and Prescaler Register
    volatile uint32 TSCC;                                            //[0xFFEE4020] : Timestamp Counter Configuration Register
    volatile uint32 TSCV;                                            //[0xFFEE4024] : Timestamp Counter Value Register
    volatile uint32 TOCC;                                            //[0xFFEE4028] : Timeout Counter Configuration Register
    volatile uint32 TOCV;                                            //[0xFFEE402C] : Timeout Counter Value Register
    volatile uint32 RESERVED1[4];                                    //[0xFFEE4030...0xFFEE403F] : reserved space
    volatile uint32 ECR;                                             //[0xFFEE4040] : Error Counter Register
    volatile uint32 PSR;                                             //[0xFFEE4044] : Protocol Status Register
    volatile uint32 RESERVED2[2];                                    //[0xFFEE4048...0xFFEE404F] : reserved space
    volatile uint32 IR;                                              //[0xFFEE4050] : Interrupt Register
    volatile uint32 IE;                                              //[0xFFEE4054] : Interrupt Enable Register
    volatile uint32 ILS;                                             //[0xFFEE4058] : Interrupt Line Select Register
    volatile uint32 ILE;                                             //[0xFFEE405C] : Interrupt Line Enable Register
    volatile uint32 RESERVED3[8];                                    //[0xFFEE4060...0xFFEE407F] : reserved space
    volatile uint32 GFC;                                             //[0xFFEE4080] : Global Filter Configuration Register
    volatile uint32 SIDFC;                                           //[0xFFEE4084] : Standard ID Filter Configuration Register
    volatile uint32 XIDFC;                                           //[0xFFEE4088] : Extended ID Filter Configuration Register
    volatile uint32 RESERVED4[1];                                    //[0xFFEE408C...0xFFEE408F] : reserved space
    volatile uint32 XIDAM;                                           //[0xFFEE4090] : Extended ID and Mask Register
    volatile uint32 HPMS;                                            //[0xFFEE4094] : High Priority Message Status Register
    volatile uint32 NDAT1;                                           //[0xFFEE4098] : New Data 1 Register
    volatile uint32 NDAT2;                                           //[0xFFEE409C] : New Data 2 Register
    volatile uint32 RXF0C;                                           //[0xFFEE40A0] : Rx FIFO 0 Configuration
    volatile uint32 RXF0S;                                           //[0xFFEE40A4] : Rx FIFO 0 Status Register
    volatile uint32 RXF0A;                                           //[0xFFEE40A8] : Rx FIFO 0 Acknowledge Register
    volatile uint32 RXBC;                                            //[0xFFEE40AC] : Rx Buffer Configuration Register
    volatile uint32 RXF1C;                                           //[0xFFEE40B0] : Rx FIFO 1 Configuration Register
    volatile uint32 RXF1S;                                           //[0xFFEE40B4] : Rx FIFO 1 Status Register
    volatile uint32 RXF1A;                                           //[0xFFEE40B8] : Rx FIFO 1 Acknowledge Register
    volatile uint32 RXESC;                                           //[0xFFEE40BC] : Rx Buffer / FIFO Element Size Configuration Register
    volatile uint32 TXBC;                                            //[0xFFEE40C0] : Tx Buffer Configuration Register
    volatile uint32 TXFQS;                                           //[0xFFEE40C4] : Tx FIFO/Queue Status Register
    volatile uint32 TXESC;                                           //[0xFFEE40C8] : Tx Buffer Element Size Configuration
    volatile uint32 TXBRP;                                           //[0xFFEE40CC] : Tx Buffer Request Pending Register
    volatile uint32 TXBAR;                                           //[0xFFEE40D0] : Tx Buffer Add Request register
    volatile uint32 TXBCR;                                           //[0xFFEE40D4] : Tx Buffer Cancellation Request register
    volatile uint32 TXBTO;                                           //[0xFFEE40D8] : Tx Buffer Transmission Occurred register
    volatile uint32 TXBCF;                                           //[0xFFEE40DC] : Tx Buffer Cancellation Finished register
    volatile uint32 TXBTIE;                                          //[0xFFEE40E0] : Tx Buffer Transmission Interrupt Enable register
    volatile uint32 TXBCIE;                                          //[0xFFEE40E4] : Tx Buffer Cancellation Finished Interrupt Enable register
    volatile uint32 RESERVED5[2];                                    //[0xFFEE40E8...0xFFEE40EF] : reserved space
    volatile uint32 TXEFC;                                           //[0xFFEE40F0] : Tx Event FIFO Configuration Register
    volatile uint32 TXEFS;                                           //[0xFFEE40F4] : Tx Event FIFO Status register
    volatile uint32 TXEFA;                                           //[0xFFEE40F8] : Tx Event FIFO Acknowledge register
} rba_Reg_MCAN_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_MCAN_tst MCAN_4          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MCAN_tst MCAN_2          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MCAN_tst MCAN_3          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MCAN_tst MCAN_1          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MCAN_CREL_DAY (RO) */
#define RBA_REG_MCAN_CREL_DAY_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_CREL_DAY_LEN                                          RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_CREL_MON (RO) */
#define RBA_REG_MCAN_CREL_MON_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_CREL_MON_LEN                                          RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_CREL_YEAR (RO) */
#define RBA_REG_MCAN_CREL_YEAR_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_CREL_YEAR_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_CREL_SUBSTEP (RO) */
#define RBA_REG_MCAN_CREL_SUBSTEP_POS                                      RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_CREL_SUBSTEP_LEN                                      RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_CREL_STEP (RO) */
#define RBA_REG_MCAN_CREL_STEP_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_CREL_STEP_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_CREL_REL (RO) */
#define RBA_REG_MCAN_CREL_REL_POS                                          RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_CREL_REL_LEN                                          RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_ENDN_ETV (RO) */
#define RBA_REG_MCAN_ENDN_ETV_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_ENDN_ETV_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_FBTP_FSJW (RW) */
#define RBA_REG_MCAN_FBTP_FSJW_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_FBTP_FSJW_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_FBTP_FTSEG2 (RW) */
#define RBA_REG_MCAN_FBTP_FTSEG2_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_FBTP_FTSEG2_LEN                                       RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_FBTP_FTSEG1 (RW) */
#define RBA_REG_MCAN_FBTP_FTSEG1_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_FBTP_FTSEG1_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_FBTP_FBRP (RW) */
#define RBA_REG_MCAN_FBTP_FBRP_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_FBTP_FBRP_LEN                                         RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_FBTP_TDC (RW) */
#define RBA_REG_MCAN_FBTP_TDC_POS                                          RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_FBTP_TDC_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_FBTP_TDCO (RW) */
#define RBA_REG_MCAN_FBTP_TDCO_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_FBTP_TDCO_LEN                                         RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_TEST_LBCK (RW) */
#define RBA_REG_MCAN_TEST_LBCK_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_TEST_LBCK_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TEST_TX (RW) */
#define RBA_REG_MCAN_TEST_TX_POS                                           RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_TEST_TX_LEN                                           RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_TEST_RX (RO) */
#define RBA_REG_MCAN_TEST_RX_POS                                           RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_TEST_RX_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TEST_TDCV (RO) */
#define RBA_REG_MCAN_TEST_TDCV_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_TEST_TDCV_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RWD_WDC (RW) */
#define RBA_REG_MCAN_RWD_WDC_POS                                           RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_RWD_WDC_LEN                                           RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_RWD_WDV (RO) */
#define RBA_REG_MCAN_RWD_WDV_POS                                           RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_RWD_WDV_LEN                                           RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_CCCR_INIT (RW) */
#define RBA_REG_MCAN_CCCR_INIT_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_CCCR_INIT_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_CCE (RW) */
#define RBA_REG_MCAN_CCCR_CCE_POS                                          RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_CCCR_CCE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_ASM (RW) */
#define RBA_REG_MCAN_CCCR_ASM_POS                                          RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_CCCR_ASM_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_CSA (RO) */
#define RBA_REG_MCAN_CCCR_CSA_POS                                          RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_CCCR_CSA_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_CSR (RW) */
#define RBA_REG_MCAN_CCCR_CSR_POS                                          RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_CCCR_CSR_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_MON (RW) */
#define RBA_REG_MCAN_CCCR_MON_POS                                          RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_CCCR_MON_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_DAR (RW) */
#define RBA_REG_MCAN_CCCR_DAR_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_CCCR_DAR_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_TEST (RW) */
#define RBA_REG_MCAN_CCCR_TEST_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_CCCR_TEST_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_CME (RW) */
#define RBA_REG_MCAN_CCCR_CME_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_CCCR_CME_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_CCCR_CMR (RW) */
#define RBA_REG_MCAN_CCCR_CMR_POS                                          RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_CCCR_CMR_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_CCCR_FDO (RO) */
#define RBA_REG_MCAN_CCCR_FDO_POS                                          RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_CCCR_FDO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_FDBS (RO) */
#define RBA_REG_MCAN_CCCR_FDBS_POS                                         RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_CCCR_FDBS_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_CCCR_TXP (RW) */
#define RBA_REG_MCAN_CCCR_TXP_POS                                          RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_CCCR_TXP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_BTP_SJW (RW) */
#define RBA_REG_MCAN_BTP_SJW_POS                                           RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_BTP_SJW_LEN                                           RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_BTP_TSEG2 (RW) */
#define RBA_REG_MCAN_BTP_TSEG2_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_BTP_TSEG2_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_BTP_TSEG1 (RW) */
#define RBA_REG_MCAN_BTP_TSEG1_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_BTP_TSEG1_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_BTP_BRP (RW) */
#define RBA_REG_MCAN_BTP_BRP_POS                                           RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_BTP_BRP_LEN                                           RBA_REG_MCAN_UL(10)

/* RBA_REG_MCAN_TSCC_TSS (RW) */
#define RBA_REG_MCAN_TSCC_TSS_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TSCC_TSS_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_TSCC_TCP (RW) */
#define RBA_REG_MCAN_TSCC_TCP_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_TSCC_TCP_LEN                                          RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_TSCV_TSC (W1C) */
#define RBA_REG_MCAN_TSCV_TSC_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TSCV_TSC_LEN                                          RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_TOCC_ETOC (RW) */
#define RBA_REG_MCAN_TOCC_ETOC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TOCC_ETOC_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TOCC_TOS (RW) */
#define RBA_REG_MCAN_TOCC_TOS_POS                                          RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_TOCC_TOS_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_TOCC_TOP (RW) */
#define RBA_REG_MCAN_TOCC_TOP_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_TOCC_TOP_LEN                                          RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_TOCV_TOC (W1C) */
#define RBA_REG_MCAN_TOCV_TOC_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TOCV_TOC_LEN                                          RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_ECR_TEC (RO) */
#define RBA_REG_MCAN_ECR_TEC_POS                                           RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_ECR_TEC_LEN                                           RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_ECR_REC (RO) */
#define RBA_REG_MCAN_ECR_REC_POS                                           RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_ECR_REC_LEN                                           RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_ECR_RP (RO) */
#define RBA_REG_MCAN_ECR_RP_POS                                            RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_ECR_RP_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ECR_CEL (RO) */
#define RBA_REG_MCAN_ECR_CEL_POS                                           RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_ECR_CEL_LEN                                           RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_PSR_LEC (RO) */
#define RBA_REG_MCAN_PSR_LEC_POS                                           RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_PSR_LEC_LEN                                           RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_PSR_ACT (RO) */
#define RBA_REG_MCAN_PSR_ACT_POS                                           RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_PSR_ACT_LEN                                           RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_PSR_EP (RO) */
#define RBA_REG_MCAN_PSR_EP_POS                                            RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_PSR_EP_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_PSR_EW (RO) */
#define RBA_REG_MCAN_PSR_EW_POS                                            RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_PSR_EW_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_PSR_BO (RO) */
#define RBA_REG_MCAN_PSR_BO_POS                                            RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_PSR_BO_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_PSR_FLEC (RO) */
#define RBA_REG_MCAN_PSR_FLEC_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_PSR_FLEC_LEN                                          RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_PSR_RESI (RO) */
#define RBA_REG_MCAN_PSR_RESI_POS                                          RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_PSR_RESI_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_PSR_RBRS (RO) */
#define RBA_REG_MCAN_PSR_RBRS_POS                                          RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_PSR_RBRS_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_PSR_REDL (RO) */
#define RBA_REG_MCAN_PSR_REDL_POS                                          RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_PSR_REDL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF0N (W1C) */
#define RBA_REG_MCAN_IR_RF0N_POS                                           RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_IR_RF0N_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF0W (W1C) */
#define RBA_REG_MCAN_IR_RF0W_POS                                           RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_IR_RF0W_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF0F (W1C) */
#define RBA_REG_MCAN_IR_RF0F_POS                                           RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_IR_RF0F_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF0L (W1C) */
#define RBA_REG_MCAN_IR_RF0L_POS                                           RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_IR_RF0L_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF1N (W1C) */
#define RBA_REG_MCAN_IR_RF1N_POS                                           RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_IR_RF1N_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF1W (W1C) */
#define RBA_REG_MCAN_IR_RF1W_POS                                           RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_IR_RF1W_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF1F (W1C) */
#define RBA_REG_MCAN_IR_RF1F_POS                                           RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_IR_RF1F_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_RF1L (W1C) */
#define RBA_REG_MCAN_IR_RF1L_POS                                           RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_IR_RF1L_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_HPM (W1C) */
#define RBA_REG_MCAN_IR_HPM_POS                                            RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_IR_HPM_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TC (W1C) */
#define RBA_REG_MCAN_IR_TC_POS                                             RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_IR_TC_LEN                                             RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TCF (W1C) */
#define RBA_REG_MCAN_IR_TCF_POS                                            RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_IR_TCF_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TFE (W1C) */
#define RBA_REG_MCAN_IR_TFE_POS                                            RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_IR_TFE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TEFN (W1C) */
#define RBA_REG_MCAN_IR_TEFN_POS                                           RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_IR_TEFN_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TEFW (W1C) */
#define RBA_REG_MCAN_IR_TEFW_POS                                           RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_IR_TEFW_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TEFF (W1C) */
#define RBA_REG_MCAN_IR_TEFF_POS                                           RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_IR_TEFF_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TEFL (W1C) */
#define RBA_REG_MCAN_IR_TEFL_POS                                           RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_IR_TEFL_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TSW (W1C) */
#define RBA_REG_MCAN_IR_TSW_POS                                            RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_IR_TSW_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_MRAF (W1C) */
#define RBA_REG_MCAN_IR_MRAF_POS                                           RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_IR_MRAF_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_TOO (W1C) */
#define RBA_REG_MCAN_IR_TOO_POS                                            RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_IR_TOO_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_DRX (W1C) */
#define RBA_REG_MCAN_IR_DRX_POS                                            RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_IR_DRX_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_BEC (W1C) */
#define RBA_REG_MCAN_IR_BEC_POS                                            RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_IR_BEC_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_BEU (W1C) */
#define RBA_REG_MCAN_IR_BEU_POS                                            RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_IR_BEU_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_ELO (W1C) */
#define RBA_REG_MCAN_IR_ELO_POS                                            RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_IR_ELO_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_EP (W1C) */
#define RBA_REG_MCAN_IR_EP_POS                                             RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_IR_EP_LEN                                             RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_EW (W1C) */
#define RBA_REG_MCAN_IR_EW_POS                                             RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_IR_EW_LEN                                             RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_BO (W1C) */
#define RBA_REG_MCAN_IR_BO_POS                                             RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_IR_BO_LEN                                             RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_WDI (W1C) */
#define RBA_REG_MCAN_IR_WDI_POS                                            RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_IR_WDI_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_CRCE (W1C) */
#define RBA_REG_MCAN_IR_CRCE_POS                                           RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_IR_CRCE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_BE (W1C) */
#define RBA_REG_MCAN_IR_BE_POS                                             RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_IR_BE_LEN                                             RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_ACKE (W1C) */
#define RBA_REG_MCAN_IR_ACKE_POS                                           RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_IR_ACKE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_FOE (W1C) */
#define RBA_REG_MCAN_IR_FOE_POS                                            RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_IR_FOE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IR_STE (W1C) */
#define RBA_REG_MCAN_IR_STE_POS                                            RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_IR_STE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF0NE (RW) */
#define RBA_REG_MCAN_IE_RF0NE_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_IE_RF0NE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF0WE (RW) */
#define RBA_REG_MCAN_IE_RF0WE_POS                                          RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_IE_RF0WE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF0FE (RW) */
#define RBA_REG_MCAN_IE_RF0FE_POS                                          RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_IE_RF0FE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF0LE (RW) */
#define RBA_REG_MCAN_IE_RF0LE_POS                                          RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_IE_RF0LE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF1NE (RW) */
#define RBA_REG_MCAN_IE_RF1NE_POS                                          RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_IE_RF1NE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF1WE (RW) */
#define RBA_REG_MCAN_IE_RF1WE_POS                                          RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_IE_RF1WE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF1FE (RW) */
#define RBA_REG_MCAN_IE_RF1FE_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_IE_RF1FE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_RF1LE (RW) */
#define RBA_REG_MCAN_IE_RF1LE_POS                                          RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_IE_RF1LE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_HPME (RW) */
#define RBA_REG_MCAN_IE_HPME_POS                                           RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_IE_HPME_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TCE (RW) */
#define RBA_REG_MCAN_IE_TCE_POS                                            RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_IE_TCE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TCFE (RW) */
#define RBA_REG_MCAN_IE_TCFE_POS                                           RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_IE_TCFE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TFEE (RW) */
#define RBA_REG_MCAN_IE_TFEE_POS                                           RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_IE_TFEE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TEFNE (RW) */
#define RBA_REG_MCAN_IE_TEFNE_POS                                          RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_IE_TEFNE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TEFWE (RW) */
#define RBA_REG_MCAN_IE_TEFWE_POS                                          RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_IE_TEFWE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TEFFE (RW) */
#define RBA_REG_MCAN_IE_TEFFE_POS                                          RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_IE_TEFFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TEFLE (RW) */
#define RBA_REG_MCAN_IE_TEFLE_POS                                          RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_IE_TEFLE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TSWE (RW) */
#define RBA_REG_MCAN_IE_TSWE_POS                                           RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_IE_TSWE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_MRAFE (RW) */
#define RBA_REG_MCAN_IE_MRAFE_POS                                          RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_IE_MRAFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_TOOE (RW) */
#define RBA_REG_MCAN_IE_TOOE_POS                                           RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_IE_TOOE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_DRXE (RW) */
#define RBA_REG_MCAN_IE_DRXE_POS                                           RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_IE_DRXE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_BECE (RW) */
#define RBA_REG_MCAN_IE_BECE_POS                                           RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_IE_BECE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_BEUE (RW) */
#define RBA_REG_MCAN_IE_BEUE_POS                                           RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_IE_BEUE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_ELOE (RW) */
#define RBA_REG_MCAN_IE_ELOE_POS                                           RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_IE_ELOE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_EPE (RW) */
#define RBA_REG_MCAN_IE_EPE_POS                                            RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_IE_EPE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_EWE (RW) */
#define RBA_REG_MCAN_IE_EWE_POS                                            RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_IE_EWE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_BOE (RW) */
#define RBA_REG_MCAN_IE_BOE_POS                                            RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_IE_BOE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_WDIE (RW) */
#define RBA_REG_MCAN_IE_WDIE_POS                                           RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_IE_WDIE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_CRCEE (RW) */
#define RBA_REG_MCAN_IE_CRCEE_POS                                          RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_IE_CRCEE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_BEE (RW) */
#define RBA_REG_MCAN_IE_BEE_POS                                            RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_IE_BEE_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_ACKEE (RW) */
#define RBA_REG_MCAN_IE_ACKEE_POS                                          RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_IE_ACKEE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_FOEE (RW) */
#define RBA_REG_MCAN_IE_FOEE_POS                                           RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_IE_FOEE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_STEE (RW) */
#define RBA_REG_MCAN_IE_STEE_POS                                           RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_IE_STEE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF0NL (RW) */
#define RBA_REG_MCAN_ILS_RF0NL_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_ILS_RF0NL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF0WL (RW) */
#define RBA_REG_MCAN_ILS_RF0WL_POS                                         RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_ILS_RF0WL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF0FL (RW) */
#define RBA_REG_MCAN_ILS_RF0FL_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_ILS_RF0FL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF0LL (RW) */
#define RBA_REG_MCAN_ILS_RF0LL_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_ILS_RF0LL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF1NL (RW) */
#define RBA_REG_MCAN_ILS_RF1NL_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_ILS_RF1NL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF1WL (RW) */
#define RBA_REG_MCAN_ILS_RF1WL_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_ILS_RF1WL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF1FL (RW) */
#define RBA_REG_MCAN_ILS_RF1FL_POS                                         RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_ILS_RF1FL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_RF1LL (RW) */
#define RBA_REG_MCAN_ILS_RF1LL_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_ILS_RF1LL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_HPML (RW) */
#define RBA_REG_MCAN_ILS_HPML_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_ILS_HPML_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TCL (RW) */
#define RBA_REG_MCAN_ILS_TCL_POS                                           RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_ILS_TCL_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TCFL (RW) */
#define RBA_REG_MCAN_ILS_TCFL_POS                                          RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_ILS_TCFL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TFEL (RW) */
#define RBA_REG_MCAN_ILS_TFEL_POS                                          RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_ILS_TFEL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TEFNL (RW) */
#define RBA_REG_MCAN_ILS_TEFNL_POS                                         RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_ILS_TEFNL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TEFWL (RW) */
#define RBA_REG_MCAN_ILS_TEFWL_POS                                         RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_ILS_TEFWL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TEFFL (RW) */
#define RBA_REG_MCAN_ILS_TEFFL_POS                                         RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_ILS_TEFFL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TEFLL (RW) */
#define RBA_REG_MCAN_ILS_TEFLL_POS                                         RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_ILS_TEFLL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TSWL (RW) */
#define RBA_REG_MCAN_ILS_TSWL_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_ILS_TSWL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_MRAFL (RW) */
#define RBA_REG_MCAN_ILS_MRAFL_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_ILS_MRAFL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_TOOL (RW) */
#define RBA_REG_MCAN_ILS_TOOL_POS                                          RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_ILS_TOOL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_DRXL (RW) */
#define RBA_REG_MCAN_ILS_DRXL_POS                                          RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_ILS_DRXL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_BECL (RW) */
#define RBA_REG_MCAN_ILS_BECL_POS                                          RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_ILS_BECL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_BEUL (RW) */
#define RBA_REG_MCAN_ILS_BEUL_POS                                          RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_ILS_BEUL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_ELOL (RW) */
#define RBA_REG_MCAN_ILS_ELOL_POS                                          RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_ILS_ELOL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_EPL (RW) */
#define RBA_REG_MCAN_ILS_EPL_POS                                           RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_ILS_EPL_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_EWL (RW) */
#define RBA_REG_MCAN_ILS_EWL_POS                                           RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_ILS_EWL_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_BOL (RW) */
#define RBA_REG_MCAN_ILS_BOL_POS                                           RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_ILS_BOL_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_WDIL (RW) */
#define RBA_REG_MCAN_ILS_WDIL_POS                                          RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_ILS_WDIL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_CRCEL (RW) */
#define RBA_REG_MCAN_ILS_CRCEL_POS                                         RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_ILS_CRCEL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_BEL (RW) */
#define RBA_REG_MCAN_ILS_BEL_POS                                           RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_ILS_BEL_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_ACKEL (RW) */
#define RBA_REG_MCAN_ILS_ACKEL_POS                                         RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_ILS_ACKEL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_FOEL (RW) */
#define RBA_REG_MCAN_ILS_FOEL_POS                                          RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_ILS_FOEL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_STEL (RW) */
#define RBA_REG_MCAN_ILS_STEL_POS                                          RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_ILS_STEL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILE_EINT0 (RW) */
#define RBA_REG_MCAN_ILE_EINT0_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_ILE_EINT0_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILE_EINT1 (RW) */
#define RBA_REG_MCAN_ILE_EINT1_POS                                         RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_ILE_EINT1_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_GFC_RRFE (RW) */
#define RBA_REG_MCAN_GFC_RRFE_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_GFC_RRFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_GFC_RRFS (RW) */
#define RBA_REG_MCAN_GFC_RRFS_POS                                          RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_GFC_RRFS_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_GFC_ANFE (RW) */
#define RBA_REG_MCAN_GFC_ANFE_POS                                          RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_GFC_ANFE_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_GFC_ANFS (RW) */
#define RBA_REG_MCAN_GFC_ANFS_POS                                          RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_GFC_ANFS_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_SIDFC_FLSSA (RW) */
#define RBA_REG_MCAN_SIDFC_FLSSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_SIDFC_FLSSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_SIDFC_LSS (RW) */
#define RBA_REG_MCAN_SIDFC_LSS_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_SIDFC_LSS_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_XIDFC_FLESA (RW) */
#define RBA_REG_MCAN_XIDFC_FLESA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_XIDFC_FLESA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_XIDFC_LSE (RW) */
#define RBA_REG_MCAN_XIDFC_LSE_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_XIDFC_LSE_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_XIDAM_EIDM (RW) */
#define RBA_REG_MCAN_XIDAM_EIDM_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_XIDAM_EIDM_LEN                                        RBA_REG_MCAN_UL(29)

/* RBA_REG_MCAN_HPMS_BIDX (RO) */
#define RBA_REG_MCAN_HPMS_BIDX_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_HPMS_BIDX_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_HPMS_MSI (RO) */
#define RBA_REG_MCAN_HPMS_MSI_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_HPMS_MSI_LEN                                          RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_HPMS_FIDX (RO) */
#define RBA_REG_MCAN_HPMS_FIDX_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_HPMS_FIDX_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_HPMS_FLST (RO) */
#define RBA_REG_MCAN_HPMS_FLST_POS                                         RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_HPMS_FLST_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_NDAT1_ND (RW) */
#define RBA_REG_MCAN_NDAT1_ND_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_NDAT1_ND_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_NDAT2_ND (RW) */
#define RBA_REG_MCAN_NDAT2_ND_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_NDAT2_ND_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_RXF0C_F0SA (RW) */
#define RBA_REG_MCAN_RXF0C_F0SA_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_RXF0C_F0SA_LEN                                        RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_RXF0C_F0S (RW) */
#define RBA_REG_MCAN_RXF0C_F0S_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_RXF0C_F0S_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXF0C_F0WM (RW) */
#define RBA_REG_MCAN_RXF0C_F0WM_POS                                        RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_RXF0C_F0WM_LEN                                        RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_RXF0C_F0OM (RO) */
#define RBA_REG_MCAN_RXF0C_F0OM_POS                                        RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_RXF0C_F0OM_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_RXF0S_F0FL (RO) */
#define RBA_REG_MCAN_RXF0S_F0FL_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_RXF0S_F0FL_LEN                                        RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_RXF0S_F0GI (RO) */
#define RBA_REG_MCAN_RXF0S_F0GI_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_RXF0S_F0GI_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXF0S_F0PI (RO) */
#define RBA_REG_MCAN_RXF0S_F0PI_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_RXF0S_F0PI_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXF0S_F0F (RO) */
#define RBA_REG_MCAN_RXF0S_F0F_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_RXF0S_F0F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_RXF0S_RF0L (RO) */
#define RBA_REG_MCAN_RXF0S_RF0L_POS                                        RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_RXF0S_RF0L_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_RXF0A_F0AI (RW) */
#define RBA_REG_MCAN_RXF0A_F0AI_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_RXF0A_F0AI_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXBC_RBSA (RW) */
#define RBA_REG_MCAN_RXBC_RBSA_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_RXBC_RBSA_LEN                                         RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_RXF1C_F1SA (RW) */
#define RBA_REG_MCAN_RXF1C_F1SA_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_RXF1C_F1SA_LEN                                        RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_RXF1C_F1S (RW) */
#define RBA_REG_MCAN_RXF1C_F1S_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_RXF1C_F1S_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_RXF1C_F1WM (RW) */
#define RBA_REG_MCAN_RXF1C_F1WM_POS                                        RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_RXF1C_F1WM_LEN                                        RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_RXF1C_F1OM (RW) */
#define RBA_REG_MCAN_RXF1C_F1OM_POS                                        RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_RXF1C_F1OM_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_RXF1S_F1FL (RO) */
#define RBA_REG_MCAN_RXF1S_F1FL_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_RXF1S_F1FL_LEN                                        RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_RXF1S_F1G1 (RO) */
#define RBA_REG_MCAN_RXF1S_F1G1_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_RXF1S_F1G1_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXF1S_F1PI (RO) */
#define RBA_REG_MCAN_RXF1S_F1PI_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_RXF1S_F1PI_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXF1S_F1F (RO) */
#define RBA_REG_MCAN_RXF1S_F1F_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_RXF1S_F1F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_RXF1S_RF1L (RO) */
#define RBA_REG_MCAN_RXF1S_RF1L_POS                                        RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_RXF1S_RF1L_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_RXF1S_DMS (RW) */
#define RBA_REG_MCAN_RXF1S_DMS_POS                                         RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_RXF1S_DMS_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_RXF1A_F1AI (RW) */
#define RBA_REG_MCAN_RXF1A_F1AI_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_RXF1A_F1AI_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_RXESC_F0DS (RW) */
#define RBA_REG_MCAN_RXESC_F0DS_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_RXESC_F0DS_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_RXESC_F1DS (RW) */
#define RBA_REG_MCAN_RXESC_F1DS_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_RXESC_F1DS_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_RXESC_RBDS (RW) */
#define RBA_REG_MCAN_RXESC_RBDS_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_RXESC_RBDS_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_TXBC_TBSA (RW) */
#define RBA_REG_MCAN_TXBC_TBSA_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_TXBC_TBSA_LEN                                         RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_TXBC_NDTB (RW) */
#define RBA_REG_MCAN_TXBC_NDTB_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_TXBC_NDTB_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_TXBC_TQFS (RW) */
#define RBA_REG_MCAN_TXBC_TQFS_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_TXBC_TQFS_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_TXBC_TQFM (RW) */
#define RBA_REG_MCAN_TXBC_TQFM_POS                                         RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_TXBC_TQFM_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TXFQS_TFFL (RO) */
#define RBA_REG_MCAN_TXFQS_TFFL_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXFQS_TFFL_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_TXFQS_TFGI (RO) */
#define RBA_REG_MCAN_TXFQS_TFGI_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_TXFQS_TFGI_LEN                                        RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_TXFQS_TFQPI (RO) */
#define RBA_REG_MCAN_TXFQS_TFQPI_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_TXFQS_TFQPI_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_TXFQS_TFQF (RO) */
#define RBA_REG_MCAN_TXFQS_TFQF_POS                                        RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_TXFQS_TFQF_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TXESC_TBDS (RW) */
#define RBA_REG_MCAN_TXESC_TBDS_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXESC_TBDS_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_TXBRP_TRP (RO) */
#define RBA_REG_MCAN_TXBRP_TRP_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBRP_TRP_LEN                                         RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXBAR_AR (RW) */
#define RBA_REG_MCAN_TXBAR_AR_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBAR_AR_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXBCR_CR (RW) */
#define RBA_REG_MCAN_TXBCR_CR_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBCR_CR_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXBTO_TO (RO) */
#define RBA_REG_MCAN_TXBTO_TO_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBTO_TO_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXBCF_CF (RO) */
#define RBA_REG_MCAN_TXBCF_CF_POS                                          RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBCF_CF_LEN                                          RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXBTIE_TIE (RW) */
#define RBA_REG_MCAN_TXBTIE_TIE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBTIE_TIE_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXBCIE_CFIE (RW) */
#define RBA_REG_MCAN_TXBCIE_CFIE_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXBCIE_CFIE_LEN                                       RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_TXEFC_EFSA (RW) */
#define RBA_REG_MCAN_TXEFC_EFSA_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_TXEFC_EFSA_LEN                                        RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_TXEFC_EFS (RW) */
#define RBA_REG_MCAN_TXEFC_EFS_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_TXEFC_EFS_LEN                                         RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_TXEFC_EFWM (RW) */
#define RBA_REG_MCAN_TXEFC_EFWM_POS                                        RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_TXEFC_EFWM_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_TXEFS_EFFL (RO) */
#define RBA_REG_MCAN_TXEFS_EFFL_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXEFS_EFFL_LEN                                        RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_TXEFS_EFGI (RO) */
#define RBA_REG_MCAN_TXEFS_EFGI_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_TXEFS_EFGI_LEN                                        RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_TXEFS_EFPI (RO) */
#define RBA_REG_MCAN_TXEFS_EFPI_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_TXEFS_EFPI_LEN                                        RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_TXEFS_EFF (RO) */
#define RBA_REG_MCAN_TXEFS_EFF_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_TXEFS_EFF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TXEFS_TEFL (RO) */
#define RBA_REG_MCAN_TXEFS_TEFL_POS                                        RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_TXEFS_TEFL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_TXEFA_EFAI (RW) */
#define RBA_REG_MCAN_TXEFA_EFAI_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_TXEFA_EFAI_LEN                                        RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_CREL_DAY (RO) */
#define RBA_REG_MCAN_4_CREL_DAY_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_CREL_DAY_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_CREL_MON (RO) */
#define RBA_REG_MCAN_4_CREL_MON_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_CREL_MON_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_CREL_YEAR (RO) */
#define RBA_REG_MCAN_4_CREL_YEAR_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_CREL_YEAR_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_CREL_SUBSTEP (RO) */
#define RBA_REG_MCAN_4_CREL_SUBSTEP_POS                                    RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_4_CREL_SUBSTEP_LEN                                    RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_CREL_STEP (RO) */
#define RBA_REG_MCAN_4_CREL_STEP_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_CREL_STEP_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_CREL_REL (RO) */
#define RBA_REG_MCAN_4_CREL_REL_POS                                        RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_4_CREL_REL_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_ENDN_ETV (RO) */
#define RBA_REG_MCAN_4_ENDN_ETV_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_ENDN_ETV_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_FBTP_FSJW (RW) */
#define RBA_REG_MCAN_4_FBTP_FSJW_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_FBTP_FSJW_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_FBTP_FTSEG2 (RW) */
#define RBA_REG_MCAN_4_FBTP_FTSEG2_POS                                     RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_FBTP_FTSEG2_LEN                                     RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_FBTP_FTSEG1 (RW) */
#define RBA_REG_MCAN_4_FBTP_FTSEG1_POS                                     RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_FBTP_FTSEG1_LEN                                     RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_FBTP_FBRP (RW) */
#define RBA_REG_MCAN_4_FBTP_FBRP_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_FBTP_FBRP_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_FBTP_TDC (RW) */
#define RBA_REG_MCAN_4_FBTP_TDC_POS                                        RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_4_FBTP_TDC_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_FBTP_TDCO (RW) */
#define RBA_REG_MCAN_4_FBTP_TDCO_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_FBTP_TDCO_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_TEST_LBCK (RW) */
#define RBA_REG_MCAN_4_TEST_LBCK_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_TEST_LBCK_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TEST_TX (RW) */
#define RBA_REG_MCAN_4_TEST_TX_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_4_TEST_TX_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_TEST_RX (RO) */
#define RBA_REG_MCAN_4_TEST_RX_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_4_TEST_RX_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TEST_TDCV (RO) */
#define RBA_REG_MCAN_4_TEST_TDCV_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_TEST_TDCV_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RWD_WDC (RW) */
#define RBA_REG_MCAN_4_RWD_WDC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_RWD_WDC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_RWD_WDV (RO) */
#define RBA_REG_MCAN_4_RWD_WDV_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_RWD_WDV_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_CCCR_INIT (RW) */
#define RBA_REG_MCAN_4_CCCR_INIT_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_CCCR_INIT_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_CCE (RW) */
#define RBA_REG_MCAN_4_CCCR_CCE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_CCCR_CCE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_ASM (RW) */
#define RBA_REG_MCAN_4_CCCR_ASM_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_CCCR_ASM_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_CSA (RO) */
#define RBA_REG_MCAN_4_CCCR_CSA_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_4_CCCR_CSA_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_CSR (RW) */
#define RBA_REG_MCAN_4_CCCR_CSR_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_CCCR_CSR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_MON (RW) */
#define RBA_REG_MCAN_4_CCCR_MON_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_4_CCCR_MON_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_DAR (RW) */
#define RBA_REG_MCAN_4_CCCR_DAR_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_4_CCCR_DAR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_TEST (RW) */
#define RBA_REG_MCAN_4_CCCR_TEST_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_4_CCCR_TEST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_CME (RW) */
#define RBA_REG_MCAN_4_CCCR_CME_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_CCCR_CME_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_CCCR_CMR (RW) */
#define RBA_REG_MCAN_4_CCCR_CMR_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_4_CCCR_CMR_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_CCCR_FDO (RO) */
#define RBA_REG_MCAN_4_CCCR_FDO_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_4_CCCR_FDO_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_FDBS (RO) */
#define RBA_REG_MCAN_4_CCCR_FDBS_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_4_CCCR_FDBS_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_CCCR_TXP (RW) */
#define RBA_REG_MCAN_4_CCCR_TXP_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_4_CCCR_TXP_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_BTP_SJW (RW) */
#define RBA_REG_MCAN_4_BTP_SJW_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_BTP_SJW_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_BTP_TSEG2 (RW) */
#define RBA_REG_MCAN_4_BTP_TSEG2_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_BTP_TSEG2_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_BTP_TSEG1 (RW) */
#define RBA_REG_MCAN_4_BTP_TSEG1_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_BTP_TSEG1_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_BTP_BRP (RW) */
#define RBA_REG_MCAN_4_BTP_BRP_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_BTP_BRP_LEN                                         RBA_REG_MCAN_UL(10)

/* RBA_REG_MCAN_4_TSCC_TSS (RW) */
#define RBA_REG_MCAN_4_TSCC_TSS_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TSCC_TSS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_TSCC_TCP (RW) */
#define RBA_REG_MCAN_4_TSCC_TCP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_TSCC_TCP_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_4_TSCV_TSC (W1C) */
#define RBA_REG_MCAN_4_TSCV_TSC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TSCV_TSC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_4_TOCC_ETOC (RW) */
#define RBA_REG_MCAN_4_TOCC_ETOC_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TOCC_ETOC_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TOCC_TOS (RW) */
#define RBA_REG_MCAN_4_TOCC_TOS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_TOCC_TOS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_TOCC_TOP (RW) */
#define RBA_REG_MCAN_4_TOCC_TOP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_TOCC_TOP_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_4_TOCV_TOC (W1C) */
#define RBA_REG_MCAN_4_TOCV_TOC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TOCV_TOC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_4_ECR_TEC (RO) */
#define RBA_REG_MCAN_4_ECR_TEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_ECR_TEC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_ECR_REC (RO) */
#define RBA_REG_MCAN_4_ECR_REC_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_ECR_REC_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_ECR_RP (RO) */
#define RBA_REG_MCAN_4_ECR_RP_POS                                          RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_4_ECR_RP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ECR_CEL (RO) */
#define RBA_REG_MCAN_4_ECR_CEL_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_ECR_CEL_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_PSR_LEC (RO) */
#define RBA_REG_MCAN_4_PSR_LEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_PSR_LEC_LEN                                         RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_PSR_ACT (RO) */
#define RBA_REG_MCAN_4_PSR_ACT_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_4_PSR_ACT_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_PSR_EP (RO) */
#define RBA_REG_MCAN_4_PSR_EP_POS                                          RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_4_PSR_EP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_PSR_EW (RO) */
#define RBA_REG_MCAN_4_PSR_EW_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_4_PSR_EW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_PSR_BO (RO) */
#define RBA_REG_MCAN_4_PSR_BO_POS                                          RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_4_PSR_BO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_PSR_FLEC (RO) */
#define RBA_REG_MCAN_4_PSR_FLEC_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_PSR_FLEC_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_PSR_RESI (RO) */
#define RBA_REG_MCAN_4_PSR_RESI_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_4_PSR_RESI_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_PSR_RBRS (RO) */
#define RBA_REG_MCAN_4_PSR_RBRS_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_4_PSR_RBRS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_PSR_REDL (RO) */
#define RBA_REG_MCAN_4_PSR_REDL_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_4_PSR_REDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF0N (W1C) */
#define RBA_REG_MCAN_4_IR_RF0N_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_IR_RF0N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF0W (W1C) */
#define RBA_REG_MCAN_4_IR_RF0W_POS                                         RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_IR_RF0W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF0F (W1C) */
#define RBA_REG_MCAN_4_IR_RF0F_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_IR_RF0F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF0L (W1C) */
#define RBA_REG_MCAN_4_IR_RF0L_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_4_IR_RF0L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF1N (W1C) */
#define RBA_REG_MCAN_4_IR_RF1N_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_IR_RF1N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF1W (W1C) */
#define RBA_REG_MCAN_4_IR_RF1W_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_4_IR_RF1W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF1F (W1C) */
#define RBA_REG_MCAN_4_IR_RF1F_POS                                         RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_4_IR_RF1F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_RF1L (W1C) */
#define RBA_REG_MCAN_4_IR_RF1L_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_4_IR_RF1L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_HPM (W1C) */
#define RBA_REG_MCAN_4_IR_HPM_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_IR_HPM_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TC (W1C) */
#define RBA_REG_MCAN_4_IR_TC_POS                                           RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_4_IR_TC_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TCF (W1C) */
#define RBA_REG_MCAN_4_IR_TCF_POS                                          RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_4_IR_TCF_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TFE (W1C) */
#define RBA_REG_MCAN_4_IR_TFE_POS                                          RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_4_IR_TFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TEFN (W1C) */
#define RBA_REG_MCAN_4_IR_TEFN_POS                                         RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_4_IR_TEFN_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TEFW (W1C) */
#define RBA_REG_MCAN_4_IR_TEFW_POS                                         RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_4_IR_TEFW_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TEFF (W1C) */
#define RBA_REG_MCAN_4_IR_TEFF_POS                                         RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_4_IR_TEFF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TEFL (W1C) */
#define RBA_REG_MCAN_4_IR_TEFL_POS                                         RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_4_IR_TEFL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TSW (W1C) */
#define RBA_REG_MCAN_4_IR_TSW_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_IR_TSW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_MRAF (W1C) */
#define RBA_REG_MCAN_4_IR_MRAF_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_4_IR_MRAF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_TOO (W1C) */
#define RBA_REG_MCAN_4_IR_TOO_POS                                          RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_4_IR_TOO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_DRX (W1C) */
#define RBA_REG_MCAN_4_IR_DRX_POS                                          RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_4_IR_DRX_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_BEC (W1C) */
#define RBA_REG_MCAN_4_IR_BEC_POS                                          RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_4_IR_BEC_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_BEU (W1C) */
#define RBA_REG_MCAN_4_IR_BEU_POS                                          RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_4_IR_BEU_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_ELO (W1C) */
#define RBA_REG_MCAN_4_IR_ELO_POS                                          RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_4_IR_ELO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_EP (W1C) */
#define RBA_REG_MCAN_4_IR_EP_POS                                           RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_4_IR_EP_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_EW (W1C) */
#define RBA_REG_MCAN_4_IR_EW_POS                                           RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_IR_EW_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_BO (W1C) */
#define RBA_REG_MCAN_4_IR_BO_POS                                           RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_4_IR_BO_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_WDI (W1C) */
#define RBA_REG_MCAN_4_IR_WDI_POS                                          RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_4_IR_WDI_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_CRCE (W1C) */
#define RBA_REG_MCAN_4_IR_CRCE_POS                                         RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_4_IR_CRCE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_BE (W1C) */
#define RBA_REG_MCAN_4_IR_BE_POS                                           RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_4_IR_BE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_ACKE (W1C) */
#define RBA_REG_MCAN_4_IR_ACKE_POS                                         RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_4_IR_ACKE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_FOE (W1C) */
#define RBA_REG_MCAN_4_IR_FOE_POS                                          RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_4_IR_FOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_STE (W1C) */
#define RBA_REG_MCAN_4_IR_STE_POS                                          RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_4_IR_STE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF0NE (RW) */
#define RBA_REG_MCAN_4_IE_RF0NE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_IE_RF0NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF0WE (RW) */
#define RBA_REG_MCAN_4_IE_RF0WE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_IE_RF0WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF0FE (RW) */
#define RBA_REG_MCAN_4_IE_RF0FE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_IE_RF0FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF0LE (RW) */
#define RBA_REG_MCAN_4_IE_RF0LE_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_4_IE_RF0LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF1NE (RW) */
#define RBA_REG_MCAN_4_IE_RF1NE_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_IE_RF1NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF1WE (RW) */
#define RBA_REG_MCAN_4_IE_RF1WE_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_4_IE_RF1WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF1FE (RW) */
#define RBA_REG_MCAN_4_IE_RF1FE_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_4_IE_RF1FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_RF1LE (RW) */
#define RBA_REG_MCAN_4_IE_RF1LE_POS                                        RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_4_IE_RF1LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_HPME (RW) */
#define RBA_REG_MCAN_4_IE_HPME_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_IE_HPME_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TCE (RW) */
#define RBA_REG_MCAN_4_IE_TCE_POS                                          RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_4_IE_TCE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TCFE (RW) */
#define RBA_REG_MCAN_4_IE_TCFE_POS                                         RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_4_IE_TCFE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TFEE (RW) */
#define RBA_REG_MCAN_4_IE_TFEE_POS                                         RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_4_IE_TFEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TEFNE (RW) */
#define RBA_REG_MCAN_4_IE_TEFNE_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_4_IE_TEFNE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TEFWE (RW) */
#define RBA_REG_MCAN_4_IE_TEFWE_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_4_IE_TEFWE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TEFFE (RW) */
#define RBA_REG_MCAN_4_IE_TEFFE_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_4_IE_TEFFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TEFLE (RW) */
#define RBA_REG_MCAN_4_IE_TEFLE_POS                                        RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_4_IE_TEFLE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TSWE (RW) */
#define RBA_REG_MCAN_4_IE_TSWE_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_IE_TSWE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_MRAFE (RW) */
#define RBA_REG_MCAN_4_IE_MRAFE_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_4_IE_MRAFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_TOOE (RW) */
#define RBA_REG_MCAN_4_IE_TOOE_POS                                         RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_4_IE_TOOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_DRXE (RW) */
#define RBA_REG_MCAN_4_IE_DRXE_POS                                         RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_4_IE_DRXE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_BECE (RW) */
#define RBA_REG_MCAN_4_IE_BECE_POS                                         RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_4_IE_BECE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_BEUE (RW) */
#define RBA_REG_MCAN_4_IE_BEUE_POS                                         RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_4_IE_BEUE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_ELOE (RW) */
#define RBA_REG_MCAN_4_IE_ELOE_POS                                         RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_4_IE_ELOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_EPE (RW) */
#define RBA_REG_MCAN_4_IE_EPE_POS                                          RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_4_IE_EPE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_EWE (RW) */
#define RBA_REG_MCAN_4_IE_EWE_POS                                          RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_IE_EWE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_BOE (RW) */
#define RBA_REG_MCAN_4_IE_BOE_POS                                          RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_4_IE_BOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_WDIE (RW) */
#define RBA_REG_MCAN_4_IE_WDIE_POS                                         RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_4_IE_WDIE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_CRCEE (RW) */
#define RBA_REG_MCAN_4_IE_CRCEE_POS                                        RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_4_IE_CRCEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_BEE (RW) */
#define RBA_REG_MCAN_4_IE_BEE_POS                                          RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_4_IE_BEE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_ACKEE (RW) */
#define RBA_REG_MCAN_4_IE_ACKEE_POS                                        RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_4_IE_ACKEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_FOEE (RW) */
#define RBA_REG_MCAN_4_IE_FOEE_POS                                         RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_4_IE_FOEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_STEE (RW) */
#define RBA_REG_MCAN_4_IE_STEE_POS                                         RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_4_IE_STEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF0NL (RW) */
#define RBA_REG_MCAN_4_ILS_RF0NL_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_ILS_RF0NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF0WL (RW) */
#define RBA_REG_MCAN_4_ILS_RF0WL_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_ILS_RF0WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF0FL (RW) */
#define RBA_REG_MCAN_4_ILS_RF0FL_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_ILS_RF0FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF0LL (RW) */
#define RBA_REG_MCAN_4_ILS_RF0LL_POS                                       RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_4_ILS_RF0LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF1NL (RW) */
#define RBA_REG_MCAN_4_ILS_RF1NL_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_ILS_RF1NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF1WL (RW) */
#define RBA_REG_MCAN_4_ILS_RF1WL_POS                                       RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_4_ILS_RF1WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF1FL (RW) */
#define RBA_REG_MCAN_4_ILS_RF1FL_POS                                       RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_4_ILS_RF1FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_RF1LL (RW) */
#define RBA_REG_MCAN_4_ILS_RF1LL_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_4_ILS_RF1LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_HPML (RW) */
#define RBA_REG_MCAN_4_ILS_HPML_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_ILS_HPML_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TCL (RW) */
#define RBA_REG_MCAN_4_ILS_TCL_POS                                         RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_4_ILS_TCL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TCFL (RW) */
#define RBA_REG_MCAN_4_ILS_TCFL_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_4_ILS_TCFL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TFEL (RW) */
#define RBA_REG_MCAN_4_ILS_TFEL_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_4_ILS_TFEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TEFNL (RW) */
#define RBA_REG_MCAN_4_ILS_TEFNL_POS                                       RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_4_ILS_TEFNL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TEFWL (RW) */
#define RBA_REG_MCAN_4_ILS_TEFWL_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_4_ILS_TEFWL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TEFFL (RW) */
#define RBA_REG_MCAN_4_ILS_TEFFL_POS                                       RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_4_ILS_TEFFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TEFLL (RW) */
#define RBA_REG_MCAN_4_ILS_TEFLL_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_4_ILS_TEFLL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TSWL (RW) */
#define RBA_REG_MCAN_4_ILS_TSWL_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_ILS_TSWL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_MRAFL (RW) */
#define RBA_REG_MCAN_4_ILS_MRAFL_POS                                       RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_4_ILS_MRAFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_TOOL (RW) */
#define RBA_REG_MCAN_4_ILS_TOOL_POS                                        RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_4_ILS_TOOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_DRXL (RW) */
#define RBA_REG_MCAN_4_ILS_DRXL_POS                                        RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_4_ILS_DRXL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_BECL (RW) */
#define RBA_REG_MCAN_4_ILS_BECL_POS                                        RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_4_ILS_BECL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_BEUL (RW) */
#define RBA_REG_MCAN_4_ILS_BEUL_POS                                        RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_4_ILS_BEUL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_ELOL (RW) */
#define RBA_REG_MCAN_4_ILS_ELOL_POS                                        RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_4_ILS_ELOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_EPL (RW) */
#define RBA_REG_MCAN_4_ILS_EPL_POS                                         RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_4_ILS_EPL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_EWL (RW) */
#define RBA_REG_MCAN_4_ILS_EWL_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_ILS_EWL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_BOL (RW) */
#define RBA_REG_MCAN_4_ILS_BOL_POS                                         RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_4_ILS_BOL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_WDIL (RW) */
#define RBA_REG_MCAN_4_ILS_WDIL_POS                                        RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_4_ILS_WDIL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_CRCEL (RW) */
#define RBA_REG_MCAN_4_ILS_CRCEL_POS                                       RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_4_ILS_CRCEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_BEL (RW) */
#define RBA_REG_MCAN_4_ILS_BEL_POS                                         RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_4_ILS_BEL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_ACKEL (RW) */
#define RBA_REG_MCAN_4_ILS_ACKEL_POS                                       RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_4_ILS_ACKEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_FOEL (RW) */
#define RBA_REG_MCAN_4_ILS_FOEL_POS                                        RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_4_ILS_FOEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_STEL (RW) */
#define RBA_REG_MCAN_4_ILS_STEL_POS                                        RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_4_ILS_STEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILE_EINT0 (RW) */
#define RBA_REG_MCAN_4_ILE_EINT0_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_ILE_EINT0_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILE_EINT1 (RW) */
#define RBA_REG_MCAN_4_ILE_EINT1_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_ILE_EINT1_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_GFC_RRFE (RW) */
#define RBA_REG_MCAN_4_GFC_RRFE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_GFC_RRFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_GFC_RRFS (RW) */
#define RBA_REG_MCAN_4_GFC_RRFS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_4_GFC_RRFS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_GFC_ANFE (RW) */
#define RBA_REG_MCAN_4_GFC_ANFE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_GFC_ANFE_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_GFC_ANFS (RW) */
#define RBA_REG_MCAN_4_GFC_ANFS_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_GFC_ANFS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_SIDFC_FLSSA (RW) */
#define RBA_REG_MCAN_4_SIDFC_FLSSA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_SIDFC_FLSSA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_SIDFC_LSS (RW) */
#define RBA_REG_MCAN_4_SIDFC_LSS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_SIDFC_LSS_LEN                                       RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_4_XIDFC_FLESA (RW) */
#define RBA_REG_MCAN_4_XIDFC_FLESA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_XIDFC_FLESA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_XIDFC_LSE (RW) */
#define RBA_REG_MCAN_4_XIDFC_LSE_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_XIDFC_LSE_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_XIDAM_EIDM (RW) */
#define RBA_REG_MCAN_4_XIDAM_EIDM_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_XIDAM_EIDM_LEN                                      RBA_REG_MCAN_UL(29)

/* RBA_REG_MCAN_4_HPMS_BIDX (RO) */
#define RBA_REG_MCAN_4_HPMS_BIDX_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_HPMS_BIDX_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_HPMS_MSI (RO) */
#define RBA_REG_MCAN_4_HPMS_MSI_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_4_HPMS_MSI_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_HPMS_FIDX (RO) */
#define RBA_REG_MCAN_4_HPMS_FIDX_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_HPMS_FIDX_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_HPMS_FLST (RO) */
#define RBA_REG_MCAN_4_HPMS_FLST_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_4_HPMS_FLST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_NDAT1_ND (RW) */
#define RBA_REG_MCAN_4_NDAT1_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_NDAT1_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_NDAT2_ND (RW) */
#define RBA_REG_MCAN_4_NDAT2_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_NDAT2_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_RXF0C_F0SA (RW) */
#define RBA_REG_MCAN_4_RXF0C_F0SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_RXF0C_F0SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_RXF0C_F0S (RW) */
#define RBA_REG_MCAN_4_RXF0C_F0S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_RXF0C_F0S_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXF0C_F0WM (RW) */
#define RBA_REG_MCAN_4_RXF0C_F0WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_RXF0C_F0WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_RXF0C_F0OM (RO) */
#define RBA_REG_MCAN_4_RXF0C_F0OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_4_RXF0C_F0OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_RXF0S_F0FL (RO) */
#define RBA_REG_MCAN_4_RXF0S_F0FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_RXF0S_F0FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_RXF0S_F0GI (RO) */
#define RBA_REG_MCAN_4_RXF0S_F0GI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_RXF0S_F0GI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXF0S_F0PI (RO) */
#define RBA_REG_MCAN_4_RXF0S_F0PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_RXF0S_F0PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXF0S_F0F (RO) */
#define RBA_REG_MCAN_4_RXF0S_F0F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_RXF0S_F0F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_RXF0S_RF0L (RO) */
#define RBA_REG_MCAN_4_RXF0S_RF0L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_4_RXF0S_RF0L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_RXF0A_F0AI (RW) */
#define RBA_REG_MCAN_4_RXF0A_F0AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_RXF0A_F0AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXBC_RBSA (RW) */
#define RBA_REG_MCAN_4_RXBC_RBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_RXBC_RBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_RXF1C_F1SA (RW) */
#define RBA_REG_MCAN_4_RXF1C_F1SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_RXF1C_F1SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_RXF1C_F1S (RW) */
#define RBA_REG_MCAN_4_RXF1C_F1S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_RXF1C_F1S_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_RXF1C_F1WM (RW) */
#define RBA_REG_MCAN_4_RXF1C_F1WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_RXF1C_F1WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_RXF1C_F1OM (RW) */
#define RBA_REG_MCAN_4_RXF1C_F1OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_4_RXF1C_F1OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_RXF1S_F1FL (RO) */
#define RBA_REG_MCAN_4_RXF1S_F1FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_RXF1S_F1FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_4_RXF1S_F1G1 (RO) */
#define RBA_REG_MCAN_4_RXF1S_F1G1_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_RXF1S_F1G1_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXF1S_F1PI (RO) */
#define RBA_REG_MCAN_4_RXF1S_F1PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_RXF1S_F1PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXF1S_F1F (RO) */
#define RBA_REG_MCAN_4_RXF1S_F1F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_RXF1S_F1F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_RXF1S_RF1L (RO) */
#define RBA_REG_MCAN_4_RXF1S_RF1L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_4_RXF1S_RF1L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_RXF1S_DMS (RW) */
#define RBA_REG_MCAN_4_RXF1S_DMS_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_4_RXF1S_DMS_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_4_RXF1A_F1AI (RW) */
#define RBA_REG_MCAN_4_RXF1A_F1AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_RXF1A_F1AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_RXESC_F0DS (RW) */
#define RBA_REG_MCAN_4_RXESC_F0DS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_RXESC_F0DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_RXESC_F1DS (RW) */
#define RBA_REG_MCAN_4_RXESC_F1DS_POS                                      RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_4_RXESC_F1DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_RXESC_RBDS (RW) */
#define RBA_REG_MCAN_4_RXESC_RBDS_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_RXESC_RBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_TXBC_TBSA (RW) */
#define RBA_REG_MCAN_4_TXBC_TBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_TXBC_TBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_TXBC_NDTB (RW) */
#define RBA_REG_MCAN_4_TXBC_NDTB_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_TXBC_NDTB_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_TXBC_TQFS (RW) */
#define RBA_REG_MCAN_4_TXBC_TQFS_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_TXBC_TQFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_TXBC_TQFM (RW) */
#define RBA_REG_MCAN_4_TXBC_TQFM_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_4_TXBC_TQFM_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TXFQS_TFFL (RO) */
#define RBA_REG_MCAN_4_TXFQS_TFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXFQS_TFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_TXFQS_TFGI (RO) */
#define RBA_REG_MCAN_4_TXFQS_TFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_TXFQS_TFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_TXFQS_TFQPI (RO) */
#define RBA_REG_MCAN_4_TXFQS_TFQPI_POS                                     RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_TXFQS_TFQPI_LEN                                     RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_TXFQS_TFQF (RO) */
#define RBA_REG_MCAN_4_TXFQS_TFQF_POS                                      RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_4_TXFQS_TFQF_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TXESC_TBDS (RW) */
#define RBA_REG_MCAN_4_TXESC_TBDS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXESC_TBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_4_TXBRP_TRP (RO) */
#define RBA_REG_MCAN_4_TXBRP_TRP_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBRP_TRP_LEN                                       RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXBAR_AR (RW) */
#define RBA_REG_MCAN_4_TXBAR_AR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBAR_AR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXBCR_CR (RW) */
#define RBA_REG_MCAN_4_TXBCR_CR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBCR_CR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXBTO_TO (RO) */
#define RBA_REG_MCAN_4_TXBTO_TO_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBTO_TO_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXBCF_CF (RO) */
#define RBA_REG_MCAN_4_TXBCF_CF_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBCF_CF_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXBTIE_TIE (RW) */
#define RBA_REG_MCAN_4_TXBTIE_TIE_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBTIE_TIE_LEN                                      RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXBCIE_CFIE (RW) */
#define RBA_REG_MCAN_4_TXBCIE_CFIE_POS                                     RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXBCIE_CFIE_LEN                                     RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_4_TXEFC_EFSA (RW) */
#define RBA_REG_MCAN_4_TXEFC_EFSA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_4_TXEFC_EFSA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_4_TXEFC_EFS (RW) */
#define RBA_REG_MCAN_4_TXEFC_EFS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_TXEFC_EFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_TXEFC_EFWM (RW) */
#define RBA_REG_MCAN_4_TXEFC_EFWM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_TXEFC_EFWM_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_TXEFS_EFFL (RO) */
#define RBA_REG_MCAN_4_TXEFS_EFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXEFS_EFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_4_TXEFS_EFGI (RO) */
#define RBA_REG_MCAN_4_TXEFS_EFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_4_TXEFS_EFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_TXEFS_EFPI (RO) */
#define RBA_REG_MCAN_4_TXEFS_EFPI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_4_TXEFS_EFPI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_4_TXEFS_EFF (RO) */
#define RBA_REG_MCAN_4_TXEFS_EFF_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_4_TXEFS_EFF_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TXEFS_TEFL (RO) */
#define RBA_REG_MCAN_4_TXEFS_TEFL_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_4_TXEFS_TEFL_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_TXEFA_EFAI (RW) */
#define RBA_REG_MCAN_4_TXEFA_EFAI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_4_TXEFA_EFAI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_CREL_DAY (RO) */
#define RBA_REG_MCAN_2_CREL_DAY_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_CREL_DAY_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_CREL_MON (RO) */
#define RBA_REG_MCAN_2_CREL_MON_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_CREL_MON_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_CREL_YEAR (RO) */
#define RBA_REG_MCAN_2_CREL_YEAR_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_CREL_YEAR_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_CREL_SUBSTEP (RO) */
#define RBA_REG_MCAN_2_CREL_SUBSTEP_POS                                    RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_2_CREL_SUBSTEP_LEN                                    RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_CREL_STEP (RO) */
#define RBA_REG_MCAN_2_CREL_STEP_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_CREL_STEP_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_CREL_REL (RO) */
#define RBA_REG_MCAN_2_CREL_REL_POS                                        RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_2_CREL_REL_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_ENDN_ETV (RO) */
#define RBA_REG_MCAN_2_ENDN_ETV_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_ENDN_ETV_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_FBTP_FSJW (RW) */
#define RBA_REG_MCAN_2_FBTP_FSJW_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_FBTP_FSJW_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_FBTP_FTSEG2 (RW) */
#define RBA_REG_MCAN_2_FBTP_FTSEG2_POS                                     RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_FBTP_FTSEG2_LEN                                     RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_FBTP_FTSEG1 (RW) */
#define RBA_REG_MCAN_2_FBTP_FTSEG1_POS                                     RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_FBTP_FTSEG1_LEN                                     RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_FBTP_FBRP (RW) */
#define RBA_REG_MCAN_2_FBTP_FBRP_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_FBTP_FBRP_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_FBTP_TDC (RW) */
#define RBA_REG_MCAN_2_FBTP_TDC_POS                                        RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_2_FBTP_TDC_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_FBTP_TDCO (RW) */
#define RBA_REG_MCAN_2_FBTP_TDCO_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_FBTP_TDCO_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_TEST_LBCK (RW) */
#define RBA_REG_MCAN_2_TEST_LBCK_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_TEST_LBCK_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TEST_TX (RW) */
#define RBA_REG_MCAN_2_TEST_TX_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_2_TEST_TX_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_TEST_RX (RO) */
#define RBA_REG_MCAN_2_TEST_RX_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_2_TEST_RX_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TEST_TDCV (RO) */
#define RBA_REG_MCAN_2_TEST_TDCV_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_TEST_TDCV_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RWD_WDC (RW) */
#define RBA_REG_MCAN_2_RWD_WDC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_RWD_WDC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_RWD_WDV (RO) */
#define RBA_REG_MCAN_2_RWD_WDV_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_RWD_WDV_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_CCCR_INIT (RW) */
#define RBA_REG_MCAN_2_CCCR_INIT_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_CCCR_INIT_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_CCE (RW) */
#define RBA_REG_MCAN_2_CCCR_CCE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_CCCR_CCE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_ASM (RW) */
#define RBA_REG_MCAN_2_CCCR_ASM_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_CCCR_ASM_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_CSA (RO) */
#define RBA_REG_MCAN_2_CCCR_CSA_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_2_CCCR_CSA_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_CSR (RW) */
#define RBA_REG_MCAN_2_CCCR_CSR_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_CCCR_CSR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_MON (RW) */
#define RBA_REG_MCAN_2_CCCR_MON_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_2_CCCR_MON_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_DAR (RW) */
#define RBA_REG_MCAN_2_CCCR_DAR_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_2_CCCR_DAR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_TEST (RW) */
#define RBA_REG_MCAN_2_CCCR_TEST_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_2_CCCR_TEST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_CME (RW) */
#define RBA_REG_MCAN_2_CCCR_CME_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_CCCR_CME_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_CCCR_CMR (RW) */
#define RBA_REG_MCAN_2_CCCR_CMR_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_2_CCCR_CMR_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_CCCR_FDO (RO) */
#define RBA_REG_MCAN_2_CCCR_FDO_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_2_CCCR_FDO_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_FDBS (RO) */
#define RBA_REG_MCAN_2_CCCR_FDBS_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_2_CCCR_FDBS_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_CCCR_TXP (RW) */
#define RBA_REG_MCAN_2_CCCR_TXP_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_2_CCCR_TXP_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_BTP_SJW (RW) */
#define RBA_REG_MCAN_2_BTP_SJW_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_BTP_SJW_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_BTP_TSEG2 (RW) */
#define RBA_REG_MCAN_2_BTP_TSEG2_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_BTP_TSEG2_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_BTP_TSEG1 (RW) */
#define RBA_REG_MCAN_2_BTP_TSEG1_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_BTP_TSEG1_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_BTP_BRP (RW) */
#define RBA_REG_MCAN_2_BTP_BRP_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_BTP_BRP_LEN                                         RBA_REG_MCAN_UL(10)

/* RBA_REG_MCAN_2_TSCC_TSS (RW) */
#define RBA_REG_MCAN_2_TSCC_TSS_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TSCC_TSS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_TSCC_TCP (RW) */
#define RBA_REG_MCAN_2_TSCC_TCP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_TSCC_TCP_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_2_TSCV_TSC (W1C) */
#define RBA_REG_MCAN_2_TSCV_TSC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TSCV_TSC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_2_TOCC_ETOC (RW) */
#define RBA_REG_MCAN_2_TOCC_ETOC_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TOCC_ETOC_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TOCC_TOS (RW) */
#define RBA_REG_MCAN_2_TOCC_TOS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_TOCC_TOS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_TOCC_TOP (RW) */
#define RBA_REG_MCAN_2_TOCC_TOP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_TOCC_TOP_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_2_TOCV_TOC (W1C) */
#define RBA_REG_MCAN_2_TOCV_TOC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TOCV_TOC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_2_ECR_TEC (RO) */
#define RBA_REG_MCAN_2_ECR_TEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_ECR_TEC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_ECR_REC (RO) */
#define RBA_REG_MCAN_2_ECR_REC_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_ECR_REC_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_ECR_RP (RO) */
#define RBA_REG_MCAN_2_ECR_RP_POS                                          RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_2_ECR_RP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ECR_CEL (RO) */
#define RBA_REG_MCAN_2_ECR_CEL_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_ECR_CEL_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_PSR_LEC (RO) */
#define RBA_REG_MCAN_2_PSR_LEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_PSR_LEC_LEN                                         RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_PSR_ACT (RO) */
#define RBA_REG_MCAN_2_PSR_ACT_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_2_PSR_ACT_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_PSR_EP (RO) */
#define RBA_REG_MCAN_2_PSR_EP_POS                                          RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_2_PSR_EP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_PSR_EW (RO) */
#define RBA_REG_MCAN_2_PSR_EW_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_2_PSR_EW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_PSR_BO (RO) */
#define RBA_REG_MCAN_2_PSR_BO_POS                                          RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_2_PSR_BO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_PSR_FLEC (RO) */
#define RBA_REG_MCAN_2_PSR_FLEC_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_PSR_FLEC_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_PSR_RESI (RO) */
#define RBA_REG_MCAN_2_PSR_RESI_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_2_PSR_RESI_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_PSR_RBRS (RO) */
#define RBA_REG_MCAN_2_PSR_RBRS_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_2_PSR_RBRS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_PSR_REDL (RO) */
#define RBA_REG_MCAN_2_PSR_REDL_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_2_PSR_REDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF0N (W1C) */
#define RBA_REG_MCAN_2_IR_RF0N_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_IR_RF0N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF0W (W1C) */
#define RBA_REG_MCAN_2_IR_RF0W_POS                                         RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_IR_RF0W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF0F (W1C) */
#define RBA_REG_MCAN_2_IR_RF0F_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_IR_RF0F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF0L (W1C) */
#define RBA_REG_MCAN_2_IR_RF0L_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_2_IR_RF0L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF1N (W1C) */
#define RBA_REG_MCAN_2_IR_RF1N_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_IR_RF1N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF1W (W1C) */
#define RBA_REG_MCAN_2_IR_RF1W_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_2_IR_RF1W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF1F (W1C) */
#define RBA_REG_MCAN_2_IR_RF1F_POS                                         RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_2_IR_RF1F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_RF1L (W1C) */
#define RBA_REG_MCAN_2_IR_RF1L_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_2_IR_RF1L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_HPM (W1C) */
#define RBA_REG_MCAN_2_IR_HPM_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_IR_HPM_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TC (W1C) */
#define RBA_REG_MCAN_2_IR_TC_POS                                           RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_2_IR_TC_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TCF (W1C) */
#define RBA_REG_MCAN_2_IR_TCF_POS                                          RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_2_IR_TCF_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TFE (W1C) */
#define RBA_REG_MCAN_2_IR_TFE_POS                                          RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_2_IR_TFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TEFN (W1C) */
#define RBA_REG_MCAN_2_IR_TEFN_POS                                         RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_2_IR_TEFN_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TEFW (W1C) */
#define RBA_REG_MCAN_2_IR_TEFW_POS                                         RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_2_IR_TEFW_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TEFF (W1C) */
#define RBA_REG_MCAN_2_IR_TEFF_POS                                         RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_2_IR_TEFF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TEFL (W1C) */
#define RBA_REG_MCAN_2_IR_TEFL_POS                                         RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_2_IR_TEFL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TSW (W1C) */
#define RBA_REG_MCAN_2_IR_TSW_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_IR_TSW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_MRAF (W1C) */
#define RBA_REG_MCAN_2_IR_MRAF_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_IR_MRAF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_TOO (W1C) */
#define RBA_REG_MCAN_2_IR_TOO_POS                                          RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_2_IR_TOO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_DRX (W1C) */
#define RBA_REG_MCAN_2_IR_DRX_POS                                          RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_2_IR_DRX_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_BEC (W1C) */
#define RBA_REG_MCAN_2_IR_BEC_POS                                          RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_2_IR_BEC_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_BEU (W1C) */
#define RBA_REG_MCAN_2_IR_BEU_POS                                          RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_2_IR_BEU_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_ELO (W1C) */
#define RBA_REG_MCAN_2_IR_ELO_POS                                          RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_2_IR_ELO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_EP (W1C) */
#define RBA_REG_MCAN_2_IR_EP_POS                                           RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_2_IR_EP_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_EW (W1C) */
#define RBA_REG_MCAN_2_IR_EW_POS                                           RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_IR_EW_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_BO (W1C) */
#define RBA_REG_MCAN_2_IR_BO_POS                                           RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_2_IR_BO_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_WDI (W1C) */
#define RBA_REG_MCAN_2_IR_WDI_POS                                          RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_2_IR_WDI_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_CRCE (W1C) */
#define RBA_REG_MCAN_2_IR_CRCE_POS                                         RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_2_IR_CRCE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_BE (W1C) */
#define RBA_REG_MCAN_2_IR_BE_POS                                           RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_2_IR_BE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_ACKE (W1C) */
#define RBA_REG_MCAN_2_IR_ACKE_POS                                         RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_2_IR_ACKE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_FOE (W1C) */
#define RBA_REG_MCAN_2_IR_FOE_POS                                          RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_2_IR_FOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_STE (W1C) */
#define RBA_REG_MCAN_2_IR_STE_POS                                          RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_2_IR_STE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF0NE (RW) */
#define RBA_REG_MCAN_2_IE_RF0NE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_IE_RF0NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF0WE (RW) */
#define RBA_REG_MCAN_2_IE_RF0WE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_IE_RF0WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF0FE (RW) */
#define RBA_REG_MCAN_2_IE_RF0FE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_IE_RF0FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF0LE (RW) */
#define RBA_REG_MCAN_2_IE_RF0LE_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_2_IE_RF0LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF1NE (RW) */
#define RBA_REG_MCAN_2_IE_RF1NE_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_IE_RF1NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF1WE (RW) */
#define RBA_REG_MCAN_2_IE_RF1WE_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_2_IE_RF1WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF1FE (RW) */
#define RBA_REG_MCAN_2_IE_RF1FE_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_2_IE_RF1FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_RF1LE (RW) */
#define RBA_REG_MCAN_2_IE_RF1LE_POS                                        RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_2_IE_RF1LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_HPME (RW) */
#define RBA_REG_MCAN_2_IE_HPME_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_IE_HPME_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TCE (RW) */
#define RBA_REG_MCAN_2_IE_TCE_POS                                          RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_2_IE_TCE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TCFE (RW) */
#define RBA_REG_MCAN_2_IE_TCFE_POS                                         RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_2_IE_TCFE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TFEE (RW) */
#define RBA_REG_MCAN_2_IE_TFEE_POS                                         RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_2_IE_TFEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TEFNE (RW) */
#define RBA_REG_MCAN_2_IE_TEFNE_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_2_IE_TEFNE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TEFWE (RW) */
#define RBA_REG_MCAN_2_IE_TEFWE_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_2_IE_TEFWE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TEFFE (RW) */
#define RBA_REG_MCAN_2_IE_TEFFE_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_2_IE_TEFFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TEFLE (RW) */
#define RBA_REG_MCAN_2_IE_TEFLE_POS                                        RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_2_IE_TEFLE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TSWE (RW) */
#define RBA_REG_MCAN_2_IE_TSWE_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_IE_TSWE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_MRAFE (RW) */
#define RBA_REG_MCAN_2_IE_MRAFE_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_IE_MRAFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_TOOE (RW) */
#define RBA_REG_MCAN_2_IE_TOOE_POS                                         RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_2_IE_TOOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_DRXE (RW) */
#define RBA_REG_MCAN_2_IE_DRXE_POS                                         RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_2_IE_DRXE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_BECE (RW) */
#define RBA_REG_MCAN_2_IE_BECE_POS                                         RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_2_IE_BECE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_BEUE (RW) */
#define RBA_REG_MCAN_2_IE_BEUE_POS                                         RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_2_IE_BEUE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_ELOE (RW) */
#define RBA_REG_MCAN_2_IE_ELOE_POS                                         RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_2_IE_ELOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_EPE (RW) */
#define RBA_REG_MCAN_2_IE_EPE_POS                                          RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_2_IE_EPE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_EWE (RW) */
#define RBA_REG_MCAN_2_IE_EWE_POS                                          RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_IE_EWE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_BOE (RW) */
#define RBA_REG_MCAN_2_IE_BOE_POS                                          RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_2_IE_BOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_WDIE (RW) */
#define RBA_REG_MCAN_2_IE_WDIE_POS                                         RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_2_IE_WDIE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_CRCEE (RW) */
#define RBA_REG_MCAN_2_IE_CRCEE_POS                                        RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_2_IE_CRCEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_BEE (RW) */
#define RBA_REG_MCAN_2_IE_BEE_POS                                          RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_2_IE_BEE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_ACKEE (RW) */
#define RBA_REG_MCAN_2_IE_ACKEE_POS                                        RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_2_IE_ACKEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_FOEE (RW) */
#define RBA_REG_MCAN_2_IE_FOEE_POS                                         RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_2_IE_FOEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_STEE (RW) */
#define RBA_REG_MCAN_2_IE_STEE_POS                                         RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_2_IE_STEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF0NL (RW) */
#define RBA_REG_MCAN_2_ILS_RF0NL_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_ILS_RF0NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF0WL (RW) */
#define RBA_REG_MCAN_2_ILS_RF0WL_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_ILS_RF0WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF0FL (RW) */
#define RBA_REG_MCAN_2_ILS_RF0FL_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_ILS_RF0FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF0LL (RW) */
#define RBA_REG_MCAN_2_ILS_RF0LL_POS                                       RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_2_ILS_RF0LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF1NL (RW) */
#define RBA_REG_MCAN_2_ILS_RF1NL_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_ILS_RF1NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF1WL (RW) */
#define RBA_REG_MCAN_2_ILS_RF1WL_POS                                       RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_2_ILS_RF1WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF1FL (RW) */
#define RBA_REG_MCAN_2_ILS_RF1FL_POS                                       RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_2_ILS_RF1FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_RF1LL (RW) */
#define RBA_REG_MCAN_2_ILS_RF1LL_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_2_ILS_RF1LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_HPML (RW) */
#define RBA_REG_MCAN_2_ILS_HPML_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_ILS_HPML_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TCL (RW) */
#define RBA_REG_MCAN_2_ILS_TCL_POS                                         RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_2_ILS_TCL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TCFL (RW) */
#define RBA_REG_MCAN_2_ILS_TCFL_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_2_ILS_TCFL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TFEL (RW) */
#define RBA_REG_MCAN_2_ILS_TFEL_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_2_ILS_TFEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TEFNL (RW) */
#define RBA_REG_MCAN_2_ILS_TEFNL_POS                                       RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_2_ILS_TEFNL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TEFWL (RW) */
#define RBA_REG_MCAN_2_ILS_TEFWL_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_2_ILS_TEFWL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TEFFL (RW) */
#define RBA_REG_MCAN_2_ILS_TEFFL_POS                                       RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_2_ILS_TEFFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TEFLL (RW) */
#define RBA_REG_MCAN_2_ILS_TEFLL_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_2_ILS_TEFLL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TSWL (RW) */
#define RBA_REG_MCAN_2_ILS_TSWL_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_ILS_TSWL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_MRAFL (RW) */
#define RBA_REG_MCAN_2_ILS_MRAFL_POS                                       RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_ILS_MRAFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_TOOL (RW) */
#define RBA_REG_MCAN_2_ILS_TOOL_POS                                        RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_2_ILS_TOOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_DRXL (RW) */
#define RBA_REG_MCAN_2_ILS_DRXL_POS                                        RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_2_ILS_DRXL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_BECL (RW) */
#define RBA_REG_MCAN_2_ILS_BECL_POS                                        RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_2_ILS_BECL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_BEUL (RW) */
#define RBA_REG_MCAN_2_ILS_BEUL_POS                                        RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_2_ILS_BEUL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_ELOL (RW) */
#define RBA_REG_MCAN_2_ILS_ELOL_POS                                        RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_2_ILS_ELOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_EPL (RW) */
#define RBA_REG_MCAN_2_ILS_EPL_POS                                         RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_2_ILS_EPL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_EWL (RW) */
#define RBA_REG_MCAN_2_ILS_EWL_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_ILS_EWL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_BOL (RW) */
#define RBA_REG_MCAN_2_ILS_BOL_POS                                         RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_2_ILS_BOL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_WDIL (RW) */
#define RBA_REG_MCAN_2_ILS_WDIL_POS                                        RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_2_ILS_WDIL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_CRCEL (RW) */
#define RBA_REG_MCAN_2_ILS_CRCEL_POS                                       RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_2_ILS_CRCEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_BEL (RW) */
#define RBA_REG_MCAN_2_ILS_BEL_POS                                         RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_2_ILS_BEL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_ACKEL (RW) */
#define RBA_REG_MCAN_2_ILS_ACKEL_POS                                       RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_2_ILS_ACKEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_FOEL (RW) */
#define RBA_REG_MCAN_2_ILS_FOEL_POS                                        RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_2_ILS_FOEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_STEL (RW) */
#define RBA_REG_MCAN_2_ILS_STEL_POS                                        RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_2_ILS_STEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILE_EINT0 (RW) */
#define RBA_REG_MCAN_2_ILE_EINT0_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_ILE_EINT0_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILE_EINT1 (RW) */
#define RBA_REG_MCAN_2_ILE_EINT1_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_ILE_EINT1_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_GFC_RRFE (RW) */
#define RBA_REG_MCAN_2_GFC_RRFE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_GFC_RRFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_GFC_RRFS (RW) */
#define RBA_REG_MCAN_2_GFC_RRFS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_2_GFC_RRFS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_GFC_ANFE (RW) */
#define RBA_REG_MCAN_2_GFC_ANFE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_GFC_ANFE_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_GFC_ANFS (RW) */
#define RBA_REG_MCAN_2_GFC_ANFS_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_GFC_ANFS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_SIDFC_FLSSA (RW) */
#define RBA_REG_MCAN_2_SIDFC_FLSSA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_SIDFC_FLSSA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_SIDFC_LSS (RW) */
#define RBA_REG_MCAN_2_SIDFC_LSS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_SIDFC_LSS_LEN                                       RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_2_XIDFC_FLESA (RW) */
#define RBA_REG_MCAN_2_XIDFC_FLESA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_XIDFC_FLESA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_XIDFC_LSE (RW) */
#define RBA_REG_MCAN_2_XIDFC_LSE_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_XIDFC_LSE_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_XIDAM_EIDM (RW) */
#define RBA_REG_MCAN_2_XIDAM_EIDM_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_XIDAM_EIDM_LEN                                      RBA_REG_MCAN_UL(29)

/* RBA_REG_MCAN_2_HPMS_BIDX (RO) */
#define RBA_REG_MCAN_2_HPMS_BIDX_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_HPMS_BIDX_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_HPMS_MSI (RO) */
#define RBA_REG_MCAN_2_HPMS_MSI_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_2_HPMS_MSI_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_HPMS_FIDX (RO) */
#define RBA_REG_MCAN_2_HPMS_FIDX_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_HPMS_FIDX_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_HPMS_FLST (RO) */
#define RBA_REG_MCAN_2_HPMS_FLST_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_2_HPMS_FLST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_NDAT1_ND (RW) */
#define RBA_REG_MCAN_2_NDAT1_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_NDAT1_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_NDAT2_ND (RW) */
#define RBA_REG_MCAN_2_NDAT2_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_NDAT2_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_RXF0C_F0SA (RW) */
#define RBA_REG_MCAN_2_RXF0C_F0SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_RXF0C_F0SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_RXF0C_F0S (RW) */
#define RBA_REG_MCAN_2_RXF0C_F0S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_RXF0C_F0S_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXF0C_F0WM (RW) */
#define RBA_REG_MCAN_2_RXF0C_F0WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_RXF0C_F0WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_RXF0C_F0OM (RO) */
#define RBA_REG_MCAN_2_RXF0C_F0OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_2_RXF0C_F0OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_RXF0S_F0FL (RO) */
#define RBA_REG_MCAN_2_RXF0S_F0FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_RXF0S_F0FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_RXF0S_F0GI (RO) */
#define RBA_REG_MCAN_2_RXF0S_F0GI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_RXF0S_F0GI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXF0S_F0PI (RO) */
#define RBA_REG_MCAN_2_RXF0S_F0PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_RXF0S_F0PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXF0S_F0F (RO) */
#define RBA_REG_MCAN_2_RXF0S_F0F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_RXF0S_F0F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_RXF0S_RF0L (RO) */
#define RBA_REG_MCAN_2_RXF0S_RF0L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_2_RXF0S_RF0L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_RXF0A_F0AI (RW) */
#define RBA_REG_MCAN_2_RXF0A_F0AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_RXF0A_F0AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXBC_RBSA (RW) */
#define RBA_REG_MCAN_2_RXBC_RBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_RXBC_RBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_RXF1C_F1SA (RW) */
#define RBA_REG_MCAN_2_RXF1C_F1SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_RXF1C_F1SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_RXF1C_F1S (RW) */
#define RBA_REG_MCAN_2_RXF1C_F1S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_RXF1C_F1S_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_RXF1C_F1WM (RW) */
#define RBA_REG_MCAN_2_RXF1C_F1WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_RXF1C_F1WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_RXF1C_F1OM (RW) */
#define RBA_REG_MCAN_2_RXF1C_F1OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_2_RXF1C_F1OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_RXF1S_F1FL (RO) */
#define RBA_REG_MCAN_2_RXF1S_F1FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_RXF1S_F1FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_2_RXF1S_F1G1 (RO) */
#define RBA_REG_MCAN_2_RXF1S_F1G1_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_RXF1S_F1G1_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXF1S_F1PI (RO) */
#define RBA_REG_MCAN_2_RXF1S_F1PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_RXF1S_F1PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXF1S_F1F (RO) */
#define RBA_REG_MCAN_2_RXF1S_F1F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_RXF1S_F1F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_RXF1S_RF1L (RO) */
#define RBA_REG_MCAN_2_RXF1S_RF1L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_2_RXF1S_RF1L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_RXF1S_DMS (RW) */
#define RBA_REG_MCAN_2_RXF1S_DMS_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_2_RXF1S_DMS_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_2_RXF1A_F1AI (RW) */
#define RBA_REG_MCAN_2_RXF1A_F1AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_RXF1A_F1AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_RXESC_F0DS (RW) */
#define RBA_REG_MCAN_2_RXESC_F0DS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_RXESC_F0DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_RXESC_F1DS (RW) */
#define RBA_REG_MCAN_2_RXESC_F1DS_POS                                      RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_2_RXESC_F1DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_RXESC_RBDS (RW) */
#define RBA_REG_MCAN_2_RXESC_RBDS_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_RXESC_RBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_TXBC_TBSA (RW) */
#define RBA_REG_MCAN_2_TXBC_TBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_TXBC_TBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_TXBC_NDTB (RW) */
#define RBA_REG_MCAN_2_TXBC_NDTB_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_TXBC_NDTB_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_TXBC_TQFS (RW) */
#define RBA_REG_MCAN_2_TXBC_TQFS_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_TXBC_TQFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_TXBC_TQFM (RW) */
#define RBA_REG_MCAN_2_TXBC_TQFM_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_2_TXBC_TQFM_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TXFQS_TFFL (RO) */
#define RBA_REG_MCAN_2_TXFQS_TFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXFQS_TFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_TXFQS_TFGI (RO) */
#define RBA_REG_MCAN_2_TXFQS_TFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_TXFQS_TFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_TXFQS_TFQPI (RO) */
#define RBA_REG_MCAN_2_TXFQS_TFQPI_POS                                     RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_TXFQS_TFQPI_LEN                                     RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_TXFQS_TFQF (RO) */
#define RBA_REG_MCAN_2_TXFQS_TFQF_POS                                      RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_2_TXFQS_TFQF_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TXESC_TBDS (RW) */
#define RBA_REG_MCAN_2_TXESC_TBDS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXESC_TBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_2_TXBRP_TRP (RO) */
#define RBA_REG_MCAN_2_TXBRP_TRP_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBRP_TRP_LEN                                       RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXBAR_AR (RW) */
#define RBA_REG_MCAN_2_TXBAR_AR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBAR_AR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXBCR_CR (RW) */
#define RBA_REG_MCAN_2_TXBCR_CR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBCR_CR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXBTO_TO (RO) */
#define RBA_REG_MCAN_2_TXBTO_TO_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBTO_TO_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXBCF_CF (RO) */
#define RBA_REG_MCAN_2_TXBCF_CF_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBCF_CF_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXBTIE_TIE (RW) */
#define RBA_REG_MCAN_2_TXBTIE_TIE_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBTIE_TIE_LEN                                      RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXBCIE_CFIE (RW) */
#define RBA_REG_MCAN_2_TXBCIE_CFIE_POS                                     RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXBCIE_CFIE_LEN                                     RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_2_TXEFC_EFSA (RW) */
#define RBA_REG_MCAN_2_TXEFC_EFSA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_2_TXEFC_EFSA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_2_TXEFC_EFS (RW) */
#define RBA_REG_MCAN_2_TXEFC_EFS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_TXEFC_EFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_TXEFC_EFWM (RW) */
#define RBA_REG_MCAN_2_TXEFC_EFWM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_TXEFC_EFWM_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_TXEFS_EFFL (RO) */
#define RBA_REG_MCAN_2_TXEFS_EFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXEFS_EFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_2_TXEFS_EFGI (RO) */
#define RBA_REG_MCAN_2_TXEFS_EFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_2_TXEFS_EFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_TXEFS_EFPI (RO) */
#define RBA_REG_MCAN_2_TXEFS_EFPI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_2_TXEFS_EFPI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_2_TXEFS_EFF (RO) */
#define RBA_REG_MCAN_2_TXEFS_EFF_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_2_TXEFS_EFF_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TXEFS_TEFL (RO) */
#define RBA_REG_MCAN_2_TXEFS_TEFL_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_2_TXEFS_TEFL_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_TXEFA_EFAI (RW) */
#define RBA_REG_MCAN_2_TXEFA_EFAI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_2_TXEFA_EFAI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_CREL_DAY (RO) */
#define RBA_REG_MCAN_3_CREL_DAY_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_CREL_DAY_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_CREL_MON (RO) */
#define RBA_REG_MCAN_3_CREL_MON_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_CREL_MON_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_CREL_YEAR (RO) */
#define RBA_REG_MCAN_3_CREL_YEAR_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_CREL_YEAR_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_CREL_SUBSTEP (RO) */
#define RBA_REG_MCAN_3_CREL_SUBSTEP_POS                                    RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_3_CREL_SUBSTEP_LEN                                    RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_CREL_STEP (RO) */
#define RBA_REG_MCAN_3_CREL_STEP_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_CREL_STEP_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_CREL_REL (RO) */
#define RBA_REG_MCAN_3_CREL_REL_POS                                        RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_3_CREL_REL_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_ENDN_ETV (RO) */
#define RBA_REG_MCAN_3_ENDN_ETV_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_ENDN_ETV_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_FBTP_FSJW (RW) */
#define RBA_REG_MCAN_3_FBTP_FSJW_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_FBTP_FSJW_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_FBTP_FTSEG2 (RW) */
#define RBA_REG_MCAN_3_FBTP_FTSEG2_POS                                     RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_FBTP_FTSEG2_LEN                                     RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_FBTP_FTSEG1 (RW) */
#define RBA_REG_MCAN_3_FBTP_FTSEG1_POS                                     RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_FBTP_FTSEG1_LEN                                     RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_FBTP_FBRP (RW) */
#define RBA_REG_MCAN_3_FBTP_FBRP_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_FBTP_FBRP_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_FBTP_TDC (RW) */
#define RBA_REG_MCAN_3_FBTP_TDC_POS                                        RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_3_FBTP_TDC_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_FBTP_TDCO (RW) */
#define RBA_REG_MCAN_3_FBTP_TDCO_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_FBTP_TDCO_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_TEST_LBCK (RW) */
#define RBA_REG_MCAN_3_TEST_LBCK_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_TEST_LBCK_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TEST_TX (RW) */
#define RBA_REG_MCAN_3_TEST_TX_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_3_TEST_TX_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_TEST_RX (RO) */
#define RBA_REG_MCAN_3_TEST_RX_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_3_TEST_RX_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TEST_TDCV (RO) */
#define RBA_REG_MCAN_3_TEST_TDCV_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_TEST_TDCV_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RWD_WDC (RW) */
#define RBA_REG_MCAN_3_RWD_WDC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_RWD_WDC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_RWD_WDV (RO) */
#define RBA_REG_MCAN_3_RWD_WDV_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_RWD_WDV_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_CCCR_INIT (RW) */
#define RBA_REG_MCAN_3_CCCR_INIT_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_CCCR_INIT_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_CCE (RW) */
#define RBA_REG_MCAN_3_CCCR_CCE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_CCCR_CCE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_ASM (RW) */
#define RBA_REG_MCAN_3_CCCR_ASM_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_CCCR_ASM_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_CSA (RO) */
#define RBA_REG_MCAN_3_CCCR_CSA_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_3_CCCR_CSA_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_CSR (RW) */
#define RBA_REG_MCAN_3_CCCR_CSR_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_CCCR_CSR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_MON (RW) */
#define RBA_REG_MCAN_3_CCCR_MON_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_3_CCCR_MON_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_DAR (RW) */
#define RBA_REG_MCAN_3_CCCR_DAR_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_3_CCCR_DAR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_TEST (RW) */
#define RBA_REG_MCAN_3_CCCR_TEST_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_3_CCCR_TEST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_CME (RW) */
#define RBA_REG_MCAN_3_CCCR_CME_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_CCCR_CME_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_CCCR_CMR (RW) */
#define RBA_REG_MCAN_3_CCCR_CMR_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_3_CCCR_CMR_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_CCCR_FDO (RO) */
#define RBA_REG_MCAN_3_CCCR_FDO_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_3_CCCR_FDO_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_FDBS (RO) */
#define RBA_REG_MCAN_3_CCCR_FDBS_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_3_CCCR_FDBS_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_CCCR_TXP (RW) */
#define RBA_REG_MCAN_3_CCCR_TXP_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_3_CCCR_TXP_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_BTP_SJW (RW) */
#define RBA_REG_MCAN_3_BTP_SJW_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_BTP_SJW_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_BTP_TSEG2 (RW) */
#define RBA_REG_MCAN_3_BTP_TSEG2_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_BTP_TSEG2_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_BTP_TSEG1 (RW) */
#define RBA_REG_MCAN_3_BTP_TSEG1_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_BTP_TSEG1_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_BTP_BRP (RW) */
#define RBA_REG_MCAN_3_BTP_BRP_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_BTP_BRP_LEN                                         RBA_REG_MCAN_UL(10)

/* RBA_REG_MCAN_3_TSCC_TSS (RW) */
#define RBA_REG_MCAN_3_TSCC_TSS_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TSCC_TSS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_TSCC_TCP (RW) */
#define RBA_REG_MCAN_3_TSCC_TCP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_TSCC_TCP_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_3_TSCV_TSC (W1C) */
#define RBA_REG_MCAN_3_TSCV_TSC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TSCV_TSC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_3_TOCC_ETOC (RW) */
#define RBA_REG_MCAN_3_TOCC_ETOC_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TOCC_ETOC_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TOCC_TOS (RW) */
#define RBA_REG_MCAN_3_TOCC_TOS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_TOCC_TOS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_TOCC_TOP (RW) */
#define RBA_REG_MCAN_3_TOCC_TOP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_TOCC_TOP_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_3_TOCV_TOC (W1C) */
#define RBA_REG_MCAN_3_TOCV_TOC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TOCV_TOC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_3_ECR_TEC (RO) */
#define RBA_REG_MCAN_3_ECR_TEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_ECR_TEC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_ECR_REC (RO) */
#define RBA_REG_MCAN_3_ECR_REC_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_ECR_REC_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_ECR_RP (RO) */
#define RBA_REG_MCAN_3_ECR_RP_POS                                          RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_3_ECR_RP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ECR_CEL (RO) */
#define RBA_REG_MCAN_3_ECR_CEL_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_ECR_CEL_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_PSR_LEC (RO) */
#define RBA_REG_MCAN_3_PSR_LEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_PSR_LEC_LEN                                         RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_PSR_ACT (RO) */
#define RBA_REG_MCAN_3_PSR_ACT_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_3_PSR_ACT_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_PSR_EP (RO) */
#define RBA_REG_MCAN_3_PSR_EP_POS                                          RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_3_PSR_EP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_PSR_EW (RO) */
#define RBA_REG_MCAN_3_PSR_EW_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_3_PSR_EW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_PSR_BO (RO) */
#define RBA_REG_MCAN_3_PSR_BO_POS                                          RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_3_PSR_BO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_PSR_FLEC (RO) */
#define RBA_REG_MCAN_3_PSR_FLEC_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_PSR_FLEC_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_PSR_RESI (RO) */
#define RBA_REG_MCAN_3_PSR_RESI_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_3_PSR_RESI_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_PSR_RBRS (RO) */
#define RBA_REG_MCAN_3_PSR_RBRS_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_3_PSR_RBRS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_PSR_REDL (RO) */
#define RBA_REG_MCAN_3_PSR_REDL_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_3_PSR_REDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF0N (W1C) */
#define RBA_REG_MCAN_3_IR_RF0N_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_IR_RF0N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF0W (W1C) */
#define RBA_REG_MCAN_3_IR_RF0W_POS                                         RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_IR_RF0W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF0F (W1C) */
#define RBA_REG_MCAN_3_IR_RF0F_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_IR_RF0F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF0L (W1C) */
#define RBA_REG_MCAN_3_IR_RF0L_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_3_IR_RF0L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF1N (W1C) */
#define RBA_REG_MCAN_3_IR_RF1N_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_IR_RF1N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF1W (W1C) */
#define RBA_REG_MCAN_3_IR_RF1W_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_3_IR_RF1W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF1F (W1C) */
#define RBA_REG_MCAN_3_IR_RF1F_POS                                         RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_3_IR_RF1F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_RF1L (W1C) */
#define RBA_REG_MCAN_3_IR_RF1L_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_3_IR_RF1L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_HPM (W1C) */
#define RBA_REG_MCAN_3_IR_HPM_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_IR_HPM_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TC (W1C) */
#define RBA_REG_MCAN_3_IR_TC_POS                                           RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_3_IR_TC_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TCF (W1C) */
#define RBA_REG_MCAN_3_IR_TCF_POS                                          RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_3_IR_TCF_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TFE (W1C) */
#define RBA_REG_MCAN_3_IR_TFE_POS                                          RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_3_IR_TFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TEFN (W1C) */
#define RBA_REG_MCAN_3_IR_TEFN_POS                                         RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_3_IR_TEFN_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TEFW (W1C) */
#define RBA_REG_MCAN_3_IR_TEFW_POS                                         RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_3_IR_TEFW_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TEFF (W1C) */
#define RBA_REG_MCAN_3_IR_TEFF_POS                                         RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_3_IR_TEFF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TEFL (W1C) */
#define RBA_REG_MCAN_3_IR_TEFL_POS                                         RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_3_IR_TEFL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TSW (W1C) */
#define RBA_REG_MCAN_3_IR_TSW_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_IR_TSW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_MRAF (W1C) */
#define RBA_REG_MCAN_3_IR_MRAF_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_3_IR_MRAF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_TOO (W1C) */
#define RBA_REG_MCAN_3_IR_TOO_POS                                          RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_3_IR_TOO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_DRX (W1C) */
#define RBA_REG_MCAN_3_IR_DRX_POS                                          RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_3_IR_DRX_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_BEC (W1C) */
#define RBA_REG_MCAN_3_IR_BEC_POS                                          RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_3_IR_BEC_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_BEU (W1C) */
#define RBA_REG_MCAN_3_IR_BEU_POS                                          RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_3_IR_BEU_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_ELO (W1C) */
#define RBA_REG_MCAN_3_IR_ELO_POS                                          RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_3_IR_ELO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_EP (W1C) */
#define RBA_REG_MCAN_3_IR_EP_POS                                           RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_3_IR_EP_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_EW (W1C) */
#define RBA_REG_MCAN_3_IR_EW_POS                                           RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_IR_EW_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_BO (W1C) */
#define RBA_REG_MCAN_3_IR_BO_POS                                           RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_3_IR_BO_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_WDI (W1C) */
#define RBA_REG_MCAN_3_IR_WDI_POS                                          RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_3_IR_WDI_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_CRCE (W1C) */
#define RBA_REG_MCAN_3_IR_CRCE_POS                                         RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_3_IR_CRCE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_BE (W1C) */
#define RBA_REG_MCAN_3_IR_BE_POS                                           RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_3_IR_BE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_ACKE (W1C) */
#define RBA_REG_MCAN_3_IR_ACKE_POS                                         RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_3_IR_ACKE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_FOE (W1C) */
#define RBA_REG_MCAN_3_IR_FOE_POS                                          RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_3_IR_FOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_STE (W1C) */
#define RBA_REG_MCAN_3_IR_STE_POS                                          RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_3_IR_STE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF0NE (RW) */
#define RBA_REG_MCAN_3_IE_RF0NE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_IE_RF0NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF0WE (RW) */
#define RBA_REG_MCAN_3_IE_RF0WE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_IE_RF0WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF0FE (RW) */
#define RBA_REG_MCAN_3_IE_RF0FE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_IE_RF0FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF0LE (RW) */
#define RBA_REG_MCAN_3_IE_RF0LE_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_3_IE_RF0LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF1NE (RW) */
#define RBA_REG_MCAN_3_IE_RF1NE_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_IE_RF1NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF1WE (RW) */
#define RBA_REG_MCAN_3_IE_RF1WE_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_3_IE_RF1WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF1FE (RW) */
#define RBA_REG_MCAN_3_IE_RF1FE_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_3_IE_RF1FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_RF1LE (RW) */
#define RBA_REG_MCAN_3_IE_RF1LE_POS                                        RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_3_IE_RF1LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_HPME (RW) */
#define RBA_REG_MCAN_3_IE_HPME_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_IE_HPME_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TCE (RW) */
#define RBA_REG_MCAN_3_IE_TCE_POS                                          RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_3_IE_TCE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TCFE (RW) */
#define RBA_REG_MCAN_3_IE_TCFE_POS                                         RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_3_IE_TCFE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TFEE (RW) */
#define RBA_REG_MCAN_3_IE_TFEE_POS                                         RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_3_IE_TFEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TEFNE (RW) */
#define RBA_REG_MCAN_3_IE_TEFNE_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_3_IE_TEFNE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TEFWE (RW) */
#define RBA_REG_MCAN_3_IE_TEFWE_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_3_IE_TEFWE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TEFFE (RW) */
#define RBA_REG_MCAN_3_IE_TEFFE_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_3_IE_TEFFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TEFLE (RW) */
#define RBA_REG_MCAN_3_IE_TEFLE_POS                                        RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_3_IE_TEFLE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TSWE (RW) */
#define RBA_REG_MCAN_3_IE_TSWE_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_IE_TSWE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_MRAFE (RW) */
#define RBA_REG_MCAN_3_IE_MRAFE_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_3_IE_MRAFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_TOOE (RW) */
#define RBA_REG_MCAN_3_IE_TOOE_POS                                         RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_3_IE_TOOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_DRXE (RW) */
#define RBA_REG_MCAN_3_IE_DRXE_POS                                         RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_3_IE_DRXE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_BECE (RW) */
#define RBA_REG_MCAN_3_IE_BECE_POS                                         RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_3_IE_BECE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_BEUE (RW) */
#define RBA_REG_MCAN_3_IE_BEUE_POS                                         RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_3_IE_BEUE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_ELOE (RW) */
#define RBA_REG_MCAN_3_IE_ELOE_POS                                         RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_3_IE_ELOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_EPE (RW) */
#define RBA_REG_MCAN_3_IE_EPE_POS                                          RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_3_IE_EPE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_EWE (RW) */
#define RBA_REG_MCAN_3_IE_EWE_POS                                          RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_IE_EWE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_BOE (RW) */
#define RBA_REG_MCAN_3_IE_BOE_POS                                          RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_3_IE_BOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_WDIE (RW) */
#define RBA_REG_MCAN_3_IE_WDIE_POS                                         RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_3_IE_WDIE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_CRCEE (RW) */
#define RBA_REG_MCAN_3_IE_CRCEE_POS                                        RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_3_IE_CRCEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_BEE (RW) */
#define RBA_REG_MCAN_3_IE_BEE_POS                                          RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_3_IE_BEE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_ACKEE (RW) */
#define RBA_REG_MCAN_3_IE_ACKEE_POS                                        RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_3_IE_ACKEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_FOEE (RW) */
#define RBA_REG_MCAN_3_IE_FOEE_POS                                         RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_3_IE_FOEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_STEE (RW) */
#define RBA_REG_MCAN_3_IE_STEE_POS                                         RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_3_IE_STEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF0NL (RW) */
#define RBA_REG_MCAN_3_ILS_RF0NL_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_ILS_RF0NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF0WL (RW) */
#define RBA_REG_MCAN_3_ILS_RF0WL_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_ILS_RF0WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF0FL (RW) */
#define RBA_REG_MCAN_3_ILS_RF0FL_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_ILS_RF0FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF0LL (RW) */
#define RBA_REG_MCAN_3_ILS_RF0LL_POS                                       RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_3_ILS_RF0LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF1NL (RW) */
#define RBA_REG_MCAN_3_ILS_RF1NL_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_ILS_RF1NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF1WL (RW) */
#define RBA_REG_MCAN_3_ILS_RF1WL_POS                                       RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_3_ILS_RF1WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF1FL (RW) */
#define RBA_REG_MCAN_3_ILS_RF1FL_POS                                       RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_3_ILS_RF1FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_RF1LL (RW) */
#define RBA_REG_MCAN_3_ILS_RF1LL_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_3_ILS_RF1LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_HPML (RW) */
#define RBA_REG_MCAN_3_ILS_HPML_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_ILS_HPML_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TCL (RW) */
#define RBA_REG_MCAN_3_ILS_TCL_POS                                         RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_3_ILS_TCL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TCFL (RW) */
#define RBA_REG_MCAN_3_ILS_TCFL_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_3_ILS_TCFL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TFEL (RW) */
#define RBA_REG_MCAN_3_ILS_TFEL_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_3_ILS_TFEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TEFNL (RW) */
#define RBA_REG_MCAN_3_ILS_TEFNL_POS                                       RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_3_ILS_TEFNL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TEFWL (RW) */
#define RBA_REG_MCAN_3_ILS_TEFWL_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_3_ILS_TEFWL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TEFFL (RW) */
#define RBA_REG_MCAN_3_ILS_TEFFL_POS                                       RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_3_ILS_TEFFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TEFLL (RW) */
#define RBA_REG_MCAN_3_ILS_TEFLL_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_3_ILS_TEFLL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TSWL (RW) */
#define RBA_REG_MCAN_3_ILS_TSWL_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_ILS_TSWL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_MRAFL (RW) */
#define RBA_REG_MCAN_3_ILS_MRAFL_POS                                       RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_3_ILS_MRAFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_TOOL (RW) */
#define RBA_REG_MCAN_3_ILS_TOOL_POS                                        RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_3_ILS_TOOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_DRXL (RW) */
#define RBA_REG_MCAN_3_ILS_DRXL_POS                                        RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_3_ILS_DRXL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_BECL (RW) */
#define RBA_REG_MCAN_3_ILS_BECL_POS                                        RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_3_ILS_BECL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_BEUL (RW) */
#define RBA_REG_MCAN_3_ILS_BEUL_POS                                        RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_3_ILS_BEUL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_ELOL (RW) */
#define RBA_REG_MCAN_3_ILS_ELOL_POS                                        RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_3_ILS_ELOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_EPL (RW) */
#define RBA_REG_MCAN_3_ILS_EPL_POS                                         RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_3_ILS_EPL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_EWL (RW) */
#define RBA_REG_MCAN_3_ILS_EWL_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_ILS_EWL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_BOL (RW) */
#define RBA_REG_MCAN_3_ILS_BOL_POS                                         RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_3_ILS_BOL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_WDIL (RW) */
#define RBA_REG_MCAN_3_ILS_WDIL_POS                                        RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_3_ILS_WDIL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_CRCEL (RW) */
#define RBA_REG_MCAN_3_ILS_CRCEL_POS                                       RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_3_ILS_CRCEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_BEL (RW) */
#define RBA_REG_MCAN_3_ILS_BEL_POS                                         RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_3_ILS_BEL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_ACKEL (RW) */
#define RBA_REG_MCAN_3_ILS_ACKEL_POS                                       RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_3_ILS_ACKEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_FOEL (RW) */
#define RBA_REG_MCAN_3_ILS_FOEL_POS                                        RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_3_ILS_FOEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_STEL (RW) */
#define RBA_REG_MCAN_3_ILS_STEL_POS                                        RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_3_ILS_STEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILE_EINT0 (RW) */
#define RBA_REG_MCAN_3_ILE_EINT0_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_ILE_EINT0_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILE_EINT1 (RW) */
#define RBA_REG_MCAN_3_ILE_EINT1_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_ILE_EINT1_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_GFC_RRFE (RW) */
#define RBA_REG_MCAN_3_GFC_RRFE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_GFC_RRFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_GFC_RRFS (RW) */
#define RBA_REG_MCAN_3_GFC_RRFS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_3_GFC_RRFS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_GFC_ANFE (RW) */
#define RBA_REG_MCAN_3_GFC_ANFE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_GFC_ANFE_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_GFC_ANFS (RW) */
#define RBA_REG_MCAN_3_GFC_ANFS_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_GFC_ANFS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_SIDFC_FLSSA (RW) */
#define RBA_REG_MCAN_3_SIDFC_FLSSA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_SIDFC_FLSSA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_SIDFC_LSS (RW) */
#define RBA_REG_MCAN_3_SIDFC_LSS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_SIDFC_LSS_LEN                                       RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_3_XIDFC_FLESA (RW) */
#define RBA_REG_MCAN_3_XIDFC_FLESA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_XIDFC_FLESA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_XIDFC_LSE (RW) */
#define RBA_REG_MCAN_3_XIDFC_LSE_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_XIDFC_LSE_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_XIDAM_EIDM (RW) */
#define RBA_REG_MCAN_3_XIDAM_EIDM_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_XIDAM_EIDM_LEN                                      RBA_REG_MCAN_UL(29)

/* RBA_REG_MCAN_3_HPMS_BIDX (RO) */
#define RBA_REG_MCAN_3_HPMS_BIDX_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_HPMS_BIDX_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_HPMS_MSI (RO) */
#define RBA_REG_MCAN_3_HPMS_MSI_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_3_HPMS_MSI_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_HPMS_FIDX (RO) */
#define RBA_REG_MCAN_3_HPMS_FIDX_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_HPMS_FIDX_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_HPMS_FLST (RO) */
#define RBA_REG_MCAN_3_HPMS_FLST_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_3_HPMS_FLST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_NDAT1_ND (RW) */
#define RBA_REG_MCAN_3_NDAT1_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_NDAT1_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_NDAT2_ND (RW) */
#define RBA_REG_MCAN_3_NDAT2_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_NDAT2_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_RXF0C_F0SA (RW) */
#define RBA_REG_MCAN_3_RXF0C_F0SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_RXF0C_F0SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_RXF0C_F0S (RW) */
#define RBA_REG_MCAN_3_RXF0C_F0S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_RXF0C_F0S_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXF0C_F0WM (RW) */
#define RBA_REG_MCAN_3_RXF0C_F0WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_RXF0C_F0WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_RXF0C_F0OM (RO) */
#define RBA_REG_MCAN_3_RXF0C_F0OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_3_RXF0C_F0OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_RXF0S_F0FL (RO) */
#define RBA_REG_MCAN_3_RXF0S_F0FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_RXF0S_F0FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_RXF0S_F0GI (RO) */
#define RBA_REG_MCAN_3_RXF0S_F0GI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_RXF0S_F0GI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXF0S_F0PI (RO) */
#define RBA_REG_MCAN_3_RXF0S_F0PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_RXF0S_F0PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXF0S_F0F (RO) */
#define RBA_REG_MCAN_3_RXF0S_F0F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_RXF0S_F0F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_RXF0S_RF0L (RO) */
#define RBA_REG_MCAN_3_RXF0S_RF0L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_3_RXF0S_RF0L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_RXF0A_F0AI (RW) */
#define RBA_REG_MCAN_3_RXF0A_F0AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_RXF0A_F0AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXBC_RBSA (RW) */
#define RBA_REG_MCAN_3_RXBC_RBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_RXBC_RBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_RXF1C_F1SA (RW) */
#define RBA_REG_MCAN_3_RXF1C_F1SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_RXF1C_F1SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_RXF1C_F1S (RW) */
#define RBA_REG_MCAN_3_RXF1C_F1S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_RXF1C_F1S_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_RXF1C_F1WM (RW) */
#define RBA_REG_MCAN_3_RXF1C_F1WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_RXF1C_F1WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_RXF1C_F1OM (RW) */
#define RBA_REG_MCAN_3_RXF1C_F1OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_3_RXF1C_F1OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_RXF1S_F1FL (RO) */
#define RBA_REG_MCAN_3_RXF1S_F1FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_RXF1S_F1FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_3_RXF1S_F1G1 (RO) */
#define RBA_REG_MCAN_3_RXF1S_F1G1_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_RXF1S_F1G1_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXF1S_F1PI (RO) */
#define RBA_REG_MCAN_3_RXF1S_F1PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_RXF1S_F1PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXF1S_F1F (RO) */
#define RBA_REG_MCAN_3_RXF1S_F1F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_RXF1S_F1F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_RXF1S_RF1L (RO) */
#define RBA_REG_MCAN_3_RXF1S_RF1L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_3_RXF1S_RF1L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_RXF1S_DMS (RW) */
#define RBA_REG_MCAN_3_RXF1S_DMS_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_3_RXF1S_DMS_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_3_RXF1A_F1AI (RW) */
#define RBA_REG_MCAN_3_RXF1A_F1AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_RXF1A_F1AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_RXESC_F0DS (RW) */
#define RBA_REG_MCAN_3_RXESC_F0DS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_RXESC_F0DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_RXESC_F1DS (RW) */
#define RBA_REG_MCAN_3_RXESC_F1DS_POS                                      RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_3_RXESC_F1DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_RXESC_RBDS (RW) */
#define RBA_REG_MCAN_3_RXESC_RBDS_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_RXESC_RBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_TXBC_TBSA (RW) */
#define RBA_REG_MCAN_3_TXBC_TBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_TXBC_TBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_TXBC_NDTB (RW) */
#define RBA_REG_MCAN_3_TXBC_NDTB_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_TXBC_NDTB_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_TXBC_TQFS (RW) */
#define RBA_REG_MCAN_3_TXBC_TQFS_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_TXBC_TQFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_TXBC_TQFM (RW) */
#define RBA_REG_MCAN_3_TXBC_TQFM_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_3_TXBC_TQFM_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TXFQS_TFFL (RO) */
#define RBA_REG_MCAN_3_TXFQS_TFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXFQS_TFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_TXFQS_TFGI (RO) */
#define RBA_REG_MCAN_3_TXFQS_TFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_TXFQS_TFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_TXFQS_TFQPI (RO) */
#define RBA_REG_MCAN_3_TXFQS_TFQPI_POS                                     RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_TXFQS_TFQPI_LEN                                     RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_TXFQS_TFQF (RO) */
#define RBA_REG_MCAN_3_TXFQS_TFQF_POS                                      RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_3_TXFQS_TFQF_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TXESC_TBDS (RW) */
#define RBA_REG_MCAN_3_TXESC_TBDS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXESC_TBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_3_TXBRP_TRP (RO) */
#define RBA_REG_MCAN_3_TXBRP_TRP_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBRP_TRP_LEN                                       RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXBAR_AR (RW) */
#define RBA_REG_MCAN_3_TXBAR_AR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBAR_AR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXBCR_CR (RW) */
#define RBA_REG_MCAN_3_TXBCR_CR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBCR_CR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXBTO_TO (RO) */
#define RBA_REG_MCAN_3_TXBTO_TO_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBTO_TO_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXBCF_CF (RO) */
#define RBA_REG_MCAN_3_TXBCF_CF_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBCF_CF_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXBTIE_TIE (RW) */
#define RBA_REG_MCAN_3_TXBTIE_TIE_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBTIE_TIE_LEN                                      RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXBCIE_CFIE (RW) */
#define RBA_REG_MCAN_3_TXBCIE_CFIE_POS                                     RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXBCIE_CFIE_LEN                                     RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_3_TXEFC_EFSA (RW) */
#define RBA_REG_MCAN_3_TXEFC_EFSA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_3_TXEFC_EFSA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_3_TXEFC_EFS (RW) */
#define RBA_REG_MCAN_3_TXEFC_EFS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_TXEFC_EFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_TXEFC_EFWM (RW) */
#define RBA_REG_MCAN_3_TXEFC_EFWM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_TXEFC_EFWM_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_TXEFS_EFFL (RO) */
#define RBA_REG_MCAN_3_TXEFS_EFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXEFS_EFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_3_TXEFS_EFGI (RO) */
#define RBA_REG_MCAN_3_TXEFS_EFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_3_TXEFS_EFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_TXEFS_EFPI (RO) */
#define RBA_REG_MCAN_3_TXEFS_EFPI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_3_TXEFS_EFPI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_3_TXEFS_EFF (RO) */
#define RBA_REG_MCAN_3_TXEFS_EFF_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_3_TXEFS_EFF_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TXEFS_TEFL (RO) */
#define RBA_REG_MCAN_3_TXEFS_TEFL_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_3_TXEFS_TEFL_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_TXEFA_EFAI (RW) */
#define RBA_REG_MCAN_3_TXEFA_EFAI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_3_TXEFA_EFAI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_CREL_DAY (RO) */
#define RBA_REG_MCAN_1_CREL_DAY_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_CREL_DAY_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_CREL_MON (RO) */
#define RBA_REG_MCAN_1_CREL_MON_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_CREL_MON_LEN                                        RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_CREL_YEAR (RO) */
#define RBA_REG_MCAN_1_CREL_YEAR_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_CREL_YEAR_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_CREL_SUBSTEP (RO) */
#define RBA_REG_MCAN_1_CREL_SUBSTEP_POS                                    RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_1_CREL_SUBSTEP_LEN                                    RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_CREL_STEP (RO) */
#define RBA_REG_MCAN_1_CREL_STEP_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_CREL_STEP_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_CREL_REL (RO) */
#define RBA_REG_MCAN_1_CREL_REL_POS                                        RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_1_CREL_REL_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_ENDN_ETV (RO) */
#define RBA_REG_MCAN_1_ENDN_ETV_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_ENDN_ETV_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_FBTP_FSJW (RW) */
#define RBA_REG_MCAN_1_FBTP_FSJW_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_FBTP_FSJW_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_FBTP_FTSEG2 (RW) */
#define RBA_REG_MCAN_1_FBTP_FTSEG2_POS                                     RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_FBTP_FTSEG2_LEN                                     RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_FBTP_FTSEG1 (RW) */
#define RBA_REG_MCAN_1_FBTP_FTSEG1_POS                                     RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_FBTP_FTSEG1_LEN                                     RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_FBTP_FBRP (RW) */
#define RBA_REG_MCAN_1_FBTP_FBRP_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_FBTP_FBRP_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_FBTP_TDC (RW) */
#define RBA_REG_MCAN_1_FBTP_TDC_POS                                        RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_1_FBTP_TDC_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_FBTP_TDCO (RW) */
#define RBA_REG_MCAN_1_FBTP_TDCO_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_FBTP_TDCO_LEN                                       RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_TEST_LBCK (RW) */
#define RBA_REG_MCAN_1_TEST_LBCK_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_TEST_LBCK_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TEST_TX (RW) */
#define RBA_REG_MCAN_1_TEST_TX_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_1_TEST_TX_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_TEST_RX (RO) */
#define RBA_REG_MCAN_1_TEST_RX_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_1_TEST_RX_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TEST_TDCV (RO) */
#define RBA_REG_MCAN_1_TEST_TDCV_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_TEST_TDCV_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RWD_WDC (RW) */
#define RBA_REG_MCAN_1_RWD_WDC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_RWD_WDC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_RWD_WDV (RO) */
#define RBA_REG_MCAN_1_RWD_WDV_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_RWD_WDV_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_CCCR_INIT (RW) */
#define RBA_REG_MCAN_1_CCCR_INIT_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_CCCR_INIT_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_CCE (RW) */
#define RBA_REG_MCAN_1_CCCR_CCE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_CCCR_CCE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_ASM (RW) */
#define RBA_REG_MCAN_1_CCCR_ASM_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_CCCR_ASM_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_CSA (RO) */
#define RBA_REG_MCAN_1_CCCR_CSA_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_1_CCCR_CSA_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_CSR (RW) */
#define RBA_REG_MCAN_1_CCCR_CSR_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_CCCR_CSR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_MON (RW) */
#define RBA_REG_MCAN_1_CCCR_MON_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_1_CCCR_MON_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_DAR (RW) */
#define RBA_REG_MCAN_1_CCCR_DAR_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_1_CCCR_DAR_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_TEST (RW) */
#define RBA_REG_MCAN_1_CCCR_TEST_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_1_CCCR_TEST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_CME (RW) */
#define RBA_REG_MCAN_1_CCCR_CME_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_CCCR_CME_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_CCCR_CMR (RW) */
#define RBA_REG_MCAN_1_CCCR_CMR_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_1_CCCR_CMR_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_CCCR_FDO (RO) */
#define RBA_REG_MCAN_1_CCCR_FDO_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_1_CCCR_FDO_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_FDBS (RO) */
#define RBA_REG_MCAN_1_CCCR_FDBS_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_1_CCCR_FDBS_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_CCCR_TXP (RW) */
#define RBA_REG_MCAN_1_CCCR_TXP_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_1_CCCR_TXP_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_BTP_SJW (RW) */
#define RBA_REG_MCAN_1_BTP_SJW_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_BTP_SJW_LEN                                         RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_BTP_TSEG2 (RW) */
#define RBA_REG_MCAN_1_BTP_TSEG2_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_BTP_TSEG2_LEN                                       RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_BTP_TSEG1 (RW) */
#define RBA_REG_MCAN_1_BTP_TSEG1_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_BTP_TSEG1_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_BTP_BRP (RW) */
#define RBA_REG_MCAN_1_BTP_BRP_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_BTP_BRP_LEN                                         RBA_REG_MCAN_UL(10)

/* RBA_REG_MCAN_1_TSCC_TSS (RW) */
#define RBA_REG_MCAN_1_TSCC_TSS_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TSCC_TSS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_TSCC_TCP (RW) */
#define RBA_REG_MCAN_1_TSCC_TCP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_TSCC_TCP_LEN                                        RBA_REG_MCAN_UL(4)

/* RBA_REG_MCAN_1_TSCV_TSC (W1C) */
#define RBA_REG_MCAN_1_TSCV_TSC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TSCV_TSC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_1_TOCC_ETOC (RW) */
#define RBA_REG_MCAN_1_TOCC_ETOC_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TOCC_ETOC_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TOCC_TOS (RW) */
#define RBA_REG_MCAN_1_TOCC_TOS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_TOCC_TOS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_TOCC_TOP (RW) */
#define RBA_REG_MCAN_1_TOCC_TOP_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_TOCC_TOP_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_1_TOCV_TOC (W1C) */
#define RBA_REG_MCAN_1_TOCV_TOC_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TOCV_TOC_LEN                                        RBA_REG_MCAN_UL(16)

/* RBA_REG_MCAN_1_ECR_TEC (RO) */
#define RBA_REG_MCAN_1_ECR_TEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_ECR_TEC_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_ECR_REC (RO) */
#define RBA_REG_MCAN_1_ECR_REC_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_ECR_REC_LEN                                         RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_ECR_RP (RO) */
#define RBA_REG_MCAN_1_ECR_RP_POS                                          RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_1_ECR_RP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ECR_CEL (RO) */
#define RBA_REG_MCAN_1_ECR_CEL_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_ECR_CEL_LEN                                         RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_PSR_LEC (RO) */
#define RBA_REG_MCAN_1_PSR_LEC_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_PSR_LEC_LEN                                         RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_PSR_ACT (RO) */
#define RBA_REG_MCAN_1_PSR_ACT_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_1_PSR_ACT_LEN                                         RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_PSR_EP (RO) */
#define RBA_REG_MCAN_1_PSR_EP_POS                                          RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_1_PSR_EP_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_PSR_EW (RO) */
#define RBA_REG_MCAN_1_PSR_EW_POS                                          RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_1_PSR_EW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_PSR_BO (RO) */
#define RBA_REG_MCAN_1_PSR_BO_POS                                          RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_1_PSR_BO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_PSR_FLEC (RO) */
#define RBA_REG_MCAN_1_PSR_FLEC_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_PSR_FLEC_LEN                                        RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_PSR_RESI (RO) */
#define RBA_REG_MCAN_1_PSR_RESI_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_1_PSR_RESI_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_PSR_RBRS (RO) */
#define RBA_REG_MCAN_1_PSR_RBRS_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_1_PSR_RBRS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_PSR_REDL (RO) */
#define RBA_REG_MCAN_1_PSR_REDL_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_1_PSR_REDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF0N (W1C) */
#define RBA_REG_MCAN_1_IR_RF0N_POS                                         RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_IR_RF0N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF0W (W1C) */
#define RBA_REG_MCAN_1_IR_RF0W_POS                                         RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_IR_RF0W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF0F (W1C) */
#define RBA_REG_MCAN_1_IR_RF0F_POS                                         RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_IR_RF0F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF0L (W1C) */
#define RBA_REG_MCAN_1_IR_RF0L_POS                                         RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_1_IR_RF0L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF1N (W1C) */
#define RBA_REG_MCAN_1_IR_RF1N_POS                                         RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_IR_RF1N_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF1W (W1C) */
#define RBA_REG_MCAN_1_IR_RF1W_POS                                         RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_1_IR_RF1W_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF1F (W1C) */
#define RBA_REG_MCAN_1_IR_RF1F_POS                                         RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_1_IR_RF1F_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_RF1L (W1C) */
#define RBA_REG_MCAN_1_IR_RF1L_POS                                         RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_1_IR_RF1L_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_HPM (W1C) */
#define RBA_REG_MCAN_1_IR_HPM_POS                                          RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_IR_HPM_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TC (W1C) */
#define RBA_REG_MCAN_1_IR_TC_POS                                           RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_1_IR_TC_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TCF (W1C) */
#define RBA_REG_MCAN_1_IR_TCF_POS                                          RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_1_IR_TCF_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TFE (W1C) */
#define RBA_REG_MCAN_1_IR_TFE_POS                                          RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_1_IR_TFE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TEFN (W1C) */
#define RBA_REG_MCAN_1_IR_TEFN_POS                                         RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_1_IR_TEFN_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TEFW (W1C) */
#define RBA_REG_MCAN_1_IR_TEFW_POS                                         RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_1_IR_TEFW_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TEFF (W1C) */
#define RBA_REG_MCAN_1_IR_TEFF_POS                                         RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_1_IR_TEFF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TEFL (W1C) */
#define RBA_REG_MCAN_1_IR_TEFL_POS                                         RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_1_IR_TEFL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TSW (W1C) */
#define RBA_REG_MCAN_1_IR_TSW_POS                                          RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_IR_TSW_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_MRAF (W1C) */
#define RBA_REG_MCAN_1_IR_MRAF_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_1_IR_MRAF_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_TOO (W1C) */
#define RBA_REG_MCAN_1_IR_TOO_POS                                          RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_1_IR_TOO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_DRX (W1C) */
#define RBA_REG_MCAN_1_IR_DRX_POS                                          RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_1_IR_DRX_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_BEC (W1C) */
#define RBA_REG_MCAN_1_IR_BEC_POS                                          RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_1_IR_BEC_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_BEU (W1C) */
#define RBA_REG_MCAN_1_IR_BEU_POS                                          RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_1_IR_BEU_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_ELO (W1C) */
#define RBA_REG_MCAN_1_IR_ELO_POS                                          RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_1_IR_ELO_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_EP (W1C) */
#define RBA_REG_MCAN_1_IR_EP_POS                                           RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_1_IR_EP_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_EW (W1C) */
#define RBA_REG_MCAN_1_IR_EW_POS                                           RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_IR_EW_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_BO (W1C) */
#define RBA_REG_MCAN_1_IR_BO_POS                                           RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_1_IR_BO_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_WDI (W1C) */
#define RBA_REG_MCAN_1_IR_WDI_POS                                          RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_1_IR_WDI_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_CRCE (W1C) */
#define RBA_REG_MCAN_1_IR_CRCE_POS                                         RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_1_IR_CRCE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_BE (W1C) */
#define RBA_REG_MCAN_1_IR_BE_POS                                           RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_1_IR_BE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_ACKE (W1C) */
#define RBA_REG_MCAN_1_IR_ACKE_POS                                         RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_1_IR_ACKE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_FOE (W1C) */
#define RBA_REG_MCAN_1_IR_FOE_POS                                          RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_1_IR_FOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_STE (W1C) */
#define RBA_REG_MCAN_1_IR_STE_POS                                          RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_1_IR_STE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF0NE (RW) */
#define RBA_REG_MCAN_1_IE_RF0NE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_IE_RF0NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF0WE (RW) */
#define RBA_REG_MCAN_1_IE_RF0WE_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_IE_RF0WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF0FE (RW) */
#define RBA_REG_MCAN_1_IE_RF0FE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_IE_RF0FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF0LE (RW) */
#define RBA_REG_MCAN_1_IE_RF0LE_POS                                        RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_1_IE_RF0LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF1NE (RW) */
#define RBA_REG_MCAN_1_IE_RF1NE_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_IE_RF1NE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF1WE (RW) */
#define RBA_REG_MCAN_1_IE_RF1WE_POS                                        RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_1_IE_RF1WE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF1FE (RW) */
#define RBA_REG_MCAN_1_IE_RF1FE_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_1_IE_RF1FE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_RF1LE (RW) */
#define RBA_REG_MCAN_1_IE_RF1LE_POS                                        RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_1_IE_RF1LE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_HPME (RW) */
#define RBA_REG_MCAN_1_IE_HPME_POS                                         RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_IE_HPME_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TCE (RW) */
#define RBA_REG_MCAN_1_IE_TCE_POS                                          RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_1_IE_TCE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TCFE (RW) */
#define RBA_REG_MCAN_1_IE_TCFE_POS                                         RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_1_IE_TCFE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TFEE (RW) */
#define RBA_REG_MCAN_1_IE_TFEE_POS                                         RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_1_IE_TFEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TEFNE (RW) */
#define RBA_REG_MCAN_1_IE_TEFNE_POS                                        RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_1_IE_TEFNE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TEFWE (RW) */
#define RBA_REG_MCAN_1_IE_TEFWE_POS                                        RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_1_IE_TEFWE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TEFFE (RW) */
#define RBA_REG_MCAN_1_IE_TEFFE_POS                                        RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_1_IE_TEFFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TEFLE (RW) */
#define RBA_REG_MCAN_1_IE_TEFLE_POS                                        RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_1_IE_TEFLE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TSWE (RW) */
#define RBA_REG_MCAN_1_IE_TSWE_POS                                         RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_IE_TSWE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_MRAFE (RW) */
#define RBA_REG_MCAN_1_IE_MRAFE_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_1_IE_MRAFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_TOOE (RW) */
#define RBA_REG_MCAN_1_IE_TOOE_POS                                         RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_1_IE_TOOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_DRXE (RW) */
#define RBA_REG_MCAN_1_IE_DRXE_POS                                         RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_1_IE_DRXE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_BECE (RW) */
#define RBA_REG_MCAN_1_IE_BECE_POS                                         RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_1_IE_BECE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_BEUE (RW) */
#define RBA_REG_MCAN_1_IE_BEUE_POS                                         RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_1_IE_BEUE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_ELOE (RW) */
#define RBA_REG_MCAN_1_IE_ELOE_POS                                         RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_1_IE_ELOE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_EPE (RW) */
#define RBA_REG_MCAN_1_IE_EPE_POS                                          RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_1_IE_EPE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_EWE (RW) */
#define RBA_REG_MCAN_1_IE_EWE_POS                                          RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_IE_EWE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_BOE (RW) */
#define RBA_REG_MCAN_1_IE_BOE_POS                                          RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_1_IE_BOE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_WDIE (RW) */
#define RBA_REG_MCAN_1_IE_WDIE_POS                                         RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_1_IE_WDIE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_CRCEE (RW) */
#define RBA_REG_MCAN_1_IE_CRCEE_POS                                        RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_1_IE_CRCEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_BEE (RW) */
#define RBA_REG_MCAN_1_IE_BEE_POS                                          RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_1_IE_BEE_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_ACKEE (RW) */
#define RBA_REG_MCAN_1_IE_ACKEE_POS                                        RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_1_IE_ACKEE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_FOEE (RW) */
#define RBA_REG_MCAN_1_IE_FOEE_POS                                         RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_1_IE_FOEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_STEE (RW) */
#define RBA_REG_MCAN_1_IE_STEE_POS                                         RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_1_IE_STEE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF0NL (RW) */
#define RBA_REG_MCAN_1_ILS_RF0NL_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_ILS_RF0NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF0WL (RW) */
#define RBA_REG_MCAN_1_ILS_RF0WL_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_ILS_RF0WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF0FL (RW) */
#define RBA_REG_MCAN_1_ILS_RF0FL_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_ILS_RF0FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF0LL (RW) */
#define RBA_REG_MCAN_1_ILS_RF0LL_POS                                       RBA_REG_MCAN_UL(3)
#define RBA_REG_MCAN_1_ILS_RF0LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF1NL (RW) */
#define RBA_REG_MCAN_1_ILS_RF1NL_POS                                       RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_ILS_RF1NL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF1WL (RW) */
#define RBA_REG_MCAN_1_ILS_RF1WL_POS                                       RBA_REG_MCAN_UL(5)
#define RBA_REG_MCAN_1_ILS_RF1WL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF1FL (RW) */
#define RBA_REG_MCAN_1_ILS_RF1FL_POS                                       RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_1_ILS_RF1FL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_RF1LL (RW) */
#define RBA_REG_MCAN_1_ILS_RF1LL_POS                                       RBA_REG_MCAN_UL(7)
#define RBA_REG_MCAN_1_ILS_RF1LL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_HPML (RW) */
#define RBA_REG_MCAN_1_ILS_HPML_POS                                        RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_ILS_HPML_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TCL (RW) */
#define RBA_REG_MCAN_1_ILS_TCL_POS                                         RBA_REG_MCAN_UL(9)
#define RBA_REG_MCAN_1_ILS_TCL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TCFL (RW) */
#define RBA_REG_MCAN_1_ILS_TCFL_POS                                        RBA_REG_MCAN_UL(10)
#define RBA_REG_MCAN_1_ILS_TCFL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TFEL (RW) */
#define RBA_REG_MCAN_1_ILS_TFEL_POS                                        RBA_REG_MCAN_UL(11)
#define RBA_REG_MCAN_1_ILS_TFEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TEFNL (RW) */
#define RBA_REG_MCAN_1_ILS_TEFNL_POS                                       RBA_REG_MCAN_UL(12)
#define RBA_REG_MCAN_1_ILS_TEFNL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TEFWL (RW) */
#define RBA_REG_MCAN_1_ILS_TEFWL_POS                                       RBA_REG_MCAN_UL(13)
#define RBA_REG_MCAN_1_ILS_TEFWL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TEFFL (RW) */
#define RBA_REG_MCAN_1_ILS_TEFFL_POS                                       RBA_REG_MCAN_UL(14)
#define RBA_REG_MCAN_1_ILS_TEFFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TEFLL (RW) */
#define RBA_REG_MCAN_1_ILS_TEFLL_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_1_ILS_TEFLL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TSWL (RW) */
#define RBA_REG_MCAN_1_ILS_TSWL_POS                                        RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_ILS_TSWL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_MRAFL (RW) */
#define RBA_REG_MCAN_1_ILS_MRAFL_POS                                       RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_1_ILS_MRAFL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_TOOL (RW) */
#define RBA_REG_MCAN_1_ILS_TOOL_POS                                        RBA_REG_MCAN_UL(18)
#define RBA_REG_MCAN_1_ILS_TOOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_DRXL (RW) */
#define RBA_REG_MCAN_1_ILS_DRXL_POS                                        RBA_REG_MCAN_UL(19)
#define RBA_REG_MCAN_1_ILS_DRXL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_BECL (RW) */
#define RBA_REG_MCAN_1_ILS_BECL_POS                                        RBA_REG_MCAN_UL(20)
#define RBA_REG_MCAN_1_ILS_BECL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_BEUL (RW) */
#define RBA_REG_MCAN_1_ILS_BEUL_POS                                        RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_1_ILS_BEUL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_ELOL (RW) */
#define RBA_REG_MCAN_1_ILS_ELOL_POS                                        RBA_REG_MCAN_UL(22)
#define RBA_REG_MCAN_1_ILS_ELOL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_EPL (RW) */
#define RBA_REG_MCAN_1_ILS_EPL_POS                                         RBA_REG_MCAN_UL(23)
#define RBA_REG_MCAN_1_ILS_EPL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_EWL (RW) */
#define RBA_REG_MCAN_1_ILS_EWL_POS                                         RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_ILS_EWL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_BOL (RW) */
#define RBA_REG_MCAN_1_ILS_BOL_POS                                         RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_1_ILS_BOL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_WDIL (RW) */
#define RBA_REG_MCAN_1_ILS_WDIL_POS                                        RBA_REG_MCAN_UL(26)
#define RBA_REG_MCAN_1_ILS_WDIL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_CRCEL (RW) */
#define RBA_REG_MCAN_1_ILS_CRCEL_POS                                       RBA_REG_MCAN_UL(27)
#define RBA_REG_MCAN_1_ILS_CRCEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_BEL (RW) */
#define RBA_REG_MCAN_1_ILS_BEL_POS                                         RBA_REG_MCAN_UL(28)
#define RBA_REG_MCAN_1_ILS_BEL_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_ACKEL (RW) */
#define RBA_REG_MCAN_1_ILS_ACKEL_POS                                       RBA_REG_MCAN_UL(29)
#define RBA_REG_MCAN_1_ILS_ACKEL_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_FOEL (RW) */
#define RBA_REG_MCAN_1_ILS_FOEL_POS                                        RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_1_ILS_FOEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILS_STEL (RW) */
#define RBA_REG_MCAN_1_ILS_STEL_POS                                        RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_1_ILS_STEL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILE_EINT0 (RW) */
#define RBA_REG_MCAN_1_ILE_EINT0_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_ILE_EINT0_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_ILE_EINT1 (RW) */
#define RBA_REG_MCAN_1_ILE_EINT1_POS                                       RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_ILE_EINT1_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_GFC_RRFE (RW) */
#define RBA_REG_MCAN_1_GFC_RRFE_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_GFC_RRFE_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_GFC_RRFS (RW) */
#define RBA_REG_MCAN_1_GFC_RRFS_POS                                        RBA_REG_MCAN_UL(1)
#define RBA_REG_MCAN_1_GFC_RRFS_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_GFC_ANFE (RW) */
#define RBA_REG_MCAN_1_GFC_ANFE_POS                                        RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_GFC_ANFE_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_GFC_ANFS (RW) */
#define RBA_REG_MCAN_1_GFC_ANFS_POS                                        RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_GFC_ANFS_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_SIDFC_FLSSA (RW) */
#define RBA_REG_MCAN_1_SIDFC_FLSSA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_SIDFC_FLSSA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_SIDFC_LSS (RW) */
#define RBA_REG_MCAN_1_SIDFC_LSS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_SIDFC_LSS_LEN                                       RBA_REG_MCAN_UL(8)

/* RBA_REG_MCAN_1_XIDFC_FLESA (RW) */
#define RBA_REG_MCAN_1_XIDFC_FLESA_POS                                     RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_XIDFC_FLESA_LEN                                     RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_XIDFC_LSE (RW) */
#define RBA_REG_MCAN_1_XIDFC_LSE_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_XIDFC_LSE_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_XIDAM_EIDM (RW) */
#define RBA_REG_MCAN_1_XIDAM_EIDM_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_XIDAM_EIDM_LEN                                      RBA_REG_MCAN_UL(29)

/* RBA_REG_MCAN_1_HPMS_BIDX (RO) */
#define RBA_REG_MCAN_1_HPMS_BIDX_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_HPMS_BIDX_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_HPMS_MSI (RO) */
#define RBA_REG_MCAN_1_HPMS_MSI_POS                                        RBA_REG_MCAN_UL(6)
#define RBA_REG_MCAN_1_HPMS_MSI_LEN                                        RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_HPMS_FIDX (RO) */
#define RBA_REG_MCAN_1_HPMS_FIDX_POS                                       RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_HPMS_FIDX_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_HPMS_FLST (RO) */
#define RBA_REG_MCAN_1_HPMS_FLST_POS                                       RBA_REG_MCAN_UL(15)
#define RBA_REG_MCAN_1_HPMS_FLST_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_NDAT1_ND (RW) */
#define RBA_REG_MCAN_1_NDAT1_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_NDAT1_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_NDAT2_ND (RW) */
#define RBA_REG_MCAN_1_NDAT2_ND_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_NDAT2_ND_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_RXF0C_F0SA (RW) */
#define RBA_REG_MCAN_1_RXF0C_F0SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_RXF0C_F0SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_RXF0C_F0S (RW) */
#define RBA_REG_MCAN_1_RXF0C_F0S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_RXF0C_F0S_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXF0C_F0WM (RW) */
#define RBA_REG_MCAN_1_RXF0C_F0WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_RXF0C_F0WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_RXF0C_F0OM (RO) */
#define RBA_REG_MCAN_1_RXF0C_F0OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_1_RXF0C_F0OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_RXF0S_F0FL (RO) */
#define RBA_REG_MCAN_1_RXF0S_F0FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_RXF0S_F0FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_RXF0S_F0GI (RO) */
#define RBA_REG_MCAN_1_RXF0S_F0GI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_RXF0S_F0GI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXF0S_F0PI (RO) */
#define RBA_REG_MCAN_1_RXF0S_F0PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_RXF0S_F0PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXF0S_F0F (RO) */
#define RBA_REG_MCAN_1_RXF0S_F0F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_RXF0S_F0F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_RXF0S_RF0L (RO) */
#define RBA_REG_MCAN_1_RXF0S_RF0L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_1_RXF0S_RF0L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_RXF0A_F0AI (RW) */
#define RBA_REG_MCAN_1_RXF0A_F0AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_RXF0A_F0AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXBC_RBSA (RW) */
#define RBA_REG_MCAN_1_RXBC_RBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_RXBC_RBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_RXF1C_F1SA (RW) */
#define RBA_REG_MCAN_1_RXF1C_F1SA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_RXF1C_F1SA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_RXF1C_F1S (RW) */
#define RBA_REG_MCAN_1_RXF1C_F1S_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_RXF1C_F1S_LEN                                       RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_RXF1C_F1WM (RW) */
#define RBA_REG_MCAN_1_RXF1C_F1WM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_RXF1C_F1WM_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_RXF1C_F1OM (RW) */
#define RBA_REG_MCAN_1_RXF1C_F1OM_POS                                      RBA_REG_MCAN_UL(31)
#define RBA_REG_MCAN_1_RXF1C_F1OM_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_RXF1S_F1FL (RO) */
#define RBA_REG_MCAN_1_RXF1S_F1FL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_RXF1S_F1FL_LEN                                      RBA_REG_MCAN_UL(7)

/* RBA_REG_MCAN_1_RXF1S_F1G1 (RO) */
#define RBA_REG_MCAN_1_RXF1S_F1G1_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_RXF1S_F1G1_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXF1S_F1PI (RO) */
#define RBA_REG_MCAN_1_RXF1S_F1PI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_RXF1S_F1PI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXF1S_F1F (RO) */
#define RBA_REG_MCAN_1_RXF1S_F1F_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_RXF1S_F1F_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_RXF1S_RF1L (RO) */
#define RBA_REG_MCAN_1_RXF1S_RF1L_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_1_RXF1S_RF1L_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_RXF1S_DMS (RW) */
#define RBA_REG_MCAN_1_RXF1S_DMS_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_1_RXF1S_DMS_LEN                                       RBA_REG_MCAN_UL(2)

/* RBA_REG_MCAN_1_RXF1A_F1AI (RW) */
#define RBA_REG_MCAN_1_RXF1A_F1AI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_RXF1A_F1AI_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_RXESC_F0DS (RW) */
#define RBA_REG_MCAN_1_RXESC_F0DS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_RXESC_F0DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_RXESC_F1DS (RW) */
#define RBA_REG_MCAN_1_RXESC_F1DS_POS                                      RBA_REG_MCAN_UL(4)
#define RBA_REG_MCAN_1_RXESC_F1DS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_RXESC_RBDS (RW) */
#define RBA_REG_MCAN_1_RXESC_RBDS_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_RXESC_RBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_TXBC_TBSA (RW) */
#define RBA_REG_MCAN_1_TXBC_TBSA_POS                                       RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_TXBC_TBSA_LEN                                       RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_TXBC_NDTB (RW) */
#define RBA_REG_MCAN_1_TXBC_NDTB_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_TXBC_NDTB_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_TXBC_TQFS (RW) */
#define RBA_REG_MCAN_1_TXBC_TQFS_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_TXBC_TQFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_TXBC_TQFM (RW) */
#define RBA_REG_MCAN_1_TXBC_TQFM_POS                                       RBA_REG_MCAN_UL(30)
#define RBA_REG_MCAN_1_TXBC_TQFM_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TXFQS_TFFL (RO) */
#define RBA_REG_MCAN_1_TXFQS_TFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXFQS_TFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_TXFQS_TFGI (RO) */
#define RBA_REG_MCAN_1_TXFQS_TFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_TXFQS_TFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_TXFQS_TFQPI (RO) */
#define RBA_REG_MCAN_1_TXFQS_TFQPI_POS                                     RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_TXFQS_TFQPI_LEN                                     RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_TXFQS_TFQF (RO) */
#define RBA_REG_MCAN_1_TXFQS_TFQF_POS                                      RBA_REG_MCAN_UL(21)
#define RBA_REG_MCAN_1_TXFQS_TFQF_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TXESC_TBDS (RW) */
#define RBA_REG_MCAN_1_TXESC_TBDS_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXESC_TBDS_LEN                                      RBA_REG_MCAN_UL(3)

/* RBA_REG_MCAN_1_TXBRP_TRP (RO) */
#define RBA_REG_MCAN_1_TXBRP_TRP_POS                                       RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBRP_TRP_LEN                                       RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXBAR_AR (RW) */
#define RBA_REG_MCAN_1_TXBAR_AR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBAR_AR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXBCR_CR (RW) */
#define RBA_REG_MCAN_1_TXBCR_CR_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBCR_CR_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXBTO_TO (RO) */
#define RBA_REG_MCAN_1_TXBTO_TO_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBTO_TO_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXBCF_CF (RO) */
#define RBA_REG_MCAN_1_TXBCF_CF_POS                                        RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBCF_CF_LEN                                        RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXBTIE_TIE (RW) */
#define RBA_REG_MCAN_1_TXBTIE_TIE_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBTIE_TIE_LEN                                      RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXBCIE_CFIE (RW) */
#define RBA_REG_MCAN_1_TXBCIE_CFIE_POS                                     RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXBCIE_CFIE_LEN                                     RBA_REG_MCAN_UL(32)

/* RBA_REG_MCAN_1_TXEFC_EFSA (RW) */
#define RBA_REG_MCAN_1_TXEFC_EFSA_POS                                      RBA_REG_MCAN_UL(2)
#define RBA_REG_MCAN_1_TXEFC_EFSA_LEN                                      RBA_REG_MCAN_UL(14)

/* RBA_REG_MCAN_1_TXEFC_EFS (RW) */
#define RBA_REG_MCAN_1_TXEFC_EFS_POS                                       RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_TXEFC_EFS_LEN                                       RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_TXEFC_EFWM (RW) */
#define RBA_REG_MCAN_1_TXEFC_EFWM_POS                                      RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_TXEFC_EFWM_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_TXEFS_EFFL (RO) */
#define RBA_REG_MCAN_1_TXEFS_EFFL_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXEFS_EFFL_LEN                                      RBA_REG_MCAN_UL(6)

/* RBA_REG_MCAN_1_TXEFS_EFGI (RO) */
#define RBA_REG_MCAN_1_TXEFS_EFGI_POS                                      RBA_REG_MCAN_UL(8)
#define RBA_REG_MCAN_1_TXEFS_EFGI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_TXEFS_EFPI (RO) */
#define RBA_REG_MCAN_1_TXEFS_EFPI_POS                                      RBA_REG_MCAN_UL(16)
#define RBA_REG_MCAN_1_TXEFS_EFPI_LEN                                      RBA_REG_MCAN_UL(5)

/* RBA_REG_MCAN_1_TXEFS_EFF (RO) */
#define RBA_REG_MCAN_1_TXEFS_EFF_POS                                       RBA_REG_MCAN_UL(24)
#define RBA_REG_MCAN_1_TXEFS_EFF_LEN                                       RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TXEFS_TEFL (RO) */
#define RBA_REG_MCAN_1_TXEFS_TEFL_POS                                      RBA_REG_MCAN_UL(25)
#define RBA_REG_MCAN_1_TXEFS_TEFL_LEN                                      RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_TXEFA_EFAI (RW) */
#define RBA_REG_MCAN_1_TXEFA_EFAI_POS                                      RBA_REG_MCAN_UL(0)
#define RBA_REG_MCAN_1_TXEFA_EFAI_LEN                                      RBA_REG_MCAN_UL(5)

/* Compatibility macros */

/* RBA_REG_MCAN_IR_UMD (W1C) */
#define RBA_REG_MCAN_IR_UMD_POS                                            RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_IR_UMD_LEN                                            RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_IE_UMDE (RW) */
#define RBA_REG_MCAN_IE_UMDE_POS                                           RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_IE_UMDE_LEN                                           RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_ILS_UMDL (RW) */
#define RBA_REG_MCAN_ILS_UMDL_POS                                          RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_ILS_UMDL_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IR_UMD (W1C) */
#define RBA_REG_MCAN_1_IR_UMD_POS                                          RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_1_IR_UMD_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_1_IE_UMDE (RW) */
#define RBA_REG_MCAN_1_IE_UMDE_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_1_IE_UMDE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_UMDL (RW) */
#define RBA_REG_MCAN_2_ILS_UMDL_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_ILS_UMDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IR_UMD (W1C) */
#define RBA_REG_MCAN_2_IR_UMD_POS                                          RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_IR_UMD_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_IE_UMDE (RW) */
#define RBA_REG_MCAN_2_IE_UMDE_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_IE_UMDE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_2_ILS_UMDL (RW) */
#define RBA_REG_MCAN_2_ILS_UMDL_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_2_ILS_UMDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IR_UMD (W1C) */
#define RBA_REG_MCAN_3_IR_UMD_POS                                          RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_3_IR_UMD_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_IE_UMDE (RW) */
#define RBA_REG_MCAN_3_IE_UMDE_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_3_IE_UMDE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_3_ILS_UMDL (RW) */
#define RBA_REG_MCAN_3_ILS_UMDL_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_3_ILS_UMDL_LEN                                        RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IR_UMD (W1C) */
#define RBA_REG_MCAN_4_IR_UMD_POS                                          RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_4_IR_UMD_LEN                                          RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_IE_UMDE (RW) */
#define RBA_REG_MCAN_4_IE_UMDE_POS                                         RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_4_IE_UMDE_LEN                                         RBA_REG_MCAN_UL(1)

/* RBA_REG_MCAN_4_ILS_UMDL (RW) */
#define RBA_REG_MCAN_4_ILS_UMDL_POS                                        RBA_REG_MCAN_UL(17)
#define RBA_REG_MCAN_4_ILS_UMDL_LEN                                        RBA_REG_MCAN_UL(1)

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
