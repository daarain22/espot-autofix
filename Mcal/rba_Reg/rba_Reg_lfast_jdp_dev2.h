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

#ifndef RBA_LFAST_JDP_DEV2_H
#define RBA_LFAST_JDP_DEV2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DIGRF_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DIGRF on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MCR;                                             //[0xFFFD8000] : DigRF Mode Configuration Register
    volatile uint32 SCR;                                             //[0xFFFD8004] : DigRF Speed Control Register
    volatile uint32 COCR;                                            //[0xFFFD8008] : DigRF Correlator Control Register
    volatile uint32 TMCR;                                            //[0xFFFD800C] : DigRF Test Mode Control Register
    volatile uint32 ALCR;                                            //[0xFFFD8010] : DigRF Auto Loopback Control Register
    volatile uint32 RCDCR;                                           //[0xFFFD8014] : DigRF Rate Change Delay Control Register
    volatile uint32 SLCR;                                            //[0xFFFD8018] : DigRF Wakeup Delay Control Register
    volatile uint32 ICR;                                             //[0xFFFD801C] : DigRF ICLC Control Register
    volatile uint32 PICR;                                            //[0xFFFD8020] : DigRF Ping Control Register
    volatile uint32 RESERVED0[2];                                    //[0xFFFD8024...0xFFFD802B] : reserved space
    volatile uint32 RFCR;                                            //[0xFFFD802C] : DigRF Rx FIFO CTS Control Register
    volatile uint32 TIER;                                            //[0xFFFD8030] : DigRF Tx Interrupt Enable Register
    volatile uint32 RIER;                                            //[0xFFFD8034] : DigRF Rx Interrupt Enable Register
    volatile uint32 RIIER;                                           //[0xFFFD8038] : DigRF Rx ICLC Interrupt Enable Register
    volatile uint32 PLLCR;                                           //[0xFFFD803C] : DigRF PLL Control Register
    volatile uint32 LCR;                                             //[0xFFFD8040] : DigRF LVDS Control Register
    volatile uint32 UNSTCR;                                          //[0xFFFD8044] : DigRF Unsolicited Tx Control Register
    volatile uint32 UNSTDR8;                                         //[0xFFFD8048] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR7;                                         //[0xFFFD804C] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR6;                                         //[0xFFFD8050] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR5;                                         //[0xFFFD8054] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR4;                                         //[0xFFFD8058] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR3;                                         //[0xFFFD805C] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR2;                                         //[0xFFFD8060] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR1;                                         //[0xFFFD8064] : DigRF Unsolicited Tx Data Registers
    volatile uint32 UNSTDR0;                                         //[0xFFFD8068] : DigRF Unsolicited Tx Data Registers
    volatile uint32 RESERVED1[5];                                    //[0xFFFD806C...0xFFFD807F] : reserved space
    volatile uint32 GSR;                                             //[0xFFFD8080] : DigRF Global Status Register
    volatile uint32 PISR;                                            //[0xFFFD8084] : DigRF Ping Status Register
    volatile uint32 RESERVED2[3];                                    //[0xFFFD8088...0xFFFD8093] : reserved space
    volatile uint32 DFSR;                                            //[0xFFFD8094] : DigRF Data Frame Status Register
    volatile uint32 TISR;                                            //[0xFFFD8098] : DigRF Tx Interrupt Status Register
    volatile uint32 RISR;                                            //[0xFFFD809C] : DigRF Rx Interrupt Status Register
    volatile uint32 RIISR;                                           //[0xFFFD80A0] : DigRF Rx ICLC Interrupt Status Register
    volatile uint32 PLLLSR;                                          //[0xFFFD80A4] : DigRF PLL and LVDS Status Register
    volatile uint32 UNSRSR;                                          //[0xFFFD80A8] : DigRF Unsolicited Rx Status Register
    volatile uint32 UNSRDR8;                                         //[0xFFFD80AC] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR7;                                         //[0xFFFD80B0] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR6;                                         //[0xFFFD80B4] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR5;                                         //[0xFFFD80B8] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR4;                                         //[0xFFFD80BC] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR3;                                         //[0xFFFD80C0] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR2;                                         //[0xFFFD80C4] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR1;                                         //[0xFFFD80C8] : DigRF Unsolicited Rx Data Register
    volatile uint32 UNSRDR0;                                         //[0xFFFD80CC] : DigRF Unsolicited Rx Data Register
} rba_Reg_LFAST_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_LFAST_tst LFAST_0        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LFAST_tst LFAST_1        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_LFAST_tst LFAST_BD       RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_DIGRF_MCR_DATAEN (RW) */
#define RBA_REG_DIGRF_MCR_DATAEN_POS                                       RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_MCR_DATAEN_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_DRFRST (RW) */
#define RBA_REG_DIGRF_MCR_DRFRST_POS                                       RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_MCR_DRFRST_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_CTSEN (RW) */
#define RBA_REG_DIGRF_MCR_CTSEN_POS                                        RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_MCR_CTSEN_LEN                                        RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_TXARBD (RW) */
#define RBA_REG_DIGRF_MCR_TXARBD_POS                                       RBA_REG_DIGRF_UL(4)
#define RBA_REG_DIGRF_MCR_TXARBD_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_TXEN (RW) */
#define RBA_REG_DIGRF_MCR_TXEN_POS                                         RBA_REG_DIGRF_UL(13)
#define RBA_REG_DIGRF_MCR_TXEN_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_RXEN (RW) */
#define RBA_REG_DIGRF_MCR_RXEN_POS                                         RBA_REG_DIGRF_UL(14)
#define RBA_REG_DIGRF_MCR_RXEN_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_DRFEN (RW) */
#define RBA_REG_DIGRF_MCR_DRFEN_POS                                        RBA_REG_DIGRF_UL(15)
#define RBA_REG_DIGRF_MCR_DRFEN_LEN                                        RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_LSSEL (RW) */
#define RBA_REG_DIGRF_MCR_LSSEL_POS                                        RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_MCR_LSSEL_LEN                                        RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_IPGDBG (RW) */
#define RBA_REG_DIGRF_MCR_IPGDBG_POS                                       RBA_REG_DIGRF_UL(24)
#define RBA_REG_DIGRF_MCR_IPGDBG_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_MCR_MSEN (RW) */
#define RBA_REG_DIGRF_MCR_MSEN_POS                                         RBA_REG_DIGRF_UL(31)
#define RBA_REG_DIGRF_MCR_MSEN_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_SCR_TDR (RW) */
#define RBA_REG_DIGRF_SCR_TDR_POS                                          RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_SCR_TDR_LEN                                          RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_SCR_RDR (RW) */
#define RBA_REG_DIGRF_SCR_RDR_POS                                          RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_SCR_RDR_LEN                                          RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_SCR_DRMD (RW) */
#define RBA_REG_DIGRF_SCR_DRMD_POS                                         RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_SCR_DRMD_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_COCR_PHSSEL (RW) */
#define RBA_REG_DIGRF_COCR_PHSSEL_POS                                      RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_COCR_PHSSEL_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_COCR_CORRTH (RW) */
#define RBA_REG_DIGRF_COCR_CORRTH_POS                                      RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_COCR_CORRTH_LEN                                      RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_COCR_SMPSEL (RW) */
#define RBA_REG_DIGRF_COCR_SMPSEL_POS                                      RBA_REG_DIGRF_UL(24)
#define RBA_REG_DIGRF_COCR_SMPSEL_LEN                                      RBA_REG_DIGRF_UL(8)

/* RBA_REG_DIGRF_TMCR_LPFRMTH (RW) */
#define RBA_REG_DIGRF_TMCR_LPFRMTH_POS                                     RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_TMCR_LPFRMTH_LEN                                     RBA_REG_DIGRF_UL(16)

/* RBA_REG_DIGRF_TMCR_LPMOD (RW) */
#define RBA_REG_DIGRF_TMCR_LPMOD_POS                                       RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_TMCR_LPMOD_LEN                                       RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_TMCR_LPON (RW) */
#define RBA_REG_DIGRF_TMCR_LPON_POS                                        RBA_REG_DIGRF_UL(24)
#define RBA_REG_DIGRF_TMCR_LPON_LEN                                        RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TMCR_CLKTST (RW) */
#define RBA_REG_DIGRF_TMCR_CLKTST_POS                                      RBA_REG_DIGRF_UL(25)
#define RBA_REG_DIGRF_TMCR_CLKTST_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_ALCR_LPFMCNT (RW) */
#define RBA_REG_DIGRF_ALCR_LPFMCNT_POS                                     RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_ALCR_LPFMCNT_LEN                                     RBA_REG_DIGRF_UL(16)

/* RBA_REG_DIGRF_ALCR_LPCNTEN (RW) */
#define RBA_REG_DIGRF_ALCR_LPCNTEN_POS                                     RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_ALCR_LPCNTEN_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RCDCR_DRCNT (RW) */
#define RBA_REG_DIGRF_RCDCR_DRCNT_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_RCDCR_DRCNT_LEN                                      RBA_REG_DIGRF_UL(4)

/* RBA_REG_DIGRF_SLCR_LWKCNT (RW) */
#define RBA_REG_DIGRF_SLCR_LWKCNT_POS                                      RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_SLCR_LWKCNT_LEN                                      RBA_REG_DIGRF_UL(4)

/* RBA_REG_DIGRF_SLCR_HWKCNT (RW) */
#define RBA_REG_DIGRF_SLCR_HWKCNT_POS                                      RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_SLCR_HWKCNT_LEN                                      RBA_REG_DIGRF_UL(8)

/* RBA_REG_DIGRF_SLCR_LSCNT (RW) */
#define RBA_REG_DIGRF_SLCR_LSCNT_POS                                       RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_SLCR_LSCNT_LEN                                       RBA_REG_DIGRF_UL(4)

/* RBA_REG_DIGRF_SLCR_HSCNT (RW) */
#define RBA_REG_DIGRF_SLCR_HSCNT_POS                                       RBA_REG_DIGRF_UL(24)
#define RBA_REG_DIGRF_SLCR_HSCNT_LEN                                       RBA_REG_DIGRF_UL(8)

/* RBA_REG_DIGRF_ICR_ICLCPLD (RW) */
#define RBA_REG_DIGRF_ICR_ICLCPLD_POS                                      RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_ICR_ICLCPLD_LEN                                      RBA_REG_DIGRF_UL(8)

/* RBA_REG_DIGRF_ICR_SNDICLC (RW) */
#define RBA_REG_DIGRF_ICR_SNDICLC_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_ICR_SNDICLC_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_ICR_ICLCSEQ (RW) */
#define RBA_REG_DIGRF_ICR_ICLCSEQ_POS                                      RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_ICR_ICLCSEQ_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PICR_PNGPYLD (RW) */
#define RBA_REG_DIGRF_PICR_PNGPYLD_POS                                     RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_PICR_PNGPYLD_LEN                                     RBA_REG_DIGRF_UL(8)

/* RBA_REG_DIGRF_PICR_PNGAUTO (RW) */
#define RBA_REG_DIGRF_PICR_PNGAUTO_POS                                     RBA_REG_DIGRF_UL(15)
#define RBA_REG_DIGRF_PICR_PNGAUTO_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PICR_PNGREQ (RW) */
#define RBA_REG_DIGRF_PICR_PNGREQ_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_PICR_PNGREQ_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RFCR_CTSMN (RW) */
#define RBA_REG_DIGRF_RFCR_CTSMN_POS                                       RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_RFCR_CTSMN_LEN                                       RBA_REG_DIGRF_UL(6)

/* RBA_REG_DIGRF_RFCR_CTSMX (RW) */
#define RBA_REG_DIGRF_RFCR_CTSMX_POS                                       RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_RFCR_CTSMX_LEN                                       RBA_REG_DIGRF_UL(6)

/* RBA_REG_DIGRF_TIER_TXDTIE (RW) */
#define RBA_REG_DIGRF_TIER_TXDTIE_POS                                      RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_TIER_TXDTIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TIER_TXICLCIE (RW) */
#define RBA_REG_DIGRF_TIER_TXICLCIE_POS                                    RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_TIER_TXICLCIE_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TIER_TXUNSIE (RW) */
#define RBA_REG_DIGRF_TIER_TXUNSIE_POS                                     RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_TIER_TXUNSIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TIER_TXPNGIE (RW) */
#define RBA_REG_DIGRF_TIER_TXPNGIE_POS                                     RBA_REG_DIGRF_UL(4)
#define RBA_REG_DIGRF_TIER_TXPNGIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TIER_TXOVIE (RW) */
#define RBA_REG_DIGRF_TIER_TXOVIE_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_TIER_TXOVIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TIER_TXIIE (RW) */
#define RBA_REG_DIGRF_TIER_TXIIE_POS                                       RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_TIER_TXIIE_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXUNSIE (RW) */
#define RBA_REG_DIGRF_RIER_RXUNSIE_POS                                     RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_RIER_RXUNSIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXDIE (RW) */
#define RBA_REG_DIGRF_RIER_RXDIE_POS                                       RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_RIER_RXDIE_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXCTSIE (RW) */
#define RBA_REG_DIGRF_RIER_RXCTSIE_POS                                     RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_RIER_RXCTSIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXLCEIE (RW) */
#define RBA_REG_DIGRF_RIER_RXLCEIE_POS                                     RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_RIER_RXLCEIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXICIE (RW) */
#define RBA_REG_DIGRF_RIER_RXICIE_POS                                      RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_RIER_RXICIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXSZIE (RW) */
#define RBA_REG_DIGRF_RIER_RXSZIE_POS                                      RBA_REG_DIGRF_UL(18)
#define RBA_REG_DIGRF_RIER_RXSZIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXOFIE (RW) */
#define RBA_REG_DIGRF_RIER_RXOFIE_POS                                      RBA_REG_DIGRF_UL(19)
#define RBA_REG_DIGRF_RIER_RXOFIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXUFIE (RW) */
#define RBA_REG_DIGRF_RIER_RXUFIE_POS                                      RBA_REG_DIGRF_UL(20)
#define RBA_REG_DIGRF_RIER_RXUFIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXMXIE (RW) */
#define RBA_REG_DIGRF_RIER_RXMXIE_POS                                      RBA_REG_DIGRF_UL(21)
#define RBA_REG_DIGRF_RIER_RXMXIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXMNIE (RW) */
#define RBA_REG_DIGRF_RIER_RXMNIE_POS                                      RBA_REG_DIGRF_UL(22)
#define RBA_REG_DIGRF_RIER_RXMNIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIER_RXUOIE (RW) */
#define RBA_REG_DIGRF_RIER_RXUOIE_POS                                      RBA_REG_DIGRF_UL(23)
#define RBA_REG_DIGRF_RIER_RXUOIE_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICPONIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICPONIE_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_RIIER_ICPONIE_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICPOFIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICPOFIE_POS                                    RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_RIIER_ICPOFIE_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICTSIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICTSIE_POS                                     RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_RIIER_ICTSIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICTFIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICTFIE_POS                                     RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_RIIER_ICTFIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICRSIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICRSIE_POS                                     RBA_REG_DIGRF_UL(4)
#define RBA_REG_DIGRF_RIIER_ICRSIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICRFIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICRFIE_POS                                     RBA_REG_DIGRF_UL(5)
#define RBA_REG_DIGRF_RIIER_ICRFIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICTEIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICTEIE_POS                                     RBA_REG_DIGRF_UL(6)
#define RBA_REG_DIGRF_RIIER_ICTEIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICTDIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICTDIE_POS                                     RBA_REG_DIGRF_UL(7)
#define RBA_REG_DIGRF_RIIER_ICTDIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICCTIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICCTIE_POS                                     RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_RIIER_ICCTIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICLPIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICLPIE_POS                                     RBA_REG_DIGRF_UL(9)
#define RBA_REG_DIGRF_RIIER_ICLPIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICTOIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICTOIE_POS                                     RBA_REG_DIGRF_UL(10)
#define RBA_REG_DIGRF_RIIER_ICTOIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICPRIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICPRIE_POS                                     RBA_REG_DIGRF_UL(11)
#define RBA_REG_DIGRF_RIIER_ICPRIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICPSIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICPSIE_POS                                     RBA_REG_DIGRF_UL(12)
#define RBA_REG_DIGRF_RIIER_ICPSIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIIER_ICPFIE (RW) */
#define RBA_REG_DIGRF_RIIER_ICPFIE_POS                                     RBA_REG_DIGRF_UL(13)
#define RBA_REG_DIGRF_RIIER_ICPFIE_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLCR_PREDIV (RW) */
#define RBA_REG_DIGRF_PLLCR_PREDIV_POS                                     RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_PLLCR_PREDIV_LEN                                     RBA_REG_DIGRF_UL(2)

