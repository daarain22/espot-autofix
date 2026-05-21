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

#ifndef RBA_EBI_JDP_DEV4_H
#define RBA_EBI_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_EBI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module EBI on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MCR;                                             //[0xFFFF0000] : Module Configuration Register
    volatile uint32 RESERVED0[1];                                    //[0xFFFF0004...0xFFFF0007] : reserved space
    volatile uint32 TESR;                                            //[0xFFFF0008] : Transfer Error Status Register
    volatile uint32 BMCR;                                            //[0xFFFF000C] : Bus Monitor Control Register
    volatile uint32 BR0;                                             //[0xFFFF0010] : Base Register Bank
    volatile uint32 OR0;                                             //[0xFFFF0014] : Option Register Bank
    volatile uint32 BR1;                                             //[0xFFFF0018] : Base Register Bank
    volatile uint32 OR1;                                             //[0xFFFF001C] : Option Register Bank
    volatile uint32 BR2;                                             //[0xFFFF0020] : Base Register Bank
    volatile uint32 OR2;                                             //[0xFFFF0024] : Option Register Bank
    volatile uint32 BR3;                                             //[0xFFFF0028] : Base Register Bank
    volatile uint32 OR3;                                             //[0xFFFF002C] : Option Register Bank
} rba_Reg_EBI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_EBI_tst EBI              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_EBI_MCR_DBM (RW) */
#define RBA_REG_EBI_MCR_DBM_POS                                            RBA_REG_EBI_UL(0)
#define RBA_REG_EBI_MCR_DBM_LEN                                            RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_MCR_AD_MUX (RW) */
#define RBA_REG_EBI_MCR_AD_MUX_POS                                         RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_MCR_AD_MUX_LEN                                         RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_MCR_D16_31 (RW) */
#define RBA_REG_EBI_MCR_D16_31_POS                                         RBA_REG_EBI_UL(2)
#define RBA_REG_EBI_MCR_D16_31_LEN                                         RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_MCR_MDIS (RW) */
#define RBA_REG_EBI_MCR_MDIS_POS                                           RBA_REG_EBI_UL(6)
#define RBA_REG_EBI_MCR_MDIS_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_MCR_EARP (RW) */
#define RBA_REG_EBI_MCR_EARP_POS                                           RBA_REG_EBI_UL(11)
#define RBA_REG_EBI_MCR_EARP_LEN                                           RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_MCR_EARB (RW) */
#define RBA_REG_EBI_MCR_EARB_POS                                           RBA_REG_EBI_UL(13)
#define RBA_REG_EBI_MCR_EARB_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_MCR_ACGE (RW) */
#define RBA_REG_EBI_MCR_ACGE_POS                                           RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_MCR_ACGE_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_MCR_SIZE (RW) */
#define RBA_REG_EBI_MCR_SIZE_POS                                           RBA_REG_EBI_UL(24)
#define RBA_REG_EBI_MCR_SIZE_LEN                                           RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_MCR_SIZEN (RW) */
#define RBA_REG_EBI_MCR_SIZEN_POS                                          RBA_REG_EBI_UL(26)
#define RBA_REG_EBI_MCR_SIZEN_LEN                                          RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_TESR_BMTF (RO) */
#define RBA_REG_EBI_TESR_BMTF_POS                                          RBA_REG_EBI_UL(0)
#define RBA_REG_EBI_TESR_BMTF_LEN                                          RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_TESR_TEAF (RO) */
#define RBA_REG_EBI_TESR_TEAF_POS                                          RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_TESR_TEAF_LEN                                          RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BMCR_BME (RW) */
#define RBA_REG_EBI_BMCR_BME_POS                                           RBA_REG_EBI_UL(7)
#define RBA_REG_EBI_BMCR_BME_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BMCR_BMT (RW) */
#define RBA_REG_EBI_BMCR_BMT_POS                                           RBA_REG_EBI_UL(8)
#define RBA_REG_EBI_BMCR_BMT_LEN                                           RBA_REG_EBI_UL(8)

