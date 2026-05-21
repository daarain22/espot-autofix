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

#ifndef RBA_P00_IFX_DEV2B_H
#define RBA_P00_IFX_DEV2B_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_P00_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module P00 on TC26x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 OUT;                                             //[0xF003A000] : Port 00 Output Register
    volatile uint32 OMR;                                             //[0xF003A004] : Port 00 Output Modification Register
    volatile uint32 ID;                                              //[0xF003A008] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003A00C...0xF003A00F] : reserved space
    volatile uint32 IOCR0;                                           //[0xF003A010] : Port 00 Input/Output Control Register 0
    volatile uint32 IOCR4;                                           //[0xF003A014] : Port 00 Input/Output Control Register 4
    volatile uint32 IOCR8;                                           //[0xF003A018] : Port 00 Input/Output Control Register 8
    volatile uint32 IOCR12;                                          //[0xF003A01C] : Port 00 Input/Output Control Register 12
    volatile uint32 RESERVED1[1];                                    //[0xF003A020...0xF003A023] : reserved space
    volatile uint32 IN;                                              //[0xF003A024] : Port 00 Input Register
    volatile uint32 RESERVED2[6];                                    //[0xF003A028...0xF003A03F] : reserved space
    volatile uint32 PDR0;                                            //[0xF003A040] : Port 00 Pad Driver Mode 0 Register
    volatile uint32 PDR1;                                            //[0xF003A044] : Port 00 Pad Driver Mode 1 Register
    volatile uint32 RESERVED3[2];                                    //[0xF003A048...0xF003A04F] : reserved space
    volatile uint32 ESR;                                             //[0xF003A050] : Port 00 Emergency Stop Register
    volatile uint32 RESERVED4[4];                                    //[0xF003A054...0xF003A063] : reserved space
    volatile uint32 PCSR;                                            //[0xF003A064] : Port 00 Pin Controller Select Register
    volatile uint32 RESERVED5[2];                                    //[0xF003A068...0xF003A06F] : reserved space
    volatile uint32 OMSR0;                                           //[0xF003A070] : Port 00 Output Modification Set Register 0
    volatile uint32 OMSR4;                                           //[0xF003A074] : Port 00 Output Modification Set Register 4
    volatile uint32 OMSR8;                                           //[0xF003A078] : Port 00 Output Modification Set Register 8
    volatile uint32 OMSR12;                                          //[0xF003A07C] : Port 00 Output Modification Set Register 12
    volatile uint32 OMCR0;                                           //[0xF003A080] : Port 00 Output Modification Clear Register 0
    volatile uint32 OMCR4;                                           //[0xF003A084] : Port 00 Output Modification Clear Register 4
    volatile uint32 OMCR8;                                           //[0xF003A088] : Port 00 Output Modification Clear Register 8
    volatile uint32 OMCR12;                                          //[0xF003A08C] : Port 00 Output Modification Clear Register 12
    volatile uint32 OMSR;                                            //[0xF003A090] : Port 00 Output Modification Set Register
    volatile uint32 OMCR;                                            //[0xF003A094] : Port 00 Output Modification Clear Register
    volatile uint32 RESERVED6[24];                                   //[0xF003A098...0xF003A0F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF003A0F8] : Port 00 Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF003A0FC] : Port 00 Access Enable Register 0
} rba_Reg_P00_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_P00_tst P00              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_P00_OUT_P0 (RWH) */
#define RBA_REG_P00_OUT_P0_POS                                             RBA_REG_P00_UL(0)
#define RBA_REG_P00_OUT_P0_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P1 (RWH) */
#define RBA_REG_P00_OUT_P1_POS                                             RBA_REG_P00_UL(1)
#define RBA_REG_P00_OUT_P1_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P2 (RWH) */
#define RBA_REG_P00_OUT_P2_POS                                             RBA_REG_P00_UL(2)
#define RBA_REG_P00_OUT_P2_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P3 (RWH) */
#define RBA_REG_P00_OUT_P3_POS                                             RBA_REG_P00_UL(3)
#define RBA_REG_P00_OUT_P3_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P4 (RWH) */
#define RBA_REG_P00_OUT_P4_POS                                             RBA_REG_P00_UL(4)
#define RBA_REG_P00_OUT_P4_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P5 (RWH) */
#define RBA_REG_P00_OUT_P5_POS                                             RBA_REG_P00_UL(5)
#define RBA_REG_P00_OUT_P5_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P6 (RWH) */
#define RBA_REG_P00_OUT_P6_POS                                             RBA_REG_P00_UL(6)
#define RBA_REG_P00_OUT_P6_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P7 (RWH) */
#define RBA_REG_P00_OUT_P7_POS                                             RBA_REG_P00_UL(7)
#define RBA_REG_P00_OUT_P7_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P8 (RWH) */
#define RBA_REG_P00_OUT_P8_POS                                             RBA_REG_P00_UL(8)
#define RBA_REG_P00_OUT_P8_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P9 (RWH) */
#define RBA_REG_P00_OUT_P9_POS                                             RBA_REG_P00_UL(9)
#define RBA_REG_P00_OUT_P9_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P10 (RWH) */
#define RBA_REG_P00_OUT_P10_POS                                            RBA_REG_P00_UL(10)
#define RBA_REG_P00_OUT_P10_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P11 (RWH) */
#define RBA_REG_P00_OUT_P11_POS                                            RBA_REG_P00_UL(11)
#define RBA_REG_P00_OUT_P11_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P12 (RWH) */
#define RBA_REG_P00_OUT_P12_POS                                            RBA_REG_P00_UL(12)
#define RBA_REG_P00_OUT_P12_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P13 (RWH) */
#define RBA_REG_P00_OUT_P13_POS                                            RBA_REG_P00_UL(13)
#define RBA_REG_P00_OUT_P13_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P14 (RWH) */
#define RBA_REG_P00_OUT_P14_POS                                            RBA_REG_P00_UL(14)
#define RBA_REG_P00_OUT_P14_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OUT_P15 (RWH) */
#define RBA_REG_P00_OUT_P15_POS                                            RBA_REG_P00_UL(15)
#define RBA_REG_P00_OUT_P15_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS0 (W) */
#define RBA_REG_P00_OMR_PS0_POS                                            RBA_REG_P00_UL(0)
#define RBA_REG_P00_OMR_PS0_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS1 (W) */
#define RBA_REG_P00_OMR_PS1_POS                                            RBA_REG_P00_UL(1)
#define RBA_REG_P00_OMR_PS1_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS2 (W) */
#define RBA_REG_P00_OMR_PS2_POS                                            RBA_REG_P00_UL(2)
#define RBA_REG_P00_OMR_PS2_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS3 (W) */
#define RBA_REG_P00_OMR_PS3_POS                                            RBA_REG_P00_UL(3)
#define RBA_REG_P00_OMR_PS3_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS4 (W) */
#define RBA_REG_P00_OMR_PS4_POS                                            RBA_REG_P00_UL(4)
#define RBA_REG_P00_OMR_PS4_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS5 (W) */
#define RBA_REG_P00_OMR_PS5_POS                                            RBA_REG_P00_UL(5)
#define RBA_REG_P00_OMR_PS5_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS6 (W) */
#define RBA_REG_P00_OMR_PS6_POS                                            RBA_REG_P00_UL(6)
#define RBA_REG_P00_OMR_PS6_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS7 (W) */
#define RBA_REG_P00_OMR_PS7_POS                                            RBA_REG_P00_UL(7)
#define RBA_REG_P00_OMR_PS7_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS8 (W) */
#define RBA_REG_P00_OMR_PS8_POS                                            RBA_REG_P00_UL(8)
#define RBA_REG_P00_OMR_PS8_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS9 (W) */
#define RBA_REG_P00_OMR_PS9_POS                                            RBA_REG_P00_UL(9)
#define RBA_REG_P00_OMR_PS9_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS10 (W) */
#define RBA_REG_P00_OMR_PS10_POS                                           RBA_REG_P00_UL(10)
#define RBA_REG_P00_OMR_PS10_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS11 (W) */
#define RBA_REG_P00_OMR_PS11_POS                                           RBA_REG_P00_UL(11)
#define RBA_REG_P00_OMR_PS11_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS12 (W) */
#define RBA_REG_P00_OMR_PS12_POS                                           RBA_REG_P00_UL(12)
#define RBA_REG_P00_OMR_PS12_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS13 (W) */
#define RBA_REG_P00_OMR_PS13_POS                                           RBA_REG_P00_UL(13)
#define RBA_REG_P00_OMR_PS13_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS14 (W) */
#define RBA_REG_P00_OMR_PS14_POS                                           RBA_REG_P00_UL(14)
#define RBA_REG_P00_OMR_PS14_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PS15 (W) */
#define RBA_REG_P00_OMR_PS15_POS                                           RBA_REG_P00_UL(15)
#define RBA_REG_P00_OMR_PS15_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL0 (W) */
#define RBA_REG_P00_OMR_PCL0_POS                                           RBA_REG_P00_UL(16)
#define RBA_REG_P00_OMR_PCL0_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL1 (W) */
#define RBA_REG_P00_OMR_PCL1_POS                                           RBA_REG_P00_UL(17)
#define RBA_REG_P00_OMR_PCL1_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL2 (W) */
#define RBA_REG_P00_OMR_PCL2_POS                                           RBA_REG_P00_UL(18)
#define RBA_REG_P00_OMR_PCL2_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL3 (W) */
#define RBA_REG_P00_OMR_PCL3_POS                                           RBA_REG_P00_UL(19)
#define RBA_REG_P00_OMR_PCL3_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL4 (W) */
#define RBA_REG_P00_OMR_PCL4_POS                                           RBA_REG_P00_UL(20)
#define RBA_REG_P00_OMR_PCL4_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL5 (W) */
#define RBA_REG_P00_OMR_PCL5_POS                                           RBA_REG_P00_UL(21)
#define RBA_REG_P00_OMR_PCL5_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL6 (W) */
#define RBA_REG_P00_OMR_PCL6_POS                                           RBA_REG_P00_UL(22)
#define RBA_REG_P00_OMR_PCL6_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL7 (W) */
#define RBA_REG_P00_OMR_PCL7_POS                                           RBA_REG_P00_UL(23)
#define RBA_REG_P00_OMR_PCL7_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL8 (W) */
#define RBA_REG_P00_OMR_PCL8_POS                                           RBA_REG_P00_UL(24)
#define RBA_REG_P00_OMR_PCL8_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL9 (W) */
#define RBA_REG_P00_OMR_PCL9_POS                                           RBA_REG_P00_UL(25)
#define RBA_REG_P00_OMR_PCL9_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL10 (W) */
#define RBA_REG_P00_OMR_PCL10_POS                                          RBA_REG_P00_UL(26)
#define RBA_REG_P00_OMR_PCL10_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL11 (W) */
#define RBA_REG_P00_OMR_PCL11_POS                                          RBA_REG_P00_UL(27)
#define RBA_REG_P00_OMR_PCL11_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL12 (W) */
#define RBA_REG_P00_OMR_PCL12_POS                                          RBA_REG_P00_UL(28)
#define RBA_REG_P00_OMR_PCL12_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL13 (W) */
#define RBA_REG_P00_OMR_PCL13_POS                                          RBA_REG_P00_UL(29)
#define RBA_REG_P00_OMR_PCL13_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL14 (W) */
#define RBA_REG_P00_OMR_PCL14_POS                                          RBA_REG_P00_UL(30)
#define RBA_REG_P00_OMR_PCL14_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMR_PCL15 (W) */
#define RBA_REG_P00_OMR_PCL15_POS                                          RBA_REG_P00_UL(31)
#define RBA_REG_P00_OMR_PCL15_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_ID_MODREV (R) */
#define RBA_REG_P00_ID_MODREV_POS                                          RBA_REG_P00_UL(0)
#define RBA_REG_P00_ID_MODREV_LEN                                          RBA_REG_P00_UL(8)