/* RBA_REG_DIGRF_PLLCR_FBDIV (RW) */
#define RBA_REG_DIGRF_PLLCR_FBDIV_POS                                      RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_PLLCR_FBDIV_LEN                                      RBA_REG_DIGRF_UL(6)

/* RBA_REG_DIGRF_PLLCR_FDIVEN (RW) */
#define RBA_REG_DIGRF_PLLCR_FDIVEN_POS                                     RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_PLLCR_FDIVEN_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLCR_PLCKCW (RW) */
#define RBA_REG_DIGRF_PLLCR_PLCKCW_POS                                     RBA_REG_DIGRF_UL(9)
#define RBA_REG_DIGRF_PLLCR_PLCKCW_LEN                                     RBA_REG_DIGRF_UL(2)

/* RBA_REG_DIGRF_PLLCR_LPCFG (RW) */
#define RBA_REG_DIGRF_PLLCR_LPCFG_POS                                      RBA_REG_DIGRF_UL(13)
#define RBA_REG_DIGRF_PLLCR_LPCFG_LEN                                      RBA_REG_DIGRF_UL(2)

/* RBA_REG_DIGRF_PLLCR_REFINV (RW) */
#define RBA_REG_DIGRF_PLLCR_REFINV_POS                                     RBA_REG_DIGRF_UL(15)
#define RBA_REG_DIGRF_PLLCR_REFINV_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLCR_SWPON (RW) */
#define RBA_REG_DIGRF_PLLCR_SWPON_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_PLLCR_SWPON_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLCR_SWPOFF (RW) */
#define RBA_REG_DIGRF_PLLCR_SWPOFF_POS                                     RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_PLLCR_SWPOFF_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLCR_IPTMOD (RW) */
#define RBA_REG_DIGRF_PLLCR_IPTMOD_POS                                     RBA_REG_DIGRF_UL(29)
#define RBA_REG_DIGRF_PLLCR_IPTMOD_LEN                                     RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_LCR_LVCKP (RW) */
#define RBA_REG_DIGRF_LCR_LVCKP_POS                                        RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_LCR_LVCKP_LEN                                        RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_LVCKSS (RW) */
#define RBA_REG_DIGRF_LCR_LVCKSS_POS                                       RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_LCR_LVCKSS_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_LVTXOP (RW) */
#define RBA_REG_DIGRF_LCR_LVTXOP_POS                                       RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_LCR_LVTXOP_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_LVRXOP (RW) */
#define RBA_REG_DIGRF_LCR_LVRXOP_POS                                       RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_LCR_LVRXOP_LEN                                       RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_LCR_LVLPEN (RW) */
#define RBA_REG_DIGRF_LCR_LVLPEN_POS                                       RBA_REG_DIGRF_UL(11)
#define RBA_REG_DIGRF_LCR_LVLPEN_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_LVRFEN (RW) */
#define RBA_REG_DIGRF_LCR_LVRFEN_POS                                       RBA_REG_DIGRF_UL(12)
#define RBA_REG_DIGRF_LCR_LVRFEN_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_TXCMUX (RW) */
#define RBA_REG_DIGRF_LCR_TXCMUX_POS                                       RBA_REG_DIGRF_UL(13)
#define RBA_REG_DIGRF_LCR_TXCMUX_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_LVTXOE (RW) */
#define RBA_REG_DIGRF_LCR_LVTXOE_POS                                       RBA_REG_DIGRF_UL(14)
#define RBA_REG_DIGRF_LCR_LVTXOE_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_LVRXOFF (RW) */
#define RBA_REG_DIGRF_LCR_LVRXOFF_POS                                      RBA_REG_DIGRF_UL(15)
#define RBA_REG_DIGRF_LCR_LVRXOFF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWONLR (RW) */
#define RBA_REG_DIGRF_LCR_SWONLR_POS                                       RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_LCR_SWONLR_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWOFFLR (RW) */
#define RBA_REG_DIGRF_LCR_SWOFFLR_POS                                      RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_LCR_SWOFFLR_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWONLD (RW) */
#define RBA_REG_DIGRF_LCR_SWONLD_POS                                       RBA_REG_DIGRF_UL(18)
#define RBA_REG_DIGRF_LCR_SWONLD_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWOFFLD (RW) */
#define RBA_REG_DIGRF_LCR_SWOFFLD_POS                                      RBA_REG_DIGRF_UL(19)
#define RBA_REG_DIGRF_LCR_SWOFFLD_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWSLPLR (RW) */
#define RBA_REG_DIGRF_LCR_SWSLPLR_POS                                      RBA_REG_DIGRF_UL(20)
#define RBA_REG_DIGRF_LCR_SWSLPLR_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWWKLR (RW) */
#define RBA_REG_DIGRF_LCR_SWWKLR_POS                                       RBA_REG_DIGRF_UL(21)
#define RBA_REG_DIGRF_LCR_SWWKLR_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWSLPLD (RW) */
#define RBA_REG_DIGRF_LCR_SWSLPLD_POS                                      RBA_REG_DIGRF_UL(22)
#define RBA_REG_DIGRF_LCR_SWSLPLD_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_LCR_SWWKLD (RW) */
#define RBA_REG_DIGRF_LCR_SWWKLD_POS                                       RBA_REG_DIGRF_UL(23)
#define RBA_REG_DIGRF_LCR_SWWKLD_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_UNSTCR_UNSHDR (RW) */
#define RBA_REG_DIGRF_UNSTCR_UNSHDR_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTCR_UNSHDR_LEN                                    RBA_REG_DIGRF_UL(7)

/* RBA_REG_DIGRF_UNSTCR_USNDRQ (RW) */
#define RBA_REG_DIGRF_UNSTCR_USNDRQ_POS                                    RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_UNSTCR_USNDRQ_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_UNSTDR8_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR8_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR8_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR7_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR7_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR7_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR6_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR6_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR6_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR5_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR5_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR5_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR4_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR4_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR4_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR3_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR3_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR3_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR2_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR2_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR2_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR1_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR1_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR1_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSTDR0_UNTXD (RW) */
#define RBA_REG_DIGRF_UNSTDR0_UNTXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSTDR0_UNTXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_GSR_LPCSDV (RO) */
#define RBA_REG_DIGRF_GSR_LPCSDV_POS                                       RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_GSR_LPCSDV_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_LPCHDV (RO) */
#define RBA_REG_DIGRF_GSR_LPCHDV_POS                                       RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_GSR_LPCHDV_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_LPCPDV (RO) */
#define RBA_REG_DIGRF_GSR_LPCPDV_POS                                       RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_GSR_LPCPDV_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_LPFPDV (RO) */
#define RBA_REG_DIGRF_GSR_LPFPDV_POS                                       RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_GSR_LPFPDV_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_LPTXDN (RO) */
#define RBA_REG_DIGRF_GSR_LPTXDN_POS                                       RBA_REG_DIGRF_UL(4)
#define RBA_REG_DIGRF_GSR_LPTXDN_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_DRSM (RO) */
#define RBA_REG_DIGRF_GSR_DRSM_POS                                         RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_GSR_DRSM_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_LDSM (RO) */
#define RBA_REG_DIGRF_GSR_LDSM_POS                                         RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_GSR_LDSM_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_LRMD (RO) */
#define RBA_REG_DIGRF_GSR_LRMD_POS                                         RBA_REG_DIGRF_UL(18)
#define RBA_REG_DIGRF_GSR_LRMD_LEN                                         RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_GSR_DUALMD (RO) */
#define RBA_REG_DIGRF_GSR_DUALMD_POS                                       RBA_REG_DIGRF_UL(31)
#define RBA_REG_DIGRF_GSR_DUALMD_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PISR_RXPNGD (RO) */
#define RBA_REG_DIGRF_PISR_RXPNGD_POS                                      RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_PISR_RXPNGD_LEN                                      RBA_REG_DIGRF_UL(8)

/* RBA_REG_DIGRF_DFSR_TXFCNT (RO) */
#define RBA_REG_DIGRF_DFSR_TXFCNT_POS                                      RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_DFSR_TXFCNT_LEN                                      RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_DFSR_TXDCNT (RO) */
#define RBA_REG_DIGRF_DFSR_TXDCNT_POS                                      RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_DFSR_TXDCNT_LEN                                      RBA_REG_DIGRF_UL(6)

/* RBA_REG_DIGRF_DFSR_RXFCNT (RO) */
#define RBA_REG_DIGRF_DFSR_RXFCNT_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_DFSR_RXFCNT_LEN                                      RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_DFSR_RXDCNT (RO) */
#define RBA_REG_DIGRF_DFSR_RXDCNT_POS                                      RBA_REG_DIGRF_UL(24)
#define RBA_REG_DIGRF_DFSR_RXDCNT_LEN                                      RBA_REG_DIGRF_UL(6)

/* RBA_REG_DIGRF_TISR_TXDTF (RW) */
#define RBA_REG_DIGRF_TISR_TXDTF_POS                                       RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_TISR_TXDTF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TISR_TXICLCF (RW) */
#define RBA_REG_DIGRF_TISR_TXICLCF_POS                                     RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_TISR_TXICLCF_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TISR_TXUNSF (RW) */
#define RBA_REG_DIGRF_TISR_TXUNSF_POS                                      RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_TISR_TXUNSF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TISR_TXPNGF (RW) */
#define RBA_REG_DIGRF_TISR_TXPNGF_POS                                      RBA_REG_DIGRF_UL(4)
#define RBA_REG_DIGRF_TISR_TXPNGF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TISR_TXOVF (RW) */
#define RBA_REG_DIGRF_TISR_TXOVF_POS                                       RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_TISR_TXOVF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_TISR_TXIEF (RW) */
#define RBA_REG_DIGRF_TISR_TXIEF_POS                                       RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_TISR_TXIEF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXUNSF (RW) */
#define RBA_REG_DIGRF_RISR_RXUNSF_POS                                      RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_RISR_RXUNSF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXDF (RW) */
#define RBA_REG_DIGRF_RISR_RXDF_POS                                        RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_RISR_RXDF_LEN                                        RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXCTSF (RW) */
#define RBA_REG_DIGRF_RISR_RXCTSF_POS                                      RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_RISR_RXCTSF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXLCEF (RW) */
#define RBA_REG_DIGRF_RISR_RXLCEF_POS                                      RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_RISR_RXLCEF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXICF (RW) */
#define RBA_REG_DIGRF_RISR_RXICF_POS                                       RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_RISR_RXICF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXSZF (RW) */
#define RBA_REG_DIGRF_RISR_RXSZF_POS                                       RBA_REG_DIGRF_UL(18)
#define RBA_REG_DIGRF_RISR_RXSZF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXOFF (RW) */
#define RBA_REG_DIGRF_RISR_RXOFF_POS                                       RBA_REG_DIGRF_UL(19)
#define RBA_REG_DIGRF_RISR_RXOFF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXUFF (RW) */
#define RBA_REG_DIGRF_RISR_RXUFF_POS                                       RBA_REG_DIGRF_UL(20)
#define RBA_REG_DIGRF_RISR_RXUFF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXMXF (RW) */
#define RBA_REG_DIGRF_RISR_RXMXF_POS                                       RBA_REG_DIGRF_UL(21)
#define RBA_REG_DIGRF_RISR_RXMXF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXMNF (RW) */
#define RBA_REG_DIGRF_RISR_RXMNF_POS                                       RBA_REG_DIGRF_UL(22)
#define RBA_REG_DIGRF_RISR_RXMNF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RISR_RXUOF (RW) */
#define RBA_REG_DIGRF_RISR_RXUOF_POS                                       RBA_REG_DIGRF_UL(23)
#define RBA_REG_DIGRF_RISR_RXUOF_LEN                                       RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICPONF (RW) */
#define RBA_REG_DIGRF_RIISR_ICPONF_POS                                     RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_RIISR_ICPONF_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICPOFF (RW) */
#define RBA_REG_DIGRF_RIISR_ICPOFF_POS                                     RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_RIISR_ICPOFF_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICTSF (RW) */
#define RBA_REG_DIGRF_RIISR_ICTSF_POS                                      RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_RIISR_ICTSF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICTFF (RW) */
#define RBA_REG_DIGRF_RIISR_ICTFF_POS                                      RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_RIISR_ICTFF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICRSF (RW) */
#define RBA_REG_DIGRF_RIISR_ICRSF_POS                                      RBA_REG_DIGRF_UL(4)
#define RBA_REG_DIGRF_RIISR_ICRSF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICRFF (RW) */
#define RBA_REG_DIGRF_RIISR_ICRFF_POS                                      RBA_REG_DIGRF_UL(5)
#define RBA_REG_DIGRF_RIISR_ICRFF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICTEF (RW) */
#define RBA_REG_DIGRF_RIISR_ICTEF_POS                                      RBA_REG_DIGRF_UL(6)
#define RBA_REG_DIGRF_RIISR_ICTEF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICTDF (RW) */
#define RBA_REG_DIGRF_RIISR_ICTDF_POS                                      RBA_REG_DIGRF_UL(7)
#define RBA_REG_DIGRF_RIISR_ICTDF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICCTF (RW) */
#define RBA_REG_DIGRF_RIISR_ICCTF_POS                                      RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_RIISR_ICCTF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICLPF (RW) */
#define RBA_REG_DIGRF_RIISR_ICLPF_POS                                      RBA_REG_DIGRF_UL(9)
#define RBA_REG_DIGRF_RIISR_ICLPF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICTOF (RW) */
#define RBA_REG_DIGRF_RIISR_ICTOF_POS                                      RBA_REG_DIGRF_UL(10)
#define RBA_REG_DIGRF_RIISR_ICTOF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICPRF (RW) */
#define RBA_REG_DIGRF_RIISR_ICPRF_POS                                      RBA_REG_DIGRF_UL(11)
#define RBA_REG_DIGRF_RIISR_ICPRF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICPSF (RW) */
#define RBA_REG_DIGRF_RIISR_ICPSF_POS                                      RBA_REG_DIGRF_UL(12)
#define RBA_REG_DIGRF_RIISR_ICPSF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_RIISR_ICPFF (RW) */
#define RBA_REG_DIGRF_RIISR_ICPFF_POS                                      RBA_REG_DIGRF_UL(13)
#define RBA_REG_DIGRF_RIISR_ICPFF_LEN                                      RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLLSR_LRPDS (RO) */
#define RBA_REG_DIGRF_PLLLSR_LRPDS_POS                                     RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_PLLLSR_LRPDS_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLLSR_LDPDS (RO) */
#define RBA_REG_DIGRF_PLLLSR_LDPDS_POS                                     RBA_REG_DIGRF_UL(1)
#define RBA_REG_DIGRF_PLLLSR_LDPDS_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLLSR_LRSLPS (RO) */
#define RBA_REG_DIGRF_PLLLSR_LRSLPS_POS                                    RBA_REG_DIGRF_UL(2)
#define RBA_REG_DIGRF_PLLLSR_LRSLPS_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLLSR_LDSLPS (RO) */
#define RBA_REG_DIGRF_PLLLSR_LDSLPS_POS                                    RBA_REG_DIGRF_UL(3)
#define RBA_REG_DIGRF_PLLLSR_LDSLPS_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLLSR_PLDCR (RO) */
#define RBA_REG_DIGRF_PLLLSR_PLDCR_POS                                     RBA_REG_DIGRF_UL(16)
#define RBA_REG_DIGRF_PLLLSR_PLDCR_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_PLLLSR_PLLDIS (RO) */
#define RBA_REG_DIGRF_PLLLSR_PLLDIS_POS                                    RBA_REG_DIGRF_UL(17)
#define RBA_REG_DIGRF_PLLLSR_PLLDIS_LEN                                    RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_UNSRSR_URPCNT (RW) */
#define RBA_REG_DIGRF_UNSRSR_URPCNT_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRSR_URPCNT_LEN                                    RBA_REG_DIGRF_UL(3)

