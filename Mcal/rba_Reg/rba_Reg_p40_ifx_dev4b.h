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

 #ifndef RBA_P40_IFX_DEV4B_H
 #define RBA_P40_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_P40_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module P40 on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 RESERVED4[2];                                    //[0xF003E000...0xF003E007] : reserved space
    volatile uint32 ID;                                              //[0xF003E008] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003E00C...0xF003E00F] : reserved space
    volatile uint32 IOCR0;                                           //[0xF003E010] : Port 40 Input/Output Control Register 0
    volatile uint32 IOCR4;                                           //[0xF003E014] : Port 40 Input/Output Control Register 4
    volatile uint32 IOCR8;                                           //[0xF003E018] : Port 40 Input/Output Control Register 8
    volatile uint32 IOCR12;                                          //[0xF003E01C] : Port 40 Input/Output Control Register 12
    volatile uint32 RESERVED1[1];                                    //[0xF003E020...0xF003E023] : reserved space
    volatile uint32 IN;                                              //[0xF003E024] : Port 40 Input Register
    volatile uint32 RESERVED2[14];                                   //[0xF003E028...0xF003E05F] : reserved space
    volatile uint32 PDISC;                                           //[0xF003E060] : Port 40 Pin Function Decision Control Register
    volatile uint32 PCSR;                                            //[0xF003E064] : Port 40 Pin Controller Select Register
    volatile uint32 RESERVED3[36];                                   //[0xF003E068...0xF003E0F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF003E0F8] : Port 40 Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF003E0FC] : Port 40 Access Enable Register 0
} rba_Reg_P40_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_P40_tst P40              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_P40_ID_MODREV (R) */
#define RBA_REG_P40_ID_MODREV_POS                                          RBA_REG_P40_UL(0)
#define RBA_REG_P40_ID_MODREV_LEN                                          RBA_REG_P40_UL(8)

/* RBA_REG_P40_ID_MODTYPE (R) */
#define RBA_REG_P40_ID_MODTYPE_POS                                         RBA_REG_P40_UL(8)
#define RBA_REG_P40_ID_MODTYPE_LEN                                         RBA_REG_P40_UL(8)

/* RBA_REG_P40_ID_MODNUMBER (R) */
#define RBA_REG_P40_ID_MODNUMBER_POS                                       RBA_REG_P40_UL(16)
#define RBA_REG_P40_ID_MODNUMBER_LEN                                       RBA_REG_P40_UL(16)

