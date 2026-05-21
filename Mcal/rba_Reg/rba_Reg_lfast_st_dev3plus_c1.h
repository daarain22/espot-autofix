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

#ifndef RBA_LFAST_ST_DEV3PLUS_C1_H
#define RBA_LFAST_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_LFAST_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module LFAST on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 MCR;                                             //[0xFBFD8000] : LFAST Mode Configuration Register
    volatile uint32 SCR;                                             //[0xFBFD8004] : LFAST Speed Control Register
    volatile uint32 COCR;                                            //[0xFBFD8008] : LFAST Correlator Control Register
    volatile uint32 TMCR;                                            //[0xFBFD800C] : LFAST Test Mode Control Register
    volatile uint32 ALCR;                                            //[0xFBFD8010] : LFAST Auto Loopback Control Register
    volatile uint32 RCDCR;                                           //[0xFBFD8014] : LFAST Rate Change Delay Control Register
    volatile uint32 SLCR;                                            //[0xFBFD8018] : LFAST Wakeup Delay Control Register
    volatile uint32 ICR;                                             //[0xFBFD801C] : LFAST ICLC Control Register
    volatile uint32 PICR;                                            //[0xFBFD8020] : LFAST Ping Control Register
    volatile uint32 RESERVED0[2];                                    //[0xFBFD8024...0xFBFD802B] : reserved space
    volatile uint32 RFCR;                                            //[0xFBFD802C] : LFAST Rx FIFO CTS Control Register
    volatile uint32 TIER;                                            //[0xFBFD8030] : LFAST Tx Interrupt Enable Register
    volatile uint32 RIER;                                            //[0xFBFD8034] : LFAST Rx Interrupt Enable Register
    volatile uint32 RIIER;                                           //[0xFBFD8038] : LFAST Rx ICLC Interrupt Enable Register
    volatile uint32 PLLCR;                                           //[0xFBFD803C] : LFAST PLL Control Register
    volatile uint32 LCR;                                             //[0xFBFD8040] : LFAST LVDS Control Register
    volatile uint32 UNSTCR;                                          //[0xFBFD8044] : LFAST Unsolicited Tx Control Register
    volatile uint32 UNSTDR8;                                         //[0xFBFD8048] : LFAST Unsolicited Tx Data Registers 8
    volatile uint32 UNSTDR7;                                         //[0xFBFD804C] : LFAST Unsolicited Tx Data Registers 7
    volatile uint32 UNSTDR6;                                         //[0xFBFD8050] : LFAST Unsolicited Tx Data Registers 6
    volatile uint32 UNSTDR5;                                         //[0xFBFD8054] : LFAST Unsolicited Tx Data Registers 5
    volatile uint32 UNSTDR4;                                         //[0xFBFD8058] : LFAST Unsolicited Tx Data Registers 4
    volatile uint32 UNSTDR3;                                         //[0xFBFD805C] : LFAST Unsolicited Tx Data Registers 3
    volatile uint32 UNSTDR2;                                         //[0xFBFD8060] : LFAST Unsolicited Tx Data Registers 2
    volatile uint32 UNSTDR1;                                         //[0xFBFD8064] : LFAST Unsolicited Tx Data Registers 1
    volatile uint32 UNSTDR0;                                         //[0xFBFD8068] : LFAST Unsolicited Tx Data Registers 0
    volatile uint32 RESERVED1[5];                                    //[0xFBFD806C...0xFBFD807F] : reserved space
    volatile uint32 GSR;                                             //[0xFBFD8080] : LFAST Global Status Register
    volatile uint32 PISR;                                            //[0xFBFD8084] : LFAST Ping Status Register
    volatile uint32 RESERVED2[3];                                    //[0xFBFD8088...0xFBFD8093] : reserved space
    volatile uint32 DFSR;                                            //[0xFBFD8094] : LFAST Data Frame Status Register
    volatile uint32 TISR;                                            //[0xFBFD8098] : LFAST Tx Interrupt Status Register
    volatile uint32 RISR;                                            //[0xFBFD809C] : LFAST Rx Interrupt Status Register
    volatile uint32 RIISR;                                           //[0xFBFD80A0] : LFAST Rx ICLC Interrupt Status Register
    volatile uint32 PLLLSR;                                          //[0xFBFD80A4] : LFAST PLL and LVDS Status Register
    volatile uint32 UNSRSR;                                          //[0xFBFD80A8] : LFAST Unsolicited Rx Status Register
    volatile uint32 UNSRDR8;                                         //[0xFBFD80AC] : LFAST Unsolicited Rx Data Register 8
    volatile uint32 UNSRDR7;                                         //[0xFBFD80B0] : LFAST Unsolicited Rx Data Register 7
    volatile uint32 UNSRDR6;                                         //[0xFBFD80B4] : LFAST Unsolicited Rx Data Register 6
    volatile uint32 UNSRDR5;                                         //[0xFBFD80B8] : LFAST Unsolicited Rx Data Register 5
    volatile uint32 UNSRDR4;                                         //[0xFBFD80BC] : LFAST Unsolicited Rx Data Register 4
    volatile uint32 UNSRDR3;                                         //[0xFBFD80C0] : LFAST Unsolicited Rx Data Register 3
    volatile uint32 UNSRDR2;                                         //[0xFBFD80C4] : LFAST Unsolicited Rx Data Register 2
    volatile uint32 UNSRDR1;                                         //[0xFBFD80C8] : LFAST Unsolicited Rx Data Register 1
    volatile uint32 UNSRDR0;                                         //[0xFBFD80CC] : LFAST Unsolicited Rx Data Register 0
} rba_Reg_LFAST_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_LFAST_tst LFAST_0        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LFAST_tst LFAST_1        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_LFAST_MCR_DATAEN (RW) */
#define RBA_REG_LFAST_MCR_DATAEN_POS                                       RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_MCR_DATAEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_DRFRST (RW) */
#define RBA_REG_LFAST_MCR_DRFRST_POS                                       RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_MCR_DRFRST_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_CTSEN (RW) */
#define RBA_REG_LFAST_MCR_CTSEN_POS                                        RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_MCR_CTSEN_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_TXARBD (RW) */
#define RBA_REG_LFAST_MCR_TXARBD_POS                                       RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_MCR_TXARBD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_TXEN (RW) */
#define RBA_REG_LFAST_MCR_TXEN_POS                                         RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_MCR_TXEN_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_RXEN (RW) */
#define RBA_REG_LFAST_MCR_RXEN_POS                                         RBA_REG_LFAST_UL(14)
#define RBA_REG_LFAST_MCR_RXEN_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_DRFEN (RW) */
#define RBA_REG_LFAST_MCR_DRFEN_POS                                        RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_MCR_DRFEN_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_LSSEL (RW) */
#define RBA_REG_LFAST_MCR_LSSEL_POS                                        RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_MCR_LSSEL_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_IPGDBG (RW) */
#define RBA_REG_LFAST_MCR_IPGDBG_POS                                       RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_MCR_IPGDBG_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_MCR_MSEN (RW) */
#define RBA_REG_LFAST_MCR_MSEN_POS                                         RBA_REG_LFAST_UL(31)
#define RBA_REG_LFAST_MCR_MSEN_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_SCR_TDR (RW) */
#define RBA_REG_LFAST_SCR_TDR_POS                                          RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_SCR_TDR_LEN                                          RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_SCR_RDR (RW) */
#define RBA_REG_LFAST_SCR_RDR_POS                                          RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_SCR_RDR_LEN                                          RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_SCR_DRMD (RW) */
#define RBA_REG_LFAST_SCR_DRMD_POS                                         RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_SCR_DRMD_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_COCR_PHSSEL (RW) */
#define RBA_REG_LFAST_COCR_PHSSEL_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_COCR_PHSSEL_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_COCR_CORRTH (RW) */
#define RBA_REG_LFAST_COCR_CORRTH_POS                                      RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_COCR_CORRTH_LEN                                      RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_COCR_SMPSEL (RW) */
#define RBA_REG_LFAST_COCR_SMPSEL_POS                                      RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_COCR_SMPSEL_LEN                                      RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_TMCR_LPFRMTH (RW) */
#define RBA_REG_LFAST_TMCR_LPFRMTH_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_TMCR_LPFRMTH_LEN                                     RBA_REG_LFAST_UL(16)

/* RBA_REG_LFAST_TMCR_LPMOD (RW) */
#define RBA_REG_LFAST_TMCR_LPMOD_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_TMCR_LPMOD_LEN                                       RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_TMCR_LPON (RW) */
#define RBA_REG_LFAST_TMCR_LPON_POS                                        RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_TMCR_LPON_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TMCR_CLKTST (RW) */
#define RBA_REG_LFAST_TMCR_CLKTST_POS                                      RBA_REG_LFAST_UL(25)
#define RBA_REG_LFAST_TMCR_CLKTST_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_ALCR_LPFMCNT (RW) */
#define RBA_REG_LFAST_ALCR_LPFMCNT_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_ALCR_LPFMCNT_LEN                                     RBA_REG_LFAST_UL(16)