/* RBA_REG_DIGRF_UNSRSR_URXDV (RW) */
#define RBA_REG_DIGRF_UNSRSR_URXDV_POS                                     RBA_REG_DIGRF_UL(8)
#define RBA_REG_DIGRF_UNSRSR_URXDV_LEN                                     RBA_REG_DIGRF_UL(1)

/* RBA_REG_DIGRF_UNSRDR8_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR8_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR8_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR7_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR7_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR7_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR6_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR6_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR6_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR5_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR5_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR5_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR4_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR4_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR4_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR3_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR3_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR3_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR2_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR2_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR2_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR1_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR1_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR1_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_UNSRDR0_UNRXD (RO) */
#define RBA_REG_DIGRF_UNSRDR0_UNRXD_POS                                    RBA_REG_DIGRF_UL(0)
#define RBA_REG_DIGRF_UNSRDR0_UNRXD_LEN                                    RBA_REG_DIGRF_UL(32)

/* RBA_REG_DIGRF_0_MCR_DATAEN (RW) */
#define RBA_REG_DIGRF_0_MCR_DATAEN_POS                                     RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_MCR_DATAEN_LEN                                     RBA_REG_DIGRF_0_UL(1)
/* RBA_REG_DIGRF_0_MCR_DRFRST (RW) */
#define RBA_REG_DIGRF_0_MCR_DRFRST_POS                                     RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_MCR_DRFRST_LEN                                     RBA_REG_DIGRF_0_UL(1)
/* RBA_REG_DIGRF_0_MCR_CTSEN (RW) */
#define RBA_REG_DIGRF_0_MCR_CTSEN_POS                                      RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_MCR_CTSEN_LEN                                      RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_TXARBD (RW) */
#define RBA_REG_DIGRF_0_MCR_TXARBD_POS                                     RBA_REG_DIGRF_0_UL(4)
#define RBA_REG_DIGRF_0_MCR_TXARBD_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_TXEN (RW) */
#define RBA_REG_DIGRF_0_MCR_TXEN_POS                                       RBA_REG_DIGRF_0_UL(13)
#define RBA_REG_DIGRF_0_MCR_TXEN_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_RXEN (RW) */
#define RBA_REG_DIGRF_0_MCR_RXEN_POS                                       RBA_REG_DIGRF_0_UL(14)
#define RBA_REG_DIGRF_0_MCR_RXEN_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_DRFEN (RW) */
#define RBA_REG_DIGRF_0_MCR_DRFEN_POS                                      RBA_REG_DIGRF_0_UL(15)
#define RBA_REG_DIGRF_0_MCR_DRFEN_LEN                                      RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_LSSEL (RW) */
#define RBA_REG_DIGRF_0_MCR_LSSEL_POS                                      RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_MCR_LSSEL_LEN                                      RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_IPGDBG (RW) */
#define RBA_REG_DIGRF_0_MCR_IPGDBG_POS                                     RBA_REG_DIGRF_0_UL(24)
#define RBA_REG_DIGRF_0_MCR_IPGDBG_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_MCR_MSEN (RW) */
#define RBA_REG_DIGRF_0_MCR_MSEN_POS                                       RBA_REG_DIGRF_0_UL(31)
#define RBA_REG_DIGRF_0_MCR_MSEN_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_SCR_TDR (RW) */
#define RBA_REG_DIGRF_0_SCR_TDR_POS                                        RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_SCR_TDR_LEN                                        RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_SCR_RDR (RW) */
#define RBA_REG_DIGRF_0_SCR_RDR_POS                                        RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_SCR_RDR_LEN                                        RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_SCR_DRMD (RW) */
#define RBA_REG_DIGRF_0_SCR_DRMD_POS                                       RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_SCR_DRMD_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_COCR_PHSSEL (RW) */
#define RBA_REG_DIGRF_0_COCR_PHSSEL_POS                                    RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_COCR_PHSSEL_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_COCR_CORRTH (RW) */
#define RBA_REG_DIGRF_0_COCR_CORRTH_POS                                    RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_COCR_CORRTH_LEN                                    RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_COCR_SMPSEL (RW) */
#define RBA_REG_DIGRF_0_COCR_SMPSEL_POS                                    RBA_REG_DIGRF_0_UL(24)
#define RBA_REG_DIGRF_0_COCR_SMPSEL_LEN                                    RBA_REG_DIGRF_0_UL(8)

/* RBA_REG_DIGRF_0_TMCR_LPFRMTH (RW) */
#define RBA_REG_DIGRF_0_TMCR_LPFRMTH_POS                                   RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_TMCR_LPFRMTH_LEN                                   RBA_REG_DIGRF_0_UL(16)

/* RBA_REG_DIGRF_0_TMCR_LPMOD (RW) */
#define RBA_REG_DIGRF_0_TMCR_LPMOD_POS                                     RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_TMCR_LPMOD_LEN                                     RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_TMCR_LPON (RW) */
#define RBA_REG_DIGRF_0_TMCR_LPON_POS                                      RBA_REG_DIGRF_0_UL(24)
#define RBA_REG_DIGRF_0_TMCR_LPON_LEN                                      RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TMCR_CLKTST (RW) */
#define RBA_REG_DIGRF_0_TMCR_CLKTST_POS                                    RBA_REG_DIGRF_0_UL(25)
#define RBA_REG_DIGRF_0_TMCR_CLKTST_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_ALCR_LPFMCNT (RW) */
#define RBA_REG_DIGRF_0_ALCR_LPFMCNT_POS                                   RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_ALCR_LPFMCNT_LEN                                   RBA_REG_DIGRF_0_UL(16)

/* RBA_REG_DIGRF_0_ALCR_LPCNTEN (RW) */
#define RBA_REG_DIGRF_0_ALCR_LPCNTEN_POS                                   RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_ALCR_LPCNTEN_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RCDCR_DRCNT (RW) */
#define RBA_REG_DIGRF_0_RCDCR_DRCNT_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_RCDCR_DRCNT_LEN                                    RBA_REG_DIGRF_0_UL(4)

/* RBA_REG_DIGRF_0_SLCR_LWKCNT (RW) */
#define RBA_REG_DIGRF_0_SLCR_LWKCNT_POS                                    RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_SLCR_LWKCNT_LEN                                    RBA_REG_DIGRF_0_UL(4)

/* RBA_REG_DIGRF_0_SLCR_HWKCNT (RW) */
#define RBA_REG_DIGRF_0_SLCR_HWKCNT_POS                                    RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_SLCR_HWKCNT_LEN                                    RBA_REG_DIGRF_0_UL(8)

/* RBA_REG_DIGRF_0_SLCR_LSCNT (RW) */
#define RBA_REG_DIGRF_0_SLCR_LSCNT_POS                                     RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_SLCR_LSCNT_LEN                                     RBA_REG_DIGRF_0_UL(4)

/* RBA_REG_DIGRF_0_SLCR_HSCNT (RW) */
#define RBA_REG_DIGRF_0_SLCR_HSCNT_POS                                     RBA_REG_DIGRF_0_UL(24)
#define RBA_REG_DIGRF_0_SLCR_HSCNT_LEN                                     RBA_REG_DIGRF_0_UL(8)

/* RBA_REG_DIGRF_0_ICR_ICLCPLD (RW) */
#define RBA_REG_DIGRF_0_ICR_ICLCPLD_POS                                    RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_ICR_ICLCPLD_LEN                                    RBA_REG_DIGRF_0_UL(8)

/* RBA_REG_DIGRF_0_ICR_SNDICLC (RW) */
#define RBA_REG_DIGRF_0_ICR_SNDICLC_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_ICR_SNDICLC_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_ICR_ICLCSEQ (RW) */
#define RBA_REG_DIGRF_0_ICR_ICLCSEQ_POS                                    RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_ICR_ICLCSEQ_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PICR_PNGPYLD (RW) */
#define RBA_REG_DIGRF_0_PICR_PNGPYLD_POS                                   RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_PICR_PNGPYLD_LEN                                   RBA_REG_DIGRF_0_UL(8)

/* RBA_REG_DIGRF_0_PICR_PNGAUTO (RW) */
#define RBA_REG_DIGRF_0_PICR_PNGAUTO_POS                                   RBA_REG_DIGRF_0_UL(15)
#define RBA_REG_DIGRF_0_PICR_PNGAUTO_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PICR_PNGREQ (RW) */
#define RBA_REG_DIGRF_0_PICR_PNGREQ_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_PICR_PNGREQ_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RFCR_CTSMN (RW) */
#define RBA_REG_DIGRF_0_RFCR_CTSMN_POS                                     RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_RFCR_CTSMN_LEN                                     RBA_REG_DIGRF_0_UL(6)

/* RBA_REG_DIGRF_0_RFCR_CTSMX (RW) */
#define RBA_REG_DIGRF_0_RFCR_CTSMX_POS                                     RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_RFCR_CTSMX_LEN                                     RBA_REG_DIGRF_0_UL(6)

/* RBA_REG_DIGRF_0_TIER_TXDTIE (RW) */
#define RBA_REG_DIGRF_0_TIER_TXDTIE_POS                                    RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_TIER_TXDTIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TIER_TXICLCIE (RW) */
#define RBA_REG_DIGRF_0_TIER_TXICLCIE_POS                                  RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_TIER_TXICLCIE_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TIER_TXUNSIE (RW) */
#define RBA_REG_DIGRF_0_TIER_TXUNSIE_POS                                   RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_TIER_TXUNSIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TIER_TXPNGIE (RW) */
#define RBA_REG_DIGRF_0_TIER_TXPNGIE_POS                                   RBA_REG_DIGRF_0_UL(4)
#define RBA_REG_DIGRF_0_TIER_TXPNGIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TIER_TXOVIE (RW) */
#define RBA_REG_DIGRF_0_TIER_TXOVIE_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_TIER_TXOVIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TIER_TXIIE (RW) */
#define RBA_REG_DIGRF_0_TIER_TXIIE_POS                                     RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_TIER_TXIIE_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXUNSIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXUNSIE_POS                                   RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_RIER_RXUNSIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXDIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXDIE_POS                                     RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_RIER_RXDIE_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXCTSIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXCTSIE_POS                                   RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_RIER_RXCTSIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXLCEIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXLCEIE_POS                                   RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_RIER_RXLCEIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXICIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXICIE_POS                                    RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_RIER_RXICIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXSZIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXSZIE_POS                                    RBA_REG_DIGRF_0_UL(18)
#define RBA_REG_DIGRF_0_RIER_RXSZIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXOFIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXOFIE_POS                                    RBA_REG_DIGRF_0_UL(19)
#define RBA_REG_DIGRF_0_RIER_RXOFIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXUFIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXUFIE_POS                                    RBA_REG_DIGRF_0_UL(20)
#define RBA_REG_DIGRF_0_RIER_RXUFIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXMXIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXMXIE_POS                                    RBA_REG_DIGRF_0_UL(21)
#define RBA_REG_DIGRF_0_RIER_RXMXIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXMNIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXMNIE_POS                                    RBA_REG_DIGRF_0_UL(22)
#define RBA_REG_DIGRF_0_RIER_RXMNIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIER_RXUOIE (RW) */
#define RBA_REG_DIGRF_0_RIER_RXUOIE_POS                                    RBA_REG_DIGRF_0_UL(23)
#define RBA_REG_DIGRF_0_RIER_RXUOIE_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICPONIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICPONIE_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_RIIER_ICPONIE_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICPOFIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICPOFIE_POS                                  RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_RIIER_ICPOFIE_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICTSIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICTSIE_POS                                   RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_RIIER_ICTSIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICTFIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICTFIE_POS                                   RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_RIIER_ICTFIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICRSIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICRSIE_POS                                   RBA_REG_DIGRF_0_UL(4)
#define RBA_REG_DIGRF_0_RIIER_ICRSIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICRFIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICRFIE_POS                                   RBA_REG_DIGRF_0_UL(5)
#define RBA_REG_DIGRF_0_RIIER_ICRFIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICTEIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICTEIE_POS                                   RBA_REG_DIGRF_0_UL(6)
#define RBA_REG_DIGRF_0_RIIER_ICTEIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICTDIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICTDIE_POS                                   RBA_REG_DIGRF_0_UL(7)
#define RBA_REG_DIGRF_0_RIIER_ICTDIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICCTIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICCTIE_POS                                   RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_RIIER_ICCTIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICLPIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICLPIE_POS                                   RBA_REG_DIGRF_0_UL(9)
#define RBA_REG_DIGRF_0_RIIER_ICLPIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICTOIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICTOIE_POS                                   RBA_REG_DIGRF_0_UL(10)
#define RBA_REG_DIGRF_0_RIIER_ICTOIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICPRIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICPRIE_POS                                   RBA_REG_DIGRF_0_UL(11)
#define RBA_REG_DIGRF_0_RIIER_ICPRIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICPSIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICPSIE_POS                                   RBA_REG_DIGRF_0_UL(12)
#define RBA_REG_DIGRF_0_RIIER_ICPSIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIIER_ICPFIE (RW) */
#define RBA_REG_DIGRF_0_RIIER_ICPFIE_POS                                   RBA_REG_DIGRF_0_UL(13)
#define RBA_REG_DIGRF_0_RIIER_ICPFIE_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLCR_PREDIV (RW) */
#define RBA_REG_DIGRF_0_PLLCR_PREDIV_POS                                   RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_PLLCR_PREDIV_LEN                                   RBA_REG_DIGRF_0_UL(2)

