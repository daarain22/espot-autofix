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

#ifndef RBA_INTC_JDP_DEV4_H
#define RBA_INTC_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_INTC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module INTC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 BCR;                                             //[0xA3F48000] : INTC Block Configuration Register
    volatile uint32 MPROT;                                           //[0xA3F48004] : INTC Master Protection Register
    volatile uint32 RESERVED0[2];                                    //[0xA3F48004...0xA3F4800F] : reserved space
    volatile uint32 CPR[4];                                          //[0xA3F48010...0xA3F4801C] : INTC Current Priority Register for Processor n
    volatile uint32 IACKR[4];                                        //[0xA3F48020...0xA3F4802C] : INTC Interrupt Acknowledge Register for Processor n
    volatile uint32 EOIR[4];                                         //[0xA3F48030...0xA3F4803C] : INTC End Of Interrupt Register for Processor n
    volatile uint8  SSCIR[32];                                       //[0xA3F48040] : INTC Software Set/Clear Interrupt Register n
    volatile uint16 PSR[1024];                                       //[0xA3F48060] : INTC Priority Select Register n
} rba_Reg_INTC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_INTC_tst INTC            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_INTC_tst INTC_HSM        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_INTC_BCR_HVEN0 (RW) */
#define RBA_REG_INTC_BCR_HVEN0_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_BCR_HVEN0_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_BCR_HVEN1 (RW) */
#define RBA_REG_INTC_BCR_HVEN1_POS                                         RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_BCR_HVEN1_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_BCR_HVEN2 (RW) */
#define RBA_REG_INTC_BCR_HVEN2_POS                                         RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_BCR_HVEN2_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_BCR_HVEN3 (RW) */
#define RBA_REG_INTC_BCR_HVEN3_POS                                         RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_BCR_HVEN3_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_CPRx_PRI (RW) */
#define RBA_REG_INTC_CPRx_PRI_POS                                          RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_CPRx_PRI_LEN                                          RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_IACKRx_INTVEC (RW) */
#define RBA_REG_INTC_IACKRx_INTVEC_POS                                     RBA_REG_INTC_UL(2)
#define RBA_REG_INTC_IACKRx_INTVEC_LEN                                     RBA_REG_INTC_UL(10)

/* RBA_REG_INTC_IACKRx_VTBA (RW) */
#define RBA_REG_INTC_IACKRx_VTBA_POS                                       RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_IACKRx_VTBA_LEN                                       RBA_REG_INTC_UL(20)

/* RBA_REG_INTC_EOIRx_EOI (RW) */
#define RBA_REG_INTC_EOIRx_EOI_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_EOIRx_EOI_LEN                                         RBA_REG_INTC_UL(32)