/* RBA_REG_LFAST_ALCR_LPCNTEN (RW) */
#define RBA_REG_LFAST_ALCR_LPCNTEN_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_ALCR_LPCNTEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RCDCR_DRCNT (RW) */
#define RBA_REG_LFAST_RCDCR_DRCNT_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_RCDCR_DRCNT_LEN                                      RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_SLCR_LWKCNT (RW) */
#define RBA_REG_LFAST_SLCR_LWKCNT_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_SLCR_LWKCNT_LEN                                      RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_SLCR_HWKCNT (RW) */
#define RBA_REG_LFAST_SLCR_HWKCNT_POS                                      RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_SLCR_HWKCNT_LEN                                      RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_SLCR_LSCNT (RW) */
#define RBA_REG_LFAST_SLCR_LSCNT_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_SLCR_LSCNT_LEN                                       RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_SLCR_HSCNT (RW) */
#define RBA_REG_LFAST_SLCR_HSCNT_POS                                       RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_SLCR_HSCNT_LEN                                       RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_ICR_ICLCPLD (RW) */
#define RBA_REG_LFAST_ICR_ICLCPLD_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_ICR_ICLCPLD_LEN                                      RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_ICR_SNDICLC (RW) */
#define RBA_REG_LFAST_ICR_SNDICLC_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_ICR_SNDICLC_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_ICR_ICLCSEQ (RW) */
#define RBA_REG_LFAST_ICR_ICLCSEQ_POS                                      RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_ICR_ICLCSEQ_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PICR_PNGPYLD (RW) */
#define RBA_REG_LFAST_PICR_PNGPYLD_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_PICR_PNGPYLD_LEN                                     RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_PICR_PNGAUTO (RW) */
#define RBA_REG_LFAST_PICR_PNGAUTO_POS                                     RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_PICR_PNGAUTO_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PICR_PNGREQ (RW) */
#define RBA_REG_LFAST_PICR_PNGREQ_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_PICR_PNGREQ_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RFCR_RCTSMN (RW) */
#define RBA_REG_LFAST_RFCR_RCTSMN_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_RFCR_RCTSMN_LEN                                      RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_RFCR_RCTSMX (RW) */
#define RBA_REG_LFAST_RFCR_RCTSMX_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_RFCR_RCTSMX_LEN                                      RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_TIER_TXDTIE (RW) */
#define RBA_REG_LFAST_TIER_TXDTIE_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_TIER_TXDTIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TIER_TXICLCIE (RW) */
#define RBA_REG_LFAST_TIER_TXICLCIE_POS                                    RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_TIER_TXICLCIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TIER_TXUNSIE (RW) */
#define RBA_REG_LFAST_TIER_TXUNSIE_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_TIER_TXUNSIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TIER_TXPNGIE (RW) */
#define RBA_REG_LFAST_TIER_TXPNGIE_POS                                     RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_TIER_TXPNGIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TIER_TXOVIE (RW) */
#define RBA_REG_LFAST_TIER_TXOVIE_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_TIER_TXOVIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TIER_TXIIE (RW) */
#define RBA_REG_LFAST_TIER_TXIIE_POS                                       RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_TIER_TXIIE_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXUNSIE (RW) */
#define RBA_REG_LFAST_RIER_RXUNSIE_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_RIER_RXUNSIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXDIE (RW) */
#define RBA_REG_LFAST_RIER_RXDIE_POS                                       RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_RIER_RXDIE_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXCTSIE (RW) */
#define RBA_REG_LFAST_RIER_RXCTSIE_POS                                     RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_RIER_RXCTSIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXLCEIE (RW) */
#define RBA_REG_LFAST_RIER_RXLCEIE_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_RIER_RXLCEIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXICIE (RW) */
#define RBA_REG_LFAST_RIER_RXICIE_POS                                      RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_RIER_RXICIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXSZIE (RW) */
#define RBA_REG_LFAST_RIER_RXSZIE_POS                                      RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_RIER_RXSZIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXOFIE (RW) */
#define RBA_REG_LFAST_RIER_RXOFIE_POS                                      RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_RIER_RXOFIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXUFIE (RW) */
#define RBA_REG_LFAST_RIER_RXUFIE_POS                                      RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_RIER_RXUFIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXMXIE (RW) */
#define RBA_REG_LFAST_RIER_RXMXIE_POS                                      RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_RIER_RXMXIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXMNIE (RW) */
#define RBA_REG_LFAST_RIER_RXMNIE_POS                                      RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_RIER_RXMNIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIER_RXUOIE (RW) */
#define RBA_REG_LFAST_RIER_RXUOIE_POS                                      RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_RIER_RXUOIE_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICPONIE (RW) */
#define RBA_REG_LFAST_RIIER_ICPONIE_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_RIIER_ICPONIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICPOFIE (RW) */
#define RBA_REG_LFAST_RIIER_ICPOFIE_POS                                    RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_RIIER_ICPOFIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICTSIE (RW) */
#define RBA_REG_LFAST_RIIER_ICTSIE_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_RIIER_ICTSIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICTFIE (RW) */
#define RBA_REG_LFAST_RIIER_ICTFIE_POS                                     RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_RIIER_ICTFIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICRSIE (RW) */
#define RBA_REG_LFAST_RIIER_ICRSIE_POS                                     RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_RIIER_ICRSIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICRFIE (RW) */
#define RBA_REG_LFAST_RIIER_ICRFIE_POS                                     RBA_REG_LFAST_UL(5)
#define RBA_REG_LFAST_RIIER_ICRFIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICTEIE (RW) */
#define RBA_REG_LFAST_RIIER_ICTEIE_POS                                     RBA_REG_LFAST_UL(6)
#define RBA_REG_LFAST_RIIER_ICTEIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICTDIE (RW) */
#define RBA_REG_LFAST_RIIER_ICTDIE_POS                                     RBA_REG_LFAST_UL(7)
#define RBA_REG_LFAST_RIIER_ICTDIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICCTIE (RW) */
#define RBA_REG_LFAST_RIIER_ICCTIE_POS                                     RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_RIIER_ICCTIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICLPIE (RW) */
#define RBA_REG_LFAST_RIIER_ICLPIE_POS                                     RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_RIIER_ICLPIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICTOIE (RW) */
#define RBA_REG_LFAST_RIIER_ICTOIE_POS                                     RBA_REG_LFAST_UL(10)
#define RBA_REG_LFAST_RIIER_ICTOIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICPRIE (RW) */
#define RBA_REG_LFAST_RIIER_ICPRIE_POS                                     RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_RIIER_ICPRIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICPSIE (RW) */
#define RBA_REG_LFAST_RIIER_ICPSIE_POS                                     RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_RIIER_ICPSIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIIER_ICPFIE (RW) */
#define RBA_REG_LFAST_RIIER_ICPFIE_POS                                     RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_RIIER_ICPFIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLCR_PREDIV (RW) */
#define RBA_REG_LFAST_PLLCR_PREDIV_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_PLLCR_PREDIV_LEN                                     RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_PLLCR_FBDIV (RW) */
#define RBA_REG_LFAST_PLLCR_FBDIV_POS                                      RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_PLLCR_FBDIV_LEN                                      RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_PLLCR_FDIVEN (RW) */
#define RBA_REG_LFAST_PLLCR_FDIVEN_POS                                     RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_PLLCR_FDIVEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLCR_PLCKCW (RW) */
#define RBA_REG_LFAST_PLLCR_PLCKCW_POS                                     RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_PLLCR_PLCKCW_LEN                                     RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_PLLCR_LPCFG (RW) */
#define RBA_REG_LFAST_PLLCR_LPCFG_POS                                      RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_PLLCR_LPCFG_LEN                                      RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_PLLCR_REFINV (RW) */
#define RBA_REG_LFAST_PLLCR_REFINV_POS                                     RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_PLLCR_REFINV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLCR_SWPON (RW) */
#define RBA_REG_LFAST_PLLCR_SWPON_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_PLLCR_SWPON_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLCR_SWPOFF (RW) */
#define RBA_REG_LFAST_PLLCR_SWPOFF_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_PLLCR_SWPOFF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLCR_IPTMOD (RW) */
#define RBA_REG_LFAST_PLLCR_IPTMOD_POS                                     RBA_REG_LFAST_UL(29)
#define RBA_REG_LFAST_PLLCR_IPTMOD_LEN                                     RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_LCR_LVCKP (RW) */
#define RBA_REG_LFAST_LCR_LVCKP_POS                                        RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_LCR_LVCKP_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_LVCKSS (RW) */
#define RBA_REG_LFAST_LCR_LVCKSS_POS                                       RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_LCR_LVCKSS_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_LVTXOP (RW) */
#define RBA_REG_LFAST_LCR_LVTXOP_POS                                       RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_LCR_LVTXOP_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_LVRXOP (RW) */
#define RBA_REG_LFAST_LCR_LVRXOP_POS                                       RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_LCR_LVRXOP_LEN                                       RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_LCR_LVLPEN (RO) */
#define RBA_REG_LFAST_LCR_LVLPEN_POS                                       RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_LCR_LVLPEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_LVRFEN (RW) */
#define RBA_REG_LFAST_LCR_LVRFEN_POS                                       RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_LCR_LVRFEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_TXCMUX (RW) */
#define RBA_REG_LFAST_LCR_TXCMUX_POS                                       RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_LCR_TXCMUX_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_LVTXOE (RW) */
#define RBA_REG_LFAST_LCR_LVTXOE_POS                                       RBA_REG_LFAST_UL(14)
#define RBA_REG_LFAST_LCR_LVTXOE_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_LVRXOFF (RW) */
#define RBA_REG_LFAST_LCR_LVRXOFF_POS                                      RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_LCR_LVRXOFF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWONLR (RW) */
#define RBA_REG_LFAST_LCR_SWONLR_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_LCR_SWONLR_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWOFFLR (RW) */
#define RBA_REG_LFAST_LCR_SWOFFLR_POS                                      RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_LCR_SWOFFLR_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWONLD (RW) */
#define RBA_REG_LFAST_LCR_SWONLD_POS                                       RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_LCR_SWONLD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWOFFLD (RW) */
#define RBA_REG_LFAST_LCR_SWOFFLD_POS                                      RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_LCR_SWOFFLD_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWSLPLR (RW) */
#define RBA_REG_LFAST_LCR_SWSLPLR_POS                                      RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_LCR_SWSLPLR_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWWKLR (RW) */
#define RBA_REG_LFAST_LCR_SWWKLR_POS                                       RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_LCR_SWWKLR_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWSLPLD (RW) */
#define RBA_REG_LFAST_LCR_SWSLPLD_POS                                      RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_LCR_SWSLPLD_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_LCR_SWWKLD (RW) */
#define RBA_REG_LFAST_LCR_SWWKLD_POS                                       RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_LCR_SWWKLD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_UNSTCR_UNSHDR (RW) */
#define RBA_REG_LFAST_UNSTCR_UNSHDR_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTCR_UNSHDR_LEN                                    RBA_REG_LFAST_UL(7)