/* RBA_REG_DIGRF_0_PLLCR_FBDIV (RW) */
#define RBA_REG_DIGRF_0_PLLCR_FBDIV_POS                                    RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_PLLCR_FBDIV_LEN                                    RBA_REG_DIGRF_0_UL(6)

/* RBA_REG_DIGRF_0_PLLCR_FDIVEN (RW) */
#define RBA_REG_DIGRF_0_PLLCR_FDIVEN_POS                                   RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_PLLCR_FDIVEN_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLCR_PLCKCW (RW) */
#define RBA_REG_DIGRF_0_PLLCR_PLCKCW_POS                                   RBA_REG_DIGRF_0_UL(9)
#define RBA_REG_DIGRF_0_PLLCR_PLCKCW_LEN                                   RBA_REG_DIGRF_0_UL(2)

/* RBA_REG_DIGRF_0_PLLCR_LPCFG (RW) */
#define RBA_REG_DIGRF_0_PLLCR_LPCFG_POS                                    RBA_REG_DIGRF_0_UL(13)
#define RBA_REG_DIGRF_0_PLLCR_LPCFG_LEN                                    RBA_REG_DIGRF_0_UL(2)

/* RBA_REG_DIGRF_0_PLLCR_REFINV (RW) */
#define RBA_REG_DIGRF_0_PLLCR_REFINV_POS                                   RBA_REG_DIGRF_0_UL(15)
#define RBA_REG_DIGRF_0_PLLCR_REFINV_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLCR_SWPON (RW) */
#define RBA_REG_DIGRF_0_PLLCR_SWPON_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_PLLCR_SWPON_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLCR_SWPOFF (RW) */
#define RBA_REG_DIGRF_0_PLLCR_SWPOFF_POS                                   RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_PLLCR_SWPOFF_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLCR_IPTMOD (RW) */
#define RBA_REG_DIGRF_0_PLLCR_IPTMOD_POS                                   RBA_REG_DIGRF_0_UL(29)
#define RBA_REG_DIGRF_0_PLLCR_IPTMOD_LEN                                   RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_LCR_LVCKP (RW) */
#define RBA_REG_DIGRF_0_LCR_LVCKP_POS                                      RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_LCR_LVCKP_LEN                                      RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_LVCKSS (RW) */
#define RBA_REG_DIGRF_0_LCR_LVCKSS_POS                                     RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_LCR_LVCKSS_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_LVTXOP (RW) */
#define RBA_REG_DIGRF_0_LCR_LVTXOP_POS                                     RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_LCR_LVTXOP_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_LVRXOP (RW) */
#define RBA_REG_DIGRF_0_LCR_LVRXOP_POS                                     RBA_REG_DIGRF_0_UL(7)
#define RBA_REG_DIGRF_0_LCR_LVRXOP_LEN                                     RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_LCR_LVLPEN (RW) */
#define RBA_REG_DIGRF_0_LCR_LVLPEN_POS                                     RBA_REG_DIGRF_0_UL(11)
#define RBA_REG_DIGRF_0_LCR_LVLPEN_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_LVRFEN (RW) */
#define RBA_REG_DIGRF_0_LCR_LVRFEN_POS                                     RBA_REG_DIGRF_0_UL(12)
#define RBA_REG_DIGRF_0_LCR_LVRFEN_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_TXCMUX (RW) */
#define RBA_REG_DIGRF_0_LCR_TXCMUX_POS                                     RBA_REG_DIGRF_0_UL(13)
#define RBA_REG_DIGRF_0_LCR_TXCMUX_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_LVTXOE (RW) */
#define RBA_REG_DIGRF_0_LCR_LVTXOE_POS                                     RBA_REG_DIGRF_0_UL(14)
#define RBA_REG_DIGRF_0_LCR_LVTXOE_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_LVRXOFF (RW) */
#define RBA_REG_DIGRF_0_LCR_LVRXOFF_POS                                    RBA_REG_DIGRF_0_UL(15)
#define RBA_REG_DIGRF_0_LCR_LVRXOFF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWONLR (RW) */
#define RBA_REG_DIGRF_0_LCR_SWONLR_POS                                     RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_LCR_SWONLR_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWOFFLR (RW) */
#define RBA_REG_DIGRF_0_LCR_SWOFFLR_POS                                    RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_LCR_SWOFFLR_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWONLD (RW) */
#define RBA_REG_DIGRF_0_LCR_SWONLD_POS                                     RBA_REG_DIGRF_0_UL(18)
#define RBA_REG_DIGRF_0_LCR_SWONLD_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWOFFLD (RW) */
#define RBA_REG_DIGRF_0_LCR_SWOFFLD_POS                                    RBA_REG_DIGRF_0_UL(19)
#define RBA_REG_DIGRF_0_LCR_SWOFFLD_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWSLPLR (RW) */
#define RBA_REG_DIGRF_0_LCR_SWSLPLR_POS                                    RBA_REG_DIGRF_0_UL(20)
#define RBA_REG_DIGRF_0_LCR_SWSLPLR_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWWKLR (RW) */
#define RBA_REG_DIGRF_0_LCR_SWWKLR_POS                                     RBA_REG_DIGRF_0_UL(21)
#define RBA_REG_DIGRF_0_LCR_SWWKLR_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWSLPLD (RW) */
#define RBA_REG_DIGRF_0_LCR_SWSLPLD_POS                                    RBA_REG_DIGRF_0_UL(22)
#define RBA_REG_DIGRF_0_LCR_SWSLPLD_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_LCR_SWWKLD (RW) */
#define RBA_REG_DIGRF_0_LCR_SWWKLD_POS                                     RBA_REG_DIGRF_0_UL(23)
#define RBA_REG_DIGRF_0_LCR_SWWKLD_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_UNSTCR_UNSHDR (RW) */
#define RBA_REG_DIGRF_0_UNSTCR_UNSHDR_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTCR_UNSHDR_LEN                                  RBA_REG_DIGRF_0_UL(7)

/* RBA_REG_DIGRF_0_UNSTCR_USNDRQ (RW) */
#define RBA_REG_DIGRF_0_UNSTCR_USNDRQ_POS                                  RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_UNSTCR_USNDRQ_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_UNSTDR8_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR8_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR8_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR7_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR7_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR7_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR6_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR6_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR6_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR5_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR5_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR5_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR4_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR4_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR4_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR3_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR3_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR3_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR2_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR2_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR2_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR1_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR1_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR1_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSTDR0_UNTXD (RW) */
#define RBA_REG_DIGRF_0_UNSTDR0_UNTXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSTDR0_UNTXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_GSR_LPCSDV (RO) */
#define RBA_REG_DIGRF_0_GSR_LPCSDV_POS                                     RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_GSR_LPCSDV_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_LPCHDV (RO) */
#define RBA_REG_DIGRF_0_GSR_LPCHDV_POS                                     RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_GSR_LPCHDV_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_LPCPDV (RO) */
#define RBA_REG_DIGRF_0_GSR_LPCPDV_POS                                     RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_GSR_LPCPDV_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_LPFPDV (RO) */
#define RBA_REG_DIGRF_0_GSR_LPFPDV_POS                                     RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_GSR_LPFPDV_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_LPTXDN (RO) */
#define RBA_REG_DIGRF_0_GSR_LPTXDN_POS                                     RBA_REG_DIGRF_0_UL(4)
#define RBA_REG_DIGRF_0_GSR_LPTXDN_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_DRSM (RO) */
#define RBA_REG_DIGRF_0_GSR_DRSM_POS                                       RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_GSR_DRSM_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_LDSM (RO) */
#define RBA_REG_DIGRF_0_GSR_LDSM_POS                                       RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_GSR_LDSM_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_LRMD (RO) */
#define RBA_REG_DIGRF_0_GSR_LRMD_POS                                       RBA_REG_DIGRF_0_UL(18)
#define RBA_REG_DIGRF_0_GSR_LRMD_LEN                                       RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_GSR_DUALMD (RO) */
#define RBA_REG_DIGRF_0_GSR_DUALMD_POS                                     RBA_REG_DIGRF_0_UL(31)
#define RBA_REG_DIGRF_0_GSR_DUALMD_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PISR_RXPNGD (RO) */
#define RBA_REG_DIGRF_0_PISR_RXPNGD_POS                                    RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_PISR_RXPNGD_LEN                                    RBA_REG_DIGRF_0_UL(8)

/* RBA_REG_DIGRF_0_DFSR_TXFCNT (RO) */
#define RBA_REG_DIGRF_0_DFSR_TXFCNT_POS                                    RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_DFSR_TXFCNT_LEN                                    RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_DFSR_TXDCNT (RO) */
#define RBA_REG_DIGRF_0_DFSR_TXDCNT_POS                                    RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_DFSR_TXDCNT_LEN                                    RBA_REG_DIGRF_0_UL(6)

/* RBA_REG_DIGRF_0_DFSR_RXFCNT (RO) */
#define RBA_REG_DIGRF_0_DFSR_RXFCNT_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_DFSR_RXFCNT_LEN                                    RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_DFSR_RXDCNT (RO) */
#define RBA_REG_DIGRF_0_DFSR_RXDCNT_POS                                    RBA_REG_DIGRF_0_UL(24)
#define RBA_REG_DIGRF_0_DFSR_RXDCNT_LEN                                    RBA_REG_DIGRF_0_UL(6)

/* RBA_REG_DIGRF_0_TISR_TXDTF (RW) */
#define RBA_REG_DIGRF_0_TISR_TXDTF_POS                                     RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_TISR_TXDTF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TISR_TXICLCF (RW) */
#define RBA_REG_DIGRF_0_TISR_TXICLCF_POS                                   RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_TISR_TXICLCF_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TISR_TXUNSF (RW) */
#define RBA_REG_DIGRF_0_TISR_TXUNSF_POS                                    RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_TISR_TXUNSF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TISR_TXPNGF (RW) */
#define RBA_REG_DIGRF_0_TISR_TXPNGF_POS                                    RBA_REG_DIGRF_0_UL(4)
#define RBA_REG_DIGRF_0_TISR_TXPNGF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TISR_TXOVF (RW) */
#define RBA_REG_DIGRF_0_TISR_TXOVF_POS                                     RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_TISR_TXOVF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_TISR_TXIEF (RW) */
#define RBA_REG_DIGRF_0_TISR_TXIEF_POS                                     RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_TISR_TXIEF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXUNSF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXUNSF_POS                                    RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_RISR_RXUNSF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXDF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXDF_POS                                      RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_RISR_RXDF_LEN                                      RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXCTSF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXCTSF_POS                                    RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_RISR_RXCTSF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXLCEF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXLCEF_POS                                    RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_RISR_RXLCEF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXICF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXICF_POS                                     RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_RISR_RXICF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXSZF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXSZF_POS                                     RBA_REG_DIGRF_0_UL(18)
#define RBA_REG_DIGRF_0_RISR_RXSZF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXOFF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXOFF_POS                                     RBA_REG_DIGRF_0_UL(19)
#define RBA_REG_DIGRF_0_RISR_RXOFF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXUFF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXUFF_POS                                     RBA_REG_DIGRF_0_UL(20)
#define RBA_REG_DIGRF_0_RISR_RXUFF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXMXF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXMXF_POS                                     RBA_REG_DIGRF_0_UL(21)
#define RBA_REG_DIGRF_0_RISR_RXMXF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXMNF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXMNF_POS                                     RBA_REG_DIGRF_0_UL(22)
#define RBA_REG_DIGRF_0_RISR_RXMNF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RISR_RXUOF (RW) */
#define RBA_REG_DIGRF_0_RISR_RXUOF_POS                                     RBA_REG_DIGRF_0_UL(23)
#define RBA_REG_DIGRF_0_RISR_RXUOF_LEN                                     RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICPONF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICPONF_POS                                   RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_RIISR_ICPONF_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICPOFF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICPOFF_POS                                   RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_RIISR_ICPOFF_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICTSF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICTSF_POS                                    RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_RIISR_ICTSF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICTFF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICTFF_POS                                    RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_RIISR_ICTFF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICRSF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICRSF_POS                                    RBA_REG_DIGRF_0_UL(4)
#define RBA_REG_DIGRF_0_RIISR_ICRSF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICRFF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICRFF_POS                                    RBA_REG_DIGRF_0_UL(5)
#define RBA_REG_DIGRF_0_RIISR_ICRFF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICTEF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICTEF_POS                                    RBA_REG_DIGRF_0_UL(6)
#define RBA_REG_DIGRF_0_RIISR_ICTEF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICTDF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICTDF_POS                                    RBA_REG_DIGRF_0_UL(7)
#define RBA_REG_DIGRF_0_RIISR_ICTDF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICCTF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICCTF_POS                                    RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_RIISR_ICCTF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICLPF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICLPF_POS                                    RBA_REG_DIGRF_0_UL(9)
#define RBA_REG_DIGRF_0_RIISR_ICLPF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICTOF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICTOF_POS                                    RBA_REG_DIGRF_0_UL(10)
#define RBA_REG_DIGRF_0_RIISR_ICTOF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICPRF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICPRF_POS                                    RBA_REG_DIGRF_0_UL(11)
#define RBA_REG_DIGRF_0_RIISR_ICPRF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICPSF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICPSF_POS                                    RBA_REG_DIGRF_0_UL(12)
#define RBA_REG_DIGRF_0_RIISR_ICPSF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_RIISR_ICPFF (RW) */
#define RBA_REG_DIGRF_0_RIISR_ICPFF_POS                                    RBA_REG_DIGRF_0_UL(13)
#define RBA_REG_DIGRF_0_RIISR_ICPFF_LEN                                    RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLLSR_LRPDS (RO) */
#define RBA_REG_DIGRF_0_PLLLSR_LRPDS_POS                                   RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_PLLLSR_LRPDS_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLLSR_LDPDS (RO) */
#define RBA_REG_DIGRF_0_PLLLSR_LDPDS_POS                                   RBA_REG_DIGRF_0_UL(1)
#define RBA_REG_DIGRF_0_PLLLSR_LDPDS_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLLSR_LRSLPS (RO) */
#define RBA_REG_DIGRF_0_PLLLSR_LRSLPS_POS                                  RBA_REG_DIGRF_0_UL(2)
#define RBA_REG_DIGRF_0_PLLLSR_LRSLPS_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLLSR_LDSLPS (RO) */
#define RBA_REG_DIGRF_0_PLLLSR_LDSLPS_POS                                  RBA_REG_DIGRF_0_UL(3)
#define RBA_REG_DIGRF_0_PLLLSR_LDSLPS_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLLSR_PLDCR (RO) */
#define RBA_REG_DIGRF_0_PLLLSR_PLDCR_POS                                   RBA_REG_DIGRF_0_UL(16)
#define RBA_REG_DIGRF_0_PLLLSR_PLDCR_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_PLLLSR_PLLDIS (RO) */
#define RBA_REG_DIGRF_0_PLLLSR_PLLDIS_POS                                  RBA_REG_DIGRF_0_UL(17)
#define RBA_REG_DIGRF_0_PLLLSR_PLLDIS_LEN                                  RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_UNSRSR_URPCNT (RW) */
#define RBA_REG_DIGRF_0_UNSRSR_URPCNT_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRSR_URPCNT_LEN                                  RBA_REG_DIGRF_0_UL(3)