/* RBA_REG_EBI_BR0_V (RW) */
#define RBA_REG_EBI_BR0_V_POS                                              RBA_REG_EBI_UL(0)
#define RBA_REG_EBI_BR0_V_LEN                                              RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_BI (RW) */
#define RBA_REG_EBI_BR0_BI_POS                                             RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_BR0_BI_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_SETA (RW) */
#define RBA_REG_EBI_BR0_SETA_POS                                           RBA_REG_EBI_UL(2)
#define RBA_REG_EBI_BR0_SETA_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_GCSN (RW) */
#define RBA_REG_EBI_BR0_GCSN_POS                                           RBA_REG_EBI_UL(3)
#define RBA_REG_EBI_BR0_GCSN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_WEBS (RW) */
#define RBA_REG_EBI_BR0_WEBS_POS                                           RBA_REG_EBI_UL(5)
#define RBA_REG_EBI_BR0_WEBS_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_BL (RW) */
#define RBA_REG_EBI_BR0_BL_POS                                             RBA_REG_EBI_UL(6)
#define RBA_REG_EBI_BR0_BL_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_AD_MUX (RW) */
#define RBA_REG_EBI_BR0_AD_MUX_POS                                         RBA_REG_EBI_UL(7)
#define RBA_REG_EBI_BR0_AD_MUX_LEN                                         RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_SBL (RW) */
#define RBA_REG_EBI_BR0_SBL_POS                                            RBA_REG_EBI_UL(8)
#define RBA_REG_EBI_BR0_SBL_LEN                                            RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_EOE (RW) */
#define RBA_REG_EBI_BR0_EOE_POS                                            RBA_REG_EBI_UL(9)
#define RBA_REG_EBI_BR0_EOE_LEN                                            RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_BR0_PS (RW) */
#define RBA_REG_EBI_BR0_PS_POS                                             RBA_REG_EBI_UL(11)
#define RBA_REG_EBI_BR0_PS_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_LWRN (RW) */
#define RBA_REG_EBI_BR0_LWRN_POS                                           RBA_REG_EBI_UL(12)
#define RBA_REG_EBI_BR0_LWRN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR0_BA (RW) */
#define RBA_REG_EBI_BR0_BA_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_BR0_BA_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_OR0_BSCY (RW) */
#define RBA_REG_EBI_OR0_BSCY_POS                                           RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_OR0_BSCY_LEN                                           RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_OR0_SCY (RW) */
#define RBA_REG_EBI_OR0_SCY_POS                                            RBA_REG_EBI_UL(4)
#define RBA_REG_EBI_OR0_SCY_LEN                                            RBA_REG_EBI_UL(4)