/* RBA_REG_P40_IOCR0_PC0 (RW) */
#define RBA_REG_P40_IOCR0_PC0_POS                                          RBA_REG_P40_UL(3)
#define RBA_REG_P40_IOCR0_PC0_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR0_PC1 (RW) */
#define RBA_REG_P40_IOCR0_PC1_POS                                          RBA_REG_P40_UL(11)
#define RBA_REG_P40_IOCR0_PC1_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR0_PC2 (RW) */
#define RBA_REG_P40_IOCR0_PC2_POS                                          RBA_REG_P40_UL(19)
#define RBA_REG_P40_IOCR0_PC2_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR0_PC3 (RW) */
#define RBA_REG_P40_IOCR0_PC3_POS                                          RBA_REG_P40_UL(27)
#define RBA_REG_P40_IOCR0_PC3_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR4_PC4 (RW) */
#define RBA_REG_P40_IOCR4_PC4_POS                                          RBA_REG_P40_UL(3)
#define RBA_REG_P40_IOCR4_PC4_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR4_PC5 (RW) */
#define RBA_REG_P40_IOCR4_PC5_POS                                          RBA_REG_P40_UL(11)
#define RBA_REG_P40_IOCR4_PC5_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR4_PC6 (RW) */
#define RBA_REG_P40_IOCR4_PC6_POS                                          RBA_REG_P40_UL(19)
#define RBA_REG_P40_IOCR4_PC6_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR4_PC7 (RW) */
#define RBA_REG_P40_IOCR4_PC7_POS                                          RBA_REG_P40_UL(27)
#define RBA_REG_P40_IOCR4_PC7_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR8_PC8 (RW) */
#define RBA_REG_P40_IOCR8_PC8_POS                                          RBA_REG_P40_UL(3)
#define RBA_REG_P40_IOCR8_PC8_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR8_PC9 (RW) */
#define RBA_REG_P40_IOCR8_PC9_POS                                          RBA_REG_P40_UL(11)
#define RBA_REG_P40_IOCR8_PC9_LEN                                          RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR8_PC10 (RW) */
#define RBA_REG_P40_IOCR8_PC10_POS                                         RBA_REG_P40_UL(19)
#define RBA_REG_P40_IOCR8_PC10_LEN                                         RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR8_PC11 (RW) */
#define RBA_REG_P40_IOCR8_PC11_POS                                         RBA_REG_P40_UL(27)
#define RBA_REG_P40_IOCR8_PC11_LEN                                         RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR12_PC12 (RW) */
#define RBA_REG_P40_IOCR12_PC12_POS                                        RBA_REG_P40_UL(3)
#define RBA_REG_P40_IOCR12_PC12_LEN                                        RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR12_PC13 (RW) */
#define RBA_REG_P40_IOCR12_PC13_POS                                        RBA_REG_P40_UL(11)
#define RBA_REG_P40_IOCR12_PC13_LEN                                        RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR12_PC14 (RW) */
#define RBA_REG_P40_IOCR12_PC14_POS                                        RBA_REG_P40_UL(19)
#define RBA_REG_P40_IOCR12_PC14_LEN                                        RBA_REG_P40_UL(5)

/* RBA_REG_P40_IOCR12_PC15 (RW) */
#define RBA_REG_P40_IOCR12_PC15_POS                                        RBA_REG_P40_UL(27)
#define RBA_REG_P40_IOCR12_PC15_LEN                                        RBA_REG_P40_UL(5)

/* RBA_REG_P40_IN_P0 (RH) */
#define RBA_REG_P40_IN_P0_POS                                              RBA_REG_P40_UL(0)
#define RBA_REG_P40_IN_P0_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P1 (RH) */
#define RBA_REG_P40_IN_P1_POS                                              RBA_REG_P40_UL(1)
#define RBA_REG_P40_IN_P1_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P2 (RH) */
#define RBA_REG_P40_IN_P2_POS                                              RBA_REG_P40_UL(2)
#define RBA_REG_P40_IN_P2_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P3 (RH) */
#define RBA_REG_P40_IN_P3_POS                                              RBA_REG_P40_UL(3)
#define RBA_REG_P40_IN_P3_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P4 (RH) */
#define RBA_REG_P40_IN_P4_POS                                              RBA_REG_P40_UL(4)
#define RBA_REG_P40_IN_P4_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P5 (RH) */
#define RBA_REG_P40_IN_P5_POS                                              RBA_REG_P40_UL(5)
#define RBA_REG_P40_IN_P5_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P6 (RH) */
#define RBA_REG_P40_IN_P6_POS                                              RBA_REG_P40_UL(6)
#define RBA_REG_P40_IN_P6_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P7 (RH) */
#define RBA_REG_P40_IN_P7_POS                                              RBA_REG_P40_UL(7)
#define RBA_REG_P40_IN_P7_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P8 (RH) */
#define RBA_REG_P40_IN_P8_POS                                              RBA_REG_P40_UL(8)
#define RBA_REG_P40_IN_P8_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P9 (RH) */
#define RBA_REG_P40_IN_P9_POS                                              RBA_REG_P40_UL(9)
#define RBA_REG_P40_IN_P9_LEN                                              RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P10 (RH) */
#define RBA_REG_P40_IN_P10_POS                                             RBA_REG_P40_UL(10)
#define RBA_REG_P40_IN_P10_LEN                                             RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P11 (RH) */
#define RBA_REG_P40_IN_P11_POS                                             RBA_REG_P40_UL(11)
#define RBA_REG_P40_IN_P11_LEN                                             RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P12 (RH) */
#define RBA_REG_P40_IN_P12_POS                                             RBA_REG_P40_UL(12)
#define RBA_REG_P40_IN_P12_LEN                                             RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P13 (RH) */
#define RBA_REG_P40_IN_P13_POS                                             RBA_REG_P40_UL(13)
#define RBA_REG_P40_IN_P13_LEN                                             RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P14 (RH) */
#define RBA_REG_P40_IN_P14_POS                                             RBA_REG_P40_UL(14)
#define RBA_REG_P40_IN_P14_LEN                                             RBA_REG_P40_UL(1)

