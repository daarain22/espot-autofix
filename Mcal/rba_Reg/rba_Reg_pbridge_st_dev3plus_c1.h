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

#ifndef RBA_PBRIDGE_ST_DEV3PLUS_C1_H
#define RBA_PBRIDGE_ST_DEV3PLUS_C1_H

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
    volatile uint32 OPACRA;                                          //[0xFC000140] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRB;                                          //[0xFC000144] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRC;                                          //[0xFC000148] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRD;                                          //[0xFC00014C] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRE;                                          //[0xFC000150] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRF;                                          //[0xFC000154] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRG;                                          //[0xFC000158] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRH;                                          //[0xFC00015C] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRI;                                          //[0xFC000160] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRJ;                                          //[0xFC000164] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRK;                                          //[0xFC000168] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRL;                                          //[0xFC00016C] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRM;                                          //[0xFC000170] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRN;                                          //[0xFC000174] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRO;                                          //[0xFC000178] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRP;                                          //[0xFC00017C] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRQ;                                          //[0xFC000180] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRR;                                          //[0xFC000184] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRS;                                          //[0xFC000188] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRT;                                          //[0xFC00018C] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRU;                                          //[0xFC000190] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRV;                                          //[0xFC000194] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRW;                                          //[0xFC000198] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRX;                                          //[0xFC00019C] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRY;                                          //[0xFC0001A0] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRZ;                                          //[0xFC0001A4] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRAA;                                         //[0xFC0001A8] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRAB;                                         //[0xFC0001AC] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRAC;                                         //[0xFC0001B0] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRAD;                                         //[0xFC0001B4] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRAE;                                         //[0xFC0001B8] : Off-platform Peripheral Access Control Register
    volatile uint32 OPACRAF;                                         //[0xFC0001BC] : Off-platform Peripheral Access Control Register
} rba_Reg_PBRIDGE_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_PBRIDGE_tst PBRIDGE_B    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PBRIDGE_tst PBRIDGE_A    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_PBRIDGE_tst PBRIDGE_C    RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PBRIDGE_MPRA_MPROT7 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT7_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_MPRA_MPROT7_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT6 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT6_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_MPRA_MPROT6_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT5 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT5_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_MPRA_MPROT5_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT4 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT4_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_MPRA_MPROT4_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT3 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT3_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_MPRA_MPROT3_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT2 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT2_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_MPRA_MPROT2_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT1 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT1_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_MPRA_MPROT1_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRA_MPROT0 (RW) */
#define RBA_REG_PBRIDGE_MPRA_MPROT0_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_MPRA_MPROT0_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT15 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT15_POS                                   RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_MPRB_MPROT15_LEN                                   RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT14 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT14_POS                                   RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_MPRB_MPROT14_LEN                                   RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT13 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT13_POS                                   RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_MPRB_MPROT13_LEN                                   RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT12 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT12_POS                                   RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_MPRB_MPROT12_LEN                                   RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT11 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT11_POS                                   RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_MPRB_MPROT11_LEN                                   RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT10 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT10_POS                                   RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_MPRB_MPROT10_LEN                                   RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT9 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT9_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_MPRB_MPROT9_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_MPRB_MPROT8 (RW) */
#define RBA_REG_PBRIDGE_MPRB_MPROT8_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_MPRB_MPROT8_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRA_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRA_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRA_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRA_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRA_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRA_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRA_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRA_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRA_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRA_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRB_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRB_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRB_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRB_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRB_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRB_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRB_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRB_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRB_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRB_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRC_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRC_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRC_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRC_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRC_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRC_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRC_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRC_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRC_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRC_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRD_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRD_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRD_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRD_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRD_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRD_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRD_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRD_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRD_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRD_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRE_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRE_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRE_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRE_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRE_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRE_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRE_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRE_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRE_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRE_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRF_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRF_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRF_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRF_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRF_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRF_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRF_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRF_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRF_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRF_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRG_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRG_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRG_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRG_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRG_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRG_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRG_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRG_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRG_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRG_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRH (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRH_POS                                    RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_PACRH_PACRH_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRG (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRG_POS                                    RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_PACRH_PACRG_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRF (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRF_POS                                    RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_PACRH_PACRF_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRE (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRE_POS                                    RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_PACRH_PACRE_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRD (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRD_POS                                    RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_PACRH_PACRD_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRC (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRC_POS                                    RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_PACRH_PACRC_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRB (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRB_POS                                    RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_PACRH_PACRB_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_PACRH_PACRA (RW) */
#define RBA_REG_PBRIDGE_PACRH_PACRA_POS                                    RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_PACRH_PACRA_LEN                                    RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRA_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRA_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRA_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRA_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRA_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRA_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRA_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRA_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRA_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRB_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRB_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRB_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRB_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRB_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRB_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRB_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRB_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRB_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRC_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRC_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRC_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRC_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRC_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRC_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRC_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRC_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRC_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRD_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRD_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRD_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRD_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRD_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRD_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRD_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRD_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRD_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRE_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRE_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRE_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRE_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRE_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRE_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRE_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRE_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRE_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRF_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRF_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRF_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRF_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRF_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRF_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRF_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRF_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRF_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRG_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRG_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRG_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRG_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRG_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRG_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRG_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRG_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRG_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRG_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRH_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRH_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRH_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRH_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRH_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRH_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRH_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRH_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRH_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRH_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRI_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRI_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRI_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRI_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRI_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRI_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRI_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRI_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRI_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRI_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRJ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRJ_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRJ_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRK_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRK_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRK_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRK_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRK_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRK_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRK_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRK_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRK_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRK_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRL_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRL_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRL_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRL_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRL_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRL_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRL_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRL_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRL_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRL_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRM_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRM_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRM_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRM_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRM_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRM_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRM_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRM_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRM_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRM_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRN_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRN_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRN_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRN_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRN_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRN_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRN_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRN_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRN_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRN_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRO_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRO_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRO_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRO_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRO_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRO_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRO_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRO_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRO_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRO_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRP_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRP_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRP_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRP_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRP_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRP_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRP_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRP_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRP_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRP_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRQ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRQ_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRQ_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRR_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRR_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRR_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRR_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRR_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRR_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRR_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRR_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRR_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRR_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRS_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRS_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRS_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRS_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRS_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRS_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRS_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRS_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRS_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRS_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRT_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRT_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRT_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRT_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRT_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRT_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRT_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRT_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRT_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRT_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRU_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRU_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRU_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRU_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRU_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRU_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRU_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRU_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRU_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRU_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRV_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRV_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRV_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRV_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRV_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRV_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRV_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRV_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRV_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRV_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRW_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRW_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRW_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRW_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRW_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRW_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRW_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRW_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRW_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRW_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRX_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRX_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRX_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRX_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRX_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRX_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRX_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRX_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRX_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRX_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRY_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRY_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRY_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRY_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRY_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRY_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRY_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRY_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRY_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRY_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRZ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRZ_OPACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRZ_OPACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRH_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRH_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRG_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRG_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRF_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRF_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRE_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRE_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRD_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRD_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRC_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRC_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRB_POS                                 RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRB_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRAA_OPACRA_POS                                 RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAA_OPACRA_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRH_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRH_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRG_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRG_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRF_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRF_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRE_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRE_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRD_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRD_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRC_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRC_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRB_POS                                 RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRB_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRAB_OPACRA_POS                                 RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAB_OPACRA_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRH_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRH_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRG_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRG_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRF_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRF_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRE_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRE_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRD_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRD_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRC_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRC_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRB_POS                                 RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRB_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRAC_OPACRA_POS                                 RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAC_OPACRA_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRH_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRH_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRG_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRG_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRF_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRF_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRE_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRE_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRD_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRD_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRC_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRC_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRB_POS                                 RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRB_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRAD_OPACRA_POS                                 RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAD_OPACRA_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRH_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRH_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRG_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRG_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRF_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRF_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRE_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRE_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRD_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRD_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRC_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRC_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRB_POS                                 RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRB_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRAE_OPACRA_POS                                 RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAE_OPACRA_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRH_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRH_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRG_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRG_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRF_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRF_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRE_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRE_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRD_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRD_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRC_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRC_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRB_POS                                 RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRB_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_OPACRAF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_OPACRAF_OPACRA_POS                                 RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_OPACRAF_OPACRA_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT7 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT7_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT6 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT6_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT5 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT5_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT4 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT4_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT3 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT3_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT2 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT2_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT1 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT1_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRA_MPROT0 (RW) */
#define RBA_REG_PBRIDGE_B_MPRA_MPROT0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_MPRA_MPROT0_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT15 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT15_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT15_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT14 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT14_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT14_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT13 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT13_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT13_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT12 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT12_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT12_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT11 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT11_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT11_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT10 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT10_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT10_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT9 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT9_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT9_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_MPRB_MPROT8 (RW) */
#define RBA_REG_PBRIDGE_B_MPRB_MPROT8_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_MPRB_MPROT8_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRA_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRA_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRA_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRA_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRA_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRA_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRA_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRA_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRA_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRA_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRB_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRB_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRB_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRB_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRB_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRB_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRB_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRB_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRB_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRB_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRC_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRC_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRC_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRC_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRC_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRC_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRC_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRC_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRC_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRC_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRD_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRD_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRD_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRD_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRD_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRD_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRD_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRD_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRD_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRD_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRE_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRE_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRE_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRE_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRE_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRE_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRE_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRE_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRE_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRE_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRF_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRF_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRF_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRF_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRF_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRF_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRF_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRF_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRF_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRF_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRG_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRG_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRG_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRG_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRG_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRG_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRG_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRG_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRG_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRG_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRH (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_PACRH_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRG (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_PACRH_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRF (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_PACRH_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRE (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_PACRH_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRD (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_PACRH_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRC (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_PACRH_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRB (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_PACRH_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_PACRH_PACRA (RW) */
#define RBA_REG_PBRIDGE_B_PACRH_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_PACRH_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRA_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRB_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRC_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRD_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRE_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRF_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRG_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRG_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRH_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRH_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRI_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRI_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRJ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRJ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRK_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRK_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRL_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRL_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRM_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRM_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRN_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRN_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRO_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRO_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRP_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRP_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRQ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRQ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRR_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRR_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRS_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRS_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRT_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRT_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRU_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRU_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRV_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRV_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRW_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRW_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRX_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRX_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRY_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRY_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRZ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRZ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAA_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAB_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAC_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAD_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAE_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_B_OPACRAF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_B_OPACRAF_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT7 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT7_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT6 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT6_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT5 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT5_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT4 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT4_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT3 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT3_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT2 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT2_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT1 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT1_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRA_MPROT0 (RW) */
#define RBA_REG_PBRIDGE_A_MPRA_MPROT0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_MPRA_MPROT0_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT15 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT15_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT15_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT14 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT14_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT14_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT13 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT13_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT13_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT12 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT12_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT12_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT11 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT11_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT11_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT10 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT10_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT10_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT9 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT9_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT9_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_MPRB_MPROT8 (RW) */
#define RBA_REG_PBRIDGE_A_MPRB_MPROT8_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_MPRB_MPROT8_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRA_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRA_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRA_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRA_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRA_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRA_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRA_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRA_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRA_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRA_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRB_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRB_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRB_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRB_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRB_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRB_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRB_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRB_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRB_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRB_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRC_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRC_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRC_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRC_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRC_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRC_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRC_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRC_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRC_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRC_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRD_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRD_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRD_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRD_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRD_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRD_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRD_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRD_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRD_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRD_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRE_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRE_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRE_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRE_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRE_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRE_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRE_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRE_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRE_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRE_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRF_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRF_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRF_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRF_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRF_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRF_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRF_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRF_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRF_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRF_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRG_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRG_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRG_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRG_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRG_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRG_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRG_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRG_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRG_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRG_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRH (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_PACRH_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRG (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_PACRH_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRF (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_PACRH_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRE (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_PACRH_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRD (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_PACRH_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRC (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_PACRH_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRB (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_PACRH_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_PACRH_PACRA (RW) */
#define RBA_REG_PBRIDGE_A_PACRH_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_PACRH_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRA_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRB_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRC_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRD_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRE_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRF_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRG_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRG_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRH_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRH_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRI_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRI_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRJ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRJ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRK_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRK_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRL_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRL_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRM_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRM_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRN_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRN_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRO_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRO_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRP_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRP_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRQ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRQ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRR_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRR_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRS_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRS_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRT_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRT_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRU_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRU_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRV_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRV_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRW_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRW_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRX_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRX_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRY_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRY_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRZ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRZ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAA_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAB_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAC_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAD_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAE_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_A_OPACRAF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_A_OPACRAF_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT7 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT7_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT7_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT6 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT6_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT6_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT5 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT5_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT5_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT4 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT4_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT4_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT3 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT3_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT3_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT2 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT2_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT2_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT1 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT1_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT1_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRA_MPROT0 (RW) */
#define RBA_REG_PBRIDGE_C_MPRA_MPROT0_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_MPRA_MPROT0_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT15 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT15_POS                                 RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT15_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT14 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT14_POS                                 RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT14_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT13 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT13_POS                                 RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT13_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT12 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT12_POS                                 RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT12_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT11 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT11_POS                                 RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT11_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT10 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT10_POS                                 RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT10_LEN                                 RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT9 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT9_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT9_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_MPRB_MPROT8 (RW) */
#define RBA_REG_PBRIDGE_C_MPRB_MPROT8_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_MPRB_MPROT8_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRA_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRA_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRA_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRA_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRA_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRA_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRA_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRA_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRA_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRA_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRB_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRB_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRB_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRB_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRB_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRB_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRB_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRB_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRB_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRB_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRC_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRC_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRC_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRC_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRC_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRC_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRC_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRC_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRC_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRC_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRD_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRD_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRD_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRD_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRD_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRD_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRD_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRD_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRD_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRD_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRE_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRE_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRE_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRE_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRE_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRE_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRE_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRE_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRE_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRE_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRF_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRF_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRF_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRF_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRF_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRF_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRF_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRF_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRF_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRF_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRG_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRG_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRG_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRG_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRG_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRG_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRG_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRG_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRG_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRG_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRH (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRH_POS                                  RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_PACRH_PACRH_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRG (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRG_POS                                  RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_PACRH_PACRG_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRF (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRF_POS                                  RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_PACRH_PACRF_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRE (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRE_POS                                  RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_PACRH_PACRE_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRD (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRD_POS                                  RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_PACRH_PACRD_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRC (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRC_POS                                  RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_PACRH_PACRC_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRB (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRB_POS                                  RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_PACRH_PACRB_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_PACRH_PACRA (RW) */
#define RBA_REG_PBRIDGE_C_PACRH_PACRA_POS                                  RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_PACRH_PACRA_LEN                                  RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRA_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRB_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRC_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRD_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRE_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRF_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRG_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRG_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRH_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRH_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRI_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRI_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRJ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRJ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRK_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRK_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRL_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRL_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRM_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRM_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRN_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRN_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRO_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRO_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRP_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRP_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRQ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRQ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRR_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRR_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRS_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRS_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRT_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRT_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRU_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRU_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRV_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRV_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRW_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRW_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRX_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRX_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRY_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRY_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRH_POS                                RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRH_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRG_POS                                RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRG_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRF_POS                                RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRF_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRE_POS                                RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRE_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRD_POS                                RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRD_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRC_POS                                RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRC_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRB_POS                                RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRB_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRZ_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRA_POS                                RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRZ_OPACRA_LEN                                RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAA_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRAA_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAB_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRAB_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAC_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRAC_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAD_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRAD_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAE_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRAE_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRH (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRH_POS                               RBA_REG_PBRIDGE_UL(0)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRH_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRG (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRG_POS                               RBA_REG_PBRIDGE_UL(4)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRG_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRF (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRF_POS                               RBA_REG_PBRIDGE_UL(8)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRF_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRE (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRE_POS                               RBA_REG_PBRIDGE_UL(12)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRE_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRD (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRD_POS                               RBA_REG_PBRIDGE_UL(16)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRD_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRC (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRC_POS                               RBA_REG_PBRIDGE_UL(20)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRC_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRB (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRB_POS                               RBA_REG_PBRIDGE_UL(24)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRB_LEN                               RBA_REG_PBRIDGE_UL(4)

/* RBA_REG_PBRIDGE_C_OPACRAF_OPACRA (RW) */
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRA_POS                               RBA_REG_PBRIDGE_UL(28)
#define RBA_REG_PBRIDGE_C_OPACRAF_OPACRA_LEN                               RBA_REG_PBRIDGE_UL(4)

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