/* RBA_REG_EBI_OR0_AM (RW) */
#define RBA_REG_EBI_OR0_AM_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_OR0_AM_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_BR1_V (RW) */
#define RBA_REG_EBI_BR1_V_POS                                              RBA_REG_EBI_UL(0)
#define RBA_REG_EBI_BR1_V_LEN                                              RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_BI (RW) */
#define RBA_REG_EBI_BR1_BI_POS                                             RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_BR1_BI_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_SETA (RW) */
#define RBA_REG_EBI_BR1_SETA_POS                                           RBA_REG_EBI_UL(2)
#define RBA_REG_EBI_BR1_SETA_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_GCSN (RW) */
#define RBA_REG_EBI_BR1_GCSN_POS                                           RBA_REG_EBI_UL(3)
#define RBA_REG_EBI_BR1_GCSN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_WEBS (RW) */
#define RBA_REG_EBI_BR1_WEBS_POS                                           RBA_REG_EBI_UL(5)
#define RBA_REG_EBI_BR1_WEBS_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_BL (RW) */
#define RBA_REG_EBI_BR1_BL_POS                                             RBA_REG_EBI_UL(6)
#define RBA_REG_EBI_BR1_BL_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_AD_MUX (RW) */
#define RBA_REG_EBI_BR1_AD_MUX_POS                                         RBA_REG_EBI_UL(7)
#define RBA_REG_EBI_BR1_AD_MUX_LEN                                         RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_SBL (RW) */
#define RBA_REG_EBI_BR1_SBL_POS                                            RBA_REG_EBI_UL(8)
#define RBA_REG_EBI_BR1_SBL_LEN                                            RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_EOE (RW) */
#define RBA_REG_EBI_BR1_EOE_POS                                            RBA_REG_EBI_UL(9)
#define RBA_REG_EBI_BR1_EOE_LEN                                            RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_BR1_PS (RW) */
#define RBA_REG_EBI_BR1_PS_POS                                             RBA_REG_EBI_UL(11)
#define RBA_REG_EBI_BR1_PS_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_LWRN (RW) */
#define RBA_REG_EBI_BR1_LWRN_POS                                           RBA_REG_EBI_UL(12)
#define RBA_REG_EBI_BR1_LWRN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR1_BA (RW) */
#define RBA_REG_EBI_BR1_BA_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_BR1_BA_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_OR1_BSCY (RW) */
#define RBA_REG_EBI_OR1_BSCY_POS                                           RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_OR1_BSCY_LEN                                           RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_OR1_SCY (RW) */
#define RBA_REG_EBI_OR1_SCY_POS                                            RBA_REG_EBI_UL(4)
#define RBA_REG_EBI_OR1_SCY_LEN                                            RBA_REG_EBI_UL(4)

/* RBA_REG_EBI_OR1_AM (RW) */
#define RBA_REG_EBI_OR1_AM_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_OR1_AM_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_BR2_V (RW) */
#define RBA_REG_EBI_BR2_V_POS                                              RBA_REG_EBI_UL(0)
#define RBA_REG_EBI_BR2_V_LEN                                              RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_BI (RW) */
#define RBA_REG_EBI_BR2_BI_POS                                             RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_BR2_BI_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_SETA (RW) */
#define RBA_REG_EBI_BR2_SETA_POS                                           RBA_REG_EBI_UL(2)
#define RBA_REG_EBI_BR2_SETA_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_GCSN (RW) */
#define RBA_REG_EBI_BR2_GCSN_POS                                           RBA_REG_EBI_UL(3)
#define RBA_REG_EBI_BR2_GCSN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_WEBS (RW) */
#define RBA_REG_EBI_BR2_WEBS_POS                                           RBA_REG_EBI_UL(5)
#define RBA_REG_EBI_BR2_WEBS_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_BL (RW) */
#define RBA_REG_EBI_BR2_BL_POS                                             RBA_REG_EBI_UL(6)
#define RBA_REG_EBI_BR2_BL_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_AD_MUX (RW) */
#define RBA_REG_EBI_BR2_AD_MUX_POS                                         RBA_REG_EBI_UL(7)
#define RBA_REG_EBI_BR2_AD_MUX_LEN                                         RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_SBL (RW) */
#define RBA_REG_EBI_BR2_SBL_POS                                            RBA_REG_EBI_UL(8)
#define RBA_REG_EBI_BR2_SBL_LEN                                            RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_EOE (RW) */
#define RBA_REG_EBI_BR2_EOE_POS                                            RBA_REG_EBI_UL(9)
#define RBA_REG_EBI_BR2_EOE_LEN                                            RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_BR2_PS (RW) */
#define RBA_REG_EBI_BR2_PS_POS                                             RBA_REG_EBI_UL(11)
#define RBA_REG_EBI_BR2_PS_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_LWRN (RW) */
#define RBA_REG_EBI_BR2_LWRN_POS                                           RBA_REG_EBI_UL(12)
#define RBA_REG_EBI_BR2_LWRN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR2_BA (RW) */
#define RBA_REG_EBI_BR2_BA_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_BR2_BA_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_OR2_BSCY (RW) */
#define RBA_REG_EBI_OR2_BSCY_POS                                           RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_OR2_BSCY_LEN                                           RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_OR2_SCY (RW) */
#define RBA_REG_EBI_OR2_SCY_POS                                            RBA_REG_EBI_UL(4)
#define RBA_REG_EBI_OR2_SCY_LEN                                            RBA_REG_EBI_UL(4)

