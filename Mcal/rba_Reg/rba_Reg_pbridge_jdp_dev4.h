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

#ifndef RBA_PBRIDGE_JDP_DEV4_H
#define RBA_PBRIDGE_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PBRIDGE_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PBRIDGE on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MPRA;                                            //[0xFC000000] : Master Privilege Register A
    volatile uint32 MPRB;                                            //[0xFC000004] : Master Privilege Register B
    volatile uint32 RESERVED0[62];                                   //[0xFC000008...0xFC0000FF] : reserved space
    volatile uint32 PACRA;                                           //[0xFC000100] : Peripheral Access Control Register
    volatile uint32 PACRB;                                           //[0xFC000104] : Peripheral Access Control Register
    volatile uint32 PACRC;                                           //[0xFC000108] : Peripheral Access Control Register
    volatile uint32 PACRD;                                           //[0xFC00010C] : Peripheral Access Control Register
    volatile uint32 PACRE;                                           //[0xFC000110] : Peripheral Access Control Register
    volatile uint32 PACRF;                                           //[0xFC000114] : Peripheral Access Control Register
    volatile uint32 PACRG;                                           //[0xFC000118] : Peripheral Access Control Register
    volatile uint32 PACRH;                                           //[0xFC00011C] : Peripheral Access Control Register
    volatile uint32 RESERVED1[8];                                    //[0xFC000120...0xFC00013F] : reserved space
    volatile uint32 OPACRA;                                          //[0xFC000140] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRB;                                          //[0xFC000144] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRC;                                          //[0xFC000148] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRD;                                          //[0xFC00014C] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRE;                                          //[0xFC000150] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRF;                                          //[0xFC000154] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRG;                                          //[0xFC000158] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRH;                                          //[0xFC00015C] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRI;                                          //[0xFC000160] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRJ;                                          //[0xFC000164] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRK;                                          //[0xFC000168] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRL;                                          //[0xFC00016C] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRM;                                          //[0xFC000170] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRN;                                          //[0xFC000174] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRO;                                          //[0xFC000178] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRP;                                          //[0xFC00017C] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRQ;                                          //[0xFC000180] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRR;                                          //[0xFC000184] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRS;                                          //[0xFC000188] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRT;                                          //[0xFC00018C] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRU;                                          //[0xFC000190] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRV;                                          //[0xFC000194] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRW;                                          //[0xFC000198] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRX;                                          //[0xFC00019C] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRY;                                          //[0xFC0001A0] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRZ;                                          //[0xFC0001A4] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRAA;                                         //[0xFC0001A8] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRAB;                                         //[0xFC0001AC] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRAC;                                         //[0xFC0001B0] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRAD;                                         //[0xFC0001B4] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRAE;                                         //[0xFC0001B8] : Off-Platform Peripheral Access Control Register
    volatile uint32 OPACRAF;                                         //[0xFC0001BC] : Off-Platform Peripheral Access Control Register
} rba_Reg_PBRIDGE_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_PBRIDGE_tst PBRIDGE_A    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PBRIDGE_tst PBRIDGE_B    RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PBRIDGE_MPRA_MPL7 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_MPRA_MPL7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW7 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_MPRA_MTW7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR7 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_MPRA_MTR7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL6 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_MPRA_MPL6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW6 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_MPRA_MTW6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR6 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_MPRA_MTR6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL5 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_MPRA_MPL5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW5 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_MPRA_MTW5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR5 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_MPRA_MTR5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL4 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_MPRA_MPL4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW4 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_MPRA_MTW4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR4 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_MPRA_MTR4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL3 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_MPRA_MPL3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW3 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_MPRA_MTW3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR3 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_MPRA_MTR3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL2 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_MPRA_MPL2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW2 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_MPRA_MTW2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR2 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_MPRA_MTR2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL1 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_MPRA_MPL1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW1 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_MPRA_MTW1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR1 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_MPRA_MTR1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MPL0 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPL0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_MPRA_MPL0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTW0 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTW0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_MPRA_MTW0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRA_MTR0 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MTR0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_MPRA_MTR0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL15 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL15_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_MPRB_MPL15_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW15 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW15_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_MPRB_MTW15_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR15 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR15_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_MPRB_MTR15_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MP14 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MP14_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_MPRB_MP14_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW14 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW14_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_MPRB_MTW14_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR14 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR14_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_MPRB_MTR14_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL13 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL13_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_MPRB_MPL13_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW13 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW13_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_MPRB_MTW13_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR13 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR13_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_MPRB_MTR13_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL12 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL12_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_MPRB_MPL12_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW12 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW12_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_MPRB_MTW12_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR12 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR12_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_MPRB_MTR12_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL11 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL11_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_MPRB_MPL11_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW11 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW11_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_MPRB_MTW11_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR11 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR11_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_MPRB_MTR11_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL10 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL10_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_MPRB_MPL10_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW10 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW10_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_MPRB_MTW10_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR10 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR10_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_MPRB_MTR10_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL9 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL9_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_MPRB_MPL9_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW9 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW9_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_MPRB_MTW9_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR9 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR9_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_MPRB_MTR9_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MPL8 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPL8_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_MPRB_MPL8_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTW8 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTW8_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_MPRB_MTW8_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_MPRB_MTR8 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MTR8_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_MPRB_MTR8_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRA_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRA_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRA_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRA_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRA_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRA_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRA_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRA_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRA_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRA_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRA_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRA_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRA_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRA_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRA_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRA_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRA_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRA_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRA_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRA_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRA_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRA_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRA_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRA_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRA_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRA_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRA_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRA_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRB_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRB_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRB_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRB_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRB_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRB_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRB_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRB_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRB_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRB_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRB_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRB_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRB_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRB_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRB_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRB_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRB_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRB_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRB_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRB_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRB_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRB_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRB_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRB_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRB_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRB_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRB_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRB_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRC_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRC_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRC_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRC_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRC_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRC_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRC_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRC_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRC_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRC_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRC_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRC_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRC_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRC_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRC_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRC_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRC_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRC_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRC_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRC_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRC_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRC_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRC_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRC_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRC_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRC_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRC_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRC_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRD_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRD_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRD_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRD_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRD_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRD_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRD_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRD_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRD_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRD_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRD_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRD_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRD_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRD_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRD_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRD_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRD_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRD_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRD_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRD_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRD_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRD_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRD_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRD_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRD_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRD_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRD_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRD_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRE_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRE_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRE_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRE_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRE_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRE_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRE_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRE_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRE_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRE_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRE_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRE_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRE_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRE_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRE_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRE_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRE_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRE_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRE_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRE_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRE_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRE_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRE_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRE_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRE_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRE_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRE_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRE_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRF_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRF_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRF_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRF_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRF_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRF_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRF_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRF_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRF_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRF_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRF_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRF_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRF_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRF_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRF_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRF_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRF_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRF_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRF_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRF_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRF_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRF_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRF_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRF_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRF_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRF_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRF_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRF_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRG_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRG_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRG_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRG_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRG_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRG_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRG_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRG_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRG_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRG_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRG_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRG_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRG_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRG_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRG_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRG_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRG_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRG_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRG_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRG_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRG_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRG_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRG_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRG_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRG_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRG_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRG_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRG_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP7 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP7_POS                                      RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRH_TP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP7 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP7_POS                                      RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_PACRH_WP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP7 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP7_POS                                      RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_PACRH_SP7_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP6 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP6_POS                                      RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRH_TP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP6 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP6_POS                                      RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_PACRH_WP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP6 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP6_POS                                      RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_PACRH_SP6_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP5 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP5_POS                                      RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRH_TP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP5 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP5_POS                                      RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_PACRH_WP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP5 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP5_POS                                      RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_PACRH_SP5_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP4 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP4_POS                                      RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRH_TP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP4 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP4_POS                                      RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_PACRH_WP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP4 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP4_POS                                      RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_PACRH_SP4_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP3 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP3_POS                                      RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRH_TP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP3 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP3_POS                                      RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_PACRH_WP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP3 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP3_POS                                      RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_PACRH_SP3_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP2 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP2_POS                                      RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRH_TP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP2 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP2_POS                                      RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_PACRH_WP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP2 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP2_POS                                      RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_PACRH_SP2_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP1 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP1_POS                                      RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRH_TP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP1 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP1_POS                                      RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_PACRH_WP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP1 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP1_POS                                      RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_PACRH_SP1_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_TP0 (RW) */
#define RBA_REG_PBRIDGE_PACRH_TP0_POS                                      RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRH_TP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_WP0 (RW) */
#define RBA_REG_PBRIDGE_PACRH_WP0_POS                                      RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_PACRH_WP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_PACRH_SP0 (RW) */
#define RBA_REG_PBRIDGE_PACRH_SP0_POS                                      RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_PACRH_SP0_LEN                                      RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRA_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRA_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRA_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRA_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRA_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRA_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRA_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRA_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRA_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRA_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRA_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRA_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRA_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRA_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRA_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRA_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRA_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRA_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRA_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRA_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRA_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRA_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRA_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRA_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRA_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRA_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRB_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRB_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRB_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRB_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRB_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRB_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRB_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRB_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRB_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRB_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRB_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRB_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRB_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRB_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRB_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRB_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRB_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRB_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRB_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRB_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRB_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRB_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRB_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRB_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRB_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRB_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRC_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRC_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRC_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRC_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRC_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRC_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRC_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRC_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRC_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRC_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRC_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRC_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRC_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRC_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRC_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRC_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRC_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRC_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRC_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRC_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRC_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRC_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRC_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRC_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRC_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRC_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRD_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRD_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRD_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRD_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRD_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRD_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRD_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRD_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRD_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRD_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRD_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRD_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRD_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRD_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRD_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRD_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRD_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRD_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRD_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRD_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRD_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRD_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRD_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRD_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRD_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRD_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRE_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRE_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRE_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRE_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRE_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRE_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRE_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRE_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRE_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRE_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRE_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRE_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRE_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRE_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRE_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRE_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRE_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRE_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRE_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRE_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRE_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRE_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRE_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRE_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRE_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRE_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRF_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRF_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRF_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRF_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRF_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRF_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRF_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRF_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRF_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRF_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRF_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRF_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRF_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRF_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRF_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRF_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRF_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRF_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRF_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRF_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRF_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRF_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRF_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRF_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRF_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRF_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRG_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRG_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRG_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRG_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRG_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRG_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRG_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRG_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRG_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRG_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRG_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRG_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRG_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRG_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRG_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRG_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRG_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRG_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRG_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRG_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRG_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRG_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRG_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRG_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRG_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRG_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRH_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRH_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRH_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRH_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRH_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRH_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRH_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRH_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRH_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRH_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRH_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRH_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRH_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRH_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRH_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRH_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRH_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRH_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRH_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRH_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRH_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRH_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRH_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRH_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRH_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRH_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRI_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRI_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRI_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRI_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRI_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRI_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRI_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRI_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRI_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRI_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRI_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRI_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRI_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRI_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRI_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRI_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRI_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRI_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRI_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRI_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRI_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRI_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRI_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRI_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRI_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRI_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRJ_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRJ_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRJ_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRJ_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRJ_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRJ_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRJ_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRJ_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRJ_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRJ_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRJ_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRJ_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRJ_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRJ_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRJ_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRJ_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRJ_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRJ_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRJ_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRJ_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRJ_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRJ_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRJ_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRJ_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRJ_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRK_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRK_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRK_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRK_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRK_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRK_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRK_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRK_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRK_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRK_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRK_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRK_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRK_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRK_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRK_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRK_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRK_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRK_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRK_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRK_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRK_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRK_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRK_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRK_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRK_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRK_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRL_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRL_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRL_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRL_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRL_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRL_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRL_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRL_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRL_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRL_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRL_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRL_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRL_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRL_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRL_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRL_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRL_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRL_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRL_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRL_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRL_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRL_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRL_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRL_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRL_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRL_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRM_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRM_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRM_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRM_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRM_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRM_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRM_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRM_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRM_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRM_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRM_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRM_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRM_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRM_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRM_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRM_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRM_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRM_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRM_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRM_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRM_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRM_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRM_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRM_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRM_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRM_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRN_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRN_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRN_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRN_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRN_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRN_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRN_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRN_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRN_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRN_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRN_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRN_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRN_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRN_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRN_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRN_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRN_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRN_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRN_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRN_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRN_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRN_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRN_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRN_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRN_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRN_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRO_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRO_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRO_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRO_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRO_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRO_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRO_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRO_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRO_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRO_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRO_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRO_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRO_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRO_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRO_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRO_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRO_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRO_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRO_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRO_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRO_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRO_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRO_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRO_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRO_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRO_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRP_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRP_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRP_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRP_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRP_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRP_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRP_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRP_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRP_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRP_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRP_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRP_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRP_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRP_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRP_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRP_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRP_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRP_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRP_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRP_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRP_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRP_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRP_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRP_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRP_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRP_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRQ_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRQ_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRQ_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRQ_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRQ_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRQ_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRQ_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRQ_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRQ_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRQ_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRQ_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRQ_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRQ_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRQ_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRQ_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRQ_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRQ_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRQ_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRQ_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRQ_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRQ_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRQ_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRQ_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRQ_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRQ_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRR_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRR_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRR_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRR_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRR_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRR_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRR_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRR_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRR_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRR_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRR_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRR_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRR_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRR_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRR_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRR_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRR_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRR_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRR_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRR_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRR_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRR_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRR_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRR_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRR_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRR_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRS_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRS_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRS_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRS_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRS_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRS_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRS_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRS_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRS_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRS_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRS_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRS_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRS_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRS_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRS_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRS_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRS_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRS_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRS_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRS_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRS_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRS_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRS_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRS_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRS_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRS_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRT_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRT_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRT_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRT_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRT_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRT_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRT_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRT_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRT_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRT_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRT_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRT_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRT_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRT_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRT_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRT_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRT_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRT_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRT_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRT_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRT_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRT_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRT_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRT_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRT_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRT_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRU_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRU_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRU_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRU_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRU_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRU_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRU_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRU_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRU_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRU_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRU_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRU_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRU_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRU_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRU_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRU_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRU_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRU_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRU_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRU_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRU_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRU_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRU_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRU_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRU_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRU_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRV_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRV_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRV_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRV_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRV_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRV_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRV_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRV_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRV_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRV_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRV_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRV_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRV_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRV_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRV_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRV_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRV_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRV_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRV_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRV_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRV_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRV_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRV_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRV_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRV_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRV_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRW_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRW_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRW_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRW_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRW_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRW_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRW_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRW_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRW_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRW_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRW_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRW_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRW_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRW_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRW_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRW_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRW_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRW_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRW_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRW_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRW_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRW_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRW_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRW_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRW_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRW_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRX_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRX_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRX_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRX_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRX_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRX_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRX_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRX_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRX_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRX_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRX_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRX_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRX_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRX_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRX_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRX_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRX_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRX_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRX_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRX_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRX_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRX_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRX_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRX_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRX_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRX_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRY_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRY_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRY_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRY_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRY_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRY_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRY_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRY_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRY_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRY_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRY_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRY_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRY_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRY_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRY_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRY_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRY_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRY_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRY_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRY_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRY_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRY_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRY_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRY_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRY_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRY_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP7_POS                                     RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRZ_TP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP7_POS                                     RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRZ_WP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP7_POS                                     RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRZ_SP7_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP6_POS                                     RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRZ_TP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP6_POS                                     RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRZ_WP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP6_POS                                     RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRZ_SP6_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP5_POS                                     RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRZ_TP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP5_POS                                     RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRZ_WP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP5_POS                                     RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRZ_SP5_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP4_POS                                     RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRZ_TP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP4_POS                                     RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRZ_WP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP4_POS                                     RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRZ_SP4_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP3_POS                                     RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRZ_TP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP3_POS                                     RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRZ_WP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP3_POS                                     RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRZ_SP3_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP2_POS                                     RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRZ_TP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP2_POS                                     RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRZ_WP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP2_POS                                     RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRZ_SP2_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP1_POS                                     RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRZ_TP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP1_POS                                     RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRZ_WP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP1_POS                                     RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRZ_SP1_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_TP0_POS                                     RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRZ_TP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_WP0_POS                                     RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRZ_WP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRZ_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_SP0_POS                                     RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRZ_SP0_LEN                                     RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAA_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRAA_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRAA_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAA_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRAA_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRAA_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAA_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRAA_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRAA_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAA_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRAA_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRAA_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAA_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRAA_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRAA_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAA_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRAA_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRAA_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAA_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRAA_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRAA_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAA_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRAA_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAA_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRAA_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAB_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRAB_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRAB_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAB_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRAB_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRAB_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAB_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRAB_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRAB_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAB_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRAB_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRAB_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAB_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRAB_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRAB_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAB_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRAB_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRAB_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAB_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRAB_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRAB_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAB_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRAB_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAB_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRAB_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAC_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRAC_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRAC_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAC_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRAC_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRAC_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAC_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRAC_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRAC_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAC_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRAC_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRAC_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAC_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRAC_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRAC_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAC_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRAC_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRAC_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAC_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRAC_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRAC_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAC_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRAC_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAC_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRAC_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAD_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRAD_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRAD_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAD_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRAD_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRAD_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAD_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRAD_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRAD_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAD_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRAD_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRAD_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAD_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRAD_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRAD_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAD_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRAD_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRAD_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAD_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRAD_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRAD_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAD_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRAD_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAD_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRAD_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAE_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRAE_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRAE_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAE_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRAE_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRAE_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAE_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRAE_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRAE_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAE_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRAE_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRAE_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAE_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRAE_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRAE_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAE_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRAE_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRAE_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAE_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRAE_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRAE_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAE_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRAE_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAE_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRAE_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAF_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_OPACRAF_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP7 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_OPACRAF_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAF_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_OPACRAF_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP6 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_OPACRAF_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAF_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_OPACRAF_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP5 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_OPACRAF_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAF_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_OPACRAF_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP4 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_OPACRAF_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAF_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_OPACRAF_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP3 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_OPACRAF_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAF_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_OPACRAF_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP2 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_OPACRAF_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAF_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_OPACRAF_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP1 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_OPACRAF_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_TP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAF_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_WP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_OPACRAF_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_OPACRAF_SP0 (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_OPACRAF_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL7 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_MPRA_MPL7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW7 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_MPRA_MTW7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR7 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_MPRA_MTR7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL6 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_MPRA_MPL6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW6 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_MPRA_MTW6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR6 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_MPRA_MTR6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL5 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_MPRA_MPL5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW5 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_MPRA_MTW5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR5 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_MPRA_MTR5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL4 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_MPRA_MPL4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW4 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_MPRA_MTW4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR4 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_MPRA_MTR4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL3 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_MPRA_MPL3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW3 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_MPRA_MTW3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR3 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_MPRA_MTR3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL2 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_MPRA_MPL2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW2 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_MPRA_MTW2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR2 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_MPRA_MTR2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL1 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_MPRA_MPL1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW1 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_MPRA_MTW1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR1 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_MPRA_MTR1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MPL0 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPL0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_MPRA_MPL0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTW0 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTW0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_MPRA_MTW0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRA_MTR0 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MTR0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_MPRA_MTR0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL15 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL15_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_MPRB_MPL15_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW15 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW15_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_MPRB_MTW15_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR15 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR15_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_MPRB_MTR15_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MP14 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MP14_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_MPRB_MP14_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW14 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW14_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_MPRB_MTW14_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR14 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR14_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_MPRB_MTR14_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL13 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL13_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_MPRB_MPL13_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW13 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW13_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_MPRB_MTW13_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR13 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR13_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_MPRB_MTR13_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL12 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL12_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_MPRB_MPL12_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW12 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW12_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_MPRB_MTW12_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR12 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR12_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_MPRB_MTR12_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL11 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL11_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_MPRB_MPL11_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW11 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW11_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_MPRB_MTW11_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR11 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR11_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_MPRB_MTR11_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL10 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL10_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_MPRB_MPL10_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW10 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW10_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_MPRB_MTW10_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR10 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR10_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_MPRB_MTR10_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL9 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL9_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_MPRB_MPL9_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW9 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW9_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_MPRB_MTW9_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR9 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR9_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_MPRB_MTR9_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MPL8 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPL8_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_MPRB_MPL8_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTW8 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTW8_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_MPRB_MTW8_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_MPRB_MTR8 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MTR8_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_MPRB_MTR8_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRA_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRA_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRA_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRA_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRA_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRA_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRA_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRA_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRA_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRA_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRA_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRA_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRA_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRA_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRA_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRA_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRA_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRA_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRA_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRA_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRA_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRA_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRA_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRA_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRA_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRB_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRB_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRB_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRB_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRB_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRB_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRB_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRB_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRB_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRB_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRB_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRB_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRB_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRB_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRB_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRB_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRB_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRB_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRB_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRB_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRB_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRB_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRB_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRB_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRB_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRC_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRC_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRC_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRC_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRC_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRC_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRC_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRC_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRC_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRC_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRC_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRC_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRC_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRC_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRC_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRC_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRC_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRC_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRC_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRC_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRC_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRC_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRC_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRC_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRC_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRD_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRD_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRD_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRD_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRD_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRD_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRD_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRD_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRD_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRD_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRD_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRD_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRD_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRD_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRD_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRD_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRD_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRD_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRD_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRD_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRD_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRD_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRD_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRD_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRD_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRE_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRE_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRE_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRE_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRE_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRE_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRE_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRE_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRE_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRE_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRE_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRE_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRE_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRE_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRE_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRE_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRE_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRE_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRE_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRE_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRE_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRE_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRE_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRE_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRE_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRF_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRF_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRF_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRF_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRF_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRF_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRF_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRF_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRF_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRF_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRF_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRF_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRF_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRF_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRF_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRF_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRF_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRF_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRF_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRF_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRF_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRF_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRF_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRF_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRF_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRG_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRG_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRG_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRG_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRG_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRG_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRG_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRG_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRG_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRG_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRG_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRG_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRG_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRG_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRG_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRG_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRG_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRG_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRG_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRG_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRG_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRG_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRG_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRG_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRG_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRH_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_PACRH_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_PACRH_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRH_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_PACRH_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_PACRH_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRH_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_PACRH_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_PACRH_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRH_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_PACRH_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_PACRH_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRH_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_PACRH_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_PACRH_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRH_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_PACRH_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_PACRH_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRH_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_PACRH_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_PACRH_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRH_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_PACRH_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_PACRH_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_PACRH_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRA_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRA_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRA_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRA_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRA_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRA_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRA_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRA_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRA_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRA_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRA_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRA_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRA_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRA_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRA_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRA_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRA_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRA_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRA_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRA_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRA_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRA_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRA_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRA_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRA_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRB_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRB_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRB_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRB_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRB_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRB_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRB_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRB_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRB_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRB_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRB_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRB_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRB_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRB_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRB_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRB_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRB_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRB_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRB_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRB_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRB_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRB_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRB_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRB_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRB_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRC_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRC_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRC_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRC_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRC_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRC_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRC_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRC_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRC_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRC_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRC_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRC_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRC_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRC_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRC_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRC_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRC_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRC_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRC_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRC_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRC_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRC_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRC_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRC_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRC_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRD_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRD_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRD_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRD_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRD_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRD_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRD_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRD_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRD_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRD_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRD_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRD_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRD_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRD_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRD_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRD_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRD_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRD_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRD_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRD_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRD_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRD_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRD_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRD_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRD_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRE_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRE_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRE_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRE_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRE_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRE_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRE_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRE_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRE_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRE_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRE_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRE_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRE_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRE_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRE_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRE_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRE_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRE_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRE_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRE_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRE_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRE_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRE_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRE_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRE_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRF_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRF_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRF_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRF_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRF_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRF_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRF_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRF_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRF_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRF_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRF_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRF_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRF_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRF_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRF_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRF_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRF_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRF_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRF_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRF_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRF_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRF_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRF_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRF_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRF_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRG_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRG_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRG_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRG_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRG_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRG_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRG_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRG_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRG_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRG_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRG_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRG_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRG_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRG_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRG_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRG_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRG_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRG_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRG_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRG_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRG_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRG_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRG_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRG_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRG_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRH_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRH_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRH_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRH_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRH_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRH_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRH_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRH_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRH_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRH_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRH_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRH_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRH_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRH_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRH_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRH_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRH_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRH_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRH_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRH_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRH_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRH_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRH_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRH_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRH_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRI_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRI_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRI_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRI_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRI_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRI_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRI_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRI_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRI_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRI_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRI_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRI_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRI_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRI_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRI_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRI_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRI_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRI_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRI_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRI_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRI_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRI_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRI_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRI_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRI_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRJ_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRJ_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRJ_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRJ_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRK_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRK_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRK_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRK_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRK_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRK_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRK_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRK_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRK_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRK_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRK_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRK_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRK_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRK_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRK_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRK_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRK_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRK_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRK_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRK_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRK_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRK_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRK_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRK_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRK_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRL_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRL_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRL_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRL_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRL_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRL_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRL_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRL_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRL_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRL_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRL_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRL_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRL_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRL_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRL_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRL_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRL_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRL_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRL_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRL_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRL_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRL_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRL_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRL_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRL_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRM_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRM_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRM_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRM_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRM_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRM_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRM_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRM_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRM_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRM_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRM_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRM_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRM_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRM_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRM_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRM_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRM_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRM_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRM_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRM_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRM_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRM_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRM_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRM_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRM_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRN_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRN_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRN_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRN_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRN_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRN_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRN_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRN_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRN_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRN_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRN_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRN_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRN_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRN_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRN_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRN_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRN_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRN_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRN_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRN_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRN_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRN_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRN_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRN_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRN_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRO_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRO_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRO_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRO_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRO_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRO_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRO_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRO_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRO_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRO_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRO_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRO_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRO_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRO_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRO_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRO_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRO_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRO_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRO_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRO_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRO_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRO_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRO_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRO_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRO_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRP_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRP_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRP_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRP_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRP_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRP_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRP_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRP_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRP_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRP_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRP_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRP_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRP_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRP_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRP_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRP_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRP_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRP_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRP_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRP_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRP_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRP_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRP_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRP_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRP_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRQ_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRQ_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRQ_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRQ_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRR_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRR_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRR_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRR_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRR_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRR_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRR_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRR_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRR_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRR_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRR_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRR_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRR_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRR_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRR_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRR_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRR_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRR_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRR_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRR_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRR_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRR_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRR_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRR_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRR_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRS_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRS_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRS_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRS_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRS_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRS_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRS_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRS_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRS_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRS_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRS_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRS_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRS_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRS_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRS_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRS_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRS_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRS_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRS_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRS_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRS_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRS_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRS_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRS_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRS_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRT_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRT_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRT_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRT_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRT_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRT_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRT_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRT_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRT_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRT_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRT_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRT_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRT_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRT_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRT_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRT_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRT_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRT_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRT_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRT_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRT_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRT_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRT_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRT_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRT_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRU_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRU_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRU_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRU_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRU_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRU_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRU_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRU_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRU_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRU_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRU_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRU_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRU_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRU_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRU_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRU_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRU_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRU_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRU_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRU_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRU_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRU_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRU_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRU_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRU_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRV_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRV_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRV_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRV_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRV_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRV_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRV_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRV_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRV_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRV_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRV_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRV_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRV_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRV_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRV_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRV_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRV_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRV_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRV_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRV_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRV_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRV_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRV_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRV_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRV_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRW_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRW_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRW_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRW_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRW_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRW_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRW_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRW_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRW_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRW_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRW_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRW_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRW_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRW_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRW_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRW_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRW_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRW_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRW_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRW_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRW_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRW_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRW_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRW_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRW_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRX_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRX_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRX_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRX_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRX_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRX_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRX_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRX_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRX_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRX_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRX_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRX_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRX_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRX_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRX_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRX_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRX_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRX_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRX_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRX_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRX_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRX_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRX_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRX_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRX_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRY_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRY_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRY_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRY_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRY_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRY_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRY_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRY_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRY_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRY_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRY_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRY_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRY_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRY_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRY_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRY_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRY_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRY_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRY_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRY_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRY_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRY_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRY_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRY_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRY_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRZ_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRZ_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRZ_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRZ_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAA_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRAA_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAA_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRAA_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAB_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRAB_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAB_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRAB_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAC_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRAC_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAC_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRAC_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAD_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRAD_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAD_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRAD_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAE_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRAE_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAE_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRAE_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP7 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP6 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP5 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP4 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP3 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP2 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP1 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_TP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAF_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_WP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_A_OPACRAF_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_A_OPACRAF_SP0 (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_A_OPACRAF_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL7 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_MPRA_MPL7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW7 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_MPRA_MTW7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR7 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_MPRA_MTR7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL6 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_MPRA_MPL6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW6 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_MPRA_MTW6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR6 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_MPRA_MTR6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL5 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_MPRA_MPL5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW5 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_MPRA_MTW5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR5 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_MPRA_MTR5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL4 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_MPRA_MPL4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW4 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_MPRA_MTW4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR4 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_MPRA_MTR4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL3 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_MPRA_MPL3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW3 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_MPRA_MTW3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR3 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_MPRA_MTR3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL2 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_MPRA_MPL2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW2 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_MPRA_MTW2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR2 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_MPRA_MTR2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL1 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_MPRA_MPL1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW1 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_MPRA_MTW1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR1 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_MPRA_MTR1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MPL0 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPL0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_MPRA_MPL0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTW0 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTW0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_MPRA_MTW0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRA_MTR0 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MTR0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_MPRA_MTR0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL15 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL15_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_MPRB_MPL15_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW15 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW15_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_MPRB_MTW15_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR15 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR15_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_MPRB_MTR15_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MP14 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MP14_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_MPRB_MP14_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW14 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW14_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_MPRB_MTW14_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR14 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR14_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_MPRB_MTR14_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL13 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL13_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_MPRB_MPL13_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW13 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW13_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_MPRB_MTW13_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR13 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR13_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_MPRB_MTR13_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL12 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL12_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_MPRB_MPL12_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW12 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW12_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_MPRB_MTW12_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR12 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR12_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_MPRB_MTR12_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL11 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL11_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_MPRB_MPL11_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW11 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW11_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_MPRB_MTW11_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR11 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR11_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_MPRB_MTR11_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL10 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL10_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_MPRB_MPL10_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW10 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW10_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_MPRB_MTW10_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR10 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR10_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_MPRB_MTR10_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL9 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL9_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_MPRB_MPL9_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW9 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW9_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_MPRB_MTW9_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR9 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR9_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_MPRB_MTR9_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MPL8 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPL8_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_MPRB_MPL8_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTW8 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTW8_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_MPRB_MTW8_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_MPRB_MTR8 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MTR8_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_MPRB_MTR8_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRA_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRA_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRA_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRA_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRA_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRA_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRA_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRA_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRA_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRA_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRA_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRA_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRA_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRA_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRA_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRA_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRA_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRA_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRA_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRA_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRA_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRA_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRA_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRA_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRA_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRB_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRB_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRB_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRB_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRB_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRB_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRB_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRB_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRB_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRB_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRB_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRB_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRB_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRB_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRB_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRB_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRB_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRB_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRB_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRB_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRB_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRB_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRB_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRB_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRB_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRC_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRC_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRC_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRC_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRC_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRC_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRC_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRC_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRC_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRC_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRC_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRC_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRC_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRC_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRC_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRC_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRC_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRC_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRC_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRC_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRC_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRC_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRC_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRC_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRC_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRD_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRD_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRD_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRD_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRD_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRD_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRD_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRD_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRD_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRD_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRD_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRD_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRD_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRD_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRD_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRD_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRD_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRD_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRD_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRD_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRD_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRD_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRD_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRD_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRD_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRE_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRE_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRE_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRE_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRE_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRE_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRE_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRE_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRE_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRE_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRE_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRE_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRE_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRE_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRE_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRE_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRE_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRE_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRE_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRE_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRE_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRE_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRE_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRE_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRE_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRF_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRF_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRF_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRF_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRF_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRF_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRF_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRF_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRF_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRF_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRF_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRF_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRF_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRF_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRF_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRF_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRF_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRF_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRF_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRF_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRF_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRF_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRF_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRF_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRF_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRG_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRG_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRG_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRG_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRG_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRG_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRG_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRG_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRG_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRG_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRG_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRG_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRG_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRG_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRG_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRG_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRG_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRG_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRG_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRG_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRG_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRG_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRG_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRG_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRG_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRH_TP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP7_POS                                    RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_PACRH_WP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP7_POS                                    RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_PACRH_SP7_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRH_TP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP6_POS                                    RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_PACRH_WP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP6_POS                                    RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_PACRH_SP6_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRH_TP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP5_POS                                    RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_PACRH_WP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP5_POS                                    RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_PACRH_SP5_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRH_TP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP4_POS                                    RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_PACRH_WP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP4_POS                                    RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_PACRH_SP4_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRH_TP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP3_POS                                    RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_PACRH_WP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP3_POS                                    RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_PACRH_SP3_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRH_TP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP2_POS                                    RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_PACRH_WP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP2_POS                                    RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_PACRH_SP2_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRH_TP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP1_POS                                    RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_PACRH_WP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP1_POS                                    RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_PACRH_SP1_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_TP0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRH_TP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_WP0_POS                                    RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_PACRH_WP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_PACRH_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_SP0_POS                                    RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_PACRH_SP0_LEN                                    RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRA_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRA_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRA_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRA_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRA_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRA_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRA_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRA_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRA_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRA_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRA_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRA_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRA_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRA_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRA_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRA_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRA_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRA_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRA_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRA_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRA_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRA_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRA_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRA_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRA_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRB_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRB_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRB_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRB_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRB_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRB_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRB_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRB_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRB_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRB_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRB_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRB_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRB_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRB_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRB_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRB_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRB_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRB_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRB_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRB_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRB_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRB_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRB_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRB_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRB_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRC_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRC_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRC_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRC_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRC_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRC_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRC_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRC_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRC_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRC_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRC_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRC_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRC_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRC_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRC_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRC_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRC_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRC_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRC_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRC_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRC_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRC_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRC_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRC_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRC_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRD_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRD_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRD_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRD_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRD_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRD_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRD_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRD_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRD_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRD_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRD_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRD_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRD_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRD_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRD_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRD_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRD_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRD_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRD_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRD_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRD_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRD_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRD_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRD_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRD_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRE_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRE_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRE_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRE_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRE_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRE_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRE_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRE_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRE_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRE_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRE_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRE_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRE_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRE_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRE_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRE_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRE_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRE_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRE_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRE_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRE_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRE_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRE_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRE_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRE_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRF_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRF_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRF_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRF_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRF_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRF_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRF_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRF_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRF_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRF_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRF_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRF_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRF_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRF_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRF_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRF_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRF_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRF_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRF_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRF_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRF_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRF_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRF_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRF_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRF_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRG_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRG_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRG_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRG_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRG_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRG_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRG_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRG_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRG_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRG_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRG_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRG_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRG_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRG_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRG_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRG_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRG_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRG_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRG_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRG_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRG_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRG_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRG_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRG_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRG_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRH_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRH_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRH_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRH_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRH_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRH_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRH_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRH_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRH_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRH_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRH_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRH_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRH_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRH_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRH_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRH_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRH_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRH_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRH_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRH_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRH_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRH_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRH_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRH_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRH_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRI_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRI_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRI_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRI_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRI_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRI_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRI_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRI_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRI_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRI_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRI_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRI_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRI_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRI_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRI_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRI_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRI_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRI_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRI_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRI_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRI_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRI_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRI_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRI_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRI_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRJ_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRJ_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRJ_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRJ_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRK_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRK_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRK_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRK_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRK_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRK_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRK_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRK_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRK_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRK_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRK_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRK_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRK_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRK_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRK_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRK_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRK_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRK_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRK_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRK_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRK_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRK_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRK_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRK_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRK_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRL_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRL_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRL_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRL_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRL_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRL_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRL_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRL_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRL_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRL_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRL_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRL_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRL_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRL_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRL_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRL_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRL_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRL_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRL_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRL_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRL_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRL_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRL_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRL_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRL_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRM_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRM_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRM_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRM_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRM_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRM_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRM_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRM_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRM_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRM_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRM_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRM_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRM_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRM_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRM_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRM_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRM_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRM_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRM_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRM_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRM_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRM_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRM_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRM_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRM_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRN_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRN_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRN_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRN_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRN_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRN_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRN_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRN_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRN_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRN_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRN_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRN_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRN_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRN_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRN_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRN_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRN_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRN_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRN_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRN_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRN_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRN_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRN_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRN_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRN_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRO_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRO_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRO_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRO_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRO_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRO_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRO_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRO_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRO_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRO_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRO_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRO_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRO_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRO_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRO_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRO_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRO_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRO_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRO_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRO_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRO_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRO_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRO_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRO_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRO_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRP_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRP_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRP_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRP_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRP_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRP_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRP_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRP_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRP_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRP_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRP_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRP_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRP_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRP_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRP_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRP_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRP_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRP_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRP_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRP_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRP_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRP_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRP_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRP_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRP_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRQ_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRQ_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRQ_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRQ_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRR_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRR_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRR_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRR_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRR_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRR_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRR_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRR_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRR_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRR_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRR_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRR_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRR_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRR_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRR_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRR_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRR_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRR_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRR_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRR_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRR_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRR_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRR_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRR_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRR_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRS_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRS_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRS_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRS_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRS_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRS_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRS_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRS_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRS_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRS_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRS_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRS_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRS_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRS_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRS_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRS_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRS_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRS_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRS_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRS_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRS_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRS_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRS_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRS_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRS_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRT_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRT_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRT_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRT_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRT_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRT_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRT_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRT_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRT_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRT_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRT_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRT_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRT_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRT_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRT_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRT_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRT_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRT_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRT_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRT_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRT_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRT_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRT_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRT_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRT_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRU_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRU_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRU_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRU_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRU_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRU_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRU_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRU_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRU_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRU_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRU_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRU_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRU_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRU_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRU_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRU_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRU_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRU_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRU_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRU_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRU_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRU_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRU_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRU_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRU_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRV_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRV_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRV_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRV_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRV_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRV_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRV_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRV_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRV_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRV_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRV_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRV_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRV_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRV_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRV_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRV_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRV_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRV_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRV_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRV_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRV_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRV_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRV_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRV_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRV_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRW_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRW_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRW_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRW_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRW_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRW_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRW_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRW_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRW_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRW_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRW_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRW_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRW_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRW_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRW_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRW_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRW_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRW_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRW_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRW_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRW_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRW_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRW_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRW_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRW_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRX_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRX_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRX_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRX_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRX_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRX_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRX_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRX_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRX_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRX_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRX_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRX_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRX_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRX_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRX_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRX_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRX_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRX_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRX_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRX_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRX_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRX_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRX_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRX_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRX_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRY_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRY_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRY_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRY_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRY_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRY_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRY_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRY_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRY_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRY_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRY_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRY_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRY_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRY_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRY_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRY_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRY_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRY_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRY_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRY_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRY_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRY_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRY_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRY_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRY_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP7_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP7_POS                                   RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP7_POS                                   RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP7_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP6_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP6_POS                                   RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP6_POS                                   RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP6_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP5_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP5_POS                                   RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP5_POS                                   RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP5_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP4_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP4_POS                                   RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP4_POS                                   RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP4_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP3_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP3_POS                                   RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP3_POS                                   RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP3_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP2_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP2_POS                                   RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP2_POS                                   RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP2_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP1_POS                                   RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP1_POS                                   RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP1_POS                                   RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP1_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_TP0_POS                                   RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRZ_TP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_WP0_POS                                   RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRZ_WP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRZ_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_SP0_POS                                   RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRZ_SP0_LEN                                   RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAA_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRAA_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAA_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRAA_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAB_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRAB_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAB_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRAB_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAC_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRAC_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAC_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRAC_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAD_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRAD_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAD_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRAD_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAE_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRAE_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAE_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRAE_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP7_POS                                  RBA_REG_PBRIDGE_UL(1)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP7 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP7_POS                                  RBA_REG_PBRIDGE_UL(2)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP7_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP6_POS                                  RBA_REG_PBRIDGE_UL(5)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP6 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP6_POS                                  RBA_REG_PBRIDGE_UL(6)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP6_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP5_POS                                  RBA_REG_PBRIDGE_UL(9)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP5 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP5_POS                                  RBA_REG_PBRIDGE_UL(10)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP5_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP4_POS                                  RBA_REG_PBRIDGE_UL(13)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP4 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP4_POS                                  RBA_REG_PBRIDGE_UL(14)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP4_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP3_POS                                  RBA_REG_PBRIDGE_UL(17)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP3 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP3_POS                                  RBA_REG_PBRIDGE_UL(18)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP3_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP2_POS                                  RBA_REG_PBRIDGE_UL(21)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP2 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP2_POS                                  RBA_REG_PBRIDGE_UL(22)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP2_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP1_POS                                  RBA_REG_PBRIDGE_UL(25)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP1 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP1_POS                                  RBA_REG_PBRIDGE_UL(26)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP1_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_TP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_TP0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAF_TP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_WP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_WP0_POS                                  RBA_REG_PBRIDGE_UL(29)
#define RBA_REG_PBRIDGE_B_OPACRAF_WP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

/* RBA_REG_PBRIDGE_B_OPACRAF_SP0 (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_SP0_POS                                  RBA_REG_PBRIDGE_UL(30)
#define RBA_REG_PBRIDGE_B_OPACRAF_SP0_LEN                                  RBA_REG_PBRIDGE_UL(1)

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