/* RBA_REG_DIGRF_0_UNSRSR_URXDV (RW) */
#define RBA_REG_DIGRF_0_UNSRSR_URXDV_POS                                   RBA_REG_DIGRF_0_UL(8)
#define RBA_REG_DIGRF_0_UNSRSR_URXDV_LEN                                   RBA_REG_DIGRF_0_UL(1)

/* RBA_REG_DIGRF_0_UNSRDR8_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR8_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR8_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR7_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR7_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR7_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR6_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR6_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR6_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR5_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR5_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR5_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR4_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR4_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR4_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR3_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR3_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR3_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR2_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR2_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR2_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR1_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR1_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR1_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_0_UNSRDR0_UNRXD (RO) */
#define RBA_REG_DIGRF_0_UNSRDR0_UNRXD_POS                                  RBA_REG_DIGRF_0_UL(0)
#define RBA_REG_DIGRF_0_UNSRDR0_UNRXD_LEN                                  RBA_REG_DIGRF_0_UL(32)

/* RBA_REG_DIGRF_1_MCR_DATAEN (RW) */
#define RBA_REG_DIGRF_1_MCR_DATAEN_POS                                     RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_MCR_DATAEN_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_DRFRST (RW) */
#define RBA_REG_DIGRF_1_MCR_DRFRST_POS                                     RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_MCR_DRFRST_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_CTSEN (RW) */
#define RBA_REG_DIGRF_1_MCR_CTSEN_POS                                      RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_MCR_CTSEN_LEN                                      RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_TXARBD (RW) */
#define RBA_REG_DIGRF_1_MCR_TXARBD_POS                                     RBA_REG_DIGRF_1_UL(4)
#define RBA_REG_DIGRF_1_MCR_TXARBD_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_TXEN (RW) */
#define RBA_REG_DIGRF_1_MCR_TXEN_POS                                       RBA_REG_DIGRF_1_UL(13)
#define RBA_REG_DIGRF_1_MCR_TXEN_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_RXEN (RW) */
#define RBA_REG_DIGRF_1_MCR_RXEN_POS                                       RBA_REG_DIGRF_1_UL(14)
#define RBA_REG_DIGRF_1_MCR_RXEN_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_DRFEN (RW) */
#define RBA_REG_DIGRF_1_MCR_DRFEN_POS                                      RBA_REG_DIGRF_1_UL(15)
#define RBA_REG_DIGRF_1_MCR_DRFEN_LEN                                      RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_LSSEL (RW) */
#define RBA_REG_DIGRF_1_MCR_LSSEL_POS                                      RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_MCR_LSSEL_LEN                                      RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_IPGDBG (RW) */
#define RBA_REG_DIGRF_1_MCR_IPGDBG_POS                                     RBA_REG_DIGRF_1_UL(24)
#define RBA_REG_DIGRF_1_MCR_IPGDBG_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_MCR_MSEN (RW) */
#define RBA_REG_DIGRF_1_MCR_MSEN_POS                                       RBA_REG_DIGRF_1_UL(31)
#define RBA_REG_DIGRF_1_MCR_MSEN_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_SCR_TDR (RW) */
#define RBA_REG_DIGRF_1_SCR_TDR_POS                                        RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_SCR_TDR_LEN                                        RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_SCR_RDR (RW) */
#define RBA_REG_DIGRF_1_SCR_RDR_POS                                        RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_SCR_RDR_LEN                                        RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_SCR_DRMD (RW) */
#define RBA_REG_DIGRF_1_SCR_DRMD_POS                                       RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_SCR_DRMD_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_COCR_PHSSEL (RW) */
#define RBA_REG_DIGRF_1_COCR_PHSSEL_POS                                    RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_COCR_PHSSEL_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_COCR_CORRTH (RW) */
#define RBA_REG_DIGRF_1_COCR_CORRTH_POS                                    RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_COCR_CORRTH_LEN                                    RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_COCR_SMPSEL (RW) */
#define RBA_REG_DIGRF_1_COCR_SMPSEL_POS                                    RBA_REG_DIGRF_1_UL(24)
#define RBA_REG_DIGRF_1_COCR_SMPSEL_LEN                                    RBA_REG_DIGRF_1_UL(8)

/* RBA_REG_DIGRF_1_TMCR_LPFRMTH (RW) */
#define RBA_REG_DIGRF_1_TMCR_LPFRMTH_POS                                   RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_TMCR_LPFRMTH_LEN                                   RBA_REG_DIGRF_1_UL(16)

/* RBA_REG_DIGRF_1_TMCR_LPMOD (RW) */
#define RBA_REG_DIGRF_1_TMCR_LPMOD_POS                                     RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_TMCR_LPMOD_LEN                                     RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_TMCR_LPON (RW) */
#define RBA_REG_DIGRF_1_TMCR_LPON_POS                                      RBA_REG_DIGRF_1_UL(24)
#define RBA_REG_DIGRF_1_TMCR_LPON_LEN                                      RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TMCR_CLKTST (RW) */
#define RBA_REG_DIGRF_1_TMCR_CLKTST_POS                                    RBA_REG_DIGRF_1_UL(25)
#define RBA_REG_DIGRF_1_TMCR_CLKTST_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_ALCR_LPFMCNT (RW) */
#define RBA_REG_DIGRF_1_ALCR_LPFMCNT_POS                                   RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_ALCR_LPFMCNT_LEN                                   RBA_REG_DIGRF_1_UL(16)

/* RBA_REG_DIGRF_1_ALCR_LPCNTEN (RW) */
#define RBA_REG_DIGRF_1_ALCR_LPCNTEN_POS                                   RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_ALCR_LPCNTEN_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RCDCR_DRCNT (RW) */
#define RBA_REG_DIGRF_1_RCDCR_DRCNT_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_RCDCR_DRCNT_LEN                                    RBA_REG_DIGRF_1_UL(4)

/* RBA_REG_DIGRF_1_SLCR_LWKCNT (RW) */
#define RBA_REG_DIGRF_1_SLCR_LWKCNT_POS                                    RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_SLCR_LWKCNT_LEN                                    RBA_REG_DIGRF_1_UL(4)

/* RBA_REG_DIGRF_1_SLCR_HWKCNT (RW) */
#define RBA_REG_DIGRF_1_SLCR_HWKCNT_POS                                    RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_SLCR_HWKCNT_LEN                                    RBA_REG_DIGRF_1_UL(8)

/* RBA_REG_DIGRF_1_SLCR_LSCNT (RW) */
#define RBA_REG_DIGRF_1_SLCR_LSCNT_POS                                     RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_SLCR_LSCNT_LEN                                     RBA_REG_DIGRF_1_UL(4)

/* RBA_REG_DIGRF_1_SLCR_HSCNT (RW) */
#define RBA_REG_DIGRF_1_SLCR_HSCNT_POS                                     RBA_REG_DIGRF_1_UL(24)
#define RBA_REG_DIGRF_1_SLCR_HSCNT_LEN                                     RBA_REG_DIGRF_1_UL(8)

/* RBA_REG_DIGRF_1_ICR_ICLCPLD (RW) */
#define RBA_REG_DIGRF_1_ICR_ICLCPLD_POS                                    RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_ICR_ICLCPLD_LEN                                    RBA_REG_DIGRF_1_UL(8)

/* RBA_REG_DIGRF_1_ICR_SNDICLC (RW) */
#define RBA_REG_DIGRF_1_ICR_SNDICLC_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_ICR_SNDICLC_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_ICR_ICLCSEQ (RW) */
#define RBA_REG_DIGRF_1_ICR_ICLCSEQ_POS                                    RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_ICR_ICLCSEQ_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PICR_PNGPYLD (RW) */
#define RBA_REG_DIGRF_1_PICR_PNGPYLD_POS                                   RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_PICR_PNGPYLD_LEN                                   RBA_REG_DIGRF_1_UL(8)

/* RBA_REG_DIGRF_1_PICR_PNGAUTO (RW) */
#define RBA_REG_DIGRF_1_PICR_PNGAUTO_POS                                   RBA_REG_DIGRF_1_UL(15)
#define RBA_REG_DIGRF_1_PICR_PNGAUTO_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PICR_PNGREQ (RW) */
#define RBA_REG_DIGRF_1_PICR_PNGREQ_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_PICR_PNGREQ_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RFCR_CTSMN (RW) */
#define RBA_REG_DIGRF_1_RFCR_CTSMN_POS                                     RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_RFCR_CTSMN_LEN                                     RBA_REG_DIGRF_1_UL(6)

/* RBA_REG_DIGRF_1_RFCR_CTSMX (RW) */
#define RBA_REG_DIGRF_1_RFCR_CTSMX_POS                                     RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_RFCR_CTSMX_LEN                                     RBA_REG_DIGRF_1_UL(6)

/* RBA_REG_DIGRF_1_TIER_TXDTIE (RW) */
#define RBA_REG_DIGRF_1_TIER_TXDTIE_POS                                    RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_TIER_TXDTIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TIER_TXICLCIE (RW) */
#define RBA_REG_DIGRF_1_TIER_TXICLCIE_POS                                  RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_TIER_TXICLCIE_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TIER_TXUNSIE (RW) */
#define RBA_REG_DIGRF_1_TIER_TXUNSIE_POS                                   RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_TIER_TXUNSIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TIER_TXPNGIE (RW) */
#define RBA_REG_DIGRF_1_TIER_TXPNGIE_POS                                   RBA_REG_DIGRF_1_UL(4)
#define RBA_REG_DIGRF_1_TIER_TXPNGIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TIER_TXOVIE (RW) */
#define RBA_REG_DIGRF_1_TIER_TXOVIE_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_TIER_TXOVIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TIER_TXIIE (RW) */
#define RBA_REG_DIGRF_1_TIER_TXIIE_POS                                     RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_TIER_TXIIE_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXUNSIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXUNSIE_POS                                   RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_RIER_RXUNSIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXDIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXDIE_POS                                     RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_RIER_RXDIE_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXCTSIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXCTSIE_POS                                   RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_RIER_RXCTSIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXLCEIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXLCEIE_POS                                   RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_RIER_RXLCEIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXICIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXICIE_POS                                    RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_RIER_RXICIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXSZIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXSZIE_POS                                    RBA_REG_DIGRF_1_UL(18)
#define RBA_REG_DIGRF_1_RIER_RXSZIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXOFIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXOFIE_POS                                    RBA_REG_DIGRF_1_UL(19)
#define RBA_REG_DIGRF_1_RIER_RXOFIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXUFIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXUFIE_POS                                    RBA_REG_DIGRF_1_UL(20)
#define RBA_REG_DIGRF_1_RIER_RXUFIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXMXIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXMXIE_POS                                    RBA_REG_DIGRF_1_UL(21)
#define RBA_REG_DIGRF_1_RIER_RXMXIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXMNIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXMNIE_POS                                    RBA_REG_DIGRF_1_UL(22)
#define RBA_REG_DIGRF_1_RIER_RXMNIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIER_RXUOIE (RW) */
#define RBA_REG_DIGRF_1_RIER_RXUOIE_POS                                    RBA_REG_DIGRF_1_UL(23)
#define RBA_REG_DIGRF_1_RIER_RXUOIE_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICPONIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICPONIE_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_RIIER_ICPONIE_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICPOFIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICPOFIE_POS                                  RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_RIIER_ICPOFIE_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICTSIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICTSIE_POS                                   RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_RIIER_ICTSIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICTFIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICTFIE_POS                                   RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_RIIER_ICTFIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICRSIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICRSIE_POS                                   RBA_REG_DIGRF_1_UL(4)
#define RBA_REG_DIGRF_1_RIIER_ICRSIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICRFIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICRFIE_POS                                   RBA_REG_DIGRF_1_UL(5)
#define RBA_REG_DIGRF_1_RIIER_ICRFIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICTEIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICTEIE_POS                                   RBA_REG_DIGRF_1_UL(6)
#define RBA_REG_DIGRF_1_RIIER_ICTEIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICTDIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICTDIE_POS                                   RBA_REG_DIGRF_1_UL(7)
#define RBA_REG_DIGRF_1_RIIER_ICTDIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICCTIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICCTIE_POS                                   RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_RIIER_ICCTIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICLPIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICLPIE_POS                                   RBA_REG_DIGRF_1_UL(9)
#define RBA_REG_DIGRF_1_RIIER_ICLPIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICTOIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICTOIE_POS                                   RBA_REG_DIGRF_1_UL(10)
#define RBA_REG_DIGRF_1_RIIER_ICTOIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICPRIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICPRIE_POS                                   RBA_REG_DIGRF_1_UL(11)
#define RBA_REG_DIGRF_1_RIIER_ICPRIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICPSIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICPSIE_POS                                   RBA_REG_DIGRF_1_UL(12)
#define RBA_REG_DIGRF_1_RIIER_ICPSIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIIER_ICPFIE (RW) */
#define RBA_REG_DIGRF_1_RIIER_ICPFIE_POS                                   RBA_REG_DIGRF_1_UL(13)
#define RBA_REG_DIGRF_1_RIIER_ICPFIE_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLCR_PREDIV (RW) */
#define RBA_REG_DIGRF_1_PLLCR_PREDIV_POS                                   RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_PLLCR_PREDIV_LEN                                   RBA_REG_DIGRF_1_UL(2)