/* RBA_REG_EBI_OR2_AM (RW) */
#define RBA_REG_EBI_OR2_AM_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_OR2_AM_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_BR3_V (RW) */
#define RBA_REG_EBI_BR3_V_POS                                              RBA_REG_EBI_UL(0)
#define RBA_REG_EBI_BR3_V_LEN                                              RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_BI (RW) */
#define RBA_REG_EBI_BR3_BI_POS                                             RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_BR3_BI_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_SETA (RW) */
#define RBA_REG_EBI_BR3_SETA_POS                                           RBA_REG_EBI_UL(2)
#define RBA_REG_EBI_BR3_SETA_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_GCSN (RW) */
#define RBA_REG_EBI_BR3_GCSN_POS                                           RBA_REG_EBI_UL(3)
#define RBA_REG_EBI_BR3_GCSN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_WEBS (RW) */
#define RBA_REG_EBI_BR3_WEBS_POS                                           RBA_REG_EBI_UL(5)
#define RBA_REG_EBI_BR3_WEBS_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_BL (RW) */
#define RBA_REG_EBI_BR3_BL_POS                                             RBA_REG_EBI_UL(6)
#define RBA_REG_EBI_BR3_BL_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_AD_MUX (RW) */
#define RBA_REG_EBI_BR3_AD_MUX_POS                                         RBA_REG_EBI_UL(7)
#define RBA_REG_EBI_BR3_AD_MUX_LEN                                         RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_SBL (RW) */
#define RBA_REG_EBI_BR3_SBL_POS                                            RBA_REG_EBI_UL(8)
#define RBA_REG_EBI_BR3_SBL_LEN                                            RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_EOE (RW) */
#define RBA_REG_EBI_BR3_EOE_POS                                            RBA_REG_EBI_UL(9)
#define RBA_REG_EBI_BR3_EOE_LEN                                            RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_BR3_PS (RW) */
#define RBA_REG_EBI_BR3_PS_POS                                             RBA_REG_EBI_UL(11)
#define RBA_REG_EBI_BR3_PS_LEN                                             RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_LWRN (RW) */
#define RBA_REG_EBI_BR3_LWRN_POS                                           RBA_REG_EBI_UL(12)
#define RBA_REG_EBI_BR3_LWRN_LEN                                           RBA_REG_EBI_UL(1)

/* RBA_REG_EBI_BR3_BA (RW) */
#define RBA_REG_EBI_BR3_BA_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_BR3_BA_LEN                                             RBA_REG_EBI_UL(17)

/* RBA_REG_EBI_OR3_BSCY (RW) */
#define RBA_REG_EBI_OR3_BSCY_POS                                           RBA_REG_EBI_UL(1)
#define RBA_REG_EBI_OR3_BSCY_LEN                                           RBA_REG_EBI_UL(2)

/* RBA_REG_EBI_OR3_SCY (RW) */
#define RBA_REG_EBI_OR3_SCY_POS                                            RBA_REG_EBI_UL(4)
#define RBA_REG_EBI_OR3_SCY_LEN                                            RBA_REG_EBI_UL(4)

/* RBA_REG_EBI_OR3_AM (RW) */
#define RBA_REG_EBI_OR3_AM_POS                                             RBA_REG_EBI_UL(15)
#define RBA_REG_EBI_OR3_AM_LEN                                             RBA_REG_EBI_UL(17)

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
