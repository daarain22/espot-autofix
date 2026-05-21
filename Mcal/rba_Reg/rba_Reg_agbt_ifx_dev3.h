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

#ifndef RBA_AGBT_IFX_DEV3_H
#define RBA_AGBT_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_AGBT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module AGBT on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF00E1000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF00E1004...0xF00E1007] : reserved space
    volatile uint32 ID;                                              //[0xF00E1008] : Module Identification Register
    volatile uint32 RESERVED1[1];                                    //[0xF00E100C...0xF00E100F] : reserved space
    volatile uint32 TCR;                                             //[0xF00E1010] : Trace Control Register
    volatile uint32 TSR;                                             //[0xF00E1014] : Trace Status Register
    volatile uint32 FCTRL;                                           //[0xF00E1018] : FIFO Control Register
    volatile uint32 TACU;                                            //[0xF00E101C] : Trace Auto Channel UP
    volatile uint32 FBFLV;                                           //[0xF00E1020] : FIFO Block Fill Level
    volatile uint32 IRS;                                             //[0xF00E1024] : Intro Interrupt status register
    volatile uint32 IRE;                                             //[0xF00E1028] : Intro Interrupt enable register
    volatile uint32 RESERVED2[1];                                    //[0xF00E102C...0xF00E102F] : reserved space
    volatile uint32 PLC1;                                            //[0xF00E1030] : Intro PLL Control Register 1
    volatile uint32 PLC2;                                            //[0xF00E1034] : Intro PLL Control Register 2
    volatile uint32 PLC3;                                            //[0xF00E1038] : Intro PLL Control Register 3
    volatile uint32 PLC4;                                            //[0xF00E103C] : Intro Physical Layer Control Register 4
    volatile uint32 PTR1;                                            //[0xF00E1040] : Intro Production Test Register 1
    volatile uint32 PTR2;                                            //[0xF00E1044] : Intro Production Test Register 2
    volatile uint32 PTR3;                                            //[0xF00E1048] : Intro Production Test Register 3
    volatile uint32 DFT1;                                            //[0xF00E104C] : Intro Design For Test Register 1
    volatile uint32 PLC5;                                            //[0xF00E1050] : Intro Production Test Register 5
} rba_Reg_AGBT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_AGBT_tst AGBT            RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_AGBT_CLC_DISR (rw) */
#define RBA_REG_AGBT_CLC_DISR_POS                                          RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_CLC_DISR_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_CLC_DISS (rh) */
#define RBA_REG_AGBT_CLC_DISS_POS                                          RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_CLC_DISS_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_ID_MODREV (r) */
#define RBA_REG_AGBT_ID_MODREV_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_ID_MODREV_LEN                                         RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_ID_MODTYPE (r) */
#define RBA_REG_AGBT_ID_MODTYPE_POS                                        RBA_REG_AGBT_UL(8)
#define RBA_REG_AGBT_ID_MODTYPE_LEN                                        RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_ID_MODNUMBER (r) */
#define RBA_REG_AGBT_ID_MODNUMBER_POS                                      RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_ID_MODNUMBER_LEN                                      RBA_REG_AGBT_UL(16)

/* RBA_REG_AGBT_TCR_TE (rwh) */
#define RBA_REG_AGBT_TCR_TE_POS                                            RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_TCR_TE_LEN                                            RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_PLLE (rwh) */
#define RBA_REG_AGBT_TCR_PLLE_POS                                          RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_TCR_PLLE_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_TXA (rwh) */
#define RBA_REG_AGBT_TCR_TXA_POS                                           RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_TCR_TXA_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_PON (rw) */
#define RBA_REG_AGBT_TCR_PON_POS                                           RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_TCR_PON_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_TPV (rwh) */
#define RBA_REG_AGBT_TCR_TPV_POS                                           RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_TCR_TPV_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_BD (rw) */
#define RBA_REG_AGBT_TCR_BD_POS                                            RBA_REG_AGBT_UL(5)
#define RBA_REG_AGBT_TCR_BD_LEN                                            RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_TCR_AGBTON (rw) */
#define RBA_REG_AGBT_TCR_AGBTON_POS                                        RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_TCR_AGBTON_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_CIFON (rw) */
#define RBA_REG_AGBT_TCR_CIFON_POS                                         RBA_REG_AGBT_UL(17)
#define RBA_REG_AGBT_TCR_CIFON_LEN                                         RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_CRCON (rw) */
#define RBA_REG_AGBT_TCR_CRCON_POS                                         RBA_REG_AGBT_UL(18)
#define RBA_REG_AGBT_TCR_CRCON_LEN                                         RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_ATPMON (rw) */
#define RBA_REG_AGBT_TCR_ATPMON_POS                                        RBA_REG_AGBT_UL(19)
#define RBA_REG_AGBT_TCR_ATPMON_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_TXLNUP (rh) */
#define RBA_REG_AGBT_TSR_TXLNUP_POS                                        RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_TSR_TXLNUP_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_FBE (rh) */
#define RBA_REG_AGBT_TSR_FBE_POS                                           RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_TSR_FBE_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_PLK (rh) */
#define RBA_REG_AGBT_TSR_PLK_POS                                           RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_TSR_PLK_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_ATBS (rh) */
#define RBA_REG_AGBT_TSR_ATBS_POS                                          RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_TSR_ATBS_LEN                                          RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_TSR_ETS (rh) */
#define RBA_REG_AGBT_TSR_ETS_POS                                           RBA_REG_AGBT_UL(5)
#define RBA_REG_AGBT_TSR_ETS_LEN                                           RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_TSR_CHUP (rh) */
#define RBA_REG_AGBT_TSR_CHUP_POS                                          RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_TSR_CHUP_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_FCTRL_WMLVL (rw) */
#define RBA_REG_AGBT_FCTRL_WMLVL_POS                                       RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_FCTRL_WMLVL_LEN                                       RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_TACU_ACIC (rw) */
#define RBA_REG_AGBT_TACU_ACIC_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_TACU_ACIC_LEN                                         RBA_REG_AGBT_UL(24)

