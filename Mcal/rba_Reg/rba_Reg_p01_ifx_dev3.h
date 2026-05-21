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

#ifndef RBA_P01_IFX_DEV3_H
#define RBA_P01_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/*ul suffix in C context */

#define RBA_REG_P01_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module P01 on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 OUT;                                             //[0xF003A100] : Port 01 Output Register
    volatile uint32 OMR;                                             //[0xF003A104] : Port 01 Output Modification Register
    volatile uint32 ID;                                              //[0xF003A108] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003A10C...0xF003A10F] : reserved space
    volatile uint32 IOCR0;                                           //[0xF003A110] : Port 01 Input/Output Control Register 0
    volatile uint32 IOCR4;                                           //[0xF003A114] : Port 01 Input/Output Control Register 4
    volatile uint32 RESERVED1[3];                                    //[0xF003A118...0xF003A123] : reserved space
    volatile uint32 IN;                                              //[0xF003A124] : Port 01 Input Register
    volatile uint32 RESERVED2[6];                                    //[0xF003A128...0xF003A13F] : reserved space
    volatile uint32 PDR0;                                            //[0xF003A140] : Port 01 Pad Driver Mode 0 Register
    volatile uint32 RESERVED3[3];                                    //[0xF003A144...0xF003A14F] : reserved space
    volatile uint32 ESR;                                             //[0xF003A150] : Port 01 Emergency Stop Register
    volatile uint32 RESERVED4[7];                                    //[0xF003A154...0xF003A16F] : reserved space
    volatile uint32 OMSR0;                                           //[0xF003A170] : Port 01 Output Modification Set Register 0
    volatile uint32 OMSR4;                                           //[0xF003A174] : Port 01 Output Modification Set Register 4
    volatile uint32 RESERVED5[2];                                    //[0xF003A178...0xF003A17F] : reserved space
    volatile uint32 OMCR0;                                           //[0xF003A180] : Port 01 Output Modification Clear Register 0
    volatile uint32 OMCR4;                                           //[0xF003A184] : Port 01 Output Modification Clear Register 4
    volatile uint32 RESERVED6[2];                                    //[0xF003A188...0xF003A18F] : reserved space
    volatile uint32 OMSR;                                            //[0xF003A190] : Port 01 Output Modification Set Register
    volatile uint32 OMCR;                                            //[0xF003A194] : Port 01 Output Modification Clear Register
    volatile uint32 RESERVED7[24];                                   //[0xF003A198...0xF003A1F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF003A1F8] : Port 01 Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF003A1FC] : Port 01 Access Enable Register 0
} rba_Reg_P01_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_P01_tst P01              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_P01_OUT_P0 (rwh) */
#define RBA_REG_P01_OUT_P0_POS                                             RBA_REG_P01_UL(0)
#define RBA_REG_P01_OUT_P0_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P1 (rwh) */
#define RBA_REG_P01_OUT_P1_POS                                             RBA_REG_P01_UL(1)
#define RBA_REG_P01_OUT_P1_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P2 (rwh) */
#define RBA_REG_P01_OUT_P2_POS                                             RBA_REG_P01_UL(2)
#define RBA_REG_P01_OUT_P2_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P3 (rwh) */
#define RBA_REG_P01_OUT_P3_POS                                             RBA_REG_P01_UL(3)
#define RBA_REG_P01_OUT_P3_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P4 (rwh) */
#define RBA_REG_P01_OUT_P4_POS                                             RBA_REG_P01_UL(4)
#define RBA_REG_P01_OUT_P4_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P5 (rwh) */
#define RBA_REG_P01_OUT_P5_POS                                             RBA_REG_P01_UL(5)
#define RBA_REG_P01_OUT_P5_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P6 (rwh) */
#define RBA_REG_P01_OUT_P6_POS                                             RBA_REG_P01_UL(6)
#define RBA_REG_P01_OUT_P6_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P7 (rwh) */
#define RBA_REG_P01_OUT_P7_POS                                             RBA_REG_P01_UL(7)
#define RBA_REG_P01_OUT_P7_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P8 (rwh) */
#define RBA_REG_P01_OUT_P8_POS                                             RBA_REG_P01_UL(8)
#define RBA_REG_P01_OUT_P8_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P9 (rwh) */
#define RBA_REG_P01_OUT_P9_POS                                             RBA_REG_P01_UL(9)
#define RBA_REG_P01_OUT_P9_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P10 (rwh) */
#define RBA_REG_P01_OUT_P10_POS                                            RBA_REG_P01_UL(10)
#define RBA_REG_P01_OUT_P10_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P11 (rwh) */
#define RBA_REG_P01_OUT_P11_POS                                            RBA_REG_P01_UL(11)
#define RBA_REG_P01_OUT_P11_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P12 (rwh) */
#define RBA_REG_P01_OUT_P12_POS                                            RBA_REG_P01_UL(12)
#define RBA_REG_P01_OUT_P12_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P13 (rwh) */
#define RBA_REG_P01_OUT_P13_POS                                            RBA_REG_P01_UL(13)
#define RBA_REG_P01_OUT_P13_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P14 (rwh) */
#define RBA_REG_P01_OUT_P14_POS                                            RBA_REG_P01_UL(14)
#define RBA_REG_P01_OUT_P14_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_OUT_P15 (rwh) */
#define RBA_REG_P01_OUT_P15_POS                                            RBA_REG_P01_UL(15)
#define RBA_REG_P01_OUT_P15_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ID_MODREV (r) */
#define RBA_REG_P01_ID_MODREV_POS                                          RBA_REG_P01_UL(0)
#define RBA_REG_P01_ID_MODREV_LEN                                          RBA_REG_P01_UL(8)