/* RBA_REG_DIGRF_1_PLLCR_FBDIV (RW) */
#define RBA_REG_DIGRF_1_PLLCR_FBDIV_POS                                    RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_PLLCR_FBDIV_LEN                                    RBA_REG_DIGRF_1_UL(6)

/* RBA_REG_DIGRF_1_PLLCR_FDIVEN (RW) */
#define RBA_REG_DIGRF_1_PLLCR_FDIVEN_POS                                   RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_PLLCR_FDIVEN_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLCR_PLCKCW (RW) */
#define RBA_REG_DIGRF_1_PLLCR_PLCKCW_POS                                   RBA_REG_DIGRF_1_UL(9)
#define RBA_REG_DIGRF_1_PLLCR_PLCKCW_LEN                                   RBA_REG_DIGRF_1_UL(2)

/* RBA_REG_DIGRF_1_PLLCR_LPCFG (RW) */
#define RBA_REG_DIGRF_1_PLLCR_LPCFG_POS                                    RBA_REG_DIGRF_1_UL(13)
#define RBA_REG_DIGRF_1_PLLCR_LPCFG_LEN                                    RBA_REG_DIGRF_1_UL(2)

/* RBA_REG_DIGRF_1_PLLCR_REFINV (RW) */
#define RBA_REG_DIGRF_1_PLLCR_REFINV_POS                                   RBA_REG_DIGRF_1_UL(15)
#define RBA_REG_DIGRF_1_PLLCR_REFINV_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLCR_SWPON (RW) */
#define RBA_REG_DIGRF_1_PLLCR_SWPON_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_PLLCR_SWPON_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLCR_SWPOFF (RW) */
#define RBA_REG_DIGRF_1_PLLCR_SWPOFF_POS                                   RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_PLLCR_SWPOFF_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLCR_IPTMOD (RW) */
#define RBA_REG_DIGRF_1_PLLCR_IPTMOD_POS                                   RBA_REG_DIGRF_1_UL(29)
#define RBA_REG_DIGRF_1_PLLCR_IPTMOD_LEN                                   RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_LCR_LVCKP (RW) */
#define RBA_REG_DIGRF_1_LCR_LVCKP_POS                                      RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_LCR_LVCKP_LEN                                      RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_LVCKSS (RW) */
#define RBA_REG_DIGRF_1_LCR_LVCKSS_POS                                     RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_LCR_LVCKSS_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_LVTXOP (RW) */
#define RBA_REG_DIGRF_1_LCR_LVTXOP_POS                                     RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_LCR_LVTXOP_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_LVRXOP (RW) */
#define RBA_REG_DIGRF_1_LCR_LVRXOP_POS                                     RBA_REG_DIGRF_1_UL(7)
#define RBA_REG_DIGRF_1_LCR_LVRXOP_LEN                                     RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_LCR_LVLPEN (RW) */
#define RBA_REG_DIGRF_1_LCR_LVLPEN_POS                                     RBA_REG_DIGRF_1_UL(11)
#define RBA_REG_DIGRF_1_LCR_LVLPEN_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_LVRFEN (RW) */
#define RBA_REG_DIGRF_1_LCR_LVRFEN_POS                                     RBA_REG_DIGRF_1_UL(12)
#define RBA_REG_DIGRF_1_LCR_LVRFEN_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_TXCMUX (RW) */
#define RBA_REG_DIGRF_1_LCR_TXCMUX_POS                                     RBA_REG_DIGRF_1_UL(13)
#define RBA_REG_DIGRF_1_LCR_TXCMUX_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_LVTXOE (RW) */
#define RBA_REG_DIGRF_1_LCR_LVTXOE_POS                                     RBA_REG_DIGRF_1_UL(14)
#define RBA_REG_DIGRF_1_LCR_LVTXOE_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_LVRXOFF (RW) */
#define RBA_REG_DIGRF_1_LCR_LVRXOFF_POS                                    RBA_REG_DIGRF_1_UL(15)
#define RBA_REG_DIGRF_1_LCR_LVRXOFF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWONLR (RW) */
#define RBA_REG_DIGRF_1_LCR_SWONLR_POS                                     RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_LCR_SWONLR_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWOFFLR (RW) */
#define RBA_REG_DIGRF_1_LCR_SWOFFLR_POS                                    RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_LCR_SWOFFLR_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWONLD (RW) */
#define RBA_REG_DIGRF_1_LCR_SWONLD_POS                                     RBA_REG_DIGRF_1_UL(18)
#define RBA_REG_DIGRF_1_LCR_SWONLD_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWOFFLD (RW) */
#define RBA_REG_DIGRF_1_LCR_SWOFFLD_POS                                    RBA_REG_DIGRF_1_UL(19)
#define RBA_REG_DIGRF_1_LCR_SWOFFLD_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWSLPLR (RW) */
#define RBA_REG_DIGRF_1_LCR_SWSLPLR_POS                                    RBA_REG_DIGRF_1_UL(20)
#define RBA_REG_DIGRF_1_LCR_SWSLPLR_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWWKLR (RW) */
#define RBA_REG_DIGRF_1_LCR_SWWKLR_POS                                     RBA_REG_DIGRF_1_UL(21)
#define RBA_REG_DIGRF_1_LCR_SWWKLR_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWSLPLD (RW) */
#define RBA_REG_DIGRF_1_LCR_SWSLPLD_POS                                    RBA_REG_DIGRF_1_UL(22)
#define RBA_REG_DIGRF_1_LCR_SWSLPLD_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_LCR_SWWKLD (RW) */
#define RBA_REG_DIGRF_1_LCR_SWWKLD_POS                                     RBA_REG_DIGRF_1_UL(23)
#define RBA_REG_DIGRF_1_LCR_SWWKLD_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_UNSTCR_UNSHDR (RW) */
#define RBA_REG_DIGRF_1_UNSTCR_UNSHDR_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTCR_UNSHDR_LEN                                  RBA_REG_DIGRF_1_UL(7)

/* RBA_REG_DIGRF_1_UNSTCR_USNDRQ (RW) */
#define RBA_REG_DIGRF_1_UNSTCR_USNDRQ_POS                                  RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_UNSTCR_USNDRQ_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_UNSTDR8_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR8_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR8_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR7_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR7_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR7_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR6_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR6_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR6_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR5_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR5_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR5_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR4_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR4_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR4_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR3_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR3_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR3_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR2_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR2_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR2_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR1_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR1_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR1_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSTDR0_UNTXD (RW) */
#define RBA_REG_DIGRF_1_UNSTDR0_UNTXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSTDR0_UNTXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_GSR_LPCSDV (RO) */
#define RBA_REG_DIGRF_1_GSR_LPCSDV_POS                                     RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_GSR_LPCSDV_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_LPCHDV (RO) */
#define RBA_REG_DIGRF_1_GSR_LPCHDV_POS                                     RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_GSR_LPCHDV_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_LPCPDV (RO) */
#define RBA_REG_DIGRF_1_GSR_LPCPDV_POS                                     RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_GSR_LPCPDV_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_LPFPDV (RO) */
#define RBA_REG_DIGRF_1_GSR_LPFPDV_POS                                     RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_GSR_LPFPDV_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_LPTXDN (RO) */
#define RBA_REG_DIGRF_1_GSR_LPTXDN_POS                                     RBA_REG_DIGRF_1_UL(4)
#define RBA_REG_DIGRF_1_GSR_LPTXDN_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_DRSM (RO) */
#define RBA_REG_DIGRF_1_GSR_DRSM_POS                                       RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_GSR_DRSM_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_LDSM (RO) */
#define RBA_REG_DIGRF_1_GSR_LDSM_POS                                       RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_GSR_LDSM_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_LRMD (RO) */
#define RBA_REG_DIGRF_1_GSR_LRMD_POS                                       RBA_REG_DIGRF_1_UL(18)
#define RBA_REG_DIGRF_1_GSR_LRMD_LEN                                       RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_GSR_DUALMD (RO) */
#define RBA_REG_DIGRF_1_GSR_DUALMD_POS                                     RBA_REG_DIGRF_1_UL(31)
#define RBA_REG_DIGRF_1_GSR_DUALMD_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PISR_RXPNGD (RO) */
#define RBA_REG_DIGRF_1_PISR_RXPNGD_POS                                    RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_PISR_RXPNGD_LEN                                    RBA_REG_DIGRF_1_UL(8)

/* RBA_REG_DIGRF_1_DFSR_TXFCNT (RO) */
#define RBA_REG_DIGRF_1_DFSR_TXFCNT_POS                                    RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_DFSR_TXFCNT_LEN                                    RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_DFSR_TXDCNT (RO) */
#define RBA_REG_DIGRF_1_DFSR_TXDCNT_POS                                    RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_DFSR_TXDCNT_LEN                                    RBA_REG_DIGRF_1_UL(6)

/* RBA_REG_DIGRF_1_DFSR_RXFCNT (RO) */
#define RBA_REG_DIGRF_1_DFSR_RXFCNT_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_DFSR_RXFCNT_LEN                                    RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_DFSR_RXDCNT (RO) */
#define RBA_REG_DIGRF_1_DFSR_RXDCNT_POS                                    RBA_REG_DIGRF_1_UL(24)
#define RBA_REG_DIGRF_1_DFSR_RXDCNT_LEN                                    RBA_REG_DIGRF_1_UL(6)

/* RBA_REG_DIGRF_1_TISR_TXDTF (RW) */
#define RBA_REG_DIGRF_1_TISR_TXDTF_POS                                     RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_TISR_TXDTF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TISR_TXICLCF (RW) */
#define RBA_REG_DIGRF_1_TISR_TXICLCF_POS                                   RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_TISR_TXICLCF_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TISR_TXUNSF (RW) */
#define RBA_REG_DIGRF_1_TISR_TXUNSF_POS                                    RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_TISR_TXUNSF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TISR_TXPNGF (RW) */
#define RBA_REG_DIGRF_1_TISR_TXPNGF_POS                                    RBA_REG_DIGRF_1_UL(4)
#define RBA_REG_DIGRF_1_TISR_TXPNGF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TISR_TXOVF (RW) */
#define RBA_REG_DIGRF_1_TISR_TXOVF_POS                                     RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_TISR_TXOVF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_TISR_TXIEF (RW) */
#define RBA_REG_DIGRF_1_TISR_TXIEF_POS                                     RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_TISR_TXIEF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXUNSF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXUNSF_POS                                    RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_RISR_RXUNSF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXDF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXDF_POS                                      RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_RISR_RXDF_LEN                                      RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXCTSF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXCTSF_POS                                    RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_RISR_RXCTSF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXLCEF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXLCEF_POS                                    RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_RISR_RXLCEF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXICF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXICF_POS                                     RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_RISR_RXICF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXSZF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXSZF_POS                                     RBA_REG_DIGRF_1_UL(18)
#define RBA_REG_DIGRF_1_RISR_RXSZF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXOFF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXOFF_POS                                     RBA_REG_DIGRF_1_UL(19)
#define RBA_REG_DIGRF_1_RISR_RXOFF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXUFF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXUFF_POS                                     RBA_REG_DIGRF_1_UL(20)
#define RBA_REG_DIGRF_1_RISR_RXUFF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXMXF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXMXF_POS                                     RBA_REG_DIGRF_1_UL(21)
#define RBA_REG_DIGRF_1_RISR_RXMXF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXMNF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXMNF_POS                                     RBA_REG_DIGRF_1_UL(22)
#define RBA_REG_DIGRF_1_RISR_RXMNF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RISR_RXUOF (RW) */
#define RBA_REG_DIGRF_1_RISR_RXUOF_POS                                     RBA_REG_DIGRF_1_UL(23)
#define RBA_REG_DIGRF_1_RISR_RXUOF_LEN                                     RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICPONF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICPONF_POS                                   RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_RIISR_ICPONF_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICPOFF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICPOFF_POS                                   RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_RIISR_ICPOFF_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICTSF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICTSF_POS                                    RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_RIISR_ICTSF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICTFF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICTFF_POS                                    RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_RIISR_ICTFF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICRSF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICRSF_POS                                    RBA_REG_DIGRF_1_UL(4)
#define RBA_REG_DIGRF_1_RIISR_ICRSF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICRFF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICRFF_POS                                    RBA_REG_DIGRF_1_UL(5)
#define RBA_REG_DIGRF_1_RIISR_ICRFF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICTEF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICTEF_POS                                    RBA_REG_DIGRF_1_UL(6)
#define RBA_REG_DIGRF_1_RIISR_ICTEF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICTDF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICTDF_POS                                    RBA_REG_DIGRF_1_UL(7)
#define RBA_REG_DIGRF_1_RIISR_ICTDF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICCTF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICCTF_POS                                    RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_RIISR_ICCTF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICLPF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICLPF_POS                                    RBA_REG_DIGRF_1_UL(9)
#define RBA_REG_DIGRF_1_RIISR_ICLPF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICTOF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICTOF_POS                                    RBA_REG_DIGRF_1_UL(10)
#define RBA_REG_DIGRF_1_RIISR_ICTOF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICPRF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICPRF_POS                                    RBA_REG_DIGRF_1_UL(11)
#define RBA_REG_DIGRF_1_RIISR_ICPRF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICPSF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICPSF_POS                                    RBA_REG_DIGRF_1_UL(12)
#define RBA_REG_DIGRF_1_RIISR_ICPSF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_RIISR_ICPFF (RW) */
#define RBA_REG_DIGRF_1_RIISR_ICPFF_POS                                    RBA_REG_DIGRF_1_UL(13)
#define RBA_REG_DIGRF_1_RIISR_ICPFF_LEN                                    RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLLSR_LRPDS (RO) */
#define RBA_REG_DIGRF_1_PLLLSR_LRPDS_POS                                   RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_PLLLSR_LRPDS_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLLSR_LDPDS (RO) */
#define RBA_REG_DIGRF_1_PLLLSR_LDPDS_POS                                   RBA_REG_DIGRF_1_UL(1)
#define RBA_REG_DIGRF_1_PLLLSR_LDPDS_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLLSR_LRSLPS (RO) */
#define RBA_REG_DIGRF_1_PLLLSR_LRSLPS_POS                                  RBA_REG_DIGRF_1_UL(2)
#define RBA_REG_DIGRF_1_PLLLSR_LRSLPS_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLLSR_LDSLPS (RO) */
#define RBA_REG_DIGRF_1_PLLLSR_LDSLPS_POS                                  RBA_REG_DIGRF_1_UL(3)
#define RBA_REG_DIGRF_1_PLLLSR_LDSLPS_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLLSR_PLDCR (RO) */
#define RBA_REG_DIGRF_1_PLLLSR_PLDCR_POS                                   RBA_REG_DIGRF_1_UL(16)
#define RBA_REG_DIGRF_1_PLLLSR_PLDCR_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_PLLLSR_PLLDIS (RO) */
#define RBA_REG_DIGRF_1_PLLLSR_PLLDIS_POS                                  RBA_REG_DIGRF_1_UL(17)
#define RBA_REG_DIGRF_1_PLLLSR_PLLDIS_LEN                                  RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_UNSRSR_URPCNT (RW) */
#define RBA_REG_DIGRF_1_UNSRSR_URPCNT_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRSR_URPCNT_LEN                                  RBA_REG_DIGRF_1_UL(3)