/* RBA_REG_INTC_SSCIR0_3_CLRD (RW) */
#define RBA_REG_INTC_SSCIR0_3_CLRD_POS                                     RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR0_3_CLRD_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_SETD (RW) */
#define RBA_REG_INTC_SSCIR0_3_SETD_POS                                     RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR0_3_SETD_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_CLRC (RW) */
#define RBA_REG_INTC_SSCIR0_3_CLRC_POS                                     RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR0_3_CLRC_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_SETC (RW) */
#define RBA_REG_INTC_SSCIR0_3_SETC_POS                                     RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR0_3_SETC_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_CLRB (RW) */
#define RBA_REG_INTC_SSCIR0_3_CLRB_POS                                     RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR0_3_CLRB_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_SETB (RW) */
#define RBA_REG_INTC_SSCIR0_3_SETB_POS                                     RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR0_3_SETB_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_CLRA (RW) */
#define RBA_REG_INTC_SSCIR0_3_CLRA_POS                                     RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR0_3_CLRA_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR0_3_SETA (RW) */
#define RBA_REG_INTC_SSCIR0_3_SETA_POS                                     RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR0_3_SETA_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_CLRD (RW) */
#define RBA_REG_INTC_SSCIR4_7_CLRD_POS                                     RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR4_7_CLRD_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_SETD (RW) */
#define RBA_REG_INTC_SSCIR4_7_SETD_POS                                     RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR4_7_SETD_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_CLRC (RW) */
#define RBA_REG_INTC_SSCIR4_7_CLRC_POS                                     RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR4_7_CLRC_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_SETC (RW) */
#define RBA_REG_INTC_SSCIR4_7_SETC_POS                                     RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR4_7_SETC_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_CLRB (RW) */
#define RBA_REG_INTC_SSCIR4_7_CLRB_POS                                     RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR4_7_CLRB_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_SETB (RW) */
#define RBA_REG_INTC_SSCIR4_7_SETB_POS                                     RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR4_7_SETB_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_CLRA (RW) */
#define RBA_REG_INTC_SSCIR4_7_CLRA_POS                                     RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR4_7_CLRA_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR4_7_SETA (RW) */
#define RBA_REG_INTC_SSCIR4_7_SETA_POS                                     RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR4_7_SETA_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_CLRD (RW) */
#define RBA_REG_INTC_SSCIR8_11_CLRD_POS                                    RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR8_11_CLRD_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_SETD (RW) */
#define RBA_REG_INTC_SSCIR8_11_SETD_POS                                    RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR8_11_SETD_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_CLRC (RW) */
#define RBA_REG_INTC_SSCIR8_11_CLRC_POS                                    RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR8_11_CLRC_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_SETC (RW) */
#define RBA_REG_INTC_SSCIR8_11_SETC_POS                                    RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR8_11_SETC_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_CLRB (RW) */
#define RBA_REG_INTC_SSCIR8_11_CLRB_POS                                    RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR8_11_CLRB_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_SETB (RW) */
#define RBA_REG_INTC_SSCIR8_11_SETB_POS                                    RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR8_11_SETB_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_CLRA (RW) */
#define RBA_REG_INTC_SSCIR8_11_CLRA_POS                                    RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR8_11_CLRA_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR8_11_SETA (RW) */
#define RBA_REG_INTC_SSCIR8_11_SETA_POS                                    RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR8_11_SETA_LEN                                    RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_CLRD (RW) */
#define RBA_REG_INTC_SSCIR12_15_CLRD_POS                                   RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR12_15_CLRD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_SETD (RW) */
#define RBA_REG_INTC_SSCIR12_15_SETD_POS                                   RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR12_15_SETD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_CLRC (RW) */
#define RBA_REG_INTC_SSCIR12_15_CLRC_POS                                   RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR12_15_CLRC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_SETC (RW) */
#define RBA_REG_INTC_SSCIR12_15_SETC_POS                                   RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR12_15_SETC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_CLRB (RW) */
#define RBA_REG_INTC_SSCIR12_15_CLRB_POS                                   RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR12_15_CLRB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_SETB (RW) */
#define RBA_REG_INTC_SSCIR12_15_SETB_POS                                   RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR12_15_SETB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_CLRA (RW) */
#define RBA_REG_INTC_SSCIR12_15_CLRA_POS                                   RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR12_15_CLRA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR12_15_SETA (RW) */
#define RBA_REG_INTC_SSCIR12_15_SETA_POS                                   RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR12_15_SETA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_CLRD (RW) */
#define RBA_REG_INTC_SSCIR16_19_CLRD_POS                                   RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR16_19_CLRD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_SETD (RW) */
#define RBA_REG_INTC_SSCIR16_19_SETD_POS                                   RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR16_19_SETD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_CLRC (RW) */
#define RBA_REG_INTC_SSCIR16_19_CLRC_POS                                   RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR16_19_CLRC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_SETC (RW) */
#define RBA_REG_INTC_SSCIR16_19_SETC_POS                                   RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR16_19_SETC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_CLRB (RW) */
#define RBA_REG_INTC_SSCIR16_19_CLRB_POS                                   RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR16_19_CLRB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_SETB (RW) */
#define RBA_REG_INTC_SSCIR16_19_SETB_POS                                   RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR16_19_SETB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_CLRA (RW) */
#define RBA_REG_INTC_SSCIR16_19_CLRA_POS                                   RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR16_19_CLRA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR16_19_SETA (RW) */
#define RBA_REG_INTC_SSCIR16_19_SETA_POS                                   RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR16_19_SETA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_CLRD (RW) */
#define RBA_REG_INTC_SSCIR20_23_CLRD_POS                                   RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR20_23_CLRD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_SETD (RW) */
#define RBA_REG_INTC_SSCIR20_23_SETD_POS                                   RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR20_23_SETD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_CLRC (RW) */
#define RBA_REG_INTC_SSCIR20_23_CLRC_POS                                   RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR20_23_CLRC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_SETC (RW) */
#define RBA_REG_INTC_SSCIR20_23_SETC_POS                                   RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR20_23_SETC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_CLRB (RW) */
#define RBA_REG_INTC_SSCIR20_23_CLRB_POS                                   RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR20_23_CLRB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_SETB (RW) */
#define RBA_REG_INTC_SSCIR20_23_SETB_POS                                   RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR20_23_SETB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_CLRA (RW) */
#define RBA_REG_INTC_SSCIR20_23_CLRA_POS                                   RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR20_23_CLRA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR20_23_SETA (RW) */
#define RBA_REG_INTC_SSCIR20_23_SETA_POS                                   RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR20_23_SETA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_CLRD (RW) */
#define RBA_REG_INTC_SSCIR24_27_CLRD_POS                                   RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR24_27_CLRD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_SETD (RW) */
#define RBA_REG_INTC_SSCIR24_27_SETD_POS                                   RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR24_27_SETD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_CLRC (RW) */
#define RBA_REG_INTC_SSCIR24_27_CLRC_POS                                   RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR24_27_CLRC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_SETC (RW) */
#define RBA_REG_INTC_SSCIR24_27_SETC_POS                                   RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR24_27_SETC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_CLRB (RW) */
#define RBA_REG_INTC_SSCIR24_27_CLRB_POS                                   RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR24_27_CLRB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_SETB (RW) */
#define RBA_REG_INTC_SSCIR24_27_SETB_POS                                   RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR24_27_SETB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_CLRA (RW) */
#define RBA_REG_INTC_SSCIR24_27_CLRA_POS                                   RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR24_27_CLRA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR24_27_SETA (RW) */
#define RBA_REG_INTC_SSCIR24_27_SETA_POS                                   RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR24_27_SETA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_CLRD (RW) */
#define RBA_REG_INTC_SSCIR28_31_CLRD_POS                                   RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_SSCIR28_31_CLRD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_SETD (RW) */
#define RBA_REG_INTC_SSCIR28_31_SETD_POS                                   RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_SSCIR28_31_SETD_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_CLRC (RW) */
#define RBA_REG_INTC_SSCIR28_31_CLRC_POS                                   RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_SSCIR28_31_CLRC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_SETC (RW) */
#define RBA_REG_INTC_SSCIR28_31_SETC_POS                                   RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_SSCIR28_31_SETC_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_CLRB (RW) */
#define RBA_REG_INTC_SSCIR28_31_CLRB_POS                                   RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_SSCIR28_31_CLRB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_SETB (RW) */
#define RBA_REG_INTC_SSCIR28_31_SETB_POS                                   RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_SSCIR28_31_SETB_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_CLRA (RW) */
#define RBA_REG_INTC_SSCIR28_31_CLRA_POS                                   RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_SSCIR28_31_CLRA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_SSCIR28_31_SETA (RW) */
#define RBA_REG_INTC_SSCIR28_31_SETA_POS                                   RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_SSCIR28_31_SETA_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRIB (RW) */
#define RBA_REG_INTC_PSRx_PRIB_POS                                         RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_PSRx_PRIB_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_PSRx_SWTB (RW) */
#define RBA_REG_INTC_PSRx_SWTB_POS                                         RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_PSRx_SWTB_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRC_SELB (RW) */
#define RBA_REG_INTC_PSRx_PRC_SELB_POS                                     RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_PSRx_PRC_SELB_LEN                                     RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_PSRx_PRIA (RW) */
#define RBA_REG_INTC_PSRx_PRIA_POS                                         RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_PSRx_PRIA_LEN                                         RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_PSRx_SWTA (RW) */
#define RBA_REG_INTC_PSRx_SWTA_POS                                         RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_PSRx_SWTA_LEN                                         RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_PSRx_PRC_SELA (RW) */
#define RBA_REG_INTC_PSRx_PRC_SELA_POS                                     RBA_REG_INTC_UL(28)
#define RBA_REG_INTC_PSRx_PRC_SELA_LEN                                     RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_HSM_BCR_HVEN0 (RW) */
#define RBA_REG_INTC_HSM_BCR_HVEN0_POS                                     RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_BCR_HVEN0_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_BCR_HVEN1 (RW) */
#define RBA_REG_INTC_HSM_BCR_HVEN1_POS                                     RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_HSM_BCR_HVEN1_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_BCR_HVEN2 (RW) */
#define RBA_REG_INTC_HSM_BCR_HVEN2_POS                                     RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_BCR_HVEN2_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_BCR_HVEN3 (RW) */
#define RBA_REG_INTC_HSM_BCR_HVEN3_POS                                     RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_HSM_BCR_HVEN3_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_MPROT_MPROT (RW) */
#define RBA_REG_INTC_HSM_MPROT_MPROT_POS                                   RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_MPROT_MPROT_LEN                                   RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_MPROT_ID (RW) */
#define RBA_REG_INTC_HSM_MPROT_ID_POS                                      RBA_REG_INTC_UL(4)
#define RBA_REG_INTC_HSM_MPROT_ID_LEN                                      RBA_REG_INTC_UL(2)