/* RBA_REG_LFAST_UNSTCR_USNDRQ (RW) */
#define RBA_REG_LFAST_UNSTCR_USNDRQ_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_UNSTCR_USNDRQ_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_UNSTDRx_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDRx_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDRx_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR8_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR8_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR8_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR7_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR7_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR7_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR6_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR6_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR6_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR5_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR5_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR5_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR4_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR4_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR4_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR3_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR3_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR3_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR2_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR2_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR2_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR1_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR1_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR1_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSTDR0_UNTXD (RW) */
#define RBA_REG_LFAST_UNSTDR0_UNTXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSTDR0_UNTXD_LEN                                    RBA_REG_LFAST_UL(32)


/* RBA_REG_LFAST_GSR_LPCSDV (RO) */
#define RBA_REG_LFAST_GSR_LPCSDV_POS                                       RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_GSR_LPCSDV_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_LPCHDV (RO) */
#define RBA_REG_LFAST_GSR_LPCHDV_POS                                       RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_GSR_LPCHDV_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_LPCPDV (RO) */
#define RBA_REG_LFAST_GSR_LPCPDV_POS                                       RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_GSR_LPCPDV_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_LPFPDV (RO) */
#define RBA_REG_LFAST_GSR_LPFPDV_POS                                       RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_GSR_LPFPDV_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_LPTXDN (RO) */
#define RBA_REG_LFAST_GSR_LPTXDN_POS                                       RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_GSR_LPTXDN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_DRSM (RO) */
#define RBA_REG_LFAST_GSR_DRSM_POS                                         RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_GSR_DRSM_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_LDSM (RO) */
#define RBA_REG_LFAST_GSR_LDSM_POS                                         RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_GSR_LDSM_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_LRMD (RO) */
#define RBA_REG_LFAST_GSR_LRMD_POS                                         RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_GSR_LRMD_LEN                                         RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_GSR_DUALMD (RO) */
#define RBA_REG_LFAST_GSR_DUALMD_POS                                       RBA_REG_LFAST_UL(31)
#define RBA_REG_LFAST_GSR_DUALMD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PISR_RXPNGD (RO) */
#define RBA_REG_LFAST_PISR_RXPNGD_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_PISR_RXPNGD_LEN                                      RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_DFSR_TXFCNT (RO) */
#define RBA_REG_LFAST_DFSR_TXFCNT_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_DFSR_TXFCNT_LEN                                      RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_DFSR_TXDCNT (RO) */
#define RBA_REG_LFAST_DFSR_TXDCNT_POS                                      RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_DFSR_TXDCNT_LEN                                      RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_DFSR_RXFCNT (RO) */
#define RBA_REG_LFAST_DFSR_RXFCNT_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_DFSR_RXFCNT_LEN                                      RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_DFSR_RXDCNT (RO) */
#define RBA_REG_LFAST_DFSR_RXDCNT_POS                                      RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_DFSR_RXDCNT_LEN                                      RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_TISR_TXDTF (W1C) */
#define RBA_REG_LFAST_TISR_TXDTF_POS                                       RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_TISR_TXDTF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TISR_TXICLCF (W1C) */
#define RBA_REG_LFAST_TISR_TXICLCF_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_TISR_TXICLCF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TISR_TXUNSF (W1C) */
#define RBA_REG_LFAST_TISR_TXUNSF_POS                                      RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_TISR_TXUNSF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TISR_TXPNGF (W1C) */
#define RBA_REG_LFAST_TISR_TXPNGF_POS                                      RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_TISR_TXPNGF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TISR_TXOVF (W1C) */
#define RBA_REG_LFAST_TISR_TXOVF_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_TISR_TXOVF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_TISR_TXIEF (W1C) */
#define RBA_REG_LFAST_TISR_TXIEF_POS                                       RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_TISR_TXIEF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXUNSF (W1C) */
#define RBA_REG_LFAST_RISR_RXUNSF_POS                                      RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_RISR_RXUNSF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXDF (W1C) */
#define RBA_REG_LFAST_RISR_RXDF_POS                                        RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_RISR_RXDF_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXCTSF (W1C) */
#define RBA_REG_LFAST_RISR_RXCTSF_POS                                      RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_RISR_RXCTSF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXLCEF (W1C) */
#define RBA_REG_LFAST_RISR_RXLCEF_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_RISR_RXLCEF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXICF (W1C) */
#define RBA_REG_LFAST_RISR_RXICF_POS                                       RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_RISR_RXICF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXSZF (W1C) */
#define RBA_REG_LFAST_RISR_RXSZF_POS                                       RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_RISR_RXSZF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXOFF (W1C) */
#define RBA_REG_LFAST_RISR_RXOFF_POS                                       RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_RISR_RXOFF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXUFF (W1C) */
#define RBA_REG_LFAST_RISR_RXUFF_POS                                       RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_RISR_RXUFF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXMXF (W1C) */
#define RBA_REG_LFAST_RISR_RXMXF_POS                                       RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_RISR_RXMXF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXMNF (W1C) */
#define RBA_REG_LFAST_RISR_RXMNF_POS                                       RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_RISR_RXMNF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RISR_RXUOF (W1C) */
#define RBA_REG_LFAST_RISR_RXUOF_POS                                       RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_RISR_RXUOF_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICPONF (RW) */
#define RBA_REG_LFAST_RIISR_ICPONF_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_RIISR_ICPONF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICPOFF (RW) */
#define RBA_REG_LFAST_RIISR_ICPOFF_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_RIISR_ICPOFF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICTSF (RW) */
#define RBA_REG_LFAST_RIISR_ICTSF_POS                                      RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_RIISR_ICTSF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICTFF (RW) */
#define RBA_REG_LFAST_RIISR_ICTFF_POS                                      RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_RIISR_ICTFF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICRSF (RW) */
#define RBA_REG_LFAST_RIISR_ICRSF_POS                                      RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_RIISR_ICRSF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICRFF (RW) */
#define RBA_REG_LFAST_RIISR_ICRFF_POS                                      RBA_REG_LFAST_UL(5)
#define RBA_REG_LFAST_RIISR_ICRFF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICTEF (RW) */
#define RBA_REG_LFAST_RIISR_ICTEF_POS                                      RBA_REG_LFAST_UL(6)
#define RBA_REG_LFAST_RIISR_ICTEF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICTDF (RW) */
#define RBA_REG_LFAST_RIISR_ICTDF_POS                                      RBA_REG_LFAST_UL(7)
#define RBA_REG_LFAST_RIISR_ICTDF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICCTF (RW) */
#define RBA_REG_LFAST_RIISR_ICCTF_POS                                      RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_RIISR_ICCTF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICLPF (RW) */
#define RBA_REG_LFAST_RIISR_ICLPF_POS                                      RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_RIISR_ICLPF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICTOF (RW) */
#define RBA_REG_LFAST_RIISR_ICTOF_POS                                      RBA_REG_LFAST_UL(10)
#define RBA_REG_LFAST_RIISR_ICTOF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICPRF (RW) */
#define RBA_REG_LFAST_RIISR_ICPRF_POS                                      RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_RIISR_ICPRF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICPSF (RW) */
#define RBA_REG_LFAST_RIISR_ICPSF_POS                                      RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_RIISR_ICPSF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_RIISR_ICPFF (RW) */
#define RBA_REG_LFAST_RIISR_ICPFF_POS                                      RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_RIISR_ICPFF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLLSR_LRPDS (RO) */
#define RBA_REG_LFAST_PLLLSR_LRPDS_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_PLLLSR_LRPDS_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLLSR_LDPDS (RO) */
#define RBA_REG_LFAST_PLLLSR_LDPDS_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_PLLLSR_LDPDS_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLLSR_LDSLPS (RO) */
#define RBA_REG_LFAST_PLLLSR_LDSLPS_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_PLLLSR_LDSLPS_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLLSR_LRSLPS (RO) */
#define RBA_REG_LFAST_PLLLSR_LRSLPS_POS                                    RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_PLLLSR_LRSLPS_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLLSR_PLDCR (RO) */
#define RBA_REG_LFAST_PLLLSR_PLDCR_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_PLLLSR_PLDCR_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_PLLLSR_PLLDIS (RO) */
#define RBA_REG_LFAST_PLLLSR_PLLDIS_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_PLLLSR_PLLDIS_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_UNSRSR_URPCNT (RO) */
#define RBA_REG_LFAST_UNSRSR_URPCNT_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRSR_URPCNT_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_UNSRSR_URXDV (W1C) */
#define RBA_REG_LFAST_UNSRSR_URXDV_POS                                     RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_UNSRSR_URXDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_UNSRDRx_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDRx_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDRx_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR8_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR8_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR8_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR7_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR7_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR7_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR6_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR6_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR6_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR5_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR5_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR5_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR4_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR4_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR4_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR3_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR3_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR3_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR2_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR2_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR2_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR1_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR1_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR1_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_UNSRDR0_UNRXD (RO) */
#define RBA_REG_LFAST_UNSRDR0_UNRXD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_UNSRDR0_UNRXD_LEN                                    RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_MCR_DATAEN (RW) */
#define RBA_REG_LFAST_0_MCR_DATAEN_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_MCR_DATAEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_DRFRST (RW) */
#define RBA_REG_LFAST_0_MCR_DRFRST_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_MCR_DRFRST_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_CTSEN (RW) */
#define RBA_REG_LFAST_0_MCR_CTSEN_POS                                      RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_MCR_CTSEN_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_TXARBD (RW) */
#define RBA_REG_LFAST_0_MCR_TXARBD_POS                                     RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_0_MCR_TXARBD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_TXEN (RW) */
#define RBA_REG_LFAST_0_MCR_TXEN_POS                                       RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_0_MCR_TXEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_RXEN (RW) */
#define RBA_REG_LFAST_0_MCR_RXEN_POS                                       RBA_REG_LFAST_UL(14)
#define RBA_REG_LFAST_0_MCR_RXEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_DRFEN (RW) */
#define RBA_REG_LFAST_0_MCR_DRFEN_POS                                      RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_0_MCR_DRFEN_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_LSSEL (RW) */
#define RBA_REG_LFAST_0_MCR_LSSEL_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_MCR_LSSEL_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_IPGDBG (RW) */
#define RBA_REG_LFAST_0_MCR_IPGDBG_POS                                     RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_0_MCR_IPGDBG_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_MCR_MSEN (RW) */
#define RBA_REG_LFAST_0_MCR_MSEN_POS                                       RBA_REG_LFAST_UL(31)
#define RBA_REG_LFAST_0_MCR_MSEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_SCR_TDR (RW) */
#define RBA_REG_LFAST_0_SCR_TDR_POS                                        RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_SCR_TDR_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_SCR_RDR (RW) */
#define RBA_REG_LFAST_0_SCR_RDR_POS                                        RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_SCR_RDR_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_SCR_DRMD (RW) */
#define RBA_REG_LFAST_0_SCR_DRMD_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_SCR_DRMD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_COCR_PHSSEL (RW) */
#define RBA_REG_LFAST_0_COCR_PHSSEL_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_COCR_PHSSEL_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_COCR_CORRTH (RW) */
#define RBA_REG_LFAST_0_COCR_CORRTH_POS                                    RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_COCR_CORRTH_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_COCR_SMPSEL (RW) */
#define RBA_REG_LFAST_0_COCR_SMPSEL_POS                                    RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_0_COCR_SMPSEL_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_0_TMCR_LPFRMTH (RW) */
#define RBA_REG_LFAST_0_TMCR_LPFRMTH_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_TMCR_LPFRMTH_LEN                                   RBA_REG_LFAST_UL(16)

