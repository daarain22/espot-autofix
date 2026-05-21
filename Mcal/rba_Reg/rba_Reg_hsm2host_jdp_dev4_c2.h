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

 #ifndef RBA_HSM2HOST_JDP_DEV4_C2_H
 #define RBA_HSM2HOST_JDP_DEV4_C2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSM2HOST_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSM2HOST on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 HSM2HTF;                                         //[0xA3F88000] : HSM to Host Flags Register
    volatile uint32 HSM2HTIE;                                        //[0xA3F88004] : HSM to Host Interrupt Enable Register
    volatile uint32 HT2HSMF;                                         //[0xA3F88008] : Host to HSM Flags Register
    volatile uint32 RESERVED0[1];                                    //[0xA3F8800C...0xA3F8800F] : reserved space
    volatile uint32 HSM2HTS;                                         //[0xA3F88010] : HSM to Host Status Register
    volatile uint32 HT2HSMS;                                         //[0xA3F88014] : Host to HSM Status Register
} rba_Reg_HSM2HOST_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_HSM2HOST_tst HSM2HOST    RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG (RW) - old Defintion */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG_POS                                  RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG_LEN                                  RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG0 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG0_POS                                 RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG0_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG1 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG1_POS                                 RBA_REG_HSM2HOST_UL(1)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG1_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG2 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG2_POS                                 RBA_REG_HSM2HOST_UL(2)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG2_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG3 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG3_POS                                 RBA_REG_HSM2HOST_UL(3)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG3_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG4 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG4_POS                                 RBA_REG_HSM2HOST_UL(4)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG4_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG5 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG5_POS                                 RBA_REG_HSM2HOST_UL(5)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG5_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG6 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG6_POS                                 RBA_REG_HSM2HOST_UL(6)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG6_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG7 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG7_POS                                 RBA_REG_HSM2HOST_UL(7)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG7_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG8 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG8_POS                                 RBA_REG_HSM2HOST_UL(8)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG8_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG9 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG9_POS                                 RBA_REG_HSM2HOST_UL(9)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG9_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG10 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG10_POS                                RBA_REG_HSM2HOST_UL(10)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG10_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG11 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG11_POS                                RBA_REG_HSM2HOST_UL(11)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG11_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG12 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG12_POS                                RBA_REG_HSM2HOST_UL(12)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG12_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG13 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG13_POS                                RBA_REG_HSM2HOST_UL(13)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG13_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG14 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG14_POS                                RBA_REG_HSM2HOST_UL(14)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG14_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG15 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG15_POS                                RBA_REG_HSM2HOST_UL(15)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG15_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG16 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG16_POS                                RBA_REG_HSM2HOST_UL(16)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG16_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG17 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG17_POS                                RBA_REG_HSM2HOST_UL(17)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG17_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG18 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG18_POS                                RBA_REG_HSM2HOST_UL(18)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG18_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG19 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG19_POS                                RBA_REG_HSM2HOST_UL(19)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG19_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG20 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG20_POS                                RBA_REG_HSM2HOST_UL(20)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG20_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG21 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG21_POS                                RBA_REG_HSM2HOST_UL(21)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG21_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG22 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG22_POS                                RBA_REG_HSM2HOST_UL(22)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG22_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG23 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG23_POS                                RBA_REG_HSM2HOST_UL(23)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG23_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG24 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG24_POS                                RBA_REG_HSM2HOST_UL(24)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG24_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG25 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG25_POS                                RBA_REG_HSM2HOST_UL(25)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG25_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG26 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG26_POS                                RBA_REG_HSM2HOST_UL(26)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG26_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG27 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG27_POS                                RBA_REG_HSM2HOST_UL(27)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG27_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG28 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG28_POS                                RBA_REG_HSM2HOST_UL(28)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG28_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG29 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG29_POS                                RBA_REG_HSM2HOST_UL(29)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG29_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG30 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG30_POS                                RBA_REG_HSM2HOST_UL(30)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG30_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTF_FLAG31 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG31_POS                                RBA_REG_HSM2HOST_UL(31)
#define RBA_REG_HSM2HOST_HSM2HTF_FLAG31_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE (RW) - old Defintion*/
#define RBA_REG_HSM2HOST_HSM2HTIE_IE_POS                                   RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE_LEN                                   RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE0 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE0_POS                                  RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE0_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE1 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE1_POS                                  RBA_REG_HSM2HOST_UL(1)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE1_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE2 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE2_POS                                  RBA_REG_HSM2HOST_UL(2)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE2_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE3 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE3_POS                                  RBA_REG_HSM2HOST_UL(3)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE3_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE4 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE4_POS                                  RBA_REG_HSM2HOST_UL(4)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE4_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE5 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE5_POS                                  RBA_REG_HSM2HOST_UL(5)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE5_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE6 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE6_POS                                  RBA_REG_HSM2HOST_UL(6)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE6_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE7 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE7_POS                                  RBA_REG_HSM2HOST_UL(7)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE7_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE8 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE8_POS                                  RBA_REG_HSM2HOST_UL(8)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE8_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE9 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE9_POS                                  RBA_REG_HSM2HOST_UL(9)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE9_LEN                                  RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE10 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE10_POS                                 RBA_REG_HSM2HOST_UL(10)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE10_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE11 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE11_POS                                 RBA_REG_HSM2HOST_UL(11)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE11_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE12 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE12_POS                                 RBA_REG_HSM2HOST_UL(12)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE12_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE13 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE13_POS                                 RBA_REG_HSM2HOST_UL(13)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE13_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE14 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE14_POS                                 RBA_REG_HSM2HOST_UL(14)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE14_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE15 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE15_POS                                 RBA_REG_HSM2HOST_UL(15)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE15_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE16 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE16_POS                                 RBA_REG_HSM2HOST_UL(16)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE16_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE17 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE17_POS                                 RBA_REG_HSM2HOST_UL(17)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE17_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE18 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE18_POS                                 RBA_REG_HSM2HOST_UL(18)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE18_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE19 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE19_POS                                 RBA_REG_HSM2HOST_UL(19)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE19_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE20 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE20_POS                                 RBA_REG_HSM2HOST_UL(20)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE20_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE21 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE21_POS                                 RBA_REG_HSM2HOST_UL(21)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE21_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE22 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE22_POS                                 RBA_REG_HSM2HOST_UL(22)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE22_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE23 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE23_POS                                 RBA_REG_HSM2HOST_UL(23)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE23_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE24 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE24_POS                                 RBA_REG_HSM2HOST_UL(24)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE24_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE25 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE25_POS                                 RBA_REG_HSM2HOST_UL(25)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE25_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE26 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE26_POS                                 RBA_REG_HSM2HOST_UL(26)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE26_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE27 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE27_POS                                 RBA_REG_HSM2HOST_UL(27)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE27_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE28 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE28_POS                                 RBA_REG_HSM2HOST_UL(28)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE28_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE29 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE29_POS                                 RBA_REG_HSM2HOST_UL(29)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE29_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE30 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE30_POS                                 RBA_REG_HSM2HOST_UL(30)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE30_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTIE_IE31 (RO) */
#define RBA_REG_HSM2HOST_HSM2HTIE_IE31_POS                                 RBA_REG_HSM2HOST_UL(31)
#define RBA_REG_HSM2HOST_HSM2HTIE_IE31_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG (RW) -old defintion*/
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG_POS                                  RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG_LEN                                  RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG0 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG0_POS                                 RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG0_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG1 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG1_POS                                 RBA_REG_HSM2HOST_UL(1)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG1_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG2 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG2_POS                                 RBA_REG_HSM2HOST_UL(2)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG2_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG3 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG3_POS                                 RBA_REG_HSM2HOST_UL(3)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG3_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG4 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG4_POS                                 RBA_REG_HSM2HOST_UL(4)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG4_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG5 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG5_POS                                 RBA_REG_HSM2HOST_UL(5)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG5_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG6 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG6_POS                                 RBA_REG_HSM2HOST_UL(6)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG6_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG7 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG7_POS                                 RBA_REG_HSM2HOST_UL(7)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG7_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG8 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG8_POS                                 RBA_REG_HSM2HOST_UL(8)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG8_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG9 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG9_POS                                 RBA_REG_HSM2HOST_UL(9)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG9_LEN                                 RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG10 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG10_POS                                RBA_REG_HSM2HOST_UL(10)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG10_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG11 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG11_POS                                RBA_REG_HSM2HOST_UL(11)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG11_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG12 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG12_POS                                RBA_REG_HSM2HOST_UL(12)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG12_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG13 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG13_POS                                RBA_REG_HSM2HOST_UL(13)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG13_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG14 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG14_POS                                RBA_REG_HSM2HOST_UL(14)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG14_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG15 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG15_POS                                RBA_REG_HSM2HOST_UL(15)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG15_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG16 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG16_POS                                RBA_REG_HSM2HOST_UL(16)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG16_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG17 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG17_POS                                RBA_REG_HSM2HOST_UL(17)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG17_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG18 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG18_POS                                RBA_REG_HSM2HOST_UL(18)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG18_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG19 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG19_POS                                RBA_REG_HSM2HOST_UL(19)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG19_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG20 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG20_POS                                RBA_REG_HSM2HOST_UL(20)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG20_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG21 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG21_POS                                RBA_REG_HSM2HOST_UL(21)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG21_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG22 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG22_POS                                RBA_REG_HSM2HOST_UL(22)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG22_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG23 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG23_POS                                RBA_REG_HSM2HOST_UL(23)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG23_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG24 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG24_POS                                RBA_REG_HSM2HOST_UL(24)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG24_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG25 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG25_POS                                RBA_REG_HSM2HOST_UL(25)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG25_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG26 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG26_POS                                RBA_REG_HSM2HOST_UL(26)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG26_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG27 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG27_POS                                RBA_REG_HSM2HOST_UL(27)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG27_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG28 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG28_POS                                RBA_REG_HSM2HOST_UL(28)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG28_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG29 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG29_POS                                RBA_REG_HSM2HOST_UL(29)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG29_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG30 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG30_POS                                RBA_REG_HSM2HOST_UL(30)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG30_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMF_FLAG31 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG31_POS                                RBA_REG_HSM2HOST_UL(31)
#define RBA_REG_HSM2HOST_HT2HSMF_FLAG31_LEN                                RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS_POS                                RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS_LEN                                RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS0 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS0_POS                               RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS0_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS1 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS1_POS                               RBA_REG_HSM2HOST_UL(1)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS1_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS2 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS2_POS                               RBA_REG_HSM2HOST_UL(2)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS2_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS3 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS3_POS                               RBA_REG_HSM2HOST_UL(3)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS3_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS4 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS4_POS                               RBA_REG_HSM2HOST_UL(4)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS4_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS5 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS5_POS                               RBA_REG_HSM2HOST_UL(5)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS5_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS6 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS6_POS                               RBA_REG_HSM2HOST_UL(6)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS6_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS7 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS7_POS                               RBA_REG_HSM2HOST_UL(7)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS7_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS8 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS8_POS                               RBA_REG_HSM2HOST_UL(8)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS8_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS9 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS9_POS                               RBA_REG_HSM2HOST_UL(9)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS9_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS10 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS10_POS                              RBA_REG_HSM2HOST_UL(10)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS10_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS11 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS11_POS                              RBA_REG_HSM2HOST_UL(11)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS11_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS12 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS12_POS                              RBA_REG_HSM2HOST_UL(12)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS12_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS13 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS13_POS                              RBA_REG_HSM2HOST_UL(13)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS13_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS14 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS14_POS                              RBA_REG_HSM2HOST_UL(14)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS14_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS15 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS15_POS                              RBA_REG_HSM2HOST_UL(15)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS15_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS16 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS16_POS                              RBA_REG_HSM2HOST_UL(16)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS16_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS17 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS17_POS                              RBA_REG_HSM2HOST_UL(17)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS17_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS18 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS18_POS                              RBA_REG_HSM2HOST_UL(18)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS18_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS19 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS19_POS                              RBA_REG_HSM2HOST_UL(19)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS19_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS20 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS20_POS                              RBA_REG_HSM2HOST_UL(20)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS20_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS21 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS21_POS                              RBA_REG_HSM2HOST_UL(21)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS21_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS22 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS22_POS                              RBA_REG_HSM2HOST_UL(22)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS22_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS23 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS23_POS                              RBA_REG_HSM2HOST_UL(23)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS23_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS24 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS24_POS                              RBA_REG_HSM2HOST_UL(24)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS24_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS25 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS25_POS                              RBA_REG_HSM2HOST_UL(25)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS25_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS26 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS26_POS                              RBA_REG_HSM2HOST_UL(26)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS26_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS27 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS27_POS                              RBA_REG_HSM2HOST_UL(27)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS27_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS28 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS28_POS                              RBA_REG_HSM2HOST_UL(28)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS28_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS29 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS29_POS                              RBA_REG_HSM2HOST_UL(29)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS29_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS30 (RW) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS30_POS                              RBA_REG_HSM2HOST_UL(30)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS30_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HSM2HTS_STATUS31 (RO) */
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS31_POS                              RBA_REG_HSM2HOST_UL(31)
#define RBA_REG_HSM2HOST_HSM2HTS_STATUS31_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS_POS                                RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS_LEN                                RBA_REG_HSM2HOST_UL(32)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS0 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS0_POS                               RBA_REG_HSM2HOST_UL(0)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS0_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS1 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS1_POS                               RBA_REG_HSM2HOST_UL(1)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS1_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS2 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS2_POS                               RBA_REG_HSM2HOST_UL(2)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS2_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS3 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS3_POS                               RBA_REG_HSM2HOST_UL(3)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS3_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS4 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS4_POS                               RBA_REG_HSM2HOST_UL(4)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS4_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS5 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS5_POS                               RBA_REG_HSM2HOST_UL(5)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS5_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS6 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS6_POS                               RBA_REG_HSM2HOST_UL(6)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS6_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS7 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS7_POS                               RBA_REG_HSM2HOST_UL(7)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS7_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS8 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS8_POS                               RBA_REG_HSM2HOST_UL(8)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS8_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS9 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS9_POS                               RBA_REG_HSM2HOST_UL(9)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS9_LEN                               RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS10 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS10_POS                              RBA_REG_HSM2HOST_UL(10)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS10_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS11 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS11_POS                              RBA_REG_HSM2HOST_UL(11)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS11_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS12 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS12_POS                              RBA_REG_HSM2HOST_UL(12)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS12_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS13 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS13_POS                              RBA_REG_HSM2HOST_UL(13)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS13_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS14 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS14_POS                              RBA_REG_HSM2HOST_UL(14)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS14_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS15 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS15_POS                              RBA_REG_HSM2HOST_UL(15)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS15_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS16 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS16_POS                              RBA_REG_HSM2HOST_UL(16)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS16_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS17 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS17_POS                              RBA_REG_HSM2HOST_UL(17)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS17_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS18 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS18_POS                              RBA_REG_HSM2HOST_UL(18)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS18_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS19 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS19_POS                              RBA_REG_HSM2HOST_UL(19)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS19_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS20 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS20_POS                              RBA_REG_HSM2HOST_UL(20)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS20_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS21 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS21_POS                              RBA_REG_HSM2HOST_UL(21)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS21_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS22 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS22_POS                              RBA_REG_HSM2HOST_UL(22)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS22_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS23 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS23_POS                              RBA_REG_HSM2HOST_UL(23)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS23_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS24 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS24_POS                              RBA_REG_HSM2HOST_UL(24)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS24_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS25 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS25_POS                              RBA_REG_HSM2HOST_UL(25)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS25_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS26 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS26_POS                              RBA_REG_HSM2HOST_UL(26)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS26_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS27 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS27_POS                              RBA_REG_HSM2HOST_UL(27)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS27_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS28 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS28_POS                              RBA_REG_HSM2HOST_UL(28)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS28_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS29 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS29_POS                              RBA_REG_HSM2HOST_UL(29)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS29_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS30 (RW) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS30_POS                              RBA_REG_HSM2HOST_UL(30)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS30_LEN                              RBA_REG_HSM2HOST_UL(1)

/* RBA_REG_HSM2HOST_HT2HSMS_STATUS31 (RO) */
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS31_POS                              RBA_REG_HSM2HOST_UL(31)
#define RBA_REG_HSM2HOST_HT2HSMS_STATUS31_LEN                              RBA_REG_HSM2HOST_UL(1)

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
