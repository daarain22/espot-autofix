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

 #ifndef RBA_AGBT_IFX_DEV3C_H
 #define RBA_AGBT_IFX_DEV3C_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_AGBT_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module AGBT on TC29/7/6/4/3xED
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
    volatile uint32 IRS;                                             //[0xF00E1024] : EMEM Interrupt status register
    volatile uint32 IRE;                                             //[0xF00E1028] : EMEM Interrupt enable register
    volatile uint32 RESERVED2[1];                                    //[0xF00E102C...0xF00E102F] : reserved space
    volatile uint32 PLC1;                                            //[0xF00E1030] : EMEM PLL Control Register 1
    volatile uint32 PLC2;                                            //[0xF00E1034] : EMEM PLL Control Register 2
    volatile uint32 PLC3;                                            //[0xF00E1038] : EMEM PLL Control Register 3
    volatile uint32 PLC4;                                            //[0xF00E103C] : EMEM Physical Layer Control Register 4
    volatile uint32 RESERVED3[4];                                    //[0xF00E1040...0xF00E104F] : reserved space
    volatile uint32 PLC5;                                            //[0xF00E1050] : EMEM Production Test Register 5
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

/* RBA_REG_AGBT_CLC_DISR (RW) */
#define RBA_REG_AGBT_CLC_DISR_POS                                          RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_CLC_DISR_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_CLC_DISS (RH) */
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

/* RBA_REG_AGBT_TCR_TE (RWH) */
#define RBA_REG_AGBT_TCR_TE_POS                                            RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_TCR_TE_LEN                                            RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_PLLE (RW) */
#define RBA_REG_AGBT_TCR_PLLE_POS                                          RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_TCR_PLLE_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_TXA (RWH) */
#define RBA_REG_AGBT_TCR_TXA_POS                                           RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_TCR_TXA_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_PON (RW) */
#define RBA_REG_AGBT_TCR_PON_POS                                           RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_TCR_PON_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_TPV (RWH) */
#define RBA_REG_AGBT_TCR_TPV_POS                                           RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_TCR_TPV_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_BD (RW) */
#define RBA_REG_AGBT_TCR_BD_POS                                            RBA_REG_AGBT_UL(5)
#define RBA_REG_AGBT_TCR_BD_LEN                                            RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_TCR_AGBTON (RW) */
#define RBA_REG_AGBT_TCR_AGBTON_POS                                        RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_TCR_AGBTON_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_CRCON (RW) */
#define RBA_REG_AGBT_TCR_CRCON_POS                                         RBA_REG_AGBT_UL(18)
#define RBA_REG_AGBT_TCR_CRCON_LEN                                         RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TCR_ATPMON (RW) */
#define RBA_REG_AGBT_TCR_ATPMON_POS                                        RBA_REG_AGBT_UL(19)
#define RBA_REG_AGBT_TCR_ATPMON_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_TXLNUP (RH) */
#define RBA_REG_AGBT_TSR_TXLNUP_POS                                        RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_TSR_TXLNUP_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_FBE (RH) */
#define RBA_REG_AGBT_TSR_FBE_POS                                           RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_TSR_FBE_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_PLK (RH) */
#define RBA_REG_AGBT_TSR_PLK_POS                                           RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_TSR_PLK_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_TSR_ATBS (RH) */
#define RBA_REG_AGBT_TSR_ATBS_POS                                          RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_TSR_ATBS_LEN                                          RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_TSR_CHUP (RH) */
#define RBA_REG_AGBT_TSR_CHUP_POS                                          RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_TSR_CHUP_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_FCTRL_WMLVL (RW) */
#define RBA_REG_AGBT_FCTRL_WMLVL_POS                                       RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_FCTRL_WMLVL_LEN                                       RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_TACU_ACIC (RW) */
#define RBA_REG_AGBT_TACU_ACIC_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_TACU_ACIC_LEN                                         RBA_REG_AGBT_UL(24)

/* RBA_REG_AGBT_TACU_ACIEN (RW) */
#define RBA_REG_AGBT_TACU_ACIEN_POS                                        RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_TACU_ACIEN_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_FBFLV_CURLVL (RH) */
#define RBA_REG_AGBT_FBFLV_CURLVL_POS                                      RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_FBFLV_CURLVL_LEN                                      RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_FBFLV_MAXLVL (RWH) */
#define RBA_REG_AGBT_FBFLV_MAXLVL_POS                                      RBA_REG_AGBT_UL(8)
#define RBA_REG_AGBT_FBFLV_MAXLVL_LEN                                      RBA_REG_AGBT_UL(8)