/* RBA_REG_LFAST_0_TMCR_LPMOD (RW) */
#define RBA_REG_LFAST_0_TMCR_LPMOD_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_TMCR_LPMOD_LEN                                     RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_TMCR_LPON (RW) */
#define RBA_REG_LFAST_0_TMCR_LPON_POS                                      RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_0_TMCR_LPON_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TMCR_CLKTST (RW) */
#define RBA_REG_LFAST_0_TMCR_CLKTST_POS                                    RBA_REG_LFAST_UL(25)
#define RBA_REG_LFAST_0_TMCR_CLKTST_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_ALCR_LPFMCNT (RW) */
#define RBA_REG_LFAST_0_ALCR_LPFMCNT_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_ALCR_LPFMCNT_LEN                                   RBA_REG_LFAST_UL(16)

/* RBA_REG_LFAST_0_ALCR_LPCNTEN (RW) */
#define RBA_REG_LFAST_0_ALCR_LPCNTEN_POS                                   RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_ALCR_LPCNTEN_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RCDCR_DRCNT (RW) */
#define RBA_REG_LFAST_0_RCDCR_DRCNT_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_RCDCR_DRCNT_LEN                                    RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_0_SLCR_LWKCNT (RW) */
#define RBA_REG_LFAST_0_SLCR_LWKCNT_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_SLCR_LWKCNT_LEN                                    RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_0_SLCR_HWKCNT (RW) */
#define RBA_REG_LFAST_0_SLCR_HWKCNT_POS                                    RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_SLCR_HWKCNT_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_0_SLCR_LSCNT (RW) */
#define RBA_REG_LFAST_0_SLCR_LSCNT_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_SLCR_LSCNT_LEN                                     RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_0_SLCR_HSCNT (RW) */
#define RBA_REG_LFAST_0_SLCR_HSCNT_POS                                     RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_0_SLCR_HSCNT_LEN                                     RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_0_ICR_ICLCPLD (RW) */
#define RBA_REG_LFAST_0_ICR_ICLCPLD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_ICR_ICLCPLD_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_0_ICR_SNDICLC (RW) */
#define RBA_REG_LFAST_0_ICR_SNDICLC_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_ICR_SNDICLC_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_ICR_ICLCSEQ (RW) */
#define RBA_REG_LFAST_0_ICR_ICLCSEQ_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_ICR_ICLCSEQ_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PICR_PNGPYLD (RW) */
#define RBA_REG_LFAST_0_PICR_PNGPYLD_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_PICR_PNGPYLD_LEN                                   RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_0_PICR_PNGAUTO (RW) */
#define RBA_REG_LFAST_0_PICR_PNGAUTO_POS                                   RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_0_PICR_PNGAUTO_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PICR_PNGREQ (RW) */
#define RBA_REG_LFAST_0_PICR_PNGREQ_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_PICR_PNGREQ_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RFCR_RCTSMN (RW) */
#define RBA_REG_LFAST_0_RFCR_RCTSMN_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_RFCR_RCTSMN_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_0_RFCR_RCTSMX (RW) */
#define RBA_REG_LFAST_0_RFCR_RCTSMX_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_RFCR_RCTSMX_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_0_TIER_TXDTIE (RW) */
#define RBA_REG_LFAST_0_TIER_TXDTIE_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_TIER_TXDTIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TIER_TXICLCIE (RW) */
#define RBA_REG_LFAST_0_TIER_TXICLCIE_POS                                  RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_TIER_TXICLCIE_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TIER_TXUNSIE (RW) */
#define RBA_REG_LFAST_0_TIER_TXUNSIE_POS                                   RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_TIER_TXUNSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TIER_TXPNGIE (RW) */
#define RBA_REG_LFAST_0_TIER_TXPNGIE_POS                                   RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_0_TIER_TXPNGIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TIER_TXOVIE (RW) */
#define RBA_REG_LFAST_0_TIER_TXOVIE_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_TIER_TXOVIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TIER_TXIIE (RW) */
#define RBA_REG_LFAST_0_TIER_TXIIE_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_TIER_TXIIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXUNSIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXUNSIE_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_RIER_RXUNSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXDIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXDIE_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_RIER_RXDIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXCTSIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXCTSIE_POS                                   RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_RIER_RXCTSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXLCEIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXLCEIE_POS                                   RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_RIER_RXLCEIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXICIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXICIE_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_RIER_RXICIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXSZIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXSZIE_POS                                    RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_0_RIER_RXSZIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXOFIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXOFIE_POS                                    RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_0_RIER_RXOFIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXUFIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXUFIE_POS                                    RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_0_RIER_RXUFIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXMXIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXMXIE_POS                                    RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_0_RIER_RXMXIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXMNIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXMNIE_POS                                    RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_0_RIER_RXMNIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIER_RXUOIE (RW) */
#define RBA_REG_LFAST_0_RIER_RXUOIE_POS                                    RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_0_RIER_RXUOIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICPONIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICPONIE_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_RIIER_ICPONIE_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICPOFIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICPOFIE_POS                                  RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_RIIER_ICPOFIE_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICTSIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICTSIE_POS                                   RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_RIIER_ICTSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICTFIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICTFIE_POS                                   RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_RIIER_ICTFIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICRSIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICRSIE_POS                                   RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_0_RIIER_ICRSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICRFIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICRFIE_POS                                   RBA_REG_LFAST_UL(5)
#define RBA_REG_LFAST_0_RIIER_ICRFIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICTEIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICTEIE_POS                                   RBA_REG_LFAST_UL(6)
#define RBA_REG_LFAST_0_RIIER_ICTEIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICTDIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICTDIE_POS                                   RBA_REG_LFAST_UL(7)
#define RBA_REG_LFAST_0_RIIER_ICTDIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICCTIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICCTIE_POS                                   RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_RIIER_ICCTIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICLPIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICLPIE_POS                                   RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_0_RIIER_ICLPIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICTOIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICTOIE_POS                                   RBA_REG_LFAST_UL(10)
#define RBA_REG_LFAST_0_RIIER_ICTOIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICPRIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICPRIE_POS                                   RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_0_RIIER_ICPRIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICPSIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICPSIE_POS                                   RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_0_RIIER_ICPSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIIER_ICPFIE (RW) */
#define RBA_REG_LFAST_0_RIIER_ICPFIE_POS                                   RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_0_RIIER_ICPFIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLCR_PREDIV (RW) */
#define RBA_REG_LFAST_0_PLLCR_PREDIV_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_PLLCR_PREDIV_LEN                                   RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_0_PLLCR_FBDIV (RW) */
#define RBA_REG_LFAST_0_PLLCR_FBDIV_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_PLLCR_FBDIV_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_0_PLLCR_FDIVEN (RW) */
#define RBA_REG_LFAST_0_PLLCR_FDIVEN_POS                                   RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_PLLCR_FDIVEN_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLCR_PLCKCW (RW) */
#define RBA_REG_LFAST_0_PLLCR_PLCKCW_POS                                   RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_0_PLLCR_PLCKCW_LEN                                   RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_0_PLLCR_LPCFG (RW) */
#define RBA_REG_LFAST_0_PLLCR_LPCFG_POS                                    RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_0_PLLCR_LPCFG_LEN                                    RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_0_PLLCR_REFINV (RW) */
#define RBA_REG_LFAST_0_PLLCR_REFINV_POS                                   RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_0_PLLCR_REFINV_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLCR_SWPON (RW) */
#define RBA_REG_LFAST_0_PLLCR_SWPON_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_PLLCR_SWPON_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLCR_SWPOFF (RW) */
#define RBA_REG_LFAST_0_PLLCR_SWPOFF_POS                                   RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_PLLCR_SWPOFF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLCR_IPTMOD (RW) */
#define RBA_REG_LFAST_0_PLLCR_IPTMOD_POS                                   RBA_REG_LFAST_UL(29)
#define RBA_REG_LFAST_0_PLLCR_IPTMOD_LEN                                   RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_LCR_LVCKP (RW) */
#define RBA_REG_LFAST_0_LCR_LVCKP_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_LCR_LVCKP_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_LVCKSS (RW) */
#define RBA_REG_LFAST_0_LCR_LVCKSS_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_LCR_LVCKSS_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_LVTXOP (RW) */
#define RBA_REG_LFAST_0_LCR_LVTXOP_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_LCR_LVTXOP_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_LVRXOP (RW) */
#define RBA_REG_LFAST_0_LCR_LVRXOP_POS                                     RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_LCR_LVRXOP_LEN                                     RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_LCR_LVLPEN (RO) */
#define RBA_REG_LFAST_0_LCR_LVLPEN_POS                                     RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_0_LCR_LVLPEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_LVRFEN (RW) */
#define RBA_REG_LFAST_0_LCR_LVRFEN_POS                                     RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_0_LCR_LVRFEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_TXCMUX (RW) */
#define RBA_REG_LFAST_0_LCR_TXCMUX_POS                                     RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_0_LCR_TXCMUX_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_LVTXOE (RW) */
#define RBA_REG_LFAST_0_LCR_LVTXOE_POS                                     RBA_REG_LFAST_UL(14)
#define RBA_REG_LFAST_0_LCR_LVTXOE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_LVRXOFF (RW) */
#define RBA_REG_LFAST_0_LCR_LVRXOFF_POS                                    RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_0_LCR_LVRXOFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWONLR (RW) */
#define RBA_REG_LFAST_0_LCR_SWONLR_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_LCR_SWONLR_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWOFFLR (RW) */
#define RBA_REG_LFAST_0_LCR_SWOFFLR_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_LCR_SWOFFLR_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWONLD (RW) */
#define RBA_REG_LFAST_0_LCR_SWONLD_POS                                     RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_0_LCR_SWONLD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWOFFLD (RW) */
#define RBA_REG_LFAST_0_LCR_SWOFFLD_POS                                    RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_0_LCR_SWOFFLD_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWSLPLR (RW) */
#define RBA_REG_LFAST_0_LCR_SWSLPLR_POS                                    RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_0_LCR_SWSLPLR_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWWKLR (RW) */
#define RBA_REG_LFAST_0_LCR_SWWKLR_POS                                     RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_0_LCR_SWWKLR_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWSLPLD (RW) */
#define RBA_REG_LFAST_0_LCR_SWSLPLD_POS                                    RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_0_LCR_SWSLPLD_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_LCR_SWWKLD (RW) */
#define RBA_REG_LFAST_0_LCR_SWWKLD_POS                                     RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_0_LCR_SWWKLD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_UNSTCR_UNSHDR (RW) */
#define RBA_REG_LFAST_0_UNSTCR_UNSHDR_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTCR_UNSHDR_LEN                                  RBA_REG_LFAST_UL(7)

