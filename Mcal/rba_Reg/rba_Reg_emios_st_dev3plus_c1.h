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

#ifndef RBA_EMIOS_ST_DEV3PLUS_C1_H
#define RBA_EMIOS_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_EMIOS_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module EMIOS_0 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 EMIOSA;                                          //[0xF7C38020] : eMIOS UC A Register
    volatile uint32 EMIOSB;                                          //[0xF7C38024] : eMIOS UC B Register
    volatile uint32 EMIOSCNT;                                        //[0xF7C38028] : eMIOS UC Counter Register
    volatile uint32 EMIOSC;                                          //[0xF7C3802C] : eMIOS UC Control Register
    volatile uint32 EMIOSS;                                          //[0xF7C38030] : eMIOS UC Status Register
    volatile uint32 EMIOSALTA;                                       //[0xF7C38034] : eMIOS UC Alternate A Register
    volatile uint32 RESERVED1[2];                                    //[0xF7C38038...0xF7C3803F] : reserved space
} rba_Reg_EMIOS_Channel_tst

typedef struct
{
    volatile uint32 EMIOSMCR;                                        //[0xF7C38000] : eMIOS Module Configuration Register
    volatile uint32 EMIOSGFLAG;                                      //[0xF7C38004] : eMIOS Global FLAG
    volatile uint32 EMIOSOUDIS;                                      //[0xF7C38008] : eMIOS Output Update Disable
    volatile uint32 EMIOSUCDIS;                                      //[0xF7C3800C] : eMIOS Disable Channel
    volatile uint32 RESERVED0[4];                                    //[0xF7C38010...0xF7C3801F] : reserved space
    rba_Reg_EMIOS_Channel_tst      CH[32];
} rba_Reg_EMIOS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_EMIOS_tst EMIOS_0        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_EMIOS_tst EMIOS_1        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_EMIOS_0_EMIOSMCR_GPRE (RW) */
#define RBA_REG_EMIOS_0_EMIOSMCR_GPRE_POS                                  RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_0_EMIOSMCR_GPRE_LEN                                  RBA_REG_EMIOS_UL(8)