/* RBA_REG_P40_IN_P15 (RH) */
#define RBA_REG_P40_IN_P15_POS                                             RBA_REG_P40_UL(15)
#define RBA_REG_P40_IN_P15_LEN                                             RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS0 (RW) */
#define RBA_REG_P40_PDISC_PDIS0_POS                                        RBA_REG_P40_UL(0)
#define RBA_REG_P40_PDISC_PDIS0_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS1 (RW) */
#define RBA_REG_P40_PDISC_PDIS1_POS                                        RBA_REG_P40_UL(1)
#define RBA_REG_P40_PDISC_PDIS1_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS2 (RW) */
#define RBA_REG_P40_PDISC_PDIS2_POS                                        RBA_REG_P40_UL(2)
#define RBA_REG_P40_PDISC_PDIS2_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS3 (RW) */
#define RBA_REG_P40_PDISC_PDIS3_POS                                        RBA_REG_P40_UL(3)
#define RBA_REG_P40_PDISC_PDIS3_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS4 (RW) */
#define RBA_REG_P40_PDISC_PDIS4_POS                                        RBA_REG_P40_UL(4)
#define RBA_REG_P40_PDISC_PDIS4_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS5 (RW) */
#define RBA_REG_P40_PDISC_PDIS5_POS                                        RBA_REG_P40_UL(5)
#define RBA_REG_P40_PDISC_PDIS5_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS6 (RW) */
#define RBA_REG_P40_PDISC_PDIS6_POS                                        RBA_REG_P40_UL(6)
#define RBA_REG_P40_PDISC_PDIS6_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS7 (RW) */
#define RBA_REG_P40_PDISC_PDIS7_POS                                        RBA_REG_P40_UL(7)
#define RBA_REG_P40_PDISC_PDIS7_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS8 (RW) */
#define RBA_REG_P40_PDISC_PDIS8_POS                                        RBA_REG_P40_UL(8)
#define RBA_REG_P40_PDISC_PDIS8_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS9 (RW) */
#define RBA_REG_P40_PDISC_PDIS9_POS                                        RBA_REG_P40_UL(9)
#define RBA_REG_P40_PDISC_PDIS9_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS10 (RW) */
#define RBA_REG_P40_PDISC_PDIS10_POS                                       RBA_REG_P40_UL(10)
#define RBA_REG_P40_PDISC_PDIS10_LEN                                       RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS11 (RW) */
#define RBA_REG_P40_PDISC_PDIS11_POS                                       RBA_REG_P40_UL(11)
#define RBA_REG_P40_PDISC_PDIS11_LEN                                       RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS12 (RW) */
#define RBA_REG_P40_PDISC_PDIS12_POS                                       RBA_REG_P40_UL(12)
#define RBA_REG_P40_PDISC_PDIS12_LEN                                       RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS13 (RW) */
#define RBA_REG_P40_PDISC_PDIS13_POS                                       RBA_REG_P40_UL(13)
#define RBA_REG_P40_PDISC_PDIS13_LEN                                       RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS14 (RW) */
#define RBA_REG_P40_PDISC_PDIS14_POS                                       RBA_REG_P40_UL(14)
#define RBA_REG_P40_PDISC_PDIS14_LEN                                       RBA_REG_P40_UL(1)