/* RBA_REG_INTC_HSM_CPRx_PRI (RW) */
#define RBA_REG_INTC_HSM_CPRx_PRI_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_CPRx_PRI_LEN                                      RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_CPR0_PRI (RW) */
#define RBA_REG_INTC_HSM_CPR0_PRI_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_CPR0_PRI_LEN                                      RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_CPR1_PRI (RW) */
#define RBA_REG_INTC_HSM_CPR1_PRI_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_CPR1_PRI_LEN                                      RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_CPR2_PRI (RW) */
#define RBA_REG_INTC_HSM_CPR2_PRI_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_CPR2_PRI_LEN                                      RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_CPR3_PRI (RW) */
#define RBA_REG_INTC_HSM_CPR3_PRI_POS                                      RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_CPR3_PRI_LEN                                      RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_IACKRx_INTVEC (RW) */
#define RBA_REG_INTC_HSM_IACKRx_INTVEC_POS                                 RBA_REG_INTC_UL(2)
#define RBA_REG_INTC_HSM_IACKRx_INTVEC_LEN                                 RBA_REG_INTC_UL(10)

/* RBA_REG_INTC_HSM_IACKRx_VTBA (RW) */
#define RBA_REG_INTC_HSM_IACKRx_VTBA_POS                                   RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_HSM_IACKRx_VTBA_LEN                                   RBA_REG_INTC_UL(20)