/* RBA_REG_EMIOS_0_EMIOSMCR_GPREN (RW) */
#define RBA_REG_EMIOS_0_EMIOSMCR_GPREN_POS                                 RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_0_EMIOSMCR_GPREN_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSMCR_GTBE (RW) */
#define RBA_REG_EMIOS_0_EMIOSMCR_GTBE_POS                                  RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_0_EMIOSMCR_GTBE_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSMCR_FRZ (RW) */
#define RBA_REG_EMIOS_0_EMIOSMCR_FRZ_POS                                   RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_0_EMIOSMCR_FRZ_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSMCR_MDIS (RW) */
#define RBA_REG_EMIOS_0_EMIOSMCR_MDIS_POS                                  RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_0_EMIOSMCR_MDIS_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F0 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F0_POS                                  RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F0_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F1 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F1_POS                                  RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F1_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F2 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F2_POS                                  RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F2_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F3 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F3_POS                                  RBA_REG_EMIOS_UL(3)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F3_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F4 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F4_POS                                  RBA_REG_EMIOS_UL(4)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F4_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F5 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F5_POS                                  RBA_REG_EMIOS_UL(5)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F5_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F6 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F6_POS                                  RBA_REG_EMIOS_UL(6)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F6_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F7 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F7_POS                                  RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F7_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F8 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F8_POS                                  RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F8_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F9 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F9_POS                                  RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F9_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F10 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F10_POS                                 RBA_REG_EMIOS_UL(10)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F10_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F11 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F11_POS                                 RBA_REG_EMIOS_UL(11)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F11_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F12 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F12_POS                                 RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F12_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F13 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F13_POS                                 RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F13_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F14 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F14_POS                                 RBA_REG_EMIOS_UL(14)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F14_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F15 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F15_POS                                 RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F15_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F16 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F16_POS                                 RBA_REG_EMIOS_UL(16)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F16_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F17 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F17_POS                                 RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F17_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F18 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F18_POS                                 RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F18_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F19 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F19_POS                                 RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F19_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F20 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F20_POS                                 RBA_REG_EMIOS_UL(20)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F20_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F21 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F21_POS                                 RBA_REG_EMIOS_UL(21)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F21_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F22 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F22_POS                                 RBA_REG_EMIOS_UL(22)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F22_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F23 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F23_POS                                 RBA_REG_EMIOS_UL(23)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F23_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F24 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F24_POS                                 RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F24_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F25 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F25_POS                                 RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F25_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F26 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F26_POS                                 RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F26_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F27 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F27_POS                                 RBA_REG_EMIOS_UL(27)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F27_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F28 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F28_POS                                 RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F28_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F29 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F29_POS                                 RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F29_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F30 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F30_POS                                 RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F30_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSGFLAG_F31 (RO) */
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F31_POS                                 RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_0_EMIOSGFLAG_F31_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU0 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU0_POS                                 RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU0_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU1 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU1_POS                                 RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU1_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU2 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU2_POS                                 RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU2_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU3 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU3_POS                                 RBA_REG_EMIOS_UL(3)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU3_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU4 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU4_POS                                 RBA_REG_EMIOS_UL(4)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU4_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU5 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU5_POS                                 RBA_REG_EMIOS_UL(5)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU5_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU6 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU6_POS                                 RBA_REG_EMIOS_UL(6)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU6_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU7 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU7_POS                                 RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU7_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU8 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU8_POS                                 RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU8_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU9 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU9_POS                                 RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU9_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU10 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU10_POS                                RBA_REG_EMIOS_UL(10)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU10_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU11 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU11_POS                                RBA_REG_EMIOS_UL(11)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU11_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU12 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU12_POS                                RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU12_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU13 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU13_POS                                RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU13_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU14 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU14_POS                                RBA_REG_EMIOS_UL(14)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU14_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU15 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU15_POS                                RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU15_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU16 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU16_POS                                RBA_REG_EMIOS_UL(16)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU16_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU17 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU17_POS                                RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU17_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU18 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU18_POS                                RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU18_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU19 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU19_POS                                RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU19_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU20 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU20_POS                                RBA_REG_EMIOS_UL(20)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU20_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU21 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU21_POS                                RBA_REG_EMIOS_UL(21)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU21_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU22 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU22_POS                                RBA_REG_EMIOS_UL(22)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU22_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU23 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU23_POS                                RBA_REG_EMIOS_UL(23)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU23_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU24 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU24_POS                                RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU24_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU25 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU25_POS                                RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU25_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU26 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU26_POS                                RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU26_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU27 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU27_POS                                RBA_REG_EMIOS_UL(27)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU27_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU28 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU28_POS                                RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU28_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU29 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU29_POS                                RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU29_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU30 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU30_POS                                RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU30_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSOUDIS_OU31 (RW) */
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU31_POS                                RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_0_EMIOSOUDIS_OU31_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS0 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS0_POS                              RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS0_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS1 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS1_POS                              RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS1_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS2 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS2_POS                              RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS2_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS3 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS3_POS                              RBA_REG_EMIOS_UL(3)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS3_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS4 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS4_POS                              RBA_REG_EMIOS_UL(4)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS4_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS5 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS5_POS                              RBA_REG_EMIOS_UL(5)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS5_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS6 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS6_POS                              RBA_REG_EMIOS_UL(6)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS6_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS7 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS7_POS                              RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS7_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS8 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS8_POS                              RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS8_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS9 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS9_POS                              RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS9_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS10 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS10_POS                             RBA_REG_EMIOS_UL(10)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS10_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS11 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS11_POS                             RBA_REG_EMIOS_UL(11)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS11_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS12 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS12_POS                             RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS12_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS13 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS13_POS                             RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS13_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS14 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS14_POS                             RBA_REG_EMIOS_UL(14)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS14_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS15 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS15_POS                             RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS15_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS16 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS16_POS                             RBA_REG_EMIOS_UL(16)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS16_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS17 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS17_POS                             RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS17_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS18 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS18_POS                             RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS18_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS19 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS19_POS                             RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS19_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS20 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS20_POS                             RBA_REG_EMIOS_UL(20)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS20_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS21 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS21_POS                             RBA_REG_EMIOS_UL(21)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS21_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS22 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS22_POS                             RBA_REG_EMIOS_UL(22)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS22_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS23 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS23_POS                             RBA_REG_EMIOS_UL(23)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS23_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS24 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS24_POS                             RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS24_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS25 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS25_POS                             RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS25_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS26 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS26_POS                             RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS26_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS27 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS27_POS                             RBA_REG_EMIOS_UL(27)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS27_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS28 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS28_POS                             RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS28_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS29 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS29_POS                             RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS29_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS30 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS30_POS                             RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS30_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS31 (RW) */
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS31_POS                             RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_0_EMIOSUCDIS_CHDIS31_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSAx_A (RW) */
#define RBA_REG_EMIOS_0_EMIOSAx_A_POS                                      RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSAx_A_LEN                                      RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_0_EMIOSBx_B (RW) */
#define RBA_REG_EMIOS_0_EMIOSBx_B_POS                                      RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSBx_B_LEN                                      RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_0_EMIOSCNTx_C (RO) */
#define RBA_REG_EMIOS_0_EMIOSCNTx_C_POS                                    RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSCNTx_C_LEN                                    RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_0_EMIOSCx_MODE (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_MODE_POS                                   RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSCx_MODE_LEN                                   RBA_REG_EMIOS_UL(7)