/* RBA_REG_AGBT_TACU_ACIEN (rw) */
#define RBA_REG_AGBT_TACU_ACIEN_POS                                        RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_TACU_ACIEN_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_FBFLV_CURLVL (rh) */
#define RBA_REG_AGBT_FBFLV_CURLVL_POS                                      RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_FBFLV_CURLVL_LEN                                      RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_FBFLV_MAXLVL (rwh) */
#define RBA_REG_AGBT_FBFLV_MAXLVL_POS                                      RBA_REG_AGBT_UL(8)
#define RBA_REG_AGBT_FBFLV_MAXLVL_LEN                                      RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_IRS_OFW (rwh) */
#define RBA_REG_AGBT_IRS_OFW_POS                                           RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_IRS_OFW_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRS_WM (rwh) */
#define RBA_REG_AGBT_IRS_WM_POS                                            RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_IRS_WM_LEN                                            RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRS_HW (rwh) */
#define RBA_REG_AGBT_IRS_HW_POS                                            RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_IRS_HW_LEN                                            RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRS_FER (rwh) */
#define RBA_REG_AGBT_IRS_FER_POS                                           RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_IRS_FER_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_OFWE (rw) */
#define RBA_REG_AGBT_IRE_OFWE_POS                                          RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_IRE_OFWE_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_WME (rw) */
#define RBA_REG_AGBT_IRE_WME_POS                                           RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_IRE_WME_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_HWE (rw) */
#define RBA_REG_AGBT_IRE_HWE_POS                                           RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_IRE_HWE_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_FERE (rw) */
#define RBA_REG_AGBT_IRE_FERE_POS                                          RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_IRE_FERE_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR0 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR0_POS                                        RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC1_PCTR0_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR1 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR1_POS                                        RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_PLC1_PCTR1_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR2 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR2_POS                                        RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_PLC1_PCTR2_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR3 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR3_POS                                        RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_PLC1_PCTR3_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR4 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR4_POS                                        RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_PLC1_PCTR4_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR24 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR24_POS                                       RBA_REG_AGBT_UL(24)
#define RBA_REG_AGBT_PLC1_PCTR24_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR25 (rw) */
#define RBA_REG_AGBT_PLC1_PCTR25_POS                                       RBA_REG_AGBT_UL(25)
#define RBA_REG_AGBT_PLC1_PCTR25_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTRA (rw) */
#define RBA_REG_AGBT_PLC1_PCTRA_POS                                        RBA_REG_AGBT_UL(26)
#define RBA_REG_AGBT_PLC1_PCTRA_LEN                                        RBA_REG_AGBT_UL(6)

/* RBA_REG_AGBT_PLC2_PCTRL2 (rw) */
#define RBA_REG_AGBT_PLC2_PCTRL2_POS                                       RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC2_PCTRL2_LEN                                       RBA_REG_AGBT_UL(32)

/* RBA_REG_AGBT_PLC3_PFCW (rw) */
#define RBA_REG_AGBT_PLC3_PFCW_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC3_PFCW_LEN                                         RBA_REG_AGBT_UL(24)