/* RBA_REG_P01_ID_MODTYPE (r) */
#define RBA_REG_P01_ID_MODTYPE_POS                                         RBA_REG_P01_UL(8)
#define RBA_REG_P01_ID_MODTYPE_LEN                                         RBA_REG_P01_UL(8)

/* RBA_REG_P01_ID_MODNUMBER (r) */
#define RBA_REG_P01_ID_MODNUMBER_POS                                       RBA_REG_P01_UL(16)
#define RBA_REG_P01_ID_MODNUMBER_LEN                                       RBA_REG_P01_UL(16)

/* RBA_REG_P01_IOCR0_PC3 (rw) */
#define RBA_REG_P01_IOCR0_PC3_POS                                          RBA_REG_P01_UL(27)
#define RBA_REG_P01_IOCR0_PC3_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR0_PC0 (rw) */
#define RBA_REG_P01_IOCR0_PC0_POS                                          RBA_REG_P01_UL(3)
#define RBA_REG_P01_IOCR0_PC0_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR0_PC1 (rw) */
#define RBA_REG_P01_IOCR0_PC1_POS                                          RBA_REG_P01_UL(11)
#define RBA_REG_P01_IOCR0_PC1_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR0_PC2 (rw) */
#define RBA_REG_P01_IOCR0_PC2_POS                                          RBA_REG_P01_UL(19)
#define RBA_REG_P01_IOCR0_PC2_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR4_PC4 (rw) */
#define RBA_REG_P01_IOCR4_PC4_POS                                          RBA_REG_P01_UL(3)
#define RBA_REG_P01_IOCR4_PC4_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR4_PC5 (rw) */
#define RBA_REG_P01_IOCR4_PC5_POS                                          RBA_REG_P01_UL(11)
#define RBA_REG_P01_IOCR4_PC5_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR4_PC6 (rw) */
#define RBA_REG_P01_IOCR4_PC6_POS                                          RBA_REG_P01_UL(19)
#define RBA_REG_P01_IOCR4_PC6_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IOCR4_PC7 (rw) */
#define RBA_REG_P01_IOCR4_PC7_POS                                          RBA_REG_P01_UL(27)
#define RBA_REG_P01_IOCR4_PC7_LEN                                          RBA_REG_P01_UL(5)