/* RBA_REG_P00_ID_MODTYPE (R) */
#define RBA_REG_P00_ID_MODTYPE_POS                                         RBA_REG_P00_UL(8)
#define RBA_REG_P00_ID_MODTYPE_LEN                                         RBA_REG_P00_UL(8)

/* RBA_REG_P00_ID_MODNUMBER (R) */
#define RBA_REG_P00_ID_MODNUMBER_POS                                       RBA_REG_P00_UL(16)
#define RBA_REG_P00_ID_MODNUMBER_LEN                                       RBA_REG_P00_UL(16)

/* RBA_REG_P00_IOCR0_PC0 (RW) */
#define RBA_REG_P00_IOCR0_PC0_POS                                          RBA_REG_P00_UL(3)
#define RBA_REG_P00_IOCR0_PC0_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR0_PC1 (RW) */
#define RBA_REG_P00_IOCR0_PC1_POS                                          RBA_REG_P00_UL(11)
#define RBA_REG_P00_IOCR0_PC1_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR0_PC2 (RW) */
#define RBA_REG_P00_IOCR0_PC2_POS                                          RBA_REG_P00_UL(19)
#define RBA_REG_P00_IOCR0_PC2_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR0_PC3 (RW) */
#define RBA_REG_P00_IOCR0_PC3_POS                                          RBA_REG_P00_UL(27)
#define RBA_REG_P00_IOCR0_PC3_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR4_PC4 (RW) */
#define RBA_REG_P00_IOCR4_PC4_POS                                          RBA_REG_P00_UL(3)
#define RBA_REG_P00_IOCR4_PC4_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR4_PC5 (RW) */
#define RBA_REG_P00_IOCR4_PC5_POS                                          RBA_REG_P00_UL(11)
#define RBA_REG_P00_IOCR4_PC5_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR4_PC6 (RW) */
#define RBA_REG_P00_IOCR4_PC6_POS                                          RBA_REG_P00_UL(19)
#define RBA_REG_P00_IOCR4_PC6_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR4_PC7 (RW) */
#define RBA_REG_P00_IOCR4_PC7_POS                                          RBA_REG_P00_UL(27)
#define RBA_REG_P00_IOCR4_PC7_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR8_PC8 (RW) */
#define RBA_REG_P00_IOCR8_PC8_POS                                          RBA_REG_P00_UL(3)
#define RBA_REG_P00_IOCR8_PC8_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR8_PC9 (RW) */
#define RBA_REG_P00_IOCR8_PC9_POS                                          RBA_REG_P00_UL(11)
#define RBA_REG_P00_IOCR8_PC9_LEN                                          RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR8_PC10 (RW) */
#define RBA_REG_P00_IOCR8_PC10_POS                                         RBA_REG_P00_UL(19)
#define RBA_REG_P00_IOCR8_PC10_LEN                                         RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR8_PC11 (RW) */
#define RBA_REG_P00_IOCR8_PC11_POS                                         RBA_REG_P00_UL(27)
#define RBA_REG_P00_IOCR8_PC11_LEN                                         RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR12_PC12 (RW) */
#define RBA_REG_P00_IOCR12_PC12_POS                                        RBA_REG_P00_UL(3)
#define RBA_REG_P00_IOCR12_PC12_LEN                                        RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR12_PC13 (RW) */
#define RBA_REG_P00_IOCR12_PC13_POS                                        RBA_REG_P00_UL(11)
#define RBA_REG_P00_IOCR12_PC13_LEN                                        RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR12_PC14 (RW) */
#define RBA_REG_P00_IOCR12_PC14_POS                                        RBA_REG_P00_UL(19)
#define RBA_REG_P00_IOCR12_PC14_LEN                                        RBA_REG_P00_UL(5)