/* RBA_REG_EMIOS_0_EMIOSCx_EDPOL (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_EDPOL_POS                                  RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_0_EMIOSCx_EDPOL_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_EDSEL (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_EDSEL_POS                                  RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_0_EMIOSCx_EDSEL_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_BSL (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_BSL_POS                                    RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_0_EMIOSCx_BSL_LEN                                    RBA_REG_EMIOS_UL(2)

/* RBA_REG_EMIOS_0_EMIOSCx_FORCMB (WO) */
#define RBA_REG_EMIOS_0_EMIOSCx_FORCMB_POS                                 RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_0_EMIOSCx_FORCMB_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_FORCMA (WO) */
#define RBA_REG_EMIOS_0_EMIOSCx_FORCMA_POS                                 RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_0_EMIOSCx_FORCMA_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_FEN (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_FEN_POS                                    RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_0_EMIOSCx_FEN_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_FCK (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_FCK_POS                                    RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_0_EMIOSCx_FCK_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_IF (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_IF_POS                                     RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_0_EMIOSCx_IF_LEN                                     RBA_REG_EMIOS_UL(4)

/* RBA_REG_EMIOS_0_EMIOSCx_DMA (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_DMA_POS                                    RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_0_EMIOSCx_DMA_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_UCPREN (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_UCPREN_POS                                 RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_0_EMIOSCx_UCPREN_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSCx_UCPRE (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_UCPRE_POS                                  RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_0_EMIOSCx_UCPRE_LEN                                  RBA_REG_EMIOS_UL(2)

/* RBA_REG_EMIOS_0_EMIOSCx_FREN (RW) */
#define RBA_REG_EMIOS_0_EMIOSCx_FREN_POS                                   RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_0_EMIOSCx_FREN_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSSx_FLAG (W1C) */
#define RBA_REG_EMIOS_0_EMIOSSx_FLAG_POS                                   RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSSx_FLAG_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSSx_UCOUT (RO) */
#define RBA_REG_EMIOS_0_EMIOSSx_UCOUT_POS                                  RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_0_EMIOSSx_UCOUT_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSSx_UCIN (RO) */
#define RBA_REG_EMIOS_0_EMIOSSx_UCIN_POS                                   RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_0_EMIOSSx_UCIN_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSSx_OVFL (W1C) */
#define RBA_REG_EMIOS_0_EMIOSSx_OVFL_POS                                   RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_0_EMIOSSx_OVFL_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSSx_OVR (W1C) */
#define RBA_REG_EMIOS_0_EMIOSSx_OVR_POS                                    RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_0_EMIOSSx_OVR_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_0_EMIOSALTAx_ALTA (RW) */
#define RBA_REG_EMIOS_0_EMIOSALTAx_ALTA_POS                                RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_0_EMIOSALTAx_ALTA_LEN                                RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_1_EMIOSMCR_GPRE (RW) */
#define RBA_REG_EMIOS_1_EMIOSMCR_GPRE_POS                                  RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_1_EMIOSMCR_GPRE_LEN                                  RBA_REG_EMIOS_UL(8)