/* RBA_REG_AGBT_PLC3_CBTRIMCUR (rw) */
#define RBA_REG_AGBT_PLC3_CBTRIMCUR_POS                                    RBA_REG_AGBT_UL(24)
#define RBA_REG_AGBT_PLC3_CBTRIMCUR_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC3_PRS (rw) */
#define RBA_REG_AGBT_PLC3_PRS_POS                                          RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_PLC3_PRS_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_PCSP (rw) */
#define RBA_REG_AGBT_PLC4_PCSP_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC4_PCSP_LEN                                         RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_SEREN (rwh) */
#define RBA_REG_AGBT_PLC4_SEREN_POS                                        RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_PLC4_SEREN_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_SERDEM (rw) */
#define RBA_REG_AGBT_PLC4_SERDEM_POS                                       RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_PLC4_SERDEM_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_DPNBS (rw) */
#define RBA_REG_AGBT_PLC4_DPNBS_POS                                        RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_PLC4_DPNBS_LEN                                        RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_PLC4_DPARE (rw) */
#define RBA_REG_AGBT_PLC4_DPARE_POS                                        RBA_REG_AGBT_UL(5)
#define RBA_REG_AGBT_PLC4_DPARE_LEN                                        RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC4_DPSRE (rw) */
#define RBA_REG_AGBT_PLC4_DPSRE_POS                                        RBA_REG_AGBT_UL(8)
#define RBA_REG_AGBT_PLC4_DPSRE_LEN                                        RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC4_DPBYS (rw) */
#define RBA_REG_AGBT_PLC4_DPBYS_POS                                        RBA_REG_AGBT_UL(11)
#define RBA_REG_AGBT_PLC4_DPBYS_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_CLKRXSCMR (rw) */
#define RBA_REG_AGBT_PLC4_CLKRXSCMR_POS                                    RBA_REG_AGBT_UL(12)
#define RBA_REG_AGBT_PLC4_CLKRXSCMR_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC4_OCDCVS (rw) */
#define RBA_REG_AGBT_PLC4_OCDCVS_POS                                       RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_PLC4_OCDCVS_LEN                                       RBA_REG_AGBT_UL(4)

/* RBA_REG_AGBT_PLC4_OCDRTS (rw) */
#define RBA_REG_AGBT_PLC4_OCDRTS_POS                                       RBA_REG_AGBT_UL(20)
#define RBA_REG_AGBT_PLC4_OCDRTS_LEN                                       RBA_REG_AGBT_UL(5)

/* RBA_REG_AGBT_PLC4_PCSMSB (rw) */
#define RBA_REG_AGBT_PLC4_PCSMSB_POS                                       RBA_REG_AGBT_UL(25)
#define RBA_REG_AGBT_PLC4_PCSMSB_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_PCSBSW (rw) */
#define RBA_REG_AGBT_PLC4_PCSBSW_POS                                       RBA_REG_AGBT_UL(26)
#define RBA_REG_AGBT_PLC4_PCSBSW_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_CLKRXSRTER (rw) */
#define RBA_REG_AGBT_PLC4_CLKRXSRTER_POS                                   RBA_REG_AGBT_UL(27)
#define RBA_REG_AGBT_PLC4_CLKRXSRTER_LEN                                   RBA_REG_AGBT_UL(4)

/* RBA_REG_AGBT_PLC4_OCDDIFEN (rw) */
#define RBA_REG_AGBT_PLC4_OCDDIFEN_POS                                     RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_PLC4_OCDDIFEN_LEN                                     RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_PCSDS (rw) */
#define RBA_REG_AGBT_PTR1_PCSDS_POS                                        RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PTR1_PCSDS_LEN                                        RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_PTR1_PCSDPAT (rw) */
#define RBA_REG_AGBT_PTR1_PCSDPAT_POS                                      RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_PTR1_PCSDPAT_LEN                                      RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_PTR1_PCSSPAT (rw) */
#define RBA_REG_AGBT_PTR1_PCSSPAT_POS                                      RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_PTR1_PCSSPAT_LEN                                      RBA_REG_AGBT_UL(20)