/* RBA_REG_P00_IOCR12_PC15 (RW) */
#define RBA_REG_P00_IOCR12_PC15_POS                                        RBA_REG_P00_UL(27)
#define RBA_REG_P00_IOCR12_PC15_LEN                                        RBA_REG_P00_UL(5)

/* RBA_REG_P00_IN_P0 (RH) */
#define RBA_REG_P00_IN_P0_POS                                              RBA_REG_P00_UL(0)
#define RBA_REG_P00_IN_P0_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P1 (RH) */
#define RBA_REG_P00_IN_P1_POS                                              RBA_REG_P00_UL(1)
#define RBA_REG_P00_IN_P1_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P2 (RH) */
#define RBA_REG_P00_IN_P2_POS                                              RBA_REG_P00_UL(2)
#define RBA_REG_P00_IN_P2_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P3 (RH) */
#define RBA_REG_P00_IN_P3_POS                                              RBA_REG_P00_UL(3)
#define RBA_REG_P00_IN_P3_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P4 (RH) */
#define RBA_REG_P00_IN_P4_POS                                              RBA_REG_P00_UL(4)
#define RBA_REG_P00_IN_P4_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P5 (RH) */
#define RBA_REG_P00_IN_P5_POS                                              RBA_REG_P00_UL(5)
#define RBA_REG_P00_IN_P5_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P6 (RH) */
#define RBA_REG_P00_IN_P6_POS                                              RBA_REG_P00_UL(6)
#define RBA_REG_P00_IN_P6_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P7 (RH) */
#define RBA_REG_P00_IN_P7_POS                                              RBA_REG_P00_UL(7)
#define RBA_REG_P00_IN_P7_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P8 (RH) */
#define RBA_REG_P00_IN_P8_POS                                              RBA_REG_P00_UL(8)
#define RBA_REG_P00_IN_P8_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P9 (RH) */
#define RBA_REG_P00_IN_P9_POS                                              RBA_REG_P00_UL(9)
#define RBA_REG_P00_IN_P9_LEN                                              RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P10 (RH) */
#define RBA_REG_P00_IN_P10_POS                                             RBA_REG_P00_UL(10)
#define RBA_REG_P00_IN_P10_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P11 (RH) */
#define RBA_REG_P00_IN_P11_POS                                             RBA_REG_P00_UL(11)
#define RBA_REG_P00_IN_P11_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P12 (RH) */
#define RBA_REG_P00_IN_P12_POS                                             RBA_REG_P00_UL(12)
#define RBA_REG_P00_IN_P12_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P13 (RH) */
#define RBA_REG_P00_IN_P13_POS                                             RBA_REG_P00_UL(13)
#define RBA_REG_P00_IN_P13_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P14 (RH) */
#define RBA_REG_P00_IN_P14_POS                                             RBA_REG_P00_UL(14)
#define RBA_REG_P00_IN_P14_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_IN_P15 (RH) */
#define RBA_REG_P00_IN_P15_POS                                             RBA_REG_P00_UL(15)
#define RBA_REG_P00_IN_P15_LEN                                             RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD0 (RW) */
#define RBA_REG_P00_PDR0_PD0_POS                                           RBA_REG_P00_UL(0)
#define RBA_REG_P00_PDR0_PD0_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL0 (RW) */
#define RBA_REG_P00_PDR0_PL0_POS                                           RBA_REG_P00_UL(3)
#define RBA_REG_P00_PDR0_PL0_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD1 (RW) */
#define RBA_REG_P00_PDR0_PD1_POS                                           RBA_REG_P00_UL(4)
#define RBA_REG_P00_PDR0_PD1_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL1 (RW) */
#define RBA_REG_P00_PDR0_PL1_POS                                           RBA_REG_P00_UL(7)
#define RBA_REG_P00_PDR0_PL1_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD2 (RW) */
#define RBA_REG_P00_PDR0_PD2_POS                                           RBA_REG_P00_UL(8)
#define RBA_REG_P00_PDR0_PD2_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL2 (RW) */
#define RBA_REG_P00_PDR0_PL2_POS                                           RBA_REG_P00_UL(11)
#define RBA_REG_P00_PDR0_PL2_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD3 (RW) */
#define RBA_REG_P00_PDR0_PD3_POS                                           RBA_REG_P00_UL(12)
#define RBA_REG_P00_PDR0_PD3_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL3 (RW) */
#define RBA_REG_P00_PDR0_PL3_POS                                           RBA_REG_P00_UL(15)
#define RBA_REG_P00_PDR0_PL3_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD4 (RW) */
#define RBA_REG_P00_PDR0_PD4_POS                                           RBA_REG_P00_UL(16)
#define RBA_REG_P00_PDR0_PD4_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL4 (RW) */
#define RBA_REG_P00_PDR0_PL4_POS                                           RBA_REG_P00_UL(19)
#define RBA_REG_P00_PDR0_PL4_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD5 (RW) */
#define RBA_REG_P00_PDR0_PD5_POS                                           RBA_REG_P00_UL(20)
#define RBA_REG_P00_PDR0_PD5_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL5 (RW) */
#define RBA_REG_P00_PDR0_PL5_POS                                           RBA_REG_P00_UL(23)
#define RBA_REG_P00_PDR0_PL5_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD6 (RW) */
#define RBA_REG_P00_PDR0_PD6_POS                                           RBA_REG_P00_UL(24)
#define RBA_REG_P00_PDR0_PD6_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL6 (RW) */
#define RBA_REG_P00_PDR0_PL6_POS                                           RBA_REG_P00_UL(27)
#define RBA_REG_P00_PDR0_PL6_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR0_PD7 (RW) */
#define RBA_REG_P00_PDR0_PD7_POS                                           RBA_REG_P00_UL(28)
#define RBA_REG_P00_PDR0_PD7_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR0_PL7 (RW) */
#define RBA_REG_P00_PDR0_PL7_POS                                           RBA_REG_P00_UL(31)
#define RBA_REG_P00_PDR0_PL7_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD8 (RW) */
#define RBA_REG_P00_PDR1_PD8_POS                                           RBA_REG_P00_UL(0)
#define RBA_REG_P00_PDR1_PD8_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL8 (RW) */
#define RBA_REG_P00_PDR1_PL8_POS                                           RBA_REG_P00_UL(3)
#define RBA_REG_P00_PDR1_PL8_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD9 (RW) */
#define RBA_REG_P00_PDR1_PD9_POS                                           RBA_REG_P00_UL(4)
#define RBA_REG_P00_PDR1_PD9_LEN                                           RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL9 (RW) */
#define RBA_REG_P00_PDR1_PL9_POS                                           RBA_REG_P00_UL(7)
#define RBA_REG_P00_PDR1_PL9_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD10 (RW) */
#define RBA_REG_P00_PDR1_PD10_POS                                          RBA_REG_P00_UL(8)
#define RBA_REG_P00_PDR1_PD10_LEN                                          RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL10 (RW) */
#define RBA_REG_P00_PDR1_PL10_POS                                          RBA_REG_P00_UL(11)
#define RBA_REG_P00_PDR1_PL10_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD11 (RW) */
#define RBA_REG_P00_PDR1_PD11_POS                                          RBA_REG_P00_UL(12)
#define RBA_REG_P00_PDR1_PD11_LEN                                          RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL11 (RW) */
#define RBA_REG_P00_PDR1_PL11_POS                                          RBA_REG_P00_UL(15)
#define RBA_REG_P00_PDR1_PL11_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD12 (RW) */
#define RBA_REG_P00_PDR1_PD12_POS                                          RBA_REG_P00_UL(16)
#define RBA_REG_P00_PDR1_PD12_LEN                                          RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL12 (RW) */
#define RBA_REG_P00_PDR1_PL12_POS                                          RBA_REG_P00_UL(19)
#define RBA_REG_P00_PDR1_PL12_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD13 (RW) */
#define RBA_REG_P00_PDR1_PD13_POS                                          RBA_REG_P00_UL(20)
#define RBA_REG_P00_PDR1_PD13_LEN                                          RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL13 (RW) */
#define RBA_REG_P00_PDR1_PL13_POS                                          RBA_REG_P00_UL(23)
#define RBA_REG_P00_PDR1_PL13_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD14 (RW) */
#define RBA_REG_P00_PDR1_PD14_POS                                          RBA_REG_P00_UL(24)
#define RBA_REG_P00_PDR1_PD14_LEN                                          RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL14 (RW) */
#define RBA_REG_P00_PDR1_PL14_POS                                          RBA_REG_P00_UL(27)
#define RBA_REG_P00_PDR1_PL14_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PDR1_PD15 (RW) */
#define RBA_REG_P00_PDR1_PD15_POS                                          RBA_REG_P00_UL(28)
#define RBA_REG_P00_PDR1_PD15_LEN                                          RBA_REG_P00_UL(3)