/* RBA_REG_P40_PDISC_PDIS15 (RW) */
#define RBA_REG_P40_PDISC_PDIS15_POS                                       RBA_REG_P40_UL(15)
#define RBA_REG_P40_PDISC_PDIS15_LEN                                       RBA_REG_P40_UL(1)

/* RBA_REG_P40_PCSR_SEL1 (RW) */
#define RBA_REG_P40_PCSR_SEL1_POS                                          RBA_REG_P40_UL(1)
#define RBA_REG_P40_PCSR_SEL1_LEN                                          RBA_REG_P40_UL(1)

/* RBA_REG_P40_PCSR_SEL2 (RW) */
#define RBA_REG_P40_PCSR_SEL2_POS                                          RBA_REG_P40_UL(2)
#define RBA_REG_P40_PCSR_SEL2_LEN                                          RBA_REG_P40_UL(1)

/* RBA_REG_P40_PCSR_SEL3 (RW) */
#define RBA_REG_P40_PCSR_SEL3_POS                                          RBA_REG_P40_UL(3)
#define RBA_REG_P40_PCSR_SEL3_LEN                                          RBA_REG_P40_UL(1)

/* RBA_REG_P40_PCSR_SEL5 (RW) */
#define RBA_REG_P40_PCSR_SEL5_POS                                          RBA_REG_P40_UL(5)
#define RBA_REG_P40_PCSR_SEL5_LEN                                          RBA_REG_P40_UL(1)