/* RBA_REG_AGBT_PTR1_PCS8BE (rw) */
#define RBA_REG_AGBT_PTR1_PCS8BE_POS                                       RBA_REG_AGBT_UL(24)
#define RBA_REG_AGBT_PTR1_PCS8BE_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_PCSPER (rw) */
#define RBA_REG_AGBT_PTR1_PCSPER_POS                                       RBA_REG_AGBT_UL(25)
#define RBA_REG_AGBT_PTR1_PCSPER_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_PCSPCO (rh) */
#define RBA_REG_AGBT_PTR1_PCSPCO_POS                                       RBA_REG_AGBT_UL(26)
#define RBA_REG_AGBT_PTR1_PCSPCO_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_SEREIE (rw) */
#define RBA_REG_AGBT_PTR1_SEREIE_POS                                       RBA_REG_AGBT_UL(27)
#define RBA_REG_AGBT_PTR1_SEREIE_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_SERSGS (rw) */
#define RBA_REG_AGBT_PTR1_SERSGS_POS                                       RBA_REG_AGBT_UL(28)
#define RBA_REG_AGBT_PTR1_SERSGS_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_SERCES (rw) */
#define RBA_REG_AGBT_PTR1_SERCES_POS                                       RBA_REG_AGBT_UL(29)
#define RBA_REG_AGBT_PTR1_SERCES_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_SERDEEMPH (rw) */
#define RBA_REG_AGBT_PTR1_SERDEEMPH_POS                                    RBA_REG_AGBT_UL(30)
#define RBA_REG_AGBT_PTR1_SERDEEMPH_LEN                                    RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR1_SERDIV20CO (rh) */
#define RBA_REG_AGBT_PTR1_SERDIV20CO_POS                                   RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_PTR1_SERDIV20CO_LEN                                   RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSPCRX (rw) */
#define RBA_REG_AGBT_PTR2_PCSPCRX_POS                                      RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PTR2_PCSPCRX_LEN                                      RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSPFSM (rw) */
#define RBA_REG_AGBT_PTR2_PCSPFSM_POS                                      RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_PTR2_PCSPFSM_LEN                                      RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSEM (rw) */
#define RBA_REG_AGBT_PTR2_PCSEM_POS                                        RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_PTR2_PCSEM_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSBERCON (rw) */
#define RBA_REG_AGBT_PTR2_PCSBERCON_POS                                    RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_PTR2_PCSBERCON_LEN                                    RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSERRB (rw) */
#define RBA_REG_AGBT_PTR2_PCSERRB_POS                                      RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_PTR2_PCSERRB_LEN                                      RBA_REG_AGBT_UL(5)

/* RBA_REG_AGBT_PTR2_PCSBERCRST (rw) */
#define RBA_REG_AGBT_PTR2_PCSBERCRST_POS                                   RBA_REG_AGBT_UL(9)
#define RBA_REG_AGBT_PTR2_PCSBERCRST_LEN                                   RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSFERCO (rh) */
#define RBA_REG_AGBT_PTR2_PCSFERCO_POS                                     RBA_REG_AGBT_UL(10)
#define RBA_REG_AGBT_PTR2_PCSFERCO_LEN                                     RBA_REG_AGBT_UL(5)

/* RBA_REG_AGBT_PTR2_OCDPON (rw) */
#define RBA_REG_AGBT_PTR2_OCDPON_POS                                       RBA_REG_AGBT_UL(15)
#define RBA_REG_AGBT_PTR2_OCDPON_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_PCSPRBSFSM (rh) */
#define RBA_REG_AGBT_PTR2_PCSPRBSFSM_POS                                   RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_PTR2_PCSPRBSFSM_LEN                                   RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_PTR2_CLKPEN (rw) */
#define RBA_REG_AGBT_PTR2_CLKPEN_POS                                       RBA_REG_AGBT_UL(30)
#define RBA_REG_AGBT_PTR2_CLKPEN_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR2_CLKPSL (rw) */
#define RBA_REG_AGBT_PTR2_CLKPSL_POS                                       RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_PTR2_CLKPSL_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PTR3_PCSBERCOUT (rw) */
#define RBA_REG_AGBT_PTR3_PCSBERCOUT_POS                                   RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PTR3_PCSBERCOUT_LEN                                   RBA_REG_AGBT_UL(32)

/* RBA_REG_AGBT_DFT1_DFTREN (rw) */
#define RBA_REG_AGBT_DFT1_DFTREN_POS                                       RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_DFT1_DFTREN_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_DFT1_DFTANAAC (rh) */
#define RBA_REG_AGBT_DFT1_DFTANAAC_POS                                     RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_DFT1_DFTANAAC_LEN                                     RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_DFT1_DFTCIT (rh) */
#define RBA_REG_AGBT_DFT1_DFTCIT_POS                                       RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_DFT1_DFTCIT_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_DFT1_DFTPPS (rw) */
#define RBA_REG_AGBT_DFT1_DFTPPS_POS                                       RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_DFT1_DFTPPS_LEN                                       RBA_REG_AGBT_UL(6)

/* RBA_REG_AGBT_PLC5_PLLREGDO (rh) */
#define RBA_REG_AGBT_PLC5_PLLREGDO_POS                                     RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC5_PLLREGDO_LEN                                     RBA_REG_AGBT_UL(32)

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