/* RBA_REG_INTC_HSM_EOIRx_EOI (RW) */
#define RBA_REG_INTC_HSM_EOIRx_EOI_POS                                     RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_EOIRx_EOI_LEN                                     RBA_REG_INTC_UL(32)

/* RBA_REG_INTC_HSM_SSCIR0_3_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRD_POS                                 RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRD_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_SETD_POS                                 RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR0_3_SETD_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRC_POS                                 RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRC_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_SETC_POS                                 RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR0_3_SETC_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRB_POS                                 RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRB_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_SETB_POS                                 RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR0_3_SETB_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRA_POS                                 RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR0_3_CLRA_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR0_3_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR0_3_SETA_POS                                 RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR0_3_SETA_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRD_POS                                 RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRD_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_SETD_POS                                 RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR4_7_SETD_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRC_POS                                 RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRC_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_SETC_POS                                 RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR4_7_SETC_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRB_POS                                 RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRB_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_SETB_POS                                 RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR4_7_SETB_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRA_POS                                 RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR4_7_CLRA_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR4_7_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR4_7_SETA_POS                                 RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR4_7_SETA_LEN                                 RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRD_POS                                RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRD_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_SETD_POS                                RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR8_11_SETD_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRC_POS                                RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRC_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_SETC_POS                                RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR8_11_SETC_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRB_POS                                RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRB_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_SETB_POS                                RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR8_11_SETB_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRA_POS                                RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR8_11_CLRA_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR8_11_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR8_11_SETA_POS                                RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR8_11_SETA_LEN                                RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRD_POS                               RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_SETD_POS                               RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR12_15_SETD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRC_POS                               RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_SETC_POS                               RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR12_15_SETC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRB_POS                               RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_SETB_POS                               RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR12_15_SETB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRA_POS                               RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR12_15_CLRA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR12_15_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR12_15_SETA_POS                               RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR12_15_SETA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRD_POS                               RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_SETD_POS                               RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR16_19_SETD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRC_POS                               RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_SETC_POS                               RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR16_19_SETC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRB_POS                               RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_SETB_POS                               RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR16_19_SETB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRA_POS                               RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR16_19_CLRA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR16_19_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR16_19_SETA_POS                               RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR16_19_SETA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRD_POS                               RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_SETD_POS                               RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR20_23_SETD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRC_POS                               RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_SETC_POS                               RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR20_23_SETC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRB_POS                               RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_SETB_POS                               RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR20_23_SETB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRA_POS                               RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR20_23_CLRA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR20_23_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR20_23_SETA_POS                               RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR20_23_SETA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRD_POS                               RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_SETD_POS                               RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR24_27_SETD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRC_POS                               RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_SETC_POS                               RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR24_27_SETC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRB_POS                               RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_SETB_POS                               RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR24_27_SETB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRA_POS                               RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR24_27_CLRA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR24_27_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR24_27_SETA_POS                               RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR24_27_SETA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_CLRD (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRD_POS                               RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_SETD (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_SETD_POS                               RBA_REG_INTC_UL(1)
#define RBA_REG_INTC_HSM_SSCIR28_31_SETD_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_CLRC (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRC_POS                               RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_SETC (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_SETC_POS                               RBA_REG_INTC_UL(9)
#define RBA_REG_INTC_HSM_SSCIR28_31_SETC_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_CLRB (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRB_POS                               RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_SETB (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_SETB_POS                               RBA_REG_INTC_UL(17)
#define RBA_REG_INTC_HSM_SSCIR28_31_SETB_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_CLRA (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRA_POS                               RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_SSCIR28_31_CLRA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_SSCIR28_31_SETA (RW) */
#define RBA_REG_INTC_HSM_SSCIR28_31_SETA_POS                               RBA_REG_INTC_UL(25)
#define RBA_REG_INTC_HSM_SSCIR28_31_SETA_LEN                               RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_PSRx_PRIB (RW) */
#define RBA_REG_INTC_HSM_PSRx_PRIB_POS                                     RBA_REG_INTC_UL(0)
#define RBA_REG_INTC_HSM_PSRx_PRIB_LEN                                     RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_PSRx_SWTB (RW) */
#define RBA_REG_INTC_HSM_PSRx_SWTB_POS                                     RBA_REG_INTC_UL(8)
#define RBA_REG_INTC_HSM_PSRx_SWTB_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_PSRx_PRC_SELB (RW) */
#define RBA_REG_INTC_HSM_PSRx_PRC_SELB_POS                                 RBA_REG_INTC_UL(12)
#define RBA_REG_INTC_HSM_PSRx_PRC_SELB_LEN                                 RBA_REG_INTC_UL(4)

/* RBA_REG_INTC_HSM_PSRx_PRIA (RW) */
#define RBA_REG_INTC_HSM_PSRx_PRIA_POS                                     RBA_REG_INTC_UL(16)
#define RBA_REG_INTC_HSM_PSRx_PRIA_LEN                                     RBA_REG_INTC_UL(6)

/* RBA_REG_INTC_HSM_PSRx_SWTA (RW) */
#define RBA_REG_INTC_HSM_PSRx_SWTA_POS                                     RBA_REG_INTC_UL(24)
#define RBA_REG_INTC_HSM_PSRx_SWTA_LEN                                     RBA_REG_INTC_UL(1)

/* RBA_REG_INTC_HSM_PSRx_PRC_SELA (RW) */
#define RBA_REG_INTC_HSM_PSRx_PRC_SELA_POS                                 RBA_REG_INTC_UL(28)
#define RBA_REG_INTC_HSM_PSRx_PRC_SELA_LEN                                 RBA_REG_INTC_UL(4)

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