/* RBA_REG_EMIOS_1_EMIOSMCR_GPREN (RW) */
#define RBA_REG_EMIOS_1_EMIOSMCR_GPREN_POS                                 RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_1_EMIOSMCR_GPREN_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSMCR_GTBE (RW) */
#define RBA_REG_EMIOS_1_EMIOSMCR_GTBE_POS                                  RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_1_EMIOSMCR_GTBE_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSMCR_FRZ (RW) */
#define RBA_REG_EMIOS_1_EMIOSMCR_FRZ_POS                                   RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_1_EMIOSMCR_FRZ_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSMCR_MDIS (RW) */
#define RBA_REG_EMIOS_1_EMIOSMCR_MDIS_POS                                  RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_1_EMIOSMCR_MDIS_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F0 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F0_POS                                  RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F0_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F1 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F1_POS                                  RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F1_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F2 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F2_POS                                  RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F2_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F3 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F3_POS                                  RBA_REG_EMIOS_UL(3)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F3_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F4 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F4_POS                                  RBA_REG_EMIOS_UL(4)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F4_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F5 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F5_POS                                  RBA_REG_EMIOS_UL(5)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F5_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F6 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F6_POS                                  RBA_REG_EMIOS_UL(6)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F6_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F7 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F7_POS                                  RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F7_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F8 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F8_POS                                  RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F8_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F9 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F9_POS                                  RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F9_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F10 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F10_POS                                 RBA_REG_EMIOS_UL(10)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F10_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F11 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F11_POS                                 RBA_REG_EMIOS_UL(11)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F11_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F12 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F12_POS                                 RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F12_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F13 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F13_POS                                 RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F13_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F14 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F14_POS                                 RBA_REG_EMIOS_UL(14)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F14_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F15 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F15_POS                                 RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F15_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F16 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F16_POS                                 RBA_REG_EMIOS_UL(16)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F16_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F17 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F17_POS                                 RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F17_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F18 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F18_POS                                 RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F18_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F19 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F19_POS                                 RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F19_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F20 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F20_POS                                 RBA_REG_EMIOS_UL(20)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F20_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F21 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F21_POS                                 RBA_REG_EMIOS_UL(21)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F21_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F22 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F22_POS                                 RBA_REG_EMIOS_UL(22)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F22_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F23 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F23_POS                                 RBA_REG_EMIOS_UL(23)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F23_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F24 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F24_POS                                 RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F24_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F25 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F25_POS                                 RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F25_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F26 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F26_POS                                 RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F26_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F27 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F27_POS                                 RBA_REG_EMIOS_UL(27)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F27_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F28 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F28_POS                                 RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F28_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F29 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F29_POS                                 RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F29_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F30 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F30_POS                                 RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F30_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSGFLAG_F31 (RO) */
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F31_POS                                 RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_1_EMIOSGFLAG_F31_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU0 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU0_POS                                 RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU0_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU1 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU1_POS                                 RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU1_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU2 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU2_POS                                 RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU2_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU3 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU3_POS                                 RBA_REG_EMIOS_UL(3)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU3_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU4 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU4_POS                                 RBA_REG_EMIOS_UL(4)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU4_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU5 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU5_POS                                 RBA_REG_EMIOS_UL(5)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU5_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU6 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU6_POS                                 RBA_REG_EMIOS_UL(6)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU6_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU7 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU7_POS                                 RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU7_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU8 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU8_POS                                 RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU8_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU9 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU9_POS                                 RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU9_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU10 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU10_POS                                RBA_REG_EMIOS_UL(10)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU10_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU11 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU11_POS                                RBA_REG_EMIOS_UL(11)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU11_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU12 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU12_POS                                RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU12_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU13 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU13_POS                                RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU13_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU14 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU14_POS                                RBA_REG_EMIOS_UL(14)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU14_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU15 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU15_POS                                RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU15_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU16 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU16_POS                                RBA_REG_EMIOS_UL(16)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU16_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU17 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU17_POS                                RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU17_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU18 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU18_POS                                RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU18_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU19 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU19_POS                                RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU19_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU20 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU20_POS                                RBA_REG_EMIOS_UL(20)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU20_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU21 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU21_POS                                RBA_REG_EMIOS_UL(21)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU21_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU22 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU22_POS                                RBA_REG_EMIOS_UL(22)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU22_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU23 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU23_POS                                RBA_REG_EMIOS_UL(23)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU23_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU24 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU24_POS                                RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU24_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU25 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU25_POS                                RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU25_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU26 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU26_POS                                RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU26_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU27 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU27_POS                                RBA_REG_EMIOS_UL(27)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU27_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU28 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU28_POS                                RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU28_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU29 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU29_POS                                RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU29_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU30 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU30_POS                                RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU30_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSOUDIS_OU31 (RW) */
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU31_POS                                RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_1_EMIOSOUDIS_OU31_LEN                                RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS0 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS0_POS                              RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS0_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS1 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS1_POS                              RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS1_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS2 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS2_POS                              RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS2_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS3 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS3_POS                              RBA_REG_EMIOS_UL(3)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS3_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS4 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS4_POS                              RBA_REG_EMIOS_UL(4)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS4_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS5 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS5_POS                              RBA_REG_EMIOS_UL(5)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS5_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS6 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS6_POS                              RBA_REG_EMIOS_UL(6)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS6_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS7 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS7_POS                              RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS7_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS8 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS8_POS                              RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS8_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS9 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS9_POS                              RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS9_LEN                              RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS10 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS10_POS                             RBA_REG_EMIOS_UL(10)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS10_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS11 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS11_POS                             RBA_REG_EMIOS_UL(11)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS11_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS12 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS12_POS                             RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS12_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS13 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS13_POS                             RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS13_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS14 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS14_POS                             RBA_REG_EMIOS_UL(14)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS14_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS15 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS15_POS                             RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS15_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS16 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS16_POS                             RBA_REG_EMIOS_UL(16)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS16_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS17 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS17_POS                             RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS17_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS18 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS18_POS                             RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS18_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS19 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS19_POS                             RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS19_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS20 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS20_POS                             RBA_REG_EMIOS_UL(20)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS20_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS21 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS21_POS                             RBA_REG_EMIOS_UL(21)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS21_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS22 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS22_POS                             RBA_REG_EMIOS_UL(22)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS22_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS23 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS23_POS                             RBA_REG_EMIOS_UL(23)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS23_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS24 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS24_POS                             RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS24_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS25 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS25_POS                             RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS25_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS26 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS26_POS                             RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS26_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS27 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS27_POS                             RBA_REG_EMIOS_UL(27)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS27_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS28 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS28_POS                             RBA_REG_EMIOS_UL(28)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS28_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS29 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS29_POS                             RBA_REG_EMIOS_UL(29)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS29_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS30 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS30_POS                             RBA_REG_EMIOS_UL(30)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS30_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS31 (RW) */
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS31_POS                             RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_1_EMIOSUCDIS_CHDIS31_LEN                             RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSAx_A (RW) */
#define RBA_REG_EMIOS_1_EMIOSAx_A_POS                                      RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSAx_A_LEN                                      RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_1_EMIOSBx_B (RW) */
#define RBA_REG_EMIOS_1_EMIOSBx_B_POS                                      RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSBx_B_LEN                                      RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_1_EMIOSCNTx_C (RO) */
#define RBA_REG_EMIOS_1_EMIOSCNTx_C_POS                                    RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSCNTx_C_LEN                                    RBA_REG_EMIOS_UL(16)

