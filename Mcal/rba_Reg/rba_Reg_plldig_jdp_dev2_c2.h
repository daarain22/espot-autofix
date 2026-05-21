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

 #ifndef RBA_PLLDIG_JDP_DEV2_C2_H
 #define RBA_PLLDIG_JDP_DEV2_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PLLDIG_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PLLDIG on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 PLL0CR;                                          //[0xFFFB0100] : PLLDIG PLL0 Control Register
    volatile uint32 PLL0SR;                                          //[0xFFFB0104] : PLLDIG PLL0 Status Register
    volatile uint32 PLL0DV;                                          //[0xFFFB0108] : PLLDIG PLL0 Divider Register
    volatile uint32 RESERVED0[5];                                    //[0xFFFB010C...0xFFFB011F] : reserved space
    volatile uint32 PLL1CR;                                          //[0xFFFB0120] : PLLDIG PLL1 Control Register
    volatile uint32 PLL1SR;                                          //[0xFFFB0124] : PLLDIG PLL1 Status Register
    volatile uint32 PLL1DV;                                          //[0xFFFB0128] : PLLDIG PLL1 Divider Register
    volatile uint32 PLL1FM;                                          //[0xFFFB012C] : PLLDIG PLL1 Frequency Modulation Register
    volatile uint32 PLL1FD;                                          //[0xFFFB0130] : PLLDIG PLL1 Fractional Divide Register
} rba_Reg_PLLDIG_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PLLDIG_tst PLLDIG        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PLLDIG_PLL0CR_LOLRE (RW) */
#define RBA_REG_PLLDIG_PLL0CR_LOLRE_POS                                    RBA_REG_PLLDIG_UL(2)
#define RBA_REG_PLLDIG_PLL0CR_LOLRE_LEN                                    RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL0CR_LOLIE (RW) */
#define RBA_REG_PLLDIG_PLL0CR_LOLIE_POS                                    RBA_REG_PLLDIG_UL(3)
#define RBA_REG_PLLDIG_PLL0CR_LOLIE_LEN                                    RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL0CR_EXPDIE (RW) */
#define RBA_REG_PLLDIG_PLL0CR_EXPDIE_POS                                   RBA_REG_PLLDIG_UL(7)
#define RBA_REG_PLLDIG_PLL0CR_EXPDIE_LEN                                   RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL0CR_CLKCFG (RO) */
#define RBA_REG_PLLDIG_PLL0CR_CLKCFG_POS                                   RBA_REG_PLLDIG_UL(8)
#define RBA_REG_PLLDIG_PLL0CR_CLKCFG_LEN                                   RBA_REG_PLLDIG_UL(2)

/* RBA_REG_PLLDIG_PLL0SR_LOCK (RO) */
#define RBA_REG_PLLDIG_PLL0SR_LOCK_POS                                     RBA_REG_PLLDIG_UL(2)
#define RBA_REG_PLLDIG_PLL0SR_LOCK_LEN                                     RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL0SR_LOLF (W1C) */
#define RBA_REG_PLLDIG_PLL0SR_LOLF_POS                                     RBA_REG_PLLDIG_UL(3)
#define RBA_REG_PLLDIG_PLL0SR_LOLF_LEN                                     RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL0SR_EXTPDF (W1C) */
#define RBA_REG_PLLDIG_PLL0SR_EXTPDF_POS                                   RBA_REG_PLLDIG_UL(7)
#define RBA_REG_PLLDIG_PLL0SR_EXTPDF_LEN                                   RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL0DV_MFD (RW) */
#define RBA_REG_PLLDIG_PLL0DV_MFD_POS                                      RBA_REG_PLLDIG_UL(0)
#define RBA_REG_PLLDIG_PLL0DV_MFD_LEN                                      RBA_REG_PLLDIG_UL(7)

/* RBA_REG_PLLDIG_PLL0DV_PREDIV (RW) */
#define RBA_REG_PLLDIG_PLL0DV_PREDIV_POS                                   RBA_REG_PLLDIG_UL(12)
#define RBA_REG_PLLDIG_PLL0DV_PREDIV_LEN                                   RBA_REG_PLLDIG_UL(3)

/* RBA_REG_PLLDIG_PLL0DV_RFDPHI (RW) */
#define RBA_REG_PLLDIG_PLL0DV_RFDPHI_POS                                   RBA_REG_PLLDIG_UL(16)
#define RBA_REG_PLLDIG_PLL0DV_RFDPHI_LEN                                   RBA_REG_PLLDIG_UL(6)

/* RBA_REG_PLLDIG_PLL0DV_RFDPHI1 (RW) */
#define RBA_REG_PLLDIG_PLL0DV_RFDPHI1_POS                                  RBA_REG_PLLDIG_UL(27)
#define RBA_REG_PLLDIG_PLL0DV_RFDPHI1_LEN                                  RBA_REG_PLLDIG_UL(4)