/* RBA_REG_LFAST_0_UNSTCR_USNDRQ (RW) */
#define RBA_REG_LFAST_0_UNSTCR_USNDRQ_POS                                  RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_UNSTCR_USNDRQ_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_UNSTDRx_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDRx_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDRx_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR8_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR8_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR8_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR7_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR7_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR7_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR6_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR6_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR6_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR5_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR5_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR5_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR4_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR4_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR4_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR3_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR3_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR3_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR2_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR2_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR2_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR1_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR1_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR1_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSTDR0_UNTXD (RW) */
#define RBA_REG_LFAST_0_UNSTDR0_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSTDR0_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_GSR_LPCSDV (RO) */
#define RBA_REG_LFAST_0_GSR_LPCSDV_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_GSR_LPCSDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_LPCHDV (RO) */
#define RBA_REG_LFAST_0_GSR_LPCHDV_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_GSR_LPCHDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_LPCPDV (RO) */
#define RBA_REG_LFAST_0_GSR_LPCPDV_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_GSR_LPCPDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_LPFPDV (RO) */
#define RBA_REG_LFAST_0_GSR_LPFPDV_POS                                     RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_GSR_LPFPDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_LPTXDN (RO) */
#define RBA_REG_LFAST_0_GSR_LPTXDN_POS                                     RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_0_GSR_LPTXDN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_DRSM (RO) */
#define RBA_REG_LFAST_0_GSR_DRSM_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_GSR_DRSM_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_LDSM (RO) */
#define RBA_REG_LFAST_0_GSR_LDSM_POS                                       RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_GSR_LDSM_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_LRMD (RO) */
#define RBA_REG_LFAST_0_GSR_LRMD_POS                                       RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_0_GSR_LRMD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_GSR_DUALMD (RO) */
#define RBA_REG_LFAST_0_GSR_DUALMD_POS                                     RBA_REG_LFAST_UL(31)
#define RBA_REG_LFAST_0_GSR_DUALMD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PISR_RXPNGD (RO) */
#define RBA_REG_LFAST_0_PISR_RXPNGD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_PISR_RXPNGD_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_0_DFSR_TXFCNT (RO) */
#define RBA_REG_LFAST_0_DFSR_TXFCNT_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_DFSR_TXFCNT_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_DFSR_TXDCNT (RO) */
#define RBA_REG_LFAST_0_DFSR_TXDCNT_POS                                    RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_DFSR_TXDCNT_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_0_DFSR_RXFCNT (RO) */
#define RBA_REG_LFAST_0_DFSR_RXFCNT_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_DFSR_RXFCNT_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_DFSR_RXDCNT (RO) */
#define RBA_REG_LFAST_0_DFSR_RXDCNT_POS                                    RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_0_DFSR_RXDCNT_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_0_TISR_TXDTF (W1C) */
#define RBA_REG_LFAST_0_TISR_TXDTF_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_TISR_TXDTF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TISR_TXICLCF (W1C) */
#define RBA_REG_LFAST_0_TISR_TXICLCF_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_TISR_TXICLCF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TISR_TXUNSF (W1C) */
#define RBA_REG_LFAST_0_TISR_TXUNSF_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_TISR_TXUNSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TISR_TXPNGF (W1C) */
#define RBA_REG_LFAST_0_TISR_TXPNGF_POS                                    RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_0_TISR_TXPNGF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TISR_TXOVF (W1C) */
#define RBA_REG_LFAST_0_TISR_TXOVF_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_TISR_TXOVF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_TISR_TXIEF (W1C) */
#define RBA_REG_LFAST_0_TISR_TXIEF_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_TISR_TXIEF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXUNSF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXUNSF_POS                                    RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_RISR_RXUNSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXDF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXDF_POS                                      RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_RISR_RXDF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXCTSF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXCTSF_POS                                    RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_RISR_RXCTSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXLCEF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXLCEF_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_RISR_RXLCEF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXICF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXICF_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_RISR_RXICF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXSZF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXSZF_POS                                     RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_0_RISR_RXSZF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXOFF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXOFF_POS                                     RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_0_RISR_RXOFF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXUFF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXUFF_POS                                     RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_0_RISR_RXUFF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXMXF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXMXF_POS                                     RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_0_RISR_RXMXF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXMNF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXMNF_POS                                     RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_0_RISR_RXMNF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RISR_RXUOF (W1C) */
#define RBA_REG_LFAST_0_RISR_RXUOF_POS                                     RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_0_RISR_RXUOF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICPONF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICPONF_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_RIISR_ICPONF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICPOFF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICPOFF_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_RIISR_ICPOFF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICTSF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICTSF_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_RIISR_ICTSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICTFF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICTFF_POS                                    RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_RIISR_ICTFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICRSF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICRSF_POS                                    RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_0_RIISR_ICRSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICRFF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICRFF_POS                                    RBA_REG_LFAST_UL(5)
#define RBA_REG_LFAST_0_RIISR_ICRFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICTEF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICTEF_POS                                    RBA_REG_LFAST_UL(6)
#define RBA_REG_LFAST_0_RIISR_ICTEF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICTDF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICTDF_POS                                    RBA_REG_LFAST_UL(7)
#define RBA_REG_LFAST_0_RIISR_ICTDF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICCTF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICCTF_POS                                    RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_RIISR_ICCTF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICLPF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICLPF_POS                                    RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_0_RIISR_ICLPF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICTOF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICTOF_POS                                    RBA_REG_LFAST_UL(10)
#define RBA_REG_LFAST_0_RIISR_ICTOF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICPRF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICPRF_POS                                    RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_0_RIISR_ICPRF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICPSF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICPSF_POS                                    RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_0_RIISR_ICPSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_RIISR_ICPFF (RW) */
#define RBA_REG_LFAST_0_RIISR_ICPFF_POS                                    RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_0_RIISR_ICPFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLLSR_LRPDS (RO) */
#define RBA_REG_LFAST_0_PLLLSR_LRPDS_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_PLLLSR_LRPDS_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLLSR_LDPDS (RO) */
#define RBA_REG_LFAST_0_PLLLSR_LDPDS_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_0_PLLLSR_LDPDS_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLLSR_LDSLPS (RO) */
#define RBA_REG_LFAST_0_PLLLSR_LDSLPS_POS                                  RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_0_PLLLSR_LDSLPS_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLLSR_LRSLPS (RO) */
#define RBA_REG_LFAST_0_PLLLSR_LRSLPS_POS                                  RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_0_PLLLSR_LRSLPS_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLLSR_PLDCR (RO) */
#define RBA_REG_LFAST_0_PLLLSR_PLDCR_POS                                   RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_0_PLLLSR_PLDCR_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_PLLLSR_PLLDIS (RO) */
#define RBA_REG_LFAST_0_PLLLSR_PLLDIS_POS                                  RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_0_PLLLSR_PLLDIS_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_UNSRSR_URPCNT (RO) */
#define RBA_REG_LFAST_0_UNSRSR_URPCNT_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRSR_URPCNT_LEN                                  RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_0_UNSRSR_URXDV (W1C) */
#define RBA_REG_LFAST_0_UNSRSR_URXDV_POS                                   RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_0_UNSRSR_URXDV_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_0_UNSRDRx_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDRx_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDRx_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR8_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR8_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR8_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR7_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR7_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR7_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR6_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR6_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR6_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR5_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR5_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR5_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR4_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR4_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR4_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR3_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR3_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR3_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR2_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR2_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR2_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR1_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR1_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR1_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_0_UNSRDR0_UNRXD (RO) */
#define RBA_REG_LFAST_0_UNSRDR0_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_0_UNSRDR0_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)