/* RBA_REG_AGBT_IRS_OFW (RWH) */
#define RBA_REG_AGBT_IRS_OFW_POS                                           RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_IRS_OFW_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRS_WM (RWH) */
#define RBA_REG_AGBT_IRS_WM_POS                                            RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_IRS_WM_LEN                                            RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRS_HW (RWH) */
#define RBA_REG_AGBT_IRS_HW_POS                                            RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_IRS_HW_LEN                                            RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRS_FER (RWH) */
#define RBA_REG_AGBT_IRS_FER_POS                                           RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_IRS_FER_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_OFWE (RW) */
#define RBA_REG_AGBT_IRE_OFWE_POS                                          RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_IRE_OFWE_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_WME (RW) */
#define RBA_REG_AGBT_IRE_WME_POS                                           RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_IRE_WME_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_HWE (RW) */
#define RBA_REG_AGBT_IRE_HWE_POS                                           RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_IRE_HWE_LEN                                           RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_IRE_FERE (RW) */
#define RBA_REG_AGBT_IRE_FERE_POS                                          RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_IRE_FERE_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR0 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR0_POS                                        RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC1_PCTR0_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR1 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR1_POS                                        RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_PLC1_PCTR1_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR2 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR2_POS                                        RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_PLC1_PCTR2_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR3 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR3_POS                                        RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_PLC1_PCTR3_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR4 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR4_POS                                        RBA_REG_AGBT_UL(4)
#define RBA_REG_AGBT_PLC1_PCTR4_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR8 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR8_POS                                        RBA_REG_AGBT_UL(8)
#define RBA_REG_AGBT_PLC1_PCTR8_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR9 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR9_POS                                        RBA_REG_AGBT_UL(9)
#define RBA_REG_AGBT_PLC1_PCTR9_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR10 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR10_POS                                       RBA_REG_AGBT_UL(10)
#define RBA_REG_AGBT_PLC1_PCTR10_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR11 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR11_POS                                       RBA_REG_AGBT_UL(11)
#define RBA_REG_AGBT_PLC1_PCTR11_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR12 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR12_POS                                       RBA_REG_AGBT_UL(12)
#define RBA_REG_AGBT_PLC1_PCTR12_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR13_15 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR13_15_POS                                    RBA_REG_AGBT_UL(13)
#define RBA_REG_AGBT_PLC1_PCTR13_15_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC1_PCTR16 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR16_POS                                       RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_PLC1_PCTR16_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR17 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR17_POS                                       RBA_REG_AGBT_UL(17)
#define RBA_REG_AGBT_PLC1_PCTR17_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR18_20 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR18_20_POS                                    RBA_REG_AGBT_UL(18)
#define RBA_REG_AGBT_PLC1_PCTR18_20_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC1_PCTR21_23 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR21_23_POS                                    RBA_REG_AGBT_UL(21)
#define RBA_REG_AGBT_PLC1_PCTR21_23_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC1_PCTR24 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR24_POS                                       RBA_REG_AGBT_UL(24)
#define RBA_REG_AGBT_PLC1_PCTR24_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTR25 (RW) */
#define RBA_REG_AGBT_PLC1_PCTR25_POS                                       RBA_REG_AGBT_UL(25)
#define RBA_REG_AGBT_PLC1_PCTR25_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC1_PCTRA (RW) */
#define RBA_REG_AGBT_PLC1_PCTRA_POS                                        RBA_REG_AGBT_UL(26)
#define RBA_REG_AGBT_PLC1_PCTRA_LEN                                        RBA_REG_AGBT_UL(6)

/* RBA_REG_AGBT_PLC2_PCTRL2 (RW) */
#define RBA_REG_AGBT_PLC2_PCTRL2_POS                                       RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC2_PCTRL2_LEN                                       RBA_REG_AGBT_UL(32)

/* RBA_REG_AGBT_PLC3_PFCW (RW) */
#define RBA_REG_AGBT_PLC3_PFCW_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC3_PFCW_LEN                                         RBA_REG_AGBT_UL(24)