/* RBA_REG_EMIOS_1_EMIOSCx_MODE (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_MODE_POS                                   RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSCx_MODE_LEN                                   RBA_REG_EMIOS_UL(7)

/* RBA_REG_EMIOS_1_EMIOSCx_EDPOL (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_EDPOL_POS                                  RBA_REG_EMIOS_UL(7)
#define RBA_REG_EMIOS_1_EMIOSCx_EDPOL_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_EDSEL (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_EDSEL_POS                                  RBA_REG_EMIOS_UL(8)
#define RBA_REG_EMIOS_1_EMIOSCx_EDSEL_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_BSL (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_BSL_POS                                    RBA_REG_EMIOS_UL(9)
#define RBA_REG_EMIOS_1_EMIOSCx_BSL_LEN                                    RBA_REG_EMIOS_UL(2)

/* RBA_REG_EMIOS_1_EMIOSCx_FORCMB (WO) */
#define RBA_REG_EMIOS_1_EMIOSCx_FORCMB_POS                                 RBA_REG_EMIOS_UL(12)
#define RBA_REG_EMIOS_1_EMIOSCx_FORCMB_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_FORCMA (WO) */
#define RBA_REG_EMIOS_1_EMIOSCx_FORCMA_POS                                 RBA_REG_EMIOS_UL(13)
#define RBA_REG_EMIOS_1_EMIOSCx_FORCMA_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_FEN (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_FEN_POS                                    RBA_REG_EMIOS_UL(17)
#define RBA_REG_EMIOS_1_EMIOSCx_FEN_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_FCK (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_FCK_POS                                    RBA_REG_EMIOS_UL(18)
#define RBA_REG_EMIOS_1_EMIOSCx_FCK_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_IF (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_IF_POS                                     RBA_REG_EMIOS_UL(19)
#define RBA_REG_EMIOS_1_EMIOSCx_IF_LEN                                     RBA_REG_EMIOS_UL(4)