/* RBA_REG_PLLDIG_PLL1CR_LOLRE (RW) */
#define RBA_REG_PLLDIG_PLL1CR_LOLRE_POS                                    RBA_REG_PLLDIG_UL(2)
#define RBA_REG_PLLDIG_PLL1CR_LOLRE_LEN                                    RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1CR_LOLIE (RW) */
#define RBA_REG_PLLDIG_PLL1CR_LOLIE_POS                                    RBA_REG_PLLDIG_UL(3)
#define RBA_REG_PLLDIG_PLL1CR_LOLIE_LEN                                    RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1CR_EXPDIE (RW) */
#define RBA_REG_PLLDIG_PLL1CR_EXPDIE_POS                                   RBA_REG_PLLDIG_UL(7)
#define RBA_REG_PLLDIG_PLL1CR_EXPDIE_LEN                                   RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1CR_CLKCFG (RO) */
#define RBA_REG_PLLDIG_PLL1CR_CLKCFG_POS                                   RBA_REG_PLLDIG_UL(8)
#define RBA_REG_PLLDIG_PLL1CR_CLKCFG_LEN                                   RBA_REG_PLLDIG_UL(2)

/* RBA_REG_PLLDIG_PLL1SR_LOCK (RO) */
#define RBA_REG_PLLDIG_PLL1SR_LOCK_POS                                     RBA_REG_PLLDIG_UL(2)
#define RBA_REG_PLLDIG_PLL1SR_LOCK_LEN                                     RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1SR_LOLF (W1C) */
#define RBA_REG_PLLDIG_PLL1SR_LOLF_POS                                     RBA_REG_PLLDIG_UL(3)
#define RBA_REG_PLLDIG_PLL1SR_LOLF_LEN                                     RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1SR_EXTPDF (W1C) */
#define RBA_REG_PLLDIG_PLL1SR_EXTPDF_POS                                   RBA_REG_PLLDIG_UL(7)
#define RBA_REG_PLLDIG_PLL1SR_EXTPDF_LEN                                   RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1DV_MFD (RW) */
#define RBA_REG_PLLDIG_PLL1DV_MFD_POS                                      RBA_REG_PLLDIG_UL(0)
#define RBA_REG_PLLDIG_PLL1DV_MFD_LEN                                      RBA_REG_PLLDIG_UL(7)

/* RBA_REG_PLLDIG_PLL1DV_RFDPHI (RW) */
#define RBA_REG_PLLDIG_PLL1DV_RFDPHI_POS                                   RBA_REG_PLLDIG_UL(16)
#define RBA_REG_PLLDIG_PLL1DV_RFDPHI_LEN                                   RBA_REG_PLLDIG_UL(6)

/* RBA_REG_PLLDIG_PLL1FM_INCSTP (RW) */
#define RBA_REG_PLLDIG_PLL1FM_INCSTP_POS                                   RBA_REG_PLLDIG_UL(0)
#define RBA_REG_PLLDIG_PLL1FM_INCSTP_LEN                                   RBA_REG_PLLDIG_UL(15)

/* RBA_REG_PLLDIG_PLL1FM_MODPRD (RW) */
#define RBA_REG_PLLDIG_PLL1FM_MODPRD_POS                                   RBA_REG_PLLDIG_UL(16)
#define RBA_REG_PLLDIG_PLL1FM_MODPRD_LEN                                   RBA_REG_PLLDIG_UL(13)

/* RBA_REG_PLLDIG_PLL1FM_MODSEL (RW) */
#define RBA_REG_PLLDIG_PLL1FM_MODSEL_POS                                   RBA_REG_PLLDIG_UL(29)
#define RBA_REG_PLLDIG_PLL1FM_MODSEL_LEN                                   RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1FM_MODEN (RW) */
#define RBA_REG_PLLDIG_PLL1FM_MODEN_POS                                    RBA_REG_PLLDIG_UL(30)
#define RBA_REG_PLLDIG_PLL1FM_MODEN_LEN                                    RBA_REG_PLLDIG_UL(1)

/* RBA_REG_PLLDIG_PLL1FD_FRCDIV (RW) */
#define RBA_REG_PLLDIG_PLL1FD_FRCDIV_POS                                   RBA_REG_PLLDIG_UL(0)
#define RBA_REG_PLLDIG_PLL1FD_FRCDIV_LEN                                   RBA_REG_PLLDIG_UL(12)

/* RBA_REG_PLLDIG_PLL1FD_DTHDIS (RW) */
#define RBA_REG_PLLDIG_PLL1FD_DTHDIS_POS                                   RBA_REG_PLLDIG_UL(16)
#define RBA_REG_PLLDIG_PLL1FD_DTHDIS_LEN                                   RBA_REG_PLLDIG_UL(2)

/* RBA_REG_PLLDIG_PLL1FD_FDEN (RW) */
#define RBA_REG_PLLDIG_PLL1FD_FDEN_POS                                     RBA_REG_PLLDIG_UL(30)
#define RBA_REG_PLLDIG_PLL1FD_FDEN_LEN                                     RBA_REG_PLLDIG_UL(1)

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