/* RBA_REG_LFAST_1_MCR_DATAEN (RW) */
#define RBA_REG_LFAST_1_MCR_DATAEN_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_MCR_DATAEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_DRFRST (RW) */
#define RBA_REG_LFAST_1_MCR_DRFRST_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_MCR_DRFRST_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_CTSEN (RW) */
#define RBA_REG_LFAST_1_MCR_CTSEN_POS                                      RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_MCR_CTSEN_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_TXARBD (RW) */
#define RBA_REG_LFAST_1_MCR_TXARBD_POS                                     RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_1_MCR_TXARBD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_TXEN (RW) */
#define RBA_REG_LFAST_1_MCR_TXEN_POS                                       RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_1_MCR_TXEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_RXEN (RW) */
#define RBA_REG_LFAST_1_MCR_RXEN_POS                                       RBA_REG_LFAST_UL(14)
#define RBA_REG_LFAST_1_MCR_RXEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_DRFEN (RW) */
#define RBA_REG_LFAST_1_MCR_DRFEN_POS                                      RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_1_MCR_DRFEN_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_LSSEL (RW) */
#define RBA_REG_LFAST_1_MCR_LSSEL_POS                                      RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_MCR_LSSEL_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_IPGDBG (RW) */
#define RBA_REG_LFAST_1_MCR_IPGDBG_POS                                     RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_1_MCR_IPGDBG_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_MCR_MSEN (RW) */
#define RBA_REG_LFAST_1_MCR_MSEN_POS                                       RBA_REG_LFAST_UL(31)
#define RBA_REG_LFAST_1_MCR_MSEN_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_SCR_TDR (RW) */
#define RBA_REG_LFAST_1_SCR_TDR_POS                                        RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_SCR_TDR_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_SCR_RDR (RW) */
#define RBA_REG_LFAST_1_SCR_RDR_POS                                        RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_SCR_RDR_LEN                                        RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_SCR_DRMD (RW) */
#define RBA_REG_LFAST_1_SCR_DRMD_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_SCR_DRMD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_COCR_PHSSEL (RW) */
#define RBA_REG_LFAST_1_COCR_PHSSEL_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_COCR_PHSSEL_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_COCR_CORRTH (RW) */
#define RBA_REG_LFAST_1_COCR_CORRTH_POS                                    RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_COCR_CORRTH_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_COCR_SMPSEL (RW) */
#define RBA_REG_LFAST_1_COCR_SMPSEL_POS                                    RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_1_COCR_SMPSEL_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_1_TMCR_LPFRMTH (RW) */
#define RBA_REG_LFAST_1_TMCR_LPFRMTH_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_TMCR_LPFRMTH_LEN                                   RBA_REG_LFAST_UL(16)

/* RBA_REG_LFAST_1_TMCR_LPMOD (RW) */
#define RBA_REG_LFAST_1_TMCR_LPMOD_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_TMCR_LPMOD_LEN                                     RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_TMCR_LPON (RW) */
#define RBA_REG_LFAST_1_TMCR_LPON_POS                                      RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_1_TMCR_LPON_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TMCR_CLKTST (RW) */
#define RBA_REG_LFAST_1_TMCR_CLKTST_POS                                    RBA_REG_LFAST_UL(25)
#define RBA_REG_LFAST_1_TMCR_CLKTST_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_ALCR_LPFMCNT (RW) */
#define RBA_REG_LFAST_1_ALCR_LPFMCNT_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_ALCR_LPFMCNT_LEN                                   RBA_REG_LFAST_UL(16)

/* RBA_REG_LFAST_1_ALCR_LPCNTEN (RW) */
#define RBA_REG_LFAST_1_ALCR_LPCNTEN_POS                                   RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_ALCR_LPCNTEN_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RCDCR_DRCNT (RW) */
#define RBA_REG_LFAST_1_RCDCR_DRCNT_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_RCDCR_DRCNT_LEN                                    RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_1_SLCR_LWKCNT (RW) */
#define RBA_REG_LFAST_1_SLCR_LWKCNT_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_SLCR_LWKCNT_LEN                                    RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_1_SLCR_HWKCNT (RW) */
#define RBA_REG_LFAST_1_SLCR_HWKCNT_POS                                    RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_SLCR_HWKCNT_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_1_SLCR_LSCNT (RW) */
#define RBA_REG_LFAST_1_SLCR_LSCNT_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_SLCR_LSCNT_LEN                                     RBA_REG_LFAST_UL(4)