/* RBA_REG_EMIOS_1_EMIOSCx_DMA (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_DMA_POS                                    RBA_REG_EMIOS_UL(24)
#define RBA_REG_EMIOS_1_EMIOSCx_DMA_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_UCPREN (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_UCPREN_POS                                 RBA_REG_EMIOS_UL(25)
#define RBA_REG_EMIOS_1_EMIOSCx_UCPREN_LEN                                 RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSCx_UCPRE (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_UCPRE_POS                                  RBA_REG_EMIOS_UL(26)
#define RBA_REG_EMIOS_1_EMIOSCx_UCPRE_LEN                                  RBA_REG_EMIOS_UL(2)

/* RBA_REG_EMIOS_1_EMIOSCx_FREN (RW) */
#define RBA_REG_EMIOS_1_EMIOSCx_FREN_POS                                   RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_1_EMIOSCx_FREN_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSSx_FLAG (W1C) */
#define RBA_REG_EMIOS_1_EMIOSSx_FLAG_POS                                   RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSSx_FLAG_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSSx_UCOUT (RO) */
#define RBA_REG_EMIOS_1_EMIOSSx_UCOUT_POS                                  RBA_REG_EMIOS_UL(1)
#define RBA_REG_EMIOS_1_EMIOSSx_UCOUT_LEN                                  RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSSx_UCIN (RO) */
#define RBA_REG_EMIOS_1_EMIOSSx_UCIN_POS                                   RBA_REG_EMIOS_UL(2)
#define RBA_REG_EMIOS_1_EMIOSSx_UCIN_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSSx_OVFL (W1C) */
#define RBA_REG_EMIOS_1_EMIOSSx_OVFL_POS                                   RBA_REG_EMIOS_UL(15)
#define RBA_REG_EMIOS_1_EMIOSSx_OVFL_LEN                                   RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSSx_OVR (W1C) */
#define RBA_REG_EMIOS_1_EMIOSSx_OVR_POS                                    RBA_REG_EMIOS_UL(31)
#define RBA_REG_EMIOS_1_EMIOSSx_OVR_LEN                                    RBA_REG_EMIOS_UL(1)

/* RBA_REG_EMIOS_1_EMIOSALTAx_ALTA (RW) */
#define RBA_REG_EMIOS_1_EMIOSALTAx_ALTA_POS                                RBA_REG_EMIOS_UL(0)
#define RBA_REG_EMIOS_1_EMIOSALTAx_ALTA_LEN                                RBA_REG_EMIOS_UL(16)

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