/* RBA_REG_AGBT_PLC3_CBTRIMCUR (RW) */
#define RBA_REG_AGBT_PLC3_CBTRIMCUR_POS                                    RBA_REG_AGBT_UL(24)
#define RBA_REG_AGBT_PLC3_CBTRIMCUR_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC3_PRS (RW) */
#define RBA_REG_AGBT_PLC3_PRS_POS                                          RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_PLC3_PRS_LEN                                          RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_PCSP (RW) */
#define RBA_REG_AGBT_PLC4_PCSP_POS                                         RBA_REG_AGBT_UL(0)
#define RBA_REG_AGBT_PLC4_PCSP_LEN                                         RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_SEREN (RWH) */
#define RBA_REG_AGBT_PLC4_SEREN_POS                                        RBA_REG_AGBT_UL(1)
#define RBA_REG_AGBT_PLC4_SEREN_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_SERDEM (RW) */
#define RBA_REG_AGBT_PLC4_SERDEM_POS                                       RBA_REG_AGBT_UL(2)
#define RBA_REG_AGBT_PLC4_SERDEM_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_DPNBS (RW) */
#define RBA_REG_AGBT_PLC4_DPNBS_POS                                        RBA_REG_AGBT_UL(3)
#define RBA_REG_AGBT_PLC4_DPNBS_LEN                                        RBA_REG_AGBT_UL(2)

/* RBA_REG_AGBT_PLC4_DPARE (RW) */
#define RBA_REG_AGBT_PLC4_DPARE_POS                                        RBA_REG_AGBT_UL(5)
#define RBA_REG_AGBT_PLC4_DPARE_LEN                                        RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC4_DPSRE (RW) */
#define RBA_REG_AGBT_PLC4_DPSRE_POS                                        RBA_REG_AGBT_UL(8)
#define RBA_REG_AGBT_PLC4_DPSRE_LEN                                        RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC4_DPBYS (RW) */
#define RBA_REG_AGBT_PLC4_DPBYS_POS                                        RBA_REG_AGBT_UL(11)
#define RBA_REG_AGBT_PLC4_DPBYS_LEN                                        RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_CLKRXSCMR (RW) */
#define RBA_REG_AGBT_PLC4_CLKRXSCMR_POS                                    RBA_REG_AGBT_UL(12)
#define RBA_REG_AGBT_PLC4_CLKRXSCMR_LEN                                    RBA_REG_AGBT_UL(3)

/* RBA_REG_AGBT_PLC4_OCDCVS (RW) */
#define RBA_REG_AGBT_PLC4_OCDCVS_POS                                       RBA_REG_AGBT_UL(16)
#define RBA_REG_AGBT_PLC4_OCDCVS_LEN                                       RBA_REG_AGBT_UL(4)

/* RBA_REG_AGBT_PLC4_OCDRTS (RW) */
#define RBA_REG_AGBT_PLC4_OCDRTS_POS                                       RBA_REG_AGBT_UL(20)
#define RBA_REG_AGBT_PLC4_OCDRTS_LEN                                       RBA_REG_AGBT_UL(5)

/* RBA_REG_AGBT_PLC4_PCSMSB (RW) */
#define RBA_REG_AGBT_PLC4_PCSMSB_POS                                       RBA_REG_AGBT_UL(25)
#define RBA_REG_AGBT_PLC4_PCSMSB_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_PCSBSW (RW) */
#define RBA_REG_AGBT_PLC4_PCSBSW_POS                                       RBA_REG_AGBT_UL(26)
#define RBA_REG_AGBT_PLC4_PCSBSW_LEN                                       RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC4_CLKRXSRTER (RW) */
#define RBA_REG_AGBT_PLC4_CLKRXSRTER_POS                                   RBA_REG_AGBT_UL(27)
#define RBA_REG_AGBT_PLC4_CLKRXSRTER_LEN                                   RBA_REG_AGBT_UL(4)

/* RBA_REG_AGBT_PLC4_OCDDIFEN (RW) */
#define RBA_REG_AGBT_PLC4_OCDDIFEN_POS                                     RBA_REG_AGBT_UL(31)
#define RBA_REG_AGBT_PLC4_OCDDIFEN_LEN                                     RBA_REG_AGBT_UL(1)

/* RBA_REG_AGBT_PLC5_PLLREGDO (RH) */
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