/* RBA_REG_P40_PCSR_LCK (RH) */
#define RBA_REG_P40_PCSR_LCK_POS                                           RBA_REG_P40_UL(31)
#define RBA_REG_P40_PCSR_LCK_LEN                                           RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN0 (RW) */
#define RBA_REG_P40_ACCEN0_EN0_POS                                         RBA_REG_P40_UL(0)
#define RBA_REG_P40_ACCEN0_EN0_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN1 (RW) */
#define RBA_REG_P40_ACCEN0_EN1_POS                                         RBA_REG_P40_UL(1)
#define RBA_REG_P40_ACCEN0_EN1_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN2 (RW) */
#define RBA_REG_P40_ACCEN0_EN2_POS                                         RBA_REG_P40_UL(2)
#define RBA_REG_P40_ACCEN0_EN2_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN3 (RW) */
#define RBA_REG_P40_ACCEN0_EN3_POS                                         RBA_REG_P40_UL(3)
#define RBA_REG_P40_ACCEN0_EN3_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN4 (RW) */
#define RBA_REG_P40_ACCEN0_EN4_POS                                         RBA_REG_P40_UL(4)
#define RBA_REG_P40_ACCEN0_EN4_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN5 (RW) */
#define RBA_REG_P40_ACCEN0_EN5_POS                                         RBA_REG_P40_UL(5)
#define RBA_REG_P40_ACCEN0_EN5_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN6 (RW) */
#define RBA_REG_P40_ACCEN0_EN6_POS                                         RBA_REG_P40_UL(6)
#define RBA_REG_P40_ACCEN0_EN6_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN7 (RW) */
#define RBA_REG_P40_ACCEN0_EN7_POS                                         RBA_REG_P40_UL(7)
#define RBA_REG_P40_ACCEN0_EN7_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN8 (RW) */
#define RBA_REG_P40_ACCEN0_EN8_POS                                         RBA_REG_P40_UL(8)
#define RBA_REG_P40_ACCEN0_EN8_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN9 (RW) */
#define RBA_REG_P40_ACCEN0_EN9_POS                                         RBA_REG_P40_UL(9)
#define RBA_REG_P40_ACCEN0_EN9_LEN                                         RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN10 (RW) */
#define RBA_REG_P40_ACCEN0_EN10_POS                                        RBA_REG_P40_UL(10)
#define RBA_REG_P40_ACCEN0_EN10_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN11 (RW) */
#define RBA_REG_P40_ACCEN0_EN11_POS                                        RBA_REG_P40_UL(11)
#define RBA_REG_P40_ACCEN0_EN11_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN12 (RW) */
#define RBA_REG_P40_ACCEN0_EN12_POS                                        RBA_REG_P40_UL(12)
#define RBA_REG_P40_ACCEN0_EN12_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN13 (RW) */
#define RBA_REG_P40_ACCEN0_EN13_POS                                        RBA_REG_P40_UL(13)
#define RBA_REG_P40_ACCEN0_EN13_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN14 (RW) */
#define RBA_REG_P40_ACCEN0_EN14_POS                                        RBA_REG_P40_UL(14)
#define RBA_REG_P40_ACCEN0_EN14_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN15 (RW) */
#define RBA_REG_P40_ACCEN0_EN15_POS                                        RBA_REG_P40_UL(15)
#define RBA_REG_P40_ACCEN0_EN15_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN16 (RW) */
#define RBA_REG_P40_ACCEN0_EN16_POS                                        RBA_REG_P40_UL(16)
#define RBA_REG_P40_ACCEN0_EN16_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN17 (RW) */
#define RBA_REG_P40_ACCEN0_EN17_POS                                        RBA_REG_P40_UL(17)
#define RBA_REG_P40_ACCEN0_EN17_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN18 (RW) */
#define RBA_REG_P40_ACCEN0_EN18_POS                                        RBA_REG_P40_UL(18)
#define RBA_REG_P40_ACCEN0_EN18_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN19 (RW) */
#define RBA_REG_P40_ACCEN0_EN19_POS                                        RBA_REG_P40_UL(19)
#define RBA_REG_P40_ACCEN0_EN19_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN20 (RW) */
#define RBA_REG_P40_ACCEN0_EN20_POS                                        RBA_REG_P40_UL(20)
#define RBA_REG_P40_ACCEN0_EN20_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN21 (RW) */
#define RBA_REG_P40_ACCEN0_EN21_POS                                        RBA_REG_P40_UL(21)
#define RBA_REG_P40_ACCEN0_EN21_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN22 (RW) */
#define RBA_REG_P40_ACCEN0_EN22_POS                                        RBA_REG_P40_UL(22)
#define RBA_REG_P40_ACCEN0_EN22_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN23 (RW) */
#define RBA_REG_P40_ACCEN0_EN23_POS                                        RBA_REG_P40_UL(23)
#define RBA_REG_P40_ACCEN0_EN23_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN24 (RW) */
#define RBA_REG_P40_ACCEN0_EN24_POS                                        RBA_REG_P40_UL(24)
#define RBA_REG_P40_ACCEN0_EN24_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN25 (RW) */
#define RBA_REG_P40_ACCEN0_EN25_POS                                        RBA_REG_P40_UL(25)
#define RBA_REG_P40_ACCEN0_EN25_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN26 (RW) */
#define RBA_REG_P40_ACCEN0_EN26_POS                                        RBA_REG_P40_UL(26)
#define RBA_REG_P40_ACCEN0_EN26_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN27 (RW) */
#define RBA_REG_P40_ACCEN0_EN27_POS                                        RBA_REG_P40_UL(27)
#define RBA_REG_P40_ACCEN0_EN27_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN28 (RW) */
#define RBA_REG_P40_ACCEN0_EN28_POS                                        RBA_REG_P40_UL(28)
#define RBA_REG_P40_ACCEN0_EN28_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN29 (RW) */
#define RBA_REG_P40_ACCEN0_EN29_POS                                        RBA_REG_P40_UL(29)
#define RBA_REG_P40_ACCEN0_EN29_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN30 (RW) */
#define RBA_REG_P40_ACCEN0_EN30_POS                                        RBA_REG_P40_UL(30)
#define RBA_REG_P40_ACCEN0_EN30_LEN                                        RBA_REG_P40_UL(1)

/* RBA_REG_P40_ACCEN0_EN31 (RW) */
#define RBA_REG_P40_ACCEN0_EN31_POS                                        RBA_REG_P40_UL(31)
#define RBA_REG_P40_ACCEN0_EN31_LEN                                        RBA_REG_P40_UL(1)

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