/* RBA_REG_P01_IN_P0 (rh) */
#define RBA_REG_P01_IN_P0_POS                                              RBA_REG_P01_UL(0)
#define RBA_REG_P01_IN_P0_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P1 (rh) */
#define RBA_REG_P01_IN_P1_POS                                              RBA_REG_P01_UL(1)
#define RBA_REG_P01_IN_P1_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P2 (rh) */
#define RBA_REG_P01_IN_P2_POS                                              RBA_REG_P01_UL(2)
#define RBA_REG_P01_IN_P2_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P3 (rh) */
#define RBA_REG_P01_IN_P3_POS                                              RBA_REG_P01_UL(3)
#define RBA_REG_P01_IN_P3_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P4 (rh) */
#define RBA_REG_P01_IN_P4_POS                                              RBA_REG_P01_UL(4)
#define RBA_REG_P01_IN_P4_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P5 (rh) */
#define RBA_REG_P01_IN_P5_POS                                              RBA_REG_P01_UL(5)
#define RBA_REG_P01_IN_P5_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P6 (rh) */
#define RBA_REG_P01_IN_P6_POS                                              RBA_REG_P01_UL(6)
#define RBA_REG_P01_IN_P6_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P7 (rh) */
#define RBA_REG_P01_IN_P7_POS                                              RBA_REG_P01_UL(7)
#define RBA_REG_P01_IN_P7_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P8 (rh) */
#define RBA_REG_P01_IN_P8_POS                                              RBA_REG_P01_UL(8)
#define RBA_REG_P01_IN_P8_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P9 (rh) */
#define RBA_REG_P01_IN_P9_POS                                              RBA_REG_P01_UL(9)
#define RBA_REG_P01_IN_P9_LEN                                              RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P10 (rh) */
#define RBA_REG_P01_IN_P10_POS                                             RBA_REG_P01_UL(10)
#define RBA_REG_P01_IN_P10_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P11 (rh) */
#define RBA_REG_P01_IN_P11_POS                                             RBA_REG_P01_UL(11)
#define RBA_REG_P01_IN_P11_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P12 (rh) */
#define RBA_REG_P01_IN_P12_POS                                             RBA_REG_P01_UL(12)
#define RBA_REG_P01_IN_P12_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P13 (rh) */
#define RBA_REG_P01_IN_P13_POS                                             RBA_REG_P01_UL(13)
#define RBA_REG_P01_IN_P13_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P14 (rh) */
#define RBA_REG_P01_IN_P14_POS                                             RBA_REG_P01_UL(14)
#define RBA_REG_P01_IN_P14_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_IN_P15 (rh) */
#define RBA_REG_P01_IN_P15_POS                                             RBA_REG_P01_UL(15)
#define RBA_REG_P01_IN_P15_LEN                                             RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PD3 (rw) */
#define RBA_REG_P01_PDR0_PD3_POS                                           RBA_REG_P01_UL(12)
#define RBA_REG_P01_PDR0_PD3_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PD4 (rw) */
#define RBA_REG_P01_PDR0_PD4_POS                                           RBA_REG_P01_UL(16)
#define RBA_REG_P01_PDR0_PD4_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PD5 (rw) */
#define RBA_REG_P01_PDR0_PD5_POS                                           RBA_REG_P01_UL(20)
#define RBA_REG_P01_PDR0_PD5_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PD6 (rw) */
#define RBA_REG_P01_PDR0_PD6_POS                                           RBA_REG_P01_UL(24)
#define RBA_REG_P01_PDR0_PD6_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PD7 (rw) */
#define RBA_REG_P01_PDR0_PD7_POS                                           RBA_REG_P01_UL(28)
#define RBA_REG_P01_PDR0_PD7_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PL3 (rw) */
#define RBA_REG_P01_PDR0_PL3_POS                                           RBA_REG_P01_UL(15)
#define RBA_REG_P01_PDR0_PL3_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PL4 (rw) */
#define RBA_REG_P01_PDR0_PL4_POS                                           RBA_REG_P01_UL(19)
#define RBA_REG_P01_PDR0_PL4_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PL5 (rw) */
#define RBA_REG_P01_PDR0_PL5_POS                                           RBA_REG_P01_UL(23)
#define RBA_REG_P01_PDR0_PL5_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PL6 (rw) */
#define RBA_REG_P01_PDR0_PL6_POS                                           RBA_REG_P01_UL(27)
#define RBA_REG_P01_PDR0_PL6_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PL7 (rw) */
#define RBA_REG_P01_PDR0_PL7_POS                                           RBA_REG_P01_UL(31)
#define RBA_REG_P01_PDR0_PL7_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PD0 (rw) */
#define RBA_REG_P01_PDR0_PD0_POS                                           RBA_REG_P01_UL(0)
#define RBA_REG_P01_PDR0_PD0_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PD1 (rw) */
#define RBA_REG_P01_PDR0_PD1_POS                                           RBA_REG_P01_UL(4)
#define RBA_REG_P01_PDR0_PD1_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PD2 (rw) */
#define RBA_REG_P01_PDR0_PD2_POS                                           RBA_REG_P01_UL(8)
#define RBA_REG_P01_PDR0_PD2_LEN                                           RBA_REG_P01_UL(3)