/* RBA_REG_LFAST_1_SLCR_HSCNT (RW) */
#define RBA_REG_LFAST_1_SLCR_HSCNT_POS                                     RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_1_SLCR_HSCNT_LEN                                     RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_1_ICR_ICLCPLD (RW) */
#define RBA_REG_LFAST_1_ICR_ICLCPLD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_ICR_ICLCPLD_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_1_ICR_SNDICLC (RW) */
#define RBA_REG_LFAST_1_ICR_SNDICLC_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_ICR_SNDICLC_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_ICR_ICLCSEQ (RW) */
#define RBA_REG_LFAST_1_ICR_ICLCSEQ_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_ICR_ICLCSEQ_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PICR_PNGPYLD (RW) */
#define RBA_REG_LFAST_1_PICR_PNGPYLD_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_PICR_PNGPYLD_LEN                                   RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_1_PICR_PNGAUTO (RW) */
#define RBA_REG_LFAST_1_PICR_PNGAUTO_POS                                   RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_1_PICR_PNGAUTO_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PICR_PNGREQ (RW) */
#define RBA_REG_LFAST_1_PICR_PNGREQ_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_PICR_PNGREQ_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RFCR_RCTSMN (RW) */
#define RBA_REG_LFAST_1_RFCR_RCTSMN_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_RFCR_RCTSMN_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_1_RFCR_RCTSMX (RW) */
#define RBA_REG_LFAST_1_RFCR_RCTSMX_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_RFCR_RCTSMX_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_1_TIER_TXDTIE (RW) */
#define RBA_REG_LFAST_1_TIER_TXDTIE_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_TIER_TXDTIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TIER_TXICLCIE (RW) */
#define RBA_REG_LFAST_1_TIER_TXICLCIE_POS                                  RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_TIER_TXICLCIE_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TIER_TXUNSIE (RW) */
#define RBA_REG_LFAST_1_TIER_TXUNSIE_POS                                   RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_TIER_TXUNSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TIER_TXPNGIE (RW) */
#define RBA_REG_LFAST_1_TIER_TXPNGIE_POS                                   RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_1_TIER_TXPNGIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TIER_TXOVIE (RW) */
#define RBA_REG_LFAST_1_TIER_TXOVIE_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_TIER_TXOVIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TIER_TXIIE (RW) */
#define RBA_REG_LFAST_1_TIER_TXIIE_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_TIER_TXIIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXUNSIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXUNSIE_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_RIER_RXUNSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXDIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXDIE_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_RIER_RXDIE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXCTSIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXCTSIE_POS                                   RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_RIER_RXCTSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXLCEIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXLCEIE_POS                                   RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_RIER_RXLCEIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXICIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXICIE_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_RIER_RXICIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXSZIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXSZIE_POS                                    RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_1_RIER_RXSZIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXOFIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXOFIE_POS                                    RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_1_RIER_RXOFIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXUFIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXUFIE_POS                                    RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_1_RIER_RXUFIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXMXIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXMXIE_POS                                    RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_1_RIER_RXMXIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXMNIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXMNIE_POS                                    RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_1_RIER_RXMNIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIER_RXUOIE (RW) */
#define RBA_REG_LFAST_1_RIER_RXUOIE_POS                                    RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_1_RIER_RXUOIE_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICPONIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICPONIE_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_RIIER_ICPONIE_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICPOFIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICPOFIE_POS                                  RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_RIIER_ICPOFIE_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICTSIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICTSIE_POS                                   RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_RIIER_ICTSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICTFIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICTFIE_POS                                   RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_RIIER_ICTFIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICRSIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICRSIE_POS                                   RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_1_RIIER_ICRSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICRFIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICRFIE_POS                                   RBA_REG_LFAST_UL(5)
#define RBA_REG_LFAST_1_RIIER_ICRFIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICTEIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICTEIE_POS                                   RBA_REG_LFAST_UL(6)
#define RBA_REG_LFAST_1_RIIER_ICTEIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICTDIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICTDIE_POS                                   RBA_REG_LFAST_UL(7)
#define RBA_REG_LFAST_1_RIIER_ICTDIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICCTIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICCTIE_POS                                   RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_RIIER_ICCTIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICLPIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICLPIE_POS                                   RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_1_RIIER_ICLPIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICTOIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICTOIE_POS                                   RBA_REG_LFAST_UL(10)
#define RBA_REG_LFAST_1_RIIER_ICTOIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICPRIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICPRIE_POS                                   RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_1_RIIER_ICPRIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICPSIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICPSIE_POS                                   RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_1_RIIER_ICPSIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIIER_ICPFIE (RW) */
#define RBA_REG_LFAST_1_RIIER_ICPFIE_POS                                   RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_1_RIIER_ICPFIE_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLCR_PREDIV (RW) */
#define RBA_REG_LFAST_1_PLLCR_PREDIV_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_PLLCR_PREDIV_LEN                                   RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_1_PLLCR_FBDIV (RW) */
#define RBA_REG_LFAST_1_PLLCR_FBDIV_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_PLLCR_FBDIV_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_1_PLLCR_FDIVEN (RW) */
#define RBA_REG_LFAST_1_PLLCR_FDIVEN_POS                                   RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_PLLCR_FDIVEN_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLCR_PLCKCW (RW) */
#define RBA_REG_LFAST_1_PLLCR_PLCKCW_POS                                   RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_1_PLLCR_PLCKCW_LEN                                   RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_1_PLLCR_LPCFG (RW) */
#define RBA_REG_LFAST_1_PLLCR_LPCFG_POS                                    RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_1_PLLCR_LPCFG_LEN                                    RBA_REG_LFAST_UL(2)

/* RBA_REG_LFAST_1_PLLCR_REFINV (RW) */
#define RBA_REG_LFAST_1_PLLCR_REFINV_POS                                   RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_1_PLLCR_REFINV_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLCR_SWPON (RW) */
#define RBA_REG_LFAST_1_PLLCR_SWPON_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_PLLCR_SWPON_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLCR_SWPOFF (RW) */
#define RBA_REG_LFAST_1_PLLCR_SWPOFF_POS                                   RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_PLLCR_SWPOFF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLCR_IPTMOD (RW) */
#define RBA_REG_LFAST_1_PLLCR_IPTMOD_POS                                   RBA_REG_LFAST_UL(29)
#define RBA_REG_LFAST_1_PLLCR_IPTMOD_LEN                                   RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_LCR_LVCKP (RW) */
#define RBA_REG_LFAST_1_LCR_LVCKP_POS                                      RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_LCR_LVCKP_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_LVCKSS (RW) */
#define RBA_REG_LFAST_1_LCR_LVCKSS_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_LCR_LVCKSS_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_LVTXOP (RW) */
#define RBA_REG_LFAST_1_LCR_LVTXOP_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_LCR_LVTXOP_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_LVRXOP (RW) */
#define RBA_REG_LFAST_1_LCR_LVRXOP_POS                                     RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_LCR_LVRXOP_LEN                                     RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_LCR_LVLPEN (RO) */
#define RBA_REG_LFAST_1_LCR_LVLPEN_POS                                     RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_1_LCR_LVLPEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_LVRFEN (RW) */
#define RBA_REG_LFAST_1_LCR_LVRFEN_POS                                     RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_1_LCR_LVRFEN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_TXCMUX (RW) */
#define RBA_REG_LFAST_1_LCR_TXCMUX_POS                                     RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_1_LCR_TXCMUX_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_LVTXOE (RW) */
#define RBA_REG_LFAST_1_LCR_LVTXOE_POS                                     RBA_REG_LFAST_UL(14)
#define RBA_REG_LFAST_1_LCR_LVTXOE_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_LVRXOFF (RW) */
#define RBA_REG_LFAST_1_LCR_LVRXOFF_POS                                    RBA_REG_LFAST_UL(15)
#define RBA_REG_LFAST_1_LCR_LVRXOFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWONLR (RW) */
#define RBA_REG_LFAST_1_LCR_SWONLR_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_LCR_SWONLR_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWOFFLR (RW) */
#define RBA_REG_LFAST_1_LCR_SWOFFLR_POS                                    RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_LCR_SWOFFLR_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWONLD (RW) */
#define RBA_REG_LFAST_1_LCR_SWONLD_POS                                     RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_1_LCR_SWONLD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWOFFLD (RW) */
#define RBA_REG_LFAST_1_LCR_SWOFFLD_POS                                    RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_1_LCR_SWOFFLD_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWSLPLR (RW) */
#define RBA_REG_LFAST_1_LCR_SWSLPLR_POS                                    RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_1_LCR_SWSLPLR_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWWKLR (RW) */
#define RBA_REG_LFAST_1_LCR_SWWKLR_POS                                     RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_1_LCR_SWWKLR_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWSLPLD (RW) */
#define RBA_REG_LFAST_1_LCR_SWSLPLD_POS                                    RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_1_LCR_SWSLPLD_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_LCR_SWWKLD (RW) */
#define RBA_REG_LFAST_1_LCR_SWWKLD_POS                                     RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_1_LCR_SWWKLD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_UNSTCR_UNSHDR (RW) */
#define RBA_REG_LFAST_1_UNSTCR_UNSHDR_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTCR_UNSHDR_LEN                                  RBA_REG_LFAST_UL(7)

/* RBA_REG_LFAST_1_UNSTCR_USNDRQ (RW) */
#define RBA_REG_LFAST_1_UNSTCR_USNDRQ_POS                                  RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_UNSTCR_USNDRQ_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_UNSTDRx_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDRx_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDRx_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR8_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR8_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR8_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR7_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR7_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR7_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR6_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR6_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR6_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR5_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR5_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR5_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR4_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR4_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR4_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR3_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR3_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR3_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR2_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR2_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR2_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR1_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR1_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR1_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSTDR0_UNTXD (RW) */
#define RBA_REG_LFAST_1_UNSTDR0_UNTXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSTDR0_UNTXD_LEN                                  RBA_REG_LFAST_UL(32)