/* RBA_REG_DIGRF_1_UNSRSR_URXDV (RW) */
#define RBA_REG_DIGRF_1_UNSRSR_URXDV_POS                                   RBA_REG_DIGRF_1_UL(8)
#define RBA_REG_DIGRF_1_UNSRSR_URXDV_LEN                                   RBA_REG_DIGRF_1_UL(1)

/* RBA_REG_DIGRF_1_UNSRDR8_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR8_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR8_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR7_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR7_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR7_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR6_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR6_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR6_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR5_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR5_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR5_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR4_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR4_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR4_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR3_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR3_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR3_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR2_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR2_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR2_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR1_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR1_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR1_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_1_UNSRDR0_UNRXD (RO) */
#define RBA_REG_DIGRF_1_UNSRDR0_UNRXD_POS                                  RBA_REG_DIGRF_1_UL(0)
#define RBA_REG_DIGRF_1_UNSRDR0_UNRXD_LEN                                  RBA_REG_DIGRF_1_UL(32)

/* RBA_REG_DIGRF_BD_MCR_DATAEN (RW) */
#define RBA_REG_DIGRF_BD_MCR_DATAEN_POS                                    RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_MCR_DATAEN_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_DRFRST (RW) */
#define RBA_REG_DIGRF_BD_MCR_DRFRST_POS                                    RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_MCR_DRFRST_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_CTSEN (RW) */
#define RBA_REG_DIGRF_BD_MCR_CTSEN_POS                                     RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_MCR_CTSEN_LEN                                     RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_TXARBD (RW) */
#define RBA_REG_DIGRF_BD_MCR_TXARBD_POS                                    RBA_REG_DIGRF_BD_UL(4)
#define RBA_REG_DIGRF_BD_MCR_TXARBD_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_TXEN (RW) */
#define RBA_REG_DIGRF_BD_MCR_TXEN_POS                                      RBA_REG_DIGRF_BD_UL(13)
#define RBA_REG_DIGRF_BD_MCR_TXEN_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_RXEN (RW) */
#define RBA_REG_DIGRF_BD_MCR_RXEN_POS                                      RBA_REG_DIGRF_BD_UL(14)
#define RBA_REG_DIGRF_BD_MCR_RXEN_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_DRFEN (RW) */
#define RBA_REG_DIGRF_BD_MCR_DRFEN_POS                                     RBA_REG_DIGRF_BD_UL(15)
#define RBA_REG_DIGRF_BD_MCR_DRFEN_LEN                                     RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_LSSEL (RW) */
#define RBA_REG_DIGRF_BD_MCR_LSSEL_POS                                     RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_MCR_LSSEL_LEN                                     RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_IPGDBG (RW) */
#define RBA_REG_DIGRF_BD_MCR_IPGDBG_POS                                    RBA_REG_DIGRF_BD_UL(24)
#define RBA_REG_DIGRF_BD_MCR_IPGDBG_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_MCR_MSEN (RW) */
#define RBA_REG_DIGRF_BD_MCR_MSEN_POS                                      RBA_REG_DIGRF_BD_UL(31)
#define RBA_REG_DIGRF_BD_MCR_MSEN_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_SCR_TDR (RW) */
#define RBA_REG_DIGRF_BD_SCR_TDR_POS                                       RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_SCR_TDR_LEN                                       RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_SCR_RDR (RW) */
#define RBA_REG_DIGRF_BD_SCR_RDR_POS                                       RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_SCR_RDR_LEN                                       RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_SCR_DRMD (RW) */
#define RBA_REG_DIGRF_BD_SCR_DRMD_POS                                      RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_SCR_DRMD_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_COCR_PHSSEL (RW) */
#define RBA_REG_DIGRF_BD_COCR_PHSSEL_POS                                   RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_COCR_PHSSEL_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_COCR_CORRTH (RW) */
#define RBA_REG_DIGRF_BD_COCR_CORRTH_POS                                   RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_COCR_CORRTH_LEN                                   RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_COCR_SMPSEL (RW) */
#define RBA_REG_DIGRF_BD_COCR_SMPSEL_POS                                   RBA_REG_DIGRF_BD_UL(24)
#define RBA_REG_DIGRF_BD_COCR_SMPSEL_LEN                                   RBA_REG_DIGRF_BD_UL(8)

/* RBA_REG_DIGRF_BD_TMCR_LPFRMTH (RW) */
#define RBA_REG_DIGRF_BD_TMCR_LPFRMTH_POS                                  RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_TMCR_LPFRMTH_LEN                                  RBA_REG_DIGRF_BD_UL(16)

/* RBA_REG_DIGRF_BD_TMCR_LPMOD (RW) */
#define RBA_REG_DIGRF_BD_TMCR_LPMOD_POS                                    RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_TMCR_LPMOD_LEN                                    RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_TMCR_LPON (RW) */
#define RBA_REG_DIGRF_BD_TMCR_LPON_POS                                     RBA_REG_DIGRF_BD_UL(24)
#define RBA_REG_DIGRF_BD_TMCR_LPON_LEN                                     RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TMCR_CLKTST (RW) */
#define RBA_REG_DIGRF_BD_TMCR_CLKTST_POS                                   RBA_REG_DIGRF_BD_UL(25)
#define RBA_REG_DIGRF_BD_TMCR_CLKTST_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_ALCR_LPFMCNT (RW) */
#define RBA_REG_DIGRF_BD_ALCR_LPFMCNT_POS                                  RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_ALCR_LPFMCNT_LEN                                  RBA_REG_DIGRF_BD_UL(16)

/* RBA_REG_DIGRF_BD_ALCR_LPCNTEN (RW) */
#define RBA_REG_DIGRF_BD_ALCR_LPCNTEN_POS                                  RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_ALCR_LPCNTEN_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RCDCR_DRCNT (RW) */
#define RBA_REG_DIGRF_BD_RCDCR_DRCNT_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_RCDCR_DRCNT_LEN                                   RBA_REG_DIGRF_BD_UL(4)

/* RBA_REG_DIGRF_BD_SLCR_LWKCNT (RW) */
#define RBA_REG_DIGRF_BD_SLCR_LWKCNT_POS                                   RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_SLCR_LWKCNT_LEN                                   RBA_REG_DIGRF_BD_UL(4)

/* RBA_REG_DIGRF_BD_SLCR_HWKCNT (RW) */
#define RBA_REG_DIGRF_BD_SLCR_HWKCNT_POS                                   RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_SLCR_HWKCNT_LEN                                   RBA_REG_DIGRF_BD_UL(8)

/* RBA_REG_DIGRF_BD_SLCR_LSCNT (RW) */
#define RBA_REG_DIGRF_BD_SLCR_LSCNT_POS                                    RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_SLCR_LSCNT_LEN                                    RBA_REG_DIGRF_BD_UL(4)

/* RBA_REG_DIGRF_BD_SLCR_HSCNT (RW) */
#define RBA_REG_DIGRF_BD_SLCR_HSCNT_POS                                    RBA_REG_DIGRF_BD_UL(24)
#define RBA_REG_DIGRF_BD_SLCR_HSCNT_LEN                                    RBA_REG_DIGRF_BD_UL(8)

/* RBA_REG_DIGRF_BD_ICR_ICLCPLD (RW) */
#define RBA_REG_DIGRF_BD_ICR_ICLCPLD_POS                                   RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_ICR_ICLCPLD_LEN                                   RBA_REG_DIGRF_BD_UL(8)

/* RBA_REG_DIGRF_BD_ICR_SNDICLC (RW) */
#define RBA_REG_DIGRF_BD_ICR_SNDICLC_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_ICR_SNDICLC_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_ICR_ICLCSEQ (RW) */
#define RBA_REG_DIGRF_BD_ICR_ICLCSEQ_POS                                   RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_ICR_ICLCSEQ_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PICR_PNGPYLD (RW) */
#define RBA_REG_DIGRF_BD_PICR_PNGPYLD_POS                                  RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_PICR_PNGPYLD_LEN                                  RBA_REG_DIGRF_BD_UL(8)

/* RBA_REG_DIGRF_BD_PICR_PNGAUTO (RW) */
#define RBA_REG_DIGRF_BD_PICR_PNGAUTO_POS                                  RBA_REG_DIGRF_BD_UL(15)
#define RBA_REG_DIGRF_BD_PICR_PNGAUTO_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PICR_PNGREQ (RW) */
#define RBA_REG_DIGRF_BD_PICR_PNGREQ_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_PICR_PNGREQ_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RFCR_CTSMN (RW) */
#define RBA_REG_DIGRF_BD_RFCR_CTSMN_POS                                    RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_RFCR_CTSMN_LEN                                    RBA_REG_DIGRF_BD_UL(6)

/* RBA_REG_DIGRF_BD_RFCR_CTSMX (RW) */
#define RBA_REG_DIGRF_BD_RFCR_CTSMX_POS                                    RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_RFCR_CTSMX_LEN                                    RBA_REG_DIGRF_BD_UL(6)

/* RBA_REG_DIGRF_BD_TIER_TXDTIE (RW) */
#define RBA_REG_DIGRF_BD_TIER_TXDTIE_POS                                   RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_TIER_TXDTIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TIER_TXICLCIE (RW) */
#define RBA_REG_DIGRF_BD_TIER_TXICLCIE_POS                                 RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_TIER_TXICLCIE_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TIER_TXUNSIE (RW) */
#define RBA_REG_DIGRF_BD_TIER_TXUNSIE_POS                                  RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_TIER_TXUNSIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TIER_TXPNGIE (RW) */
#define RBA_REG_DIGRF_BD_TIER_TXPNGIE_POS                                  RBA_REG_DIGRF_BD_UL(4)
#define RBA_REG_DIGRF_BD_TIER_TXPNGIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TIER_TXOVIE (RW) */
#define RBA_REG_DIGRF_BD_TIER_TXOVIE_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_TIER_TXOVIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TIER_TXIIE (RW) */
#define RBA_REG_DIGRF_BD_TIER_TXIIE_POS                                    RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_TIER_TXIIE_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXUNSIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXUNSIE_POS                                  RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_RIER_RXUNSIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXDIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXDIE_POS                                    RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_RIER_RXDIE_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXCTSIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXCTSIE_POS                                  RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_RIER_RXCTSIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXLCEIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXLCEIE_POS                                  RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_RIER_RXLCEIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXICIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXICIE_POS                                   RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_RIER_RXICIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXSZIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXSZIE_POS                                   RBA_REG_DIGRF_BD_UL(18)
#define RBA_REG_DIGRF_BD_RIER_RXSZIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXOFIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXOFIE_POS                                   RBA_REG_DIGRF_BD_UL(19)
#define RBA_REG_DIGRF_BD_RIER_RXOFIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXUFIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXUFIE_POS                                   RBA_REG_DIGRF_BD_UL(20)
#define RBA_REG_DIGRF_BD_RIER_RXUFIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXMXIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXMXIE_POS                                   RBA_REG_DIGRF_BD_UL(21)
#define RBA_REG_DIGRF_BD_RIER_RXMXIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXMNIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXMNIE_POS                                   RBA_REG_DIGRF_BD_UL(22)
#define RBA_REG_DIGRF_BD_RIER_RXMNIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIER_RXUOIE (RW) */
#define RBA_REG_DIGRF_BD_RIER_RXUOIE_POS                                   RBA_REG_DIGRF_BD_UL(23)
#define RBA_REG_DIGRF_BD_RIER_RXUOIE_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICPONIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICPONIE_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_RIIER_ICPONIE_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICPOFIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICPOFIE_POS                                 RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_RIIER_ICPOFIE_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICTSIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICTSIE_POS                                  RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_RIIER_ICTSIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICTFIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICTFIE_POS                                  RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_RIIER_ICTFIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICRSIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICRSIE_POS                                  RBA_REG_DIGRF_BD_UL(4)
#define RBA_REG_DIGRF_BD_RIIER_ICRSIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICRFIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICRFIE_POS                                  RBA_REG_DIGRF_BD_UL(5)
#define RBA_REG_DIGRF_BD_RIIER_ICRFIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICTEIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICTEIE_POS                                  RBA_REG_DIGRF_BD_UL(6)
#define RBA_REG_DIGRF_BD_RIIER_ICTEIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICTDIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICTDIE_POS                                  RBA_REG_DIGRF_BD_UL(7)
#define RBA_REG_DIGRF_BD_RIIER_ICTDIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICCTIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICCTIE_POS                                  RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_RIIER_ICCTIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICLPIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICLPIE_POS                                  RBA_REG_DIGRF_BD_UL(9)
#define RBA_REG_DIGRF_BD_RIIER_ICLPIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICTOIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICTOIE_POS                                  RBA_REG_DIGRF_BD_UL(10)
#define RBA_REG_DIGRF_BD_RIIER_ICTOIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICPRIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICPRIE_POS                                  RBA_REG_DIGRF_BD_UL(11)
#define RBA_REG_DIGRF_BD_RIIER_ICPRIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICPSIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICPSIE_POS                                  RBA_REG_DIGRF_BD_UL(12)
#define RBA_REG_DIGRF_BD_RIIER_ICPSIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIIER_ICPFIE (RW) */
#define RBA_REG_DIGRF_BD_RIIER_ICPFIE_POS                                  RBA_REG_DIGRF_BD_UL(13)
#define RBA_REG_DIGRF_BD_RIIER_ICPFIE_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLCR_PREDIV (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_PREDIV_POS                                  RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_PLLCR_PREDIV_LEN                                  RBA_REG_DIGRF_BD_UL(2)