/* RBA_REG_P01_PDR0_PL0 (rw) */
#define RBA_REG_P01_PDR0_PL0_POS                                           RBA_REG_P01_UL(3)
#define RBA_REG_P01_PDR0_PL0_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PL1 (rw) */
#define RBA_REG_P01_PDR0_PL1_POS                                           RBA_REG_P01_UL(7)
#define RBA_REG_P01_PDR0_PL1_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_PDR0_PL2 (rw) */
#define RBA_REG_P01_PDR0_PL2_POS                                           RBA_REG_P01_UL(11)
#define RBA_REG_P01_PDR0_PL2_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN0 (rw) */
#define RBA_REG_P01_ESR_EN0_POS                                            RBA_REG_P01_UL(0)
#define RBA_REG_P01_ESR_EN0_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN1 (rw) */
#define RBA_REG_P01_ESR_EN1_POS                                            RBA_REG_P01_UL(1)
#define RBA_REG_P01_ESR_EN1_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN2 (rw) */
#define RBA_REG_P01_ESR_EN2_POS                                            RBA_REG_P01_UL(2)
#define RBA_REG_P01_ESR_EN2_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN3 (rw) */
#define RBA_REG_P01_ESR_EN3_POS                                            RBA_REG_P01_UL(3)
#define RBA_REG_P01_ESR_EN3_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN4 (rw) */
#define RBA_REG_P01_ESR_EN4_POS                                            RBA_REG_P01_UL(4)
#define RBA_REG_P01_ESR_EN4_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN5 (rw) */
#define RBA_REG_P01_ESR_EN5_POS                                            RBA_REG_P01_UL(5)
#define RBA_REG_P01_ESR_EN5_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN6 (rw) */
#define RBA_REG_P01_ESR_EN6_POS                                            RBA_REG_P01_UL(6)
#define RBA_REG_P01_ESR_EN6_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN7 (rw) */
#define RBA_REG_P01_ESR_EN7_POS                                            RBA_REG_P01_UL(7)
#define RBA_REG_P01_ESR_EN7_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN8 (rw) */
#define RBA_REG_P01_ESR_EN8_POS                                            RBA_REG_P01_UL(8)
#define RBA_REG_P01_ESR_EN8_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN9 (rw) */
#define RBA_REG_P01_ESR_EN9_POS                                            RBA_REG_P01_UL(9)
#define RBA_REG_P01_ESR_EN9_LEN                                            RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN10 (rw) */
#define RBA_REG_P01_ESR_EN10_POS                                           RBA_REG_P01_UL(10)
#define RBA_REG_P01_ESR_EN10_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN11 (rw) */
#define RBA_REG_P01_ESR_EN11_POS                                           RBA_REG_P01_UL(11)
#define RBA_REG_P01_ESR_EN11_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN12 (rw) */
#define RBA_REG_P01_ESR_EN12_POS                                           RBA_REG_P01_UL(12)
#define RBA_REG_P01_ESR_EN12_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN13 (rw) */
#define RBA_REG_P01_ESR_EN13_POS                                           RBA_REG_P01_UL(13)
#define RBA_REG_P01_ESR_EN13_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN14 (rw) */
#define RBA_REG_P01_ESR_EN14_POS                                           RBA_REG_P01_UL(14)
#define RBA_REG_P01_ESR_EN14_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_ESR_EN15 (rw) */
#define RBA_REG_P01_ESR_EN15_POS                                           RBA_REG_P01_UL(15)
#define RBA_REG_P01_ESR_EN15_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR0_PS0 (w) */
#define RBA_REG_P01_OMSR0_PS0_POS                                          RBA_REG_P01_UL(0)
#define RBA_REG_P01_OMSR0_PS0_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR0_PS1 (w) */
#define RBA_REG_P01_OMSR0_PS1_POS                                          RBA_REG_P01_UL(1)
#define RBA_REG_P01_OMSR0_PS1_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR0_PS2 (w) */
#define RBA_REG_P01_OMSR0_PS2_POS                                          RBA_REG_P01_UL(2)
#define RBA_REG_P01_OMSR0_PS2_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR0_PS3 (w) */
#define RBA_REG_P01_OMSR0_PS3_POS                                          RBA_REG_P01_UL(3)
#define RBA_REG_P01_OMSR0_PS3_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR4_PS7 (w) */
#define RBA_REG_P01_OMSR4_PS7_POS                                          RBA_REG_P01_UL(7)
#define RBA_REG_P01_OMSR4_PS7_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR4_PS6 (w) */
#define RBA_REG_P01_OMSR4_PS6_POS                                          RBA_REG_P01_UL(6)
#define RBA_REG_P01_OMSR4_PS6_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR4_PS5 (w) */
#define RBA_REG_P01_OMSR4_PS5_POS                                          RBA_REG_P01_UL(5)
#define RBA_REG_P01_OMSR4_PS5_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR4_PS4 (w) */
#define RBA_REG_P01_OMSR4_PS4_POS                                          RBA_REG_P01_UL(4)
#define RBA_REG_P01_OMSR4_PS4_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR0_PCL0 (w) */
#define RBA_REG_P01_OMCR0_PCL0_POS                                         RBA_REG_P01_UL(16)
#define RBA_REG_P01_OMCR0_PCL0_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR0_PCL1 (w) */
#define RBA_REG_P01_OMCR0_PCL1_POS                                         RBA_REG_P01_UL(17)
#define RBA_REG_P01_OMCR0_PCL1_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR0_PCL2 (w) */
#define RBA_REG_P01_OMCR0_PCL2_POS                                         RBA_REG_P01_UL(18)
#define RBA_REG_P01_OMCR0_PCL2_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR0_PCL3 (w) */
#define RBA_REG_P01_OMCR0_PCL3_POS                                         RBA_REG_P01_UL(19)
#define RBA_REG_P01_OMCR0_PCL3_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR4_PCL7 (w) */
#define RBA_REG_P01_OMCR4_PCL7_POS                                         RBA_REG_P01_UL(23)
#define RBA_REG_P01_OMCR4_PCL7_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR4_PCL6 (w) */
#define RBA_REG_P01_OMCR4_PCL6_POS                                         RBA_REG_P01_UL(22)
#define RBA_REG_P01_OMCR4_PCL6_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR4_PCL5 (w) */
#define RBA_REG_P01_OMCR4_PCL5_POS                                         RBA_REG_P01_UL(21)
#define RBA_REG_P01_OMCR4_PCL5_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR4_PCL4 (w) */
#define RBA_REG_P01_OMCR4_PCL4_POS                                         RBA_REG_P01_UL(20)
#define RBA_REG_P01_OMCR4_PCL4_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS0 (w) */
#define RBA_REG_P01_OMSR_PS0_POS                                           RBA_REG_P01_UL(0)
#define RBA_REG_P01_OMSR_PS0_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS1 (w) */
#define RBA_REG_P01_OMSR_PS1_POS                                           RBA_REG_P01_UL(1)
#define RBA_REG_P01_OMSR_PS1_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS2 (w) */
#define RBA_REG_P01_OMSR_PS2_POS                                           RBA_REG_P01_UL(2)
#define RBA_REG_P01_OMSR_PS2_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS3 (w) */
#define RBA_REG_P01_OMSR_PS3_POS                                           RBA_REG_P01_UL(3)
#define RBA_REG_P01_OMSR_PS3_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS4 (w) */
#define RBA_REG_P01_OMSR_PS4_POS                                           RBA_REG_P01_UL(4)
#define RBA_REG_P01_OMSR_PS4_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS5 (w) */
#define RBA_REG_P01_OMSR_PS5_POS                                           RBA_REG_P01_UL(5)
#define RBA_REG_P01_OMSR_PS5_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS6 (w) */
#define RBA_REG_P01_OMSR_PS6_POS                                           RBA_REG_P01_UL(6)
#define RBA_REG_P01_OMSR_PS6_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS7 (w) */
#define RBA_REG_P01_OMSR_PS7_POS                                           RBA_REG_P01_UL(7)
#define RBA_REG_P01_OMSR_PS7_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS8 (w) */
#define RBA_REG_P01_OMSR_PS8_POS                                           RBA_REG_P01_UL(8)
#define RBA_REG_P01_OMSR_PS8_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS9 (w) */
#define RBA_REG_P01_OMSR_PS9_POS                                           RBA_REG_P01_UL(9)
#define RBA_REG_P01_OMSR_PS9_LEN                                           RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS10 (w) */
#define RBA_REG_P01_OMSR_PS10_POS                                          RBA_REG_P01_UL(10)
#define RBA_REG_P01_OMSR_PS10_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS11 (w) */
#define RBA_REG_P01_OMSR_PS11_POS                                          RBA_REG_P01_UL(11)
#define RBA_REG_P01_OMSR_PS11_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS12 (w) */
#define RBA_REG_P01_OMSR_PS12_POS                                          RBA_REG_P01_UL(12)
#define RBA_REG_P01_OMSR_PS12_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS13 (w) */
#define RBA_REG_P01_OMSR_PS13_POS                                          RBA_REG_P01_UL(13)
#define RBA_REG_P01_OMSR_PS13_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS14 (w) */
#define RBA_REG_P01_OMSR_PS14_POS                                          RBA_REG_P01_UL(14)
#define RBA_REG_P01_OMSR_PS14_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMSR_PS15 (w) */
#define RBA_REG_P01_OMSR_PS15_POS                                          RBA_REG_P01_UL(15)
#define RBA_REG_P01_OMSR_PS15_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL0 (w) */
#define RBA_REG_P01_OMCR_PCL0_POS                                          RBA_REG_P01_UL(16)
#define RBA_REG_P01_OMCR_PCL0_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL1 (w) */
#define RBA_REG_P01_OMCR_PCL1_POS                                          RBA_REG_P01_UL(17)
#define RBA_REG_P01_OMCR_PCL1_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL2 (w) */
#define RBA_REG_P01_OMCR_PCL2_POS                                          RBA_REG_P01_UL(18)
#define RBA_REG_P01_OMCR_PCL2_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL3 (w) */
#define RBA_REG_P01_OMCR_PCL3_POS                                          RBA_REG_P01_UL(19)
#define RBA_REG_P01_OMCR_PCL3_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL4 (w) */
#define RBA_REG_P01_OMCR_PCL4_POS                                          RBA_REG_P01_UL(20)
#define RBA_REG_P01_OMCR_PCL4_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL5 (w) */
#define RBA_REG_P01_OMCR_PCL5_POS                                          RBA_REG_P01_UL(21)
#define RBA_REG_P01_OMCR_PCL5_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL6 (w) */
#define RBA_REG_P01_OMCR_PCL6_POS                                          RBA_REG_P01_UL(22)
#define RBA_REG_P01_OMCR_PCL6_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL7 (w) */
#define RBA_REG_P01_OMCR_PCL7_POS                                          RBA_REG_P01_UL(23)
#define RBA_REG_P01_OMCR_PCL7_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL8 (w) */
#define RBA_REG_P01_OMCR_PCL8_POS                                          RBA_REG_P01_UL(24)
#define RBA_REG_P01_OMCR_PCL8_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL9 (w) */
#define RBA_REG_P01_OMCR_PCL9_POS                                          RBA_REG_P01_UL(25)
#define RBA_REG_P01_OMCR_PCL9_LEN                                          RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL10 (w) */
#define RBA_REG_P01_OMCR_PCL10_POS                                         RBA_REG_P01_UL(26)
#define RBA_REG_P01_OMCR_PCL10_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL11 (w) */
#define RBA_REG_P01_OMCR_PCL11_POS                                         RBA_REG_P01_UL(27)
#define RBA_REG_P01_OMCR_PCL11_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL12 (w) */
#define RBA_REG_P01_OMCR_PCL12_POS                                         RBA_REG_P01_UL(28)
#define RBA_REG_P01_OMCR_PCL12_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL13 (w) */
#define RBA_REG_P01_OMCR_PCL13_POS                                         RBA_REG_P01_UL(29)
#define RBA_REG_P01_OMCR_PCL13_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL14 (w) */
#define RBA_REG_P01_OMCR_PCL14_POS                                         RBA_REG_P01_UL(30)
#define RBA_REG_P01_OMCR_PCL14_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_OMCR_PCL15 (w) */
#define RBA_REG_P01_OMCR_PCL15_POS                                         RBA_REG_P01_UL(31)
#define RBA_REG_P01_OMCR_PCL15_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN0 (rw) */
#define RBA_REG_P01_ACCEN0_EN0_POS                                         RBA_REG_P01_UL(0)
#define RBA_REG_P01_ACCEN0_EN0_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN1 (rw) */
#define RBA_REG_P01_ACCEN0_EN1_POS                                         RBA_REG_P01_UL(1)
#define RBA_REG_P01_ACCEN0_EN1_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN2 (rw) */
#define RBA_REG_P01_ACCEN0_EN2_POS                                         RBA_REG_P01_UL(2)
#define RBA_REG_P01_ACCEN0_EN2_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN3 (rw) */
#define RBA_REG_P01_ACCEN0_EN3_POS                                         RBA_REG_P01_UL(3)
#define RBA_REG_P01_ACCEN0_EN3_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN4 (rw) */
#define RBA_REG_P01_ACCEN0_EN4_POS                                         RBA_REG_P01_UL(4)
#define RBA_REG_P01_ACCEN0_EN4_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN5 (rw) */
#define RBA_REG_P01_ACCEN0_EN5_POS                                         RBA_REG_P01_UL(5)
#define RBA_REG_P01_ACCEN0_EN5_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN6 (rw) */
#define RBA_REG_P01_ACCEN0_EN6_POS                                         RBA_REG_P01_UL(6)
#define RBA_REG_P01_ACCEN0_EN6_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN7 (rw) */
#define RBA_REG_P01_ACCEN0_EN7_POS                                         RBA_REG_P01_UL(7)
#define RBA_REG_P01_ACCEN0_EN7_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN8 (rw) */
#define RBA_REG_P01_ACCEN0_EN8_POS                                         RBA_REG_P01_UL(8)
#define RBA_REG_P01_ACCEN0_EN8_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN9 (rw) */
#define RBA_REG_P01_ACCEN0_EN9_POS                                         RBA_REG_P01_UL(9)
#define RBA_REG_P01_ACCEN0_EN9_LEN                                         RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN10 (rw) */
#define RBA_REG_P01_ACCEN0_EN10_POS                                        RBA_REG_P01_UL(10)
#define RBA_REG_P01_ACCEN0_EN10_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN11 (rw) */
#define RBA_REG_P01_ACCEN0_EN11_POS                                        RBA_REG_P01_UL(11)
#define RBA_REG_P01_ACCEN0_EN11_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN12 (rw) */
#define RBA_REG_P01_ACCEN0_EN12_POS                                        RBA_REG_P01_UL(12)
#define RBA_REG_P01_ACCEN0_EN12_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN13 (rw) */
#define RBA_REG_P01_ACCEN0_EN13_POS                                        RBA_REG_P01_UL(13)
#define RBA_REG_P01_ACCEN0_EN13_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN14 (rw) */
#define RBA_REG_P01_ACCEN0_EN14_POS                                        RBA_REG_P01_UL(14)
#define RBA_REG_P01_ACCEN0_EN14_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN15 (rw) */
#define RBA_REG_P01_ACCEN0_EN15_POS                                        RBA_REG_P01_UL(15)
#define RBA_REG_P01_ACCEN0_EN15_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN16 (rw) */
#define RBA_REG_P01_ACCEN0_EN16_POS                                        RBA_REG_P01_UL(16)
#define RBA_REG_P01_ACCEN0_EN16_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN17 (rw) */
#define RBA_REG_P01_ACCEN0_EN17_POS                                        RBA_REG_P01_UL(17)
#define RBA_REG_P01_ACCEN0_EN17_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN18 (rw) */
#define RBA_REG_P01_ACCEN0_EN18_POS                                        RBA_REG_P01_UL(18)
#define RBA_REG_P01_ACCEN0_EN18_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN19 (rw) */
#define RBA_REG_P01_ACCEN0_EN19_POS                                        RBA_REG_P01_UL(19)
#define RBA_REG_P01_ACCEN0_EN19_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN20 (rw) */
#define RBA_REG_P01_ACCEN0_EN20_POS                                        RBA_REG_P01_UL(20)
#define RBA_REG_P01_ACCEN0_EN20_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN21 (rw) */
#define RBA_REG_P01_ACCEN0_EN21_POS                                        RBA_REG_P01_UL(21)
#define RBA_REG_P01_ACCEN0_EN21_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN22 (rw) */
#define RBA_REG_P01_ACCEN0_EN22_POS                                        RBA_REG_P01_UL(22)
#define RBA_REG_P01_ACCEN0_EN22_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN23 (rw) */
#define RBA_REG_P01_ACCEN0_EN23_POS                                        RBA_REG_P01_UL(23)
#define RBA_REG_P01_ACCEN0_EN23_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN24 (rw) */
#define RBA_REG_P01_ACCEN0_EN24_POS                                        RBA_REG_P01_UL(24)
#define RBA_REG_P01_ACCEN0_EN24_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN25 (rw) */
#define RBA_REG_P01_ACCEN0_EN25_POS                                        RBA_REG_P01_UL(25)
#define RBA_REG_P01_ACCEN0_EN25_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN26 (rw) */
#define RBA_REG_P01_ACCEN0_EN26_POS                                        RBA_REG_P01_UL(26)
#define RBA_REG_P01_ACCEN0_EN26_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN27 (rw) */
#define RBA_REG_P01_ACCEN0_EN27_POS                                        RBA_REG_P01_UL(27)
#define RBA_REG_P01_ACCEN0_EN27_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN28 (rw) */
#define RBA_REG_P01_ACCEN0_EN28_POS                                        RBA_REG_P01_UL(28)
#define RBA_REG_P01_ACCEN0_EN28_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN29 (rw) */
#define RBA_REG_P01_ACCEN0_EN29_POS                                        RBA_REG_P01_UL(29)
#define RBA_REG_P01_ACCEN0_EN29_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN30 (rw) */
#define RBA_REG_P01_ACCEN0_EN30_POS                                        RBA_REG_P01_UL(30)
#define RBA_REG_P01_ACCEN0_EN30_LEN                                        RBA_REG_P01_UL(1)

/* RBA_REG_P01_ACCEN0_EN31 (rw) */
#define RBA_REG_P01_ACCEN0_EN31_POS                                        RBA_REG_P01_UL(31)
#define RBA_REG_P01_ACCEN0_EN31_LEN                                        RBA_REG_P01_UL(1)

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