/* RBA_REG_LFAST_1_GSR_LPCSDV (RO) */
#define RBA_REG_LFAST_1_GSR_LPCSDV_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_GSR_LPCSDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_LPCHDV (RO) */
#define RBA_REG_LFAST_1_GSR_LPCHDV_POS                                     RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_GSR_LPCHDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_LPCPDV (RO) */
#define RBA_REG_LFAST_1_GSR_LPCPDV_POS                                     RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_GSR_LPCPDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_LPFPDV (RO) */
#define RBA_REG_LFAST_1_GSR_LPFPDV_POS                                     RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_GSR_LPFPDV_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_LPTXDN (RO) */
#define RBA_REG_LFAST_1_GSR_LPTXDN_POS                                     RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_1_GSR_LPTXDN_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_DRSM (RO) */
#define RBA_REG_LFAST_1_GSR_DRSM_POS                                       RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_GSR_DRSM_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_LDSM (RO) */
#define RBA_REG_LFAST_1_GSR_LDSM_POS                                       RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_GSR_LDSM_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_LRMD (RO) */
#define RBA_REG_LFAST_1_GSR_LRMD_POS                                       RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_1_GSR_LRMD_LEN                                       RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_GSR_DUALMD (RO) */
#define RBA_REG_LFAST_1_GSR_DUALMD_POS                                     RBA_REG_LFAST_UL(31)
#define RBA_REG_LFAST_1_GSR_DUALMD_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PISR_RXPNGD (RO) */
#define RBA_REG_LFAST_1_PISR_RXPNGD_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_PISR_RXPNGD_LEN                                    RBA_REG_LFAST_UL(8)

/* RBA_REG_LFAST_1_DFSR_TXFCNT (RO) */
#define RBA_REG_LFAST_1_DFSR_TXFCNT_POS                                    RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_DFSR_TXFCNT_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_DFSR_TXDCNT (RO) */
#define RBA_REG_LFAST_1_DFSR_TXDCNT_POS                                    RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_DFSR_TXDCNT_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_1_DFSR_RXFCNT (RO) */
#define RBA_REG_LFAST_1_DFSR_RXFCNT_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_DFSR_RXFCNT_LEN                                    RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_DFSR_RXDCNT (RO) */
#define RBA_REG_LFAST_1_DFSR_RXDCNT_POS                                    RBA_REG_LFAST_UL(24)
#define RBA_REG_LFAST_1_DFSR_RXDCNT_LEN                                    RBA_REG_LFAST_UL(6)

/* RBA_REG_LFAST_1_TISR_TXDTF (W1C) */
#define RBA_REG_LFAST_1_TISR_TXDTF_POS                                     RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_TISR_TXDTF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TISR_TXICLCF (W1C) */
#define RBA_REG_LFAST_1_TISR_TXICLCF_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_TISR_TXICLCF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TISR_TXUNSF (W1C) */
#define RBA_REG_LFAST_1_TISR_TXUNSF_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_TISR_TXUNSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TISR_TXPNGF (W1C) */
#define RBA_REG_LFAST_1_TISR_TXPNGF_POS                                    RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_1_TISR_TXPNGF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TISR_TXOVF (W1C) */
#define RBA_REG_LFAST_1_TISR_TXOVF_POS                                     RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_TISR_TXOVF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_TISR_TXIEF (W1C) */
#define RBA_REG_LFAST_1_TISR_TXIEF_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_TISR_TXIEF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXUNSF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXUNSF_POS                                    RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_RISR_RXUNSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXDF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXDF_POS                                      RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_RISR_RXDF_LEN                                      RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXCTSF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXCTSF_POS                                    RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_RISR_RXCTSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXLCEF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXLCEF_POS                                    RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_RISR_RXLCEF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXICF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXICF_POS                                     RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_RISR_RXICF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXSZF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXSZF_POS                                     RBA_REG_LFAST_UL(18)
#define RBA_REG_LFAST_1_RISR_RXSZF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXOFF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXOFF_POS                                     RBA_REG_LFAST_UL(19)
#define RBA_REG_LFAST_1_RISR_RXOFF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXUFF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXUFF_POS                                     RBA_REG_LFAST_UL(20)
#define RBA_REG_LFAST_1_RISR_RXUFF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXMXF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXMXF_POS                                     RBA_REG_LFAST_UL(21)
#define RBA_REG_LFAST_1_RISR_RXMXF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXMNF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXMNF_POS                                     RBA_REG_LFAST_UL(22)
#define RBA_REG_LFAST_1_RISR_RXMNF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RISR_RXUOF (W1C) */
#define RBA_REG_LFAST_1_RISR_RXUOF_POS                                     RBA_REG_LFAST_UL(23)
#define RBA_REG_LFAST_1_RISR_RXUOF_LEN                                     RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICPONF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICPONF_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_RIISR_ICPONF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICPOFF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICPOFF_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_RIISR_ICPOFF_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICTSF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICTSF_POS                                    RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_RIISR_ICTSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICTFF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICTFF_POS                                    RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_RIISR_ICTFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICRSF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICRSF_POS                                    RBA_REG_LFAST_UL(4)
#define RBA_REG_LFAST_1_RIISR_ICRSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICRFF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICRFF_POS                                    RBA_REG_LFAST_UL(5)
#define RBA_REG_LFAST_1_RIISR_ICRFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICTEF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICTEF_POS                                    RBA_REG_LFAST_UL(6)
#define RBA_REG_LFAST_1_RIISR_ICTEF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICTDF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICTDF_POS                                    RBA_REG_LFAST_UL(7)
#define RBA_REG_LFAST_1_RIISR_ICTDF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICCTF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICCTF_POS                                    RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_RIISR_ICCTF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICLPF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICLPF_POS                                    RBA_REG_LFAST_UL(9)
#define RBA_REG_LFAST_1_RIISR_ICLPF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICTOF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICTOF_POS                                    RBA_REG_LFAST_UL(10)
#define RBA_REG_LFAST_1_RIISR_ICTOF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICPRF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICPRF_POS                                    RBA_REG_LFAST_UL(11)
#define RBA_REG_LFAST_1_RIISR_ICPRF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICPSF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICPSF_POS                                    RBA_REG_LFAST_UL(12)
#define RBA_REG_LFAST_1_RIISR_ICPSF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_RIISR_ICPFF (RW) */
#define RBA_REG_LFAST_1_RIISR_ICPFF_POS                                    RBA_REG_LFAST_UL(13)
#define RBA_REG_LFAST_1_RIISR_ICPFF_LEN                                    RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLLSR_LRPDS (RO) */
#define RBA_REG_LFAST_1_PLLLSR_LRPDS_POS                                   RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_PLLLSR_LRPDS_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLLSR_LDPDS (RO) */
#define RBA_REG_LFAST_1_PLLLSR_LDPDS_POS                                   RBA_REG_LFAST_UL(1)
#define RBA_REG_LFAST_1_PLLLSR_LDPDS_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLLSR_LDSLPS (RO) */
#define RBA_REG_LFAST_1_PLLLSR_LDSLPS_POS                                  RBA_REG_LFAST_UL(2)
#define RBA_REG_LFAST_1_PLLLSR_LDSLPS_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLLSR_LRSLPS (RO) */
#define RBA_REG_LFAST_1_PLLLSR_LRSLPS_POS                                  RBA_REG_LFAST_UL(3)
#define RBA_REG_LFAST_1_PLLLSR_LRSLPS_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLLSR_PLDCR (RO) */
#define RBA_REG_LFAST_1_PLLLSR_PLDCR_POS                                   RBA_REG_LFAST_UL(16)
#define RBA_REG_LFAST_1_PLLLSR_PLDCR_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_PLLLSR_PLLDIS (RO) */
#define RBA_REG_LFAST_1_PLLLSR_PLLDIS_POS                                  RBA_REG_LFAST_UL(17)
#define RBA_REG_LFAST_1_PLLLSR_PLLDIS_LEN                                  RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_UNSRSR_URPCNT (RO) */
#define RBA_REG_LFAST_1_UNSRSR_URPCNT_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRSR_URPCNT_LEN                                  RBA_REG_LFAST_UL(3)

/* RBA_REG_LFAST_1_UNSRSR_URXDV (W1C) */
#define RBA_REG_LFAST_1_UNSRSR_URXDV_POS                                   RBA_REG_LFAST_UL(8)
#define RBA_REG_LFAST_1_UNSRSR_URXDV_LEN                                   RBA_REG_LFAST_UL(1)

/* RBA_REG_LFAST_1_UNSRDRx_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDRx_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDRx_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR8_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR8_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR8_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR7_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR7_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR7_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR6_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR6_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR6_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR5_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR5_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR5_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR4_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR4_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR4_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR3_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR3_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR3_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR2_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR2_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR2_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR1_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR1_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR1_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)

/* RBA_REG_LFAST_1_UNSRDR0_UNRXD (RO) */
#define RBA_REG_LFAST_1_UNSRDR0_UNRXD_POS                                  RBA_REG_LFAST_UL(0)
#define RBA_REG_LFAST_1_UNSRDR0_UNRXD_LEN                                  RBA_REG_LFAST_UL(32)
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