/* RBA_REG_DIGRF_BD_PLLCR_FBDIV (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_FBDIV_POS                                   RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_PLLCR_FBDIV_LEN                                   RBA_REG_DIGRF_BD_UL(6)

/* RBA_REG_DIGRF_BD_PLLCR_FDIVEN (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_FDIVEN_POS                                  RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_PLLCR_FDIVEN_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLCR_PLCKCW (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_PLCKCW_POS                                  RBA_REG_DIGRF_BD_UL(9)
#define RBA_REG_DIGRF_BD_PLLCR_PLCKCW_LEN                                  RBA_REG_DIGRF_BD_UL(2)

/* RBA_REG_DIGRF_BD_PLLCR_LPCFG (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_LPCFG_POS                                   RBA_REG_DIGRF_BD_UL(13)
#define RBA_REG_DIGRF_BD_PLLCR_LPCFG_LEN                                   RBA_REG_DIGRF_BD_UL(2)

/* RBA_REG_DIGRF_BD_PLLCR_REFINV (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_REFINV_POS                                  RBA_REG_DIGRF_BD_UL(15)
#define RBA_REG_DIGRF_BD_PLLCR_REFINV_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLCR_SWPON (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_SWPON_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_PLLCR_SWPON_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLCR_SWPOFF (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_SWPOFF_POS                                  RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_PLLCR_SWPOFF_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLCR_IPTMOD (RW) */
#define RBA_REG_DIGRF_BD_PLLCR_IPTMOD_POS                                  RBA_REG_DIGRF_BD_UL(29)
#define RBA_REG_DIGRF_BD_PLLCR_IPTMOD_LEN                                  RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_LCR_LVCKP (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVCKP_POS                                     RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_LCR_LVCKP_LEN                                     RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_LVCKSS (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVCKSS_POS                                    RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_LCR_LVCKSS_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_LVTXOP (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVTXOP_POS                                    RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_LCR_LVTXOP_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_LVRXOP (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVRXOP_POS                                    RBA_REG_DIGRF_BD_UL(7)
#define RBA_REG_DIGRF_BD_LCR_LVRXOP_LEN                                    RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_LCR_LVLPEN (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVLPEN_POS                                    RBA_REG_DIGRF_BD_UL(11)
#define RBA_REG_DIGRF_BD_LCR_LVLPEN_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_LVRFEN (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVRFEN_POS                                    RBA_REG_DIGRF_BD_UL(12)
#define RBA_REG_DIGRF_BD_LCR_LVRFEN_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_TXCMUX (RW) */
#define RBA_REG_DIGRF_BD_LCR_TXCMUX_POS                                    RBA_REG_DIGRF_BD_UL(13)
#define RBA_REG_DIGRF_BD_LCR_TXCMUX_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_LVTXOE (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVTXOE_POS                                    RBA_REG_DIGRF_BD_UL(14)
#define RBA_REG_DIGRF_BD_LCR_LVTXOE_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_LVRXOFF (RW) */
#define RBA_REG_DIGRF_BD_LCR_LVRXOFF_POS                                   RBA_REG_DIGRF_BD_UL(15)
#define RBA_REG_DIGRF_BD_LCR_LVRXOFF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWONLR (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWONLR_POS                                    RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_LCR_SWONLR_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWOFFLR (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWOFFLR_POS                                   RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_LCR_SWOFFLR_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWONLD (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWONLD_POS                                    RBA_REG_DIGRF_BD_UL(18)
#define RBA_REG_DIGRF_BD_LCR_SWONLD_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWOFFLD (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWOFFLD_POS                                   RBA_REG_DIGRF_BD_UL(19)
#define RBA_REG_DIGRF_BD_LCR_SWOFFLD_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWSLPLR (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWSLPLR_POS                                   RBA_REG_DIGRF_BD_UL(20)
#define RBA_REG_DIGRF_BD_LCR_SWSLPLR_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWWKLR (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWWKLR_POS                                    RBA_REG_DIGRF_BD_UL(21)
#define RBA_REG_DIGRF_BD_LCR_SWWKLR_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWSLPLD (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWSLPLD_POS                                   RBA_REG_DIGRF_BD_UL(22)
#define RBA_REG_DIGRF_BD_LCR_SWSLPLD_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_LCR_SWWKLD (RW) */
#define RBA_REG_DIGRF_BD_LCR_SWWKLD_POS                                    RBA_REG_DIGRF_BD_UL(23)
#define RBA_REG_DIGRF_BD_LCR_SWWKLD_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_UNSTCR_UNSHDR (RW) */
#define RBA_REG_DIGRF_BD_UNSTCR_UNSHDR_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTCR_UNSHDR_LEN                                 RBA_REG_DIGRF_BD_UL(7)

/* RBA_REG_DIGRF_BD_UNSTCR_USNDRQ (RW) */
#define RBA_REG_DIGRF_BD_UNSTCR_USNDRQ_POS                                 RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_UNSTCR_USNDRQ_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_UNSTDR8_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR8_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR8_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR7_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR7_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR7_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR6_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR6_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR6_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR5_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR5_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR5_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR4_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR4_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR4_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR3_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR3_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR3_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR2_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR2_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR2_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR1_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR1_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR1_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSTDR0_UNTXD (RW) */
#define RBA_REG_DIGRF_BD_UNSTDR0_UNTXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSTDR0_UNTXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_GSR_LPCSDV (RO) */
#define RBA_REG_DIGRF_BD_GSR_LPCSDV_POS                                    RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_GSR_LPCSDV_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_LPCHDV (RO) */
#define RBA_REG_DIGRF_BD_GSR_LPCHDV_POS                                    RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_GSR_LPCHDV_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_LPCPDV (RO) */
#define RBA_REG_DIGRF_BD_GSR_LPCPDV_POS                                    RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_GSR_LPCPDV_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_LPFPDV (RO) */
#define RBA_REG_DIGRF_BD_GSR_LPFPDV_POS                                    RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_GSR_LPFPDV_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_LPTXDN (RO) */
#define RBA_REG_DIGRF_BD_GSR_LPTXDN_POS                                    RBA_REG_DIGRF_BD_UL(4)
#define RBA_REG_DIGRF_BD_GSR_LPTXDN_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_DRSM (RO) */
#define RBA_REG_DIGRF_BD_GSR_DRSM_POS                                      RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_GSR_DRSM_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_LDSM (RO) */
#define RBA_REG_DIGRF_BD_GSR_LDSM_POS                                      RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_GSR_LDSM_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_LRMD (RO) */
#define RBA_REG_DIGRF_BD_GSR_LRMD_POS                                      RBA_REG_DIGRF_BD_UL(18)
#define RBA_REG_DIGRF_BD_GSR_LRMD_LEN                                      RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_GSR_DUALMD (RO) */
#define RBA_REG_DIGRF_BD_GSR_DUALMD_POS                                    RBA_REG_DIGRF_BD_UL(31)
#define RBA_REG_DIGRF_BD_GSR_DUALMD_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PISR_RXPNGD (RO) */
#define RBA_REG_DIGRF_BD_PISR_RXPNGD_POS                                   RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_PISR_RXPNGD_LEN                                   RBA_REG_DIGRF_BD_UL(8)

/* RBA_REG_DIGRF_BD_DFSR_TXFCNT (RO) */
#define RBA_REG_DIGRF_BD_DFSR_TXFCNT_POS                                   RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_DFSR_TXFCNT_LEN                                   RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_DFSR_TXDCNT (RO) */
#define RBA_REG_DIGRF_BD_DFSR_TXDCNT_POS                                   RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_DFSR_TXDCNT_LEN                                   RBA_REG_DIGRF_BD_UL(6)

/* RBA_REG_DIGRF_BD_DFSR_RXFCNT (RO) */
#define RBA_REG_DIGRF_BD_DFSR_RXFCNT_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_DFSR_RXFCNT_LEN                                   RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_DFSR_RXDCNT (RO) */
#define RBA_REG_DIGRF_BD_DFSR_RXDCNT_POS                                   RBA_REG_DIGRF_BD_UL(24)
#define RBA_REG_DIGRF_BD_DFSR_RXDCNT_LEN                                   RBA_REG_DIGRF_BD_UL(6)

/* RBA_REG_DIGRF_BD_TISR_TXDTF (RW) */
#define RBA_REG_DIGRF_BD_TISR_TXDTF_POS                                    RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_TISR_TXDTF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TISR_TXICLCF (RW) */
#define RBA_REG_DIGRF_BD_TISR_TXICLCF_POS                                  RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_TISR_TXICLCF_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TISR_TXUNSF (RW) */
#define RBA_REG_DIGRF_BD_TISR_TXUNSF_POS                                   RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_TISR_TXUNSF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TISR_TXPNGF (RW) */
#define RBA_REG_DIGRF_BD_TISR_TXPNGF_POS                                   RBA_REG_DIGRF_BD_UL(4)
#define RBA_REG_DIGRF_BD_TISR_TXPNGF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TISR_TXOVF (RW) */
#define RBA_REG_DIGRF_BD_TISR_TXOVF_POS                                    RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_TISR_TXOVF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_TISR_TXIEF (RW) */
#define RBA_REG_DIGRF_BD_TISR_TXIEF_POS                                    RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_TISR_TXIEF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXUNSF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXUNSF_POS                                   RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_RISR_RXUNSF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXDF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXDF_POS                                     RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_RISR_RXDF_LEN                                     RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXCTSF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXCTSF_POS                                   RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_RISR_RXCTSF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXLCEF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXLCEF_POS                                   RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_RISR_RXLCEF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXICF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXICF_POS                                    RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_RISR_RXICF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXSZF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXSZF_POS                                    RBA_REG_DIGRF_BD_UL(18)
#define RBA_REG_DIGRF_BD_RISR_RXSZF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXOFF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXOFF_POS                                    RBA_REG_DIGRF_BD_UL(19)
#define RBA_REG_DIGRF_BD_RISR_RXOFF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXUFF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXUFF_POS                                    RBA_REG_DIGRF_BD_UL(20)
#define RBA_REG_DIGRF_BD_RISR_RXUFF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXMXF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXMXF_POS                                    RBA_REG_DIGRF_BD_UL(21)
#define RBA_REG_DIGRF_BD_RISR_RXMXF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXMNF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXMNF_POS                                    RBA_REG_DIGRF_BD_UL(22)
#define RBA_REG_DIGRF_BD_RISR_RXMNF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RISR_RXUOF (RW) */
#define RBA_REG_DIGRF_BD_RISR_RXUOF_POS                                    RBA_REG_DIGRF_BD_UL(23)
#define RBA_REG_DIGRF_BD_RISR_RXUOF_LEN                                    RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICPONF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICPONF_POS                                  RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_RIISR_ICPONF_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICPOFF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICPOFF_POS                                  RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_RIISR_ICPOFF_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICTSF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICTSF_POS                                   RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_RIISR_ICTSF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICTFF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICTFF_POS                                   RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_RIISR_ICTFF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICRSF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICRSF_POS                                   RBA_REG_DIGRF_BD_UL(4)
#define RBA_REG_DIGRF_BD_RIISR_ICRSF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICRFF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICRFF_POS                                   RBA_REG_DIGRF_BD_UL(5)
#define RBA_REG_DIGRF_BD_RIISR_ICRFF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICTEF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICTEF_POS                                   RBA_REG_DIGRF_BD_UL(6)
#define RBA_REG_DIGRF_BD_RIISR_ICTEF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICTDF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICTDF_POS                                   RBA_REG_DIGRF_BD_UL(7)
#define RBA_REG_DIGRF_BD_RIISR_ICTDF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICCTF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICCTF_POS                                   RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_RIISR_ICCTF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICLPF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICLPF_POS                                   RBA_REG_DIGRF_BD_UL(9)
#define RBA_REG_DIGRF_BD_RIISR_ICLPF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICTOF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICTOF_POS                                   RBA_REG_DIGRF_BD_UL(10)
#define RBA_REG_DIGRF_BD_RIISR_ICTOF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICPRF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICPRF_POS                                   RBA_REG_DIGRF_BD_UL(11)
#define RBA_REG_DIGRF_BD_RIISR_ICPRF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICPSF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICPSF_POS                                   RBA_REG_DIGRF_BD_UL(12)
#define RBA_REG_DIGRF_BD_RIISR_ICPSF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_RIISR_ICPFF (RW) */
#define RBA_REG_DIGRF_BD_RIISR_ICPFF_POS                                   RBA_REG_DIGRF_BD_UL(13)
#define RBA_REG_DIGRF_BD_RIISR_ICPFF_LEN                                   RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLLSR_LRPDS (RO) */
#define RBA_REG_DIGRF_BD_PLLLSR_LRPDS_POS                                  RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_PLLLSR_LRPDS_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLLSR_LDPDS (RO) */
#define RBA_REG_DIGRF_BD_PLLLSR_LDPDS_POS                                  RBA_REG_DIGRF_BD_UL(1)
#define RBA_REG_DIGRF_BD_PLLLSR_LDPDS_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLLSR_LRSLPS (RO) */
#define RBA_REG_DIGRF_BD_PLLLSR_LRSLPS_POS                                 RBA_REG_DIGRF_BD_UL(2)
#define RBA_REG_DIGRF_BD_PLLLSR_LRSLPS_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLLSR_LDSLPS (RO) */
#define RBA_REG_DIGRF_BD_PLLLSR_LDSLPS_POS                                 RBA_REG_DIGRF_BD_UL(3)
#define RBA_REG_DIGRF_BD_PLLLSR_LDSLPS_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLLSR_PLDCR (RO) */
#define RBA_REG_DIGRF_BD_PLLLSR_PLDCR_POS                                  RBA_REG_DIGRF_BD_UL(16)
#define RBA_REG_DIGRF_BD_PLLLSR_PLDCR_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_PLLLSR_PLLDIS (RO) */
#define RBA_REG_DIGRF_BD_PLLLSR_PLLDIS_POS                                 RBA_REG_DIGRF_BD_UL(17)
#define RBA_REG_DIGRF_BD_PLLLSR_PLLDIS_LEN                                 RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_UNSRSR_URPCNT (RW) */
#define RBA_REG_DIGRF_BD_UNSRSR_URPCNT_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRSR_URPCNT_LEN                                 RBA_REG_DIGRF_BD_UL(3)

/* RBA_REG_DIGRF_BD_UNSRSR_URXDV (RW) */
#define RBA_REG_DIGRF_BD_UNSRSR_URXDV_POS                                  RBA_REG_DIGRF_BD_UL(8)
#define RBA_REG_DIGRF_BD_UNSRSR_URXDV_LEN                                  RBA_REG_DIGRF_BD_UL(1)

/* RBA_REG_DIGRF_BD_UNSRDR8_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR8_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR8_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR7_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR7_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR7_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR6_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR6_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR6_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR5_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR5_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR5_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR4_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR4_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR4_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR3_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR3_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR3_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR2_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR2_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR2_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR1_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR1_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR1_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

/* RBA_REG_DIGRF_BD_UNSRDR0_UNRXD (RO) */
#define RBA_REG_DIGRF_BD_UNSRDR0_UNRXD_POS                                 RBA_REG_DIGRF_BD_UL(0)
#define RBA_REG_DIGRF_BD_UNSRDR0_UNRXD_LEN                                 RBA_REG_DIGRF_BD_UL(32)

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