/* RBA_REG_P00_PDR1_PL15 (RW) */
#define RBA_REG_P00_PDR1_PL15_POS                                          RBA_REG_P00_UL(31)
#define RBA_REG_P00_PDR1_PL15_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN0 (RW) */
#define RBA_REG_P00_ESR_EN0_POS                                            RBA_REG_P00_UL(0)
#define RBA_REG_P00_ESR_EN0_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN1 (RW) */
#define RBA_REG_P00_ESR_EN1_POS                                            RBA_REG_P00_UL(1)
#define RBA_REG_P00_ESR_EN1_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN2 (RW) */
#define RBA_REG_P00_ESR_EN2_POS                                            RBA_REG_P00_UL(2)
#define RBA_REG_P00_ESR_EN2_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN3 (RW) */
#define RBA_REG_P00_ESR_EN3_POS                                            RBA_REG_P00_UL(3)
#define RBA_REG_P00_ESR_EN3_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN4 (RW) */
#define RBA_REG_P00_ESR_EN4_POS                                            RBA_REG_P00_UL(4)
#define RBA_REG_P00_ESR_EN4_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN5 (RW) */
#define RBA_REG_P00_ESR_EN5_POS                                            RBA_REG_P00_UL(5)
#define RBA_REG_P00_ESR_EN5_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN6 (RW) */
#define RBA_REG_P00_ESR_EN6_POS                                            RBA_REG_P00_UL(6)
#define RBA_REG_P00_ESR_EN6_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN7 (RW) */
#define RBA_REG_P00_ESR_EN7_POS                                            RBA_REG_P00_UL(7)
#define RBA_REG_P00_ESR_EN7_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN8 (RW) */
#define RBA_REG_P00_ESR_EN8_POS                                            RBA_REG_P00_UL(8)
#define RBA_REG_P00_ESR_EN8_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN9 (RW) */
#define RBA_REG_P00_ESR_EN9_POS                                            RBA_REG_P00_UL(9)
#define RBA_REG_P00_ESR_EN9_LEN                                            RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN10 (RW) */
#define RBA_REG_P00_ESR_EN10_POS                                           RBA_REG_P00_UL(10)
#define RBA_REG_P00_ESR_EN10_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN11 (RW) */
#define RBA_REG_P00_ESR_EN11_POS                                           RBA_REG_P00_UL(11)
#define RBA_REG_P00_ESR_EN11_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN12 (RW) */
#define RBA_REG_P00_ESR_EN12_POS                                           RBA_REG_P00_UL(12)
#define RBA_REG_P00_ESR_EN12_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN13 (RW) */
#define RBA_REG_P00_ESR_EN13_POS                                           RBA_REG_P00_UL(13)
#define RBA_REG_P00_ESR_EN13_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN14 (RW) */
#define RBA_REG_P00_ESR_EN14_POS                                           RBA_REG_P00_UL(14)
#define RBA_REG_P00_ESR_EN14_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_ESR_EN15 (RW) */
#define RBA_REG_P00_ESR_EN15_POS                                           RBA_REG_P00_UL(15)
#define RBA_REG_P00_ESR_EN15_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL0 (RW) */
#define RBA_REG_P00_PCSR_SEL0_POS                                          RBA_REG_P00_UL(0)
#define RBA_REG_P00_PCSR_SEL0_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL1 (RW) */
#define RBA_REG_P00_PCSR_SEL1_POS                                          RBA_REG_P00_UL(1)
#define RBA_REG_P00_PCSR_SEL1_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL2 (RW) */
#define RBA_REG_P00_PCSR_SEL2_POS                                          RBA_REG_P00_UL(2)
#define RBA_REG_P00_PCSR_SEL2_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL3 (RW) */
#define RBA_REG_P00_PCSR_SEL3_POS                                          RBA_REG_P00_UL(3)
#define RBA_REG_P00_PCSR_SEL3_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL4 (RW) */
#define RBA_REG_P00_PCSR_SEL4_POS                                          RBA_REG_P00_UL(4)
#define RBA_REG_P00_PCSR_SEL4_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL5 (RW) */
#define RBA_REG_P00_PCSR_SEL5_POS                                          RBA_REG_P00_UL(5)
#define RBA_REG_P00_PCSR_SEL5_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL6 (RW) */
#define RBA_REG_P00_PCSR_SEL6_POS                                          RBA_REG_P00_UL(6)
#define RBA_REG_P00_PCSR_SEL6_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL7 (RW) */
#define RBA_REG_P00_PCSR_SEL7_POS                                          RBA_REG_P00_UL(7)
#define RBA_REG_P00_PCSR_SEL7_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL10 (RW) */
#define RBA_REG_P00_PCSR_SEL10_POS                                         RBA_REG_P00_UL(10)
#define RBA_REG_P00_PCSR_SEL10_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_SEL11 (RW) */
#define RBA_REG_P00_PCSR_SEL11_POS                                         RBA_REG_P00_UL(11)
#define RBA_REG_P00_PCSR_SEL11_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_PCSR_LCK (RH) */
#define RBA_REG_P00_PCSR_LCK_POS                                           RBA_REG_P00_UL(31)
#define RBA_REG_P00_PCSR_LCK_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR0_PS0 (W) */
#define RBA_REG_P00_OMSR0_PS0_POS                                          RBA_REG_P00_UL(0)
#define RBA_REG_P00_OMSR0_PS0_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR0_PS1 (W) */
#define RBA_REG_P00_OMSR0_PS1_POS                                          RBA_REG_P00_UL(1)
#define RBA_REG_P00_OMSR0_PS1_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR0_PS2 (W) */
#define RBA_REG_P00_OMSR0_PS2_POS                                          RBA_REG_P00_UL(2)
#define RBA_REG_P00_OMSR0_PS2_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR0_PS3 (W) */
#define RBA_REG_P00_OMSR0_PS3_POS                                          RBA_REG_P00_UL(3)
#define RBA_REG_P00_OMSR0_PS3_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR4_PS4 (W) */
#define RBA_REG_P00_OMSR4_PS4_POS                                          RBA_REG_P00_UL(4)
#define RBA_REG_P00_OMSR4_PS4_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR4_PS5 (W) */
#define RBA_REG_P00_OMSR4_PS5_POS                                          RBA_REG_P00_UL(5)
#define RBA_REG_P00_OMSR4_PS5_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR4_PS6 (W) */
#define RBA_REG_P00_OMSR4_PS6_POS                                          RBA_REG_P00_UL(6)
#define RBA_REG_P00_OMSR4_PS6_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR4_PS7 (W) */
#define RBA_REG_P00_OMSR4_PS7_POS                                          RBA_REG_P00_UL(7)
#define RBA_REG_P00_OMSR4_PS7_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR8_PS8 (W) */
#define RBA_REG_P00_OMSR8_PS8_POS                                          RBA_REG_P00_UL(8)
#define RBA_REG_P00_OMSR8_PS8_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR8_PS9 (W) */
#define RBA_REG_P00_OMSR8_PS9_POS                                          RBA_REG_P00_UL(9)
#define RBA_REG_P00_OMSR8_PS9_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR8_PS10 (W) */
#define RBA_REG_P00_OMSR8_PS10_POS                                         RBA_REG_P00_UL(10)
#define RBA_REG_P00_OMSR8_PS10_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR8_PS11 (W) */
#define RBA_REG_P00_OMSR8_PS11_POS                                         RBA_REG_P00_UL(11)
#define RBA_REG_P00_OMSR8_PS11_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR12_PS12 (W) */
#define RBA_REG_P00_OMSR12_PS12_POS                                        RBA_REG_P00_UL(12)
#define RBA_REG_P00_OMSR12_PS12_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR12_PS13 (W) */
#define RBA_REG_P00_OMSR12_PS13_POS                                        RBA_REG_P00_UL(13)
#define RBA_REG_P00_OMSR12_PS13_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR12_PS14 (W) */
#define RBA_REG_P00_OMSR12_PS14_POS                                        RBA_REG_P00_UL(14)
#define RBA_REG_P00_OMSR12_PS14_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR12_PS15 (W) */
#define RBA_REG_P00_OMSR12_PS15_POS                                        RBA_REG_P00_UL(15)
#define RBA_REG_P00_OMSR12_PS15_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR0_PCL0 (W) */
#define RBA_REG_P00_OMCR0_PCL0_POS                                         RBA_REG_P00_UL(16)
#define RBA_REG_P00_OMCR0_PCL0_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR0_PCL1 (W) */
#define RBA_REG_P00_OMCR0_PCL1_POS                                         RBA_REG_P00_UL(17)
#define RBA_REG_P00_OMCR0_PCL1_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR0_PCL2 (W) */
#define RBA_REG_P00_OMCR0_PCL2_POS                                         RBA_REG_P00_UL(18)
#define RBA_REG_P00_OMCR0_PCL2_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR0_PCL3 (W) */
#define RBA_REG_P00_OMCR0_PCL3_POS                                         RBA_REG_P00_UL(19)
#define RBA_REG_P00_OMCR0_PCL3_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR4_PCL4 (W) */
#define RBA_REG_P00_OMCR4_PCL4_POS                                         RBA_REG_P00_UL(20)
#define RBA_REG_P00_OMCR4_PCL4_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR4_PCL5 (W) */
#define RBA_REG_P00_OMCR4_PCL5_POS                                         RBA_REG_P00_UL(21)
#define RBA_REG_P00_OMCR4_PCL5_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR4_PCL6 (W) */
#define RBA_REG_P00_OMCR4_PCL6_POS                                         RBA_REG_P00_UL(22)
#define RBA_REG_P00_OMCR4_PCL6_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR4_PCL7 (W) */
#define RBA_REG_P00_OMCR4_PCL7_POS                                         RBA_REG_P00_UL(23)
#define RBA_REG_P00_OMCR4_PCL7_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR8_PCL8 (W) */
#define RBA_REG_P00_OMCR8_PCL8_POS                                         RBA_REG_P00_UL(24)
#define RBA_REG_P00_OMCR8_PCL8_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR8_PCL9 (W) */
#define RBA_REG_P00_OMCR8_PCL9_POS                                         RBA_REG_P00_UL(25)
#define RBA_REG_P00_OMCR8_PCL9_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR8_PCL10 (W) */
#define RBA_REG_P00_OMCR8_PCL10_POS                                        RBA_REG_P00_UL(26)
#define RBA_REG_P00_OMCR8_PCL10_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR8_PCL11 (W) */
#define RBA_REG_P00_OMCR8_PCL11_POS                                        RBA_REG_P00_UL(27)
#define RBA_REG_P00_OMCR8_PCL11_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR12_PCL12 (W) */
#define RBA_REG_P00_OMCR12_PCL12_POS                                       RBA_REG_P00_UL(28)
#define RBA_REG_P00_OMCR12_PCL12_LEN                                       RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR12_PCL13 (W) */
#define RBA_REG_P00_OMCR12_PCL13_POS                                       RBA_REG_P00_UL(29)
#define RBA_REG_P00_OMCR12_PCL13_LEN                                       RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR12_PCL14 (W) */
#define RBA_REG_P00_OMCR12_PCL14_POS                                       RBA_REG_P00_UL(30)
#define RBA_REG_P00_OMCR12_PCL14_LEN                                       RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR12_PCL15 (W) */
#define RBA_REG_P00_OMCR12_PCL15_POS                                       RBA_REG_P00_UL(31)
#define RBA_REG_P00_OMCR12_PCL15_LEN                                       RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS0 (W) */
#define RBA_REG_P00_OMSR_PS0_POS                                           RBA_REG_P00_UL(0)
#define RBA_REG_P00_OMSR_PS0_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS1 (W) */
#define RBA_REG_P00_OMSR_PS1_POS                                           RBA_REG_P00_UL(1)
#define RBA_REG_P00_OMSR_PS1_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS2 (W) */
#define RBA_REG_P00_OMSR_PS2_POS                                           RBA_REG_P00_UL(2)
#define RBA_REG_P00_OMSR_PS2_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS3 (W) */
#define RBA_REG_P00_OMSR_PS3_POS                                           RBA_REG_P00_UL(3)
#define RBA_REG_P00_OMSR_PS3_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS4 (W) */
#define RBA_REG_P00_OMSR_PS4_POS                                           RBA_REG_P00_UL(4)
#define RBA_REG_P00_OMSR_PS4_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS5 (W) */
#define RBA_REG_P00_OMSR_PS5_POS                                           RBA_REG_P00_UL(5)
#define RBA_REG_P00_OMSR_PS5_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS6 (W) */
#define RBA_REG_P00_OMSR_PS6_POS                                           RBA_REG_P00_UL(6)
#define RBA_REG_P00_OMSR_PS6_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS7 (W) */
#define RBA_REG_P00_OMSR_PS7_POS                                           RBA_REG_P00_UL(7)
#define RBA_REG_P00_OMSR_PS7_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS8 (W) */
#define RBA_REG_P00_OMSR_PS8_POS                                           RBA_REG_P00_UL(8)
#define RBA_REG_P00_OMSR_PS8_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS9 (W) */
#define RBA_REG_P00_OMSR_PS9_POS                                           RBA_REG_P00_UL(9)
#define RBA_REG_P00_OMSR_PS9_LEN                                           RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS10 (W) */
#define RBA_REG_P00_OMSR_PS10_POS                                          RBA_REG_P00_UL(10)
#define RBA_REG_P00_OMSR_PS10_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS11 (W) */
#define RBA_REG_P00_OMSR_PS11_POS                                          RBA_REG_P00_UL(11)
#define RBA_REG_P00_OMSR_PS11_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS12 (W) */
#define RBA_REG_P00_OMSR_PS12_POS                                          RBA_REG_P00_UL(12)
#define RBA_REG_P00_OMSR_PS12_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS13 (W) */
#define RBA_REG_P00_OMSR_PS13_POS                                          RBA_REG_P00_UL(13)
#define RBA_REG_P00_OMSR_PS13_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS14 (W) */
#define RBA_REG_P00_OMSR_PS14_POS                                          RBA_REG_P00_UL(14)
#define RBA_REG_P00_OMSR_PS14_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMSR_PS15 (W) */
#define RBA_REG_P00_OMSR_PS15_POS                                          RBA_REG_P00_UL(15)
#define RBA_REG_P00_OMSR_PS15_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL0 (W) */
#define RBA_REG_P00_OMCR_PCL0_POS                                          RBA_REG_P00_UL(16)
#define RBA_REG_P00_OMCR_PCL0_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL1 (W) */
#define RBA_REG_P00_OMCR_PCL1_POS                                          RBA_REG_P00_UL(17)
#define RBA_REG_P00_OMCR_PCL1_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL2 (W) */
#define RBA_REG_P00_OMCR_PCL2_POS                                          RBA_REG_P00_UL(18)
#define RBA_REG_P00_OMCR_PCL2_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL3 (W) */
#define RBA_REG_P00_OMCR_PCL3_POS                                          RBA_REG_P00_UL(19)
#define RBA_REG_P00_OMCR_PCL3_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL4 (W) */
#define RBA_REG_P00_OMCR_PCL4_POS                                          RBA_REG_P00_UL(20)
#define RBA_REG_P00_OMCR_PCL4_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL5 (W) */
#define RBA_REG_P00_OMCR_PCL5_POS                                          RBA_REG_P00_UL(21)
#define RBA_REG_P00_OMCR_PCL5_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL6 (W) */
#define RBA_REG_P00_OMCR_PCL6_POS                                          RBA_REG_P00_UL(22)
#define RBA_REG_P00_OMCR_PCL6_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL7 (W) */
#define RBA_REG_P00_OMCR_PCL7_POS                                          RBA_REG_P00_UL(23)
#define RBA_REG_P00_OMCR_PCL7_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL8 (W) */
#define RBA_REG_P00_OMCR_PCL8_POS                                          RBA_REG_P00_UL(24)
#define RBA_REG_P00_OMCR_PCL8_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL9 (W) */
#define RBA_REG_P00_OMCR_PCL9_POS                                          RBA_REG_P00_UL(25)
#define RBA_REG_P00_OMCR_PCL9_LEN                                          RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL10 (W) */
#define RBA_REG_P00_OMCR_PCL10_POS                                         RBA_REG_P00_UL(26)
#define RBA_REG_P00_OMCR_PCL10_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL11 (W) */
#define RBA_REG_P00_OMCR_PCL11_POS                                         RBA_REG_P00_UL(27)
#define RBA_REG_P00_OMCR_PCL11_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL12 (W) */
#define RBA_REG_P00_OMCR_PCL12_POS                                         RBA_REG_P00_UL(28)
#define RBA_REG_P00_OMCR_PCL12_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL13 (W) */
#define RBA_REG_P00_OMCR_PCL13_POS                                         RBA_REG_P00_UL(29)
#define RBA_REG_P00_OMCR_PCL13_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL14 (W) */
#define RBA_REG_P00_OMCR_PCL14_POS                                         RBA_REG_P00_UL(30)
#define RBA_REG_P00_OMCR_PCL14_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_OMCR_PCL15 (W) */
#define RBA_REG_P00_OMCR_PCL15_POS                                         RBA_REG_P00_UL(31)
#define RBA_REG_P00_OMCR_PCL15_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN0 (RW) */
#define RBA_REG_P00_ACCEN0_EN0_POS                                         RBA_REG_P00_UL(0)
#define RBA_REG_P00_ACCEN0_EN0_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN1 (RW) */
#define RBA_REG_P00_ACCEN0_EN1_POS                                         RBA_REG_P00_UL(1)
#define RBA_REG_P00_ACCEN0_EN1_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN2 (RW) */
#define RBA_REG_P00_ACCEN0_EN2_POS                                         RBA_REG_P00_UL(2)
#define RBA_REG_P00_ACCEN0_EN2_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN3 (RW) */
#define RBA_REG_P00_ACCEN0_EN3_POS                                         RBA_REG_P00_UL(3)
#define RBA_REG_P00_ACCEN0_EN3_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN4 (RW) */
#define RBA_REG_P00_ACCEN0_EN4_POS                                         RBA_REG_P00_UL(4)
#define RBA_REG_P00_ACCEN0_EN4_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN5 (RW) */
#define RBA_REG_P00_ACCEN0_EN5_POS                                         RBA_REG_P00_UL(5)
#define RBA_REG_P00_ACCEN0_EN5_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN6 (RW) */
#define RBA_REG_P00_ACCEN0_EN6_POS                                         RBA_REG_P00_UL(6)
#define RBA_REG_P00_ACCEN0_EN6_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN7 (RW) */
#define RBA_REG_P00_ACCEN0_EN7_POS                                         RBA_REG_P00_UL(7)
#define RBA_REG_P00_ACCEN0_EN7_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN8 (RW) */
#define RBA_REG_P00_ACCEN0_EN8_POS                                         RBA_REG_P00_UL(8)
#define RBA_REG_P00_ACCEN0_EN8_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN9 (RW) */
#define RBA_REG_P00_ACCEN0_EN9_POS                                         RBA_REG_P00_UL(9)
#define RBA_REG_P00_ACCEN0_EN9_LEN                                         RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN10 (RW) */
#define RBA_REG_P00_ACCEN0_EN10_POS                                        RBA_REG_P00_UL(10)
#define RBA_REG_P00_ACCEN0_EN10_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN11 (RW) */
#define RBA_REG_P00_ACCEN0_EN11_POS                                        RBA_REG_P00_UL(11)
#define RBA_REG_P00_ACCEN0_EN11_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN12 (RW) */
#define RBA_REG_P00_ACCEN0_EN12_POS                                        RBA_REG_P00_UL(12)
#define RBA_REG_P00_ACCEN0_EN12_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN13 (RW) */
#define RBA_REG_P00_ACCEN0_EN13_POS                                        RBA_REG_P00_UL(13)
#define RBA_REG_P00_ACCEN0_EN13_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN14 (RW) */
#define RBA_REG_P00_ACCEN0_EN14_POS                                        RBA_REG_P00_UL(14)
#define RBA_REG_P00_ACCEN0_EN14_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN15 (RW) */
#define RBA_REG_P00_ACCEN0_EN15_POS                                        RBA_REG_P00_UL(15)
#define RBA_REG_P00_ACCEN0_EN15_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN16 (RW) */
#define RBA_REG_P00_ACCEN0_EN16_POS                                        RBA_REG_P00_UL(16)
#define RBA_REG_P00_ACCEN0_EN16_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN17 (RW) */
#define RBA_REG_P00_ACCEN0_EN17_POS                                        RBA_REG_P00_UL(17)
#define RBA_REG_P00_ACCEN0_EN17_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN18 (RW) */
#define RBA_REG_P00_ACCEN0_EN18_POS                                        RBA_REG_P00_UL(18)
#define RBA_REG_P00_ACCEN0_EN18_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN19 (RW) */
#define RBA_REG_P00_ACCEN0_EN19_POS                                        RBA_REG_P00_UL(19)
#define RBA_REG_P00_ACCEN0_EN19_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN20 (RW) */
#define RBA_REG_P00_ACCEN0_EN20_POS                                        RBA_REG_P00_UL(20)
#define RBA_REG_P00_ACCEN0_EN20_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN21 (RW) */
#define RBA_REG_P00_ACCEN0_EN21_POS                                        RBA_REG_P00_UL(21)
#define RBA_REG_P00_ACCEN0_EN21_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN22 (RW) */
#define RBA_REG_P00_ACCEN0_EN22_POS                                        RBA_REG_P00_UL(22)
#define RBA_REG_P00_ACCEN0_EN22_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN23 (RW) */
#define RBA_REG_P00_ACCEN0_EN23_POS                                        RBA_REG_P00_UL(23)
#define RBA_REG_P00_ACCEN0_EN23_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN24 (RW) */
#define RBA_REG_P00_ACCEN0_EN24_POS                                        RBA_REG_P00_UL(24)
#define RBA_REG_P00_ACCEN0_EN24_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN25 (RW) */
#define RBA_REG_P00_ACCEN0_EN25_POS                                        RBA_REG_P00_UL(25)
#define RBA_REG_P00_ACCEN0_EN25_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN26 (RW) */
#define RBA_REG_P00_ACCEN0_EN26_POS                                        RBA_REG_P00_UL(26)
#define RBA_REG_P00_ACCEN0_EN26_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN27 (RW) */
#define RBA_REG_P00_ACCEN0_EN27_POS                                        RBA_REG_P00_UL(27)
#define RBA_REG_P00_ACCEN0_EN27_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN28 (RW) */
#define RBA_REG_P00_ACCEN0_EN28_POS                                        RBA_REG_P00_UL(28)
#define RBA_REG_P00_ACCEN0_EN28_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN29 (RW) */
#define RBA_REG_P00_ACCEN0_EN29_POS                                        RBA_REG_P00_UL(29)
#define RBA_REG_P00_ACCEN0_EN29_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN30 (RW) */
#define RBA_REG_P00_ACCEN0_EN30_POS                                        RBA_REG_P00_UL(30)
#define RBA_REG_P00_ACCEN0_EN30_LEN                                        RBA_REG_P00_UL(1)

/* RBA_REG_P00_ACCEN0_EN31 (RW) */
#define RBA_REG_P00_ACCEN0_EN31_POS                                        RBA_REG_P00_UL(31)
#define RBA_REG_P00_ACCEN0_EN31_LEN                                        RBA_REG_P00_UL(1)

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
