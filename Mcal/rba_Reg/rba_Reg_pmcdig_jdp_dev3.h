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

#ifndef RBA_PMCDIG_JDP_DEV3_H
#define RBA_PMCDIG_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PMCDIG_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PMCDIG on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 GR_S;                                            //[0xFFFA0400] : Supply Gauge Status Register
    volatile uint32 GR_P;                                            //[0xFFFA0404] : Pending Gauge Status Register
    volatile uint32 IE_P;                                            //[0xFFFA0408] : Interrupt Enable Pending Register
    volatile uint32 RESERVED0[5];                                    //[0xFFFA040C...0xFFFA041F] : reserved space
    volatile uint32 EPR_VD2;                                         //[0xFFFA0420] : LVD098 Event Pending register VD2
    volatile uint32 RESERVED1[3];                                    //[0xFFFA0424...0xFFFA042F] : reserved space
    volatile uint32 EPR_VD3;                                         //[0xFFFA0430] : LVD108 Event Pending register VD3
    volatile uint32 REE_VD3;                                         //[0xFFFA0434] : Reset Event Enable VD3
    volatile uint32 RES_VD3;                                         //[0xFFFA0438] : Reset Event Selection VD3
    volatile uint32 FEE_VD3;                                         //[0xFFFA043C...0xFFFA043F] : reserved space
    volatile uint32 EPR_VD4;                                         //[0xFFFA0440] : LVD114 Event Pending register VD4
    volatile uint32 REE_VD4;                                         //[0xFFFA0444] : Reset Event Enable VD4
    volatile uint32 RES_VD4;                                         //[0xFFFA0448] : Reset Event Selection VD4
    volatile uint32 FEE_VD4;                                         //[0xFFFA044C...0xFFFA046F] : reserved space
    volatile uint32 RESERVED2[8];
    volatile uint32 EPR_VD7;                                         //[0xFFFA0470] : HVD140 Event Pending register VD7
    volatile uint32 REE_VD7;                                         //[0xFFFA0474] : Reset Event Enable VD7
    volatile uint32 RES_VD7;                                         //[0xFFFA0478] : Reset Event Selection VD7
    volatile uint32 FEE_VD7;                                         //[0xFFFA047C] : Reset Event Selection VD7
    volatile uint32 RESERVED4[4];                                    //[0xFFFA047C...0xFFFA048F] : reserved space
    volatile uint32 EPR_VD9;                                         //[0xFFFA0490] : LVD280 Event Pending register VD9
    volatile uint32 REE_VD9;                                         //[0xFFFA0494] : Reset Event Enable VD9
    volatile uint32 RES_VD9;                                         //[0xFFFA0498] : Reset Event Selection VD9
    volatile uint32 FEE_VD9;                                         //[0xFFFA049C...0xFFFA049F] : reserved space
    volatile uint32 EPR_VD10;                                        //[0xFFFA04A0] : LVD300 Event Pending register VD10
    volatile uint32 REE_VD10;                                        //[0xFFFA04A4] : Reset Event Enable VD10
    volatile uint32 RES_VD10;                                        //[0xFFFA04A8] : Reset Event Selection VD10
    volatile uint32 FEE_VD10;                                        //[0xFFFA04A8] : Reset Event Selection VD10
    volatile uint32 RESERVED6[4];                                    //[0xFFFA04AC...0xFFFA04BF] : reserved space
    volatile uint32 EPR_VD12;                                        //[0xFFFA04C0] : HVD360 Event Pending register VD12
    volatile uint32 REE_VD12;                                        //[0xFFFA04C4] : Reset Event Enable VD12
    volatile uint32 RES_VD12;                                        //[0xFFFA04C8] : Reset Event Selection VD12
    volatile uint32 FEE_VD12;                                        //[0xFFFA04CC...0xFFFA04CF] : reserved space
    volatile uint32 EPR_VD13;                                        //[0xFFFA04D0] : LVD360 Event Pending register VD13
    volatile uint32 REE_VD13;                                        //[0xFFFA04D4] : Reset Event Enable VD13
    volatile uint32 RES_VD13;                                        //[0xFFFA04D8] : Reset Event Selection VD13
    volatile uint32 FEE_VD13;                                        //[0xFFFA04DC...0xFFFA04DF] : reserved space
    volatile uint32 EPR_VD14;                                        //[0xFFFA04E0] : LVD400 Event Pending register VD14
    volatile uint32 REE_VD14;                                        //[0xFFFA04E4] : Reset Event Enable VD14
    volatile uint32 RES_VD14;                                        //[0xFFFA04E8] : Reset Event Selection VD14
    volatile uint32 FEE_VD14;                                        //[0xFFFA04EC...0xFFFA04EF] : reserved space
    volatile uint32 EPR_VD15;                                        //[0xFFFA04F0] : HVD600 Event Pending register VD15
    volatile uint32 REE_VD15;                                        //[0xFFFA04F4] : Reset Event Enable VD15
    volatile uint32 RES_VD15;                                        //[0xFFFA04F8] : Reset Event Selection VD15
    volatile uint32 FEE_VD15;                                        //[0xFFFA04F8] : Reset Event Selection VD15
    volatile uint32 RESERVED10[1];                                   //[0xFFFA04FC...0xFFFA050F] : reserved space
    volatile uint32 VSIO;                                            //[0xFFFA04F8] : Reset Event Selection VD15
    volatile uint32 RESERVED11[4];                                   //[0xFFFA04FC...0xFFFA050F] : reserved space
    volatile uint32 TRIM_VD3_C;                                      //[0xFFFA0510] : Trimming register for LVD114 hot point
    volatile uint32 TRIM_VD3_F;                                      //[0xFFFA0514] : Trimming register for LVD114 flash
    volatile uint32 TRIM_VD3_P;                                      //[0xFFFA0518] : Trimming register for LVD114 PLL
    volatile uint32 TRIM_VD4_C;                                      //[0xFFFA051C] : Trimming register for LVD114 cold point
    volatile uint32 TRIM_VD7_C;                                      //[0xFFFA0520] : Trimming register for HVD140 cold point
    volatile uint32 TRIM_VD7_F;                                      //[0xFFFA0524] : Trimming register for HVD140 Flash
    volatile uint32 RESERVED12[1];                                   //[0xFFFA0528...0xFFFA052B] : reserved space
    volatile uint32 TRIM_VD9_C;                                      //[0xFFFA052C] : Trimming register for LVD280 cold point
    volatile uint32 TRIM_VD9_F;                                      //[0xFFFA0530] : Trimming register for LVD280 flash
    volatile uint32 TRIM_VD9_IM;                                     //[0xFFFA0534] : Trimming register for LVD280 I/O main
    volatile uint32 TRIM_VD9_IJ;                                     //[0xFFFA0538] : Trimming register for LVD280 I/O JTAG
    volatile uint32 TRIM_VD9_IF;                                     //[0xFFFA053C] : Trimming register for LVD280 I/O FlexRay
    volatile uint32 TRIM_VD9_O;                                      //[0xFFFA0540] : Trimming register for LVD280 Osc
    volatile uint32 TRIM_VD10_F;                                     //[0xFFFA0544] : Trimming register for LVD300 Flash
    volatile uint32 TRIM_VD12_F;                                     //[0xFFFA0548] : Trimming register for HVD360 Flash
    volatile uint32 TRIM_VD13_IM;                                    //[0xFFFA054C] : Trimming register for LVD360 I/O main
    volatile uint32 TRIM_VD13_A;                                     //[0xFFFA0550] : Trimming register for LVD360 ADC
    volatile uint32 TRIM_VD14_IM;                                    //[0xFFFA0554] : Trimming register for LVD400 I/O main
    volatile uint32 TRIM_VD14_A;                                     //[0xFFFA0558] : Trimming register for LVD400 ADC
    volatile uint32 TRIM_VD15_C;                                     //[0xFFFA055C] : - Trimming register for HVD600 cold point
    volatile uint32 TRIM_VD15_A;                                     //[0xFFFA0560] : Trimming register for HVD600 ADC
    volatile uint32 RESERVED13[39];                                  //[0xFFFA0564...0xFFFA05FF] : reserved space
    volatile uint32 BG_CTRIM_C;                                      //[0xFFFA0600] : Trimming register for BandGap Curvature for cold temp point
    volatile uint32 BG_CTRIM_R;                                      //[0xFFFA0604] : Trimming register for BandGap Curvature for room temp point
    volatile uint32 BG_CTRIM_H;                                      //[0xFFFA0608] : Trimming register for BandGap Curvature for hot temp point
    volatile uint32 RESERVED14[1];                                   //[0xFFFA060C...0xFFFA060F] : reserved space
    volatile uint32 BG_ATRIM_C;                                      //[0xFFFA0610] : Trimming register for BandGap Absolute for cold temp point
    volatile uint32 BG_ATRIM_R;                                      //[0xFFFA0614] : Trimming register for BandGap Absolute for room temp point
    volatile uint32 BG_ATRIM_H;                                      //[0xFFFA0618] : Trimming register for BandGap Absolute for hot temp point
    volatile uint32 RESERVED15[1];                                   //[0xFFFA061C...0xFFFA061F] : reserved space
    volatile uint32 VREG3P3_TRIM;                                    //[0xFFFA0620] : Trimming register for 3.3 V Voltage Regulator
    volatile uint32 VREG1P2_TRIM;                                    //[0xFFFA0624] : Trimming register for 1.2 V Voltage Regulator
    volatile uint32 RESERVED16[54];                                  //[0xFFFA0628...0xFFFA06FF] : reserved space
    volatile uint32 EPR_TD;                                          //[0xFFFA0700] : Temperature Event Pending register
    volatile uint32 REE_TD;                                          //[0xFFFA0704] : Temperature Reset Event Enable register
    volatile uint32 RES_TD;                                          //[0xFFFA0708] : Temperature Reset Event Selection register
    volatile uint32 CTL_TD;                                          //[0xFFFA070C] : Temperature detector configuration register
    volatile uint32 NT_TD0;                                          //[0xFFFA0710] : Temperature detector trimming register
    volatile uint32 NT_TD2;                                          //[0xFFFA0714] : Temperature detector trimming register
    volatile uint32 FEE_TD;                                          //[0xFFFA0714] : Temperature detector trimming register
    volatile uint32 RESERVED17[5];                                   //[0xFFFA0718...0xFFFA072F] : reserved space
    volatile uint32 ADC_BGT;                                         //[0xFFFA0730] : ADC Bandgap trimming register
    volatile uint32 RESERVED18[3];                                   //[0xFFFA0734...0xFFFA073F] : reserved space
    volatile uint32 VD_UTST;                                         //[0xFFFA0740] : Voltage Detect User Mode Test Register
    volatile uint32 ADC_CH;                                          //[0xFFFA0744] : ADC Channel Select Register
    volatile uint32 RESERVED19[2];                                   //[0xFFFA0734...0xFFFA073F] : reserved space
    volatile uint32 SBRAM_BRDET;                                     //[0xFFFA0740] : Voltage Detect User Mode Test Register
} rba_Reg_PMCDIG_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PMCDIG_tst PMCDIG        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PMCDIG_GR_S_VD3 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD3_POS                                        RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_GR_S_VD3_LEN                                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD4 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD4_POS                                        RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_GR_S_VD4_LEN                                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD7 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD7_POS                                        RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_GR_S_VD7_LEN                                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD9 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD9_POS                                        RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_GR_S_VD9_LEN                                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD10 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD10_POS                                       RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_GR_S_VD10_LEN                                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD12 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD12_POS                                       RBA_REG_PMCDIG_UL(12)
#define RBA_REG_PMCDIG_GR_S_VD12_LEN                                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD13 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD13_POS                                       RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_GR_S_VD13_LEN                                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD14 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD14_POS                                       RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_GR_S_VD14_LEN                                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_VD15 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD15_POS                                       RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_GR_S_VD15_LEN                                       RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD3_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD3_C_POS                                      RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_GR_P_VD3_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD3_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD3_F_POS                                      RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_GR_P_VD3_F_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD3_P (RO) */
#define RBA_REG_PMCDIG_GR_P_VD3_P_POS                                      RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_GR_P_VD3_P_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD4_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD4_C_POS                                      RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_GR_P_VD4_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD7_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD7_C_POS                                      RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_GR_P_VD7_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD7_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD7_F_POS                                      RBA_REG_PMCDIG_UL(5)
#define RBA_REG_PMCDIG_GR_P_VD7_F_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_C_POS                                      RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_GR_P_VD9_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_F_POS                                      RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_GR_P_VD9_F_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_IM (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_IM_POS                                     RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_GR_P_VD9_IM_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_IJ (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_IJ_POS                                     RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_GR_P_VD9_IJ_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_IF (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_IF_POS                                     RBA_REG_PMCDIG_UL(12)
#define RBA_REG_PMCDIG_GR_P_VD9_IF_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_O (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_O_POS                                      RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_GR_P_VD9_O_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD10_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD10_F_POS                                     RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_GR_P_VD10_F_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD12_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD12_F_POS                                     RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_GR_P_VD12_F_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD13_IM (RO) */
#define RBA_REG_PMCDIG_GR_P_VD13_IM_POS                                    RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_GR_P_VD13_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD13_A (RO) */
#define RBA_REG_PMCDIG_GR_P_VD13_A_POS                                     RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_GR_P_VD13_A_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_IM (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_IM_POS                                    RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_GR_P_VD14_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD14_A (RO) */
#define RBA_REG_PMCDIG_GR_P_VD14_A_POS                                     RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_GR_P_VD14_A_LEN                                     RBA_REG_PMCDIG_UL(1)

 /* RBA_REG_PMCDIG_GR_P_VD15_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD15_C_POS                                     RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_GR_P_VD15_C_LEN                                     RBA_REG_PMCDIG_UL(1)

 /* RBA_REG_PMCDIG_GR_P_VD15_A (RO) */
#define RBA_REG_PMCDIG_GR_P_VD15_A_POS                                     RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_GR_P_VD15_A_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD3IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD3IE_C_POS                                    RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_IE_P_VD3IE_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD3IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD3IE_F_POS                                    RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_IE_P_VD3IE_F_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD3IE_P (RW) */
#define RBA_REG_PMCDIG_IE_P_VD3IE_P_POS                                    RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_IE_P_VD3IE_P_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD4IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD4IE_C_POS                                    RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_IE_P_VD4IE_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD7IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD7IE_C_POS                                    RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_IE_P_VD7IE_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD7IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD7IE_F_POS                                    RBA_REG_PMCDIG_UL(5)
#define RBA_REG_PMCDIG_IE_P_VD7IE_F_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_C_POS                                    RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_IE_P_VD9IE_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_F_POS                                    RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_IE_P_VD9IE_F_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_IM (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_IM_POS                                   RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_IE_P_VD9IE_IM_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_IJ (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_IJ_POS                                   RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_IE_P_VD9IE_IJ_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_IF (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_IF_POS                                   RBA_REG_PMCDIG_UL(12)
#define RBA_REG_PMCDIG_IE_P_VD9IE_IF_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_O (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_O_POS                                    RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_IE_P_VD9IE_O_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD10IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD10IE_F_POS                                   RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_IE_P_VD10IE_F_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD12IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD12IE_F_POS                                   RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_IE_P_VD12IE_F_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD13IE_IM (RW) */
#define RBA_REG_PMCDIG_IE_P_VD13IE_IM_POS                                  RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_IE_P_VD13IE_IM_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD13IE_A (RW) */
#define RBA_REG_PMCDIG_IE_P_VD13IE_A_POS                                   RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_IE_P_VD13IE_A_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD14IE_IM (RW) */
#define RBA_REG_PMCDIG_IE_P_VD14IE_IM_POS                                  RBA_REG_PMCDIG_UL(21)
#define RBA_REG_PMCDIG_IE_P_VD14IE_IM_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD14IE_A (RW) */
#define RBA_REG_PMCDIG_IE_P_VD14IE_A_POS                                   RBA_REG_PMCDIG_UL(22)
#define RBA_REG_PMCDIG_IE_P_VD14IE_A_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD15IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD15IE_C_POS                                   RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_IE_P_VD15IE_C_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD15IE_A (RW) */
#define RBA_REG_PMCDIG_IE_P_VD15IE_A_POS                                   RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_IE_P_VD15IE_A_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_IE_EN (RW) */
#define RBA_REG_PMCDIG_IE_P_IE_EN_POS                                      RBA_REG_PMCDIG_UL(31)
#define RBA_REG_PMCDIG_IE_P_IE_EN_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD2_LVD2_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD2_LVD2_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD2_LVD2_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD2_LVD2_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD2_LVD2_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD2_LVD2_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD3_LVD3_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD3_LVD3_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD3_LVD3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD3_LVD3_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD3_LVD3_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD3_LVD3_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD3_LVD3_P (W1C) */
#define RBA_REG_PMCDIG_EPR_VD3_LVD3_P_POS                                  RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_EPR_VD3_LVD3_P_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD3_LVD3_C (RW) */
#define RBA_REG_PMCDIG_REE_VD3_LVD3_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD3_LVD3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD3_LVD3_F (RW) */
#define RBA_REG_PMCDIG_REE_VD3_LVD3_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD3_LVD3_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD3_LVD3_P (RW) */
#define RBA_REG_PMCDIG_REE_VD3_LVD3_P_POS                                  RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_REE_VD3_LVD3_P_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD3_LVD3_C (RW) */
#define RBA_REG_PMCDIG_RES_VD3_LVD3_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD3_LVD3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD3_LVD3_F (RW) */
#define RBA_REG_PMCDIG_RES_VD3_LVD3_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_RES_VD3_LVD3_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD3_LVD3_P (RW) */
#define RBA_REG_PMCDIG_RES_VD3_LVD3_P_POS                                  RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_RES_VD3_LVD3_P_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD3_FEE3_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD3_FEE3_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD3_FEE3_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD3_FEE3_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD3_FEE3_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD3_FEE3_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD3_FEE3_P (RW) */
#define RBA_REG_PMCDIG_FEE_VD3_FEE3_P_POS                                  RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_FEE_VD3_FEE3_P_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD4_LVD4_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD4_LVD4_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD4_LVD4_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD4_LVD4_C (RW) */
#define RBA_REG_PMCDIG_REE_VD4_LVD4_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD4_LVD4_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD4_LVD4_C (RW) */
#define RBA_REG_PMCDIG_RES_VD4_LVD4_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD4_LVD4_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD4_FEE4_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD4_FEE4_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD4_FEE4_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD7_HVD7_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD7_HVD7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD7_HVD7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD7_HVD7_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD7_HVD7_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD7_HVD7_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD7_HVD7_C (RW) */
#define RBA_REG_PMCDIG_REE_VD7_HVD7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD7_HVD7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD7_HVD7_F (RW) */
#define RBA_REG_PMCDIG_REE_VD7_HVD7_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD7_HVD7_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD7_HVD7_C (W1C) */
#define RBA_REG_PMCDIG_RES_VD7_HVD7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD7_HVD7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD7_HVD7_F (W1C) */
#define RBA_REG_PMCDIG_RES_VD7_HVD7_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_RES_VD7_HVD7_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD7_FEE7_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD7_FEE7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD7_FEE7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD7_FEE7_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD7_FEE7_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD7_FEE7_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_IM (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IM_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IM_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_IJ (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IJ_POS                                 RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IJ_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_IF (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IF_POS                                 RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IF_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_O (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_C (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_F (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_IM (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IM_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IM_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_IJ (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IJ_POS                                 RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IJ_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_IF (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IF_POS                                 RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IF_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_O (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_C (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_F (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_IM (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IM_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IM_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_IJ (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IJ_POS                                 RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IJ_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_IF (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IF_POS                                 RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IF_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_O (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_IM (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IM_POS                                 RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IM_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_IJ (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IJ_POS                                 RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IJ_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_IF (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IF_POS                                 RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IF_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_O (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD10_LVD10_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD10_LVD10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD10_LVD10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD10_LVD10_F (RW) */
#define RBA_REG_PMCDIG_REE_VD10_LVD10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD10_LVD10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD10_LVD10_F (RW) */
#define RBA_REG_PMCDIG_RES_VD10_LVD10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_RES_VD10_LVD10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD10_FEE10_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD10_FEE10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD10_FEE10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD12_HVD12_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD12_HVD12_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD12_HVD12_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD12_HVD12_F (RW) */
#define RBA_REG_PMCDIG_REE_VD12_HVD12_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD12_HVD12_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD12_HVD12_F (RW) */
#define RBA_REG_PMCDIG_RES_VD12_HVD12_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_RES_VD12_HVD12_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD12_FEE12_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD12_FEE12_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD12_FEE12_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD13_LVD13_IM (W1C) */
#define RBA_REG_PMCDIG_EPR_VD13_LVD13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_EPR_VD13_LVD13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD13_LVD13_A (W1C) */
#define RBA_REG_PMCDIG_EPR_VD13_LVD13_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_EPR_VD13_LVD13_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD13_LVD13_IM (RW) */
#define RBA_REG_PMCDIG_REE_VD13_LVD13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_REE_VD13_LVD13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD13_LVD13_A (RW) */
#define RBA_REG_PMCDIG_REE_VD13_LVD13_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_REE_VD13_LVD13_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD13_LVD13_IM (RW) */
#define RBA_REG_PMCDIG_RES_VD13_LVD13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_RES_VD13_LVD13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD13_LVD13_A (RW) */
#define RBA_REG_PMCDIG_RES_VD13_LVD13_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_RES_VD13_LVD13_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD13_FEE13_IM (RW) */
#define RBA_REG_PMCDIG_FEE_VD13_FEE13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_FEE_VD13_FEE13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD13_FEE13_A (RW) */
#define RBA_REG_PMCDIG_FEE_VD13_FEE13_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_FEE_VD13_FEE13_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD14_LVD14_IM (W1C) */
#define RBA_REG_PMCDIG_EPR_VD14_LVD14_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_EPR_VD14_LVD14_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD14_LVD14_A (W1C) */
#define RBA_REG_PMCDIG_EPR_VD14_LVD14_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_EPR_VD14_LVD14_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD14_LVD14_IM (RW) */
#define RBA_REG_PMCDIG_REE_VD14_LVD14_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_REE_VD14_LVD14_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD14_LVD14_A (RW) */
#define RBA_REG_PMCDIG_REE_VD14_LVD14_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_REE_VD14_LVD14_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD14_LVD14_IM (RW) */
#define RBA_REG_PMCDIG_RES_VD14_LVD14_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_RES_VD14_LVD14_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD14_LVD14_A (RW) */
#define RBA_REG_PMCDIG_RES_VD14_LVD14_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_RES_VD14_LVD14_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD14_FEE14_IM (RW) */
#define RBA_REG_PMCDIG_FEE_VD14_FEE14_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_FEE_VD14_FEE14_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD14_FEE14_A (RW) */
#define RBA_REG_PMCDIG_FEE_VD14_FEE14_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_FEE_VD14_FEE14_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD15_HVD15_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD15_HVD15_C_POS                                RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD15_HVD15_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD15_HVD15_A (W1C) */
#define RBA_REG_PMCDIG_EPR_VD15_HVD15_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_EPR_VD15_HVD15_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD15_HVD15_C (RW) */
#define RBA_REG_PMCDIG_REE_VD15_HVD15_C_POS                                RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD15_HVD15_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD15_HVD15_A (RW) */
#define RBA_REG_PMCDIG_REE_VD15_HVD15_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_REE_VD15_HVD15_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD15_HVD15_C (RW) */
#define RBA_REG_PMCDIG_RES_VD15_HVD15_C_POS                                RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD15_HVD15_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD15_HVD15_A (RW) */
#define RBA_REG_PMCDIG_RES_VD15_HVD15_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_RES_VD15_HVD15_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD15_FEE15_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD15_FEE15_C_POS                                RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD15_FEE15_C_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD15_FEE15_A (RW) */
#define RBA_REG_PMCDIG_FEE_VD15_FEE15_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_FEE_VD15_FEE15_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_TRIM_VD3_C_TRIM_VD3_C (RW) */
#define RBA_REG_PMCDIG_TRIM_VD3_C_TRIM_VD3_C_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD3_C_TRIM_VD3_C_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD3_F_TRIM_VD3_F (RW) */
#define RBA_REG_PMCDIG_TRIM_VD3_F_TRIM_VD3_F_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD3_F_TRIM_VD3_F_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD3_P_TRIM_VD3_P (RW) */
#define RBA_REG_PMCDIG_TRIM_VD3_P_TRIM_VD3_P_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD3_P_TRIM_VD3_P_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD4_C_TRIM_VD4_C (RW) */
#define RBA_REG_PMCDIG_TRIM_VD4_C_TRIM_VD4_C_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD4_C_TRIM_VD4_C_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD7_C_TRIM_VD7_C (RW) */
#define RBA_REG_PMCDIG_TRIM_VD7_C_TRIM_VD7_C_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD7_C_TRIM_VD7_C_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD7_F_TRIM_VD7_F (RW) */
#define RBA_REG_PMCDIG_TRIM_VD7_F_TRIM_VD7_F_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD7_F_TRIM_VD7_F_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD9_C_TRIM_VD9_C (RW) */
#define RBA_REG_PMCDIG_TRIM_VD9_C_TRIM_VD9_C_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD9_C_TRIM_VD9_C_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD9_F_TRIM_VD9_F (RW) */
#define RBA_REG_PMCDIG_TRIM_VD9_F_TRIM_VD9_F_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD9_F_TRIM_VD9_F_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD9_IM_TRIM_VD9_IM (RW) */
#define RBA_REG_PMCDIG_TRIM_VD9_IM_TRIM_VD9_IM_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD9_IM_TRIM_VD9_IM_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD9_IJ_TRIM_VD9_IJ (RW) */
#define RBA_REG_PMCDIG_TRIM_VD9_IJ_TRIM_VD9_IJ_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD9_IJ_TRIM_VD9_IJ_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD9_IF_TRIM_VD9_IF (RW) */
#define RBA_REG_PMCDIG_TRIM_VD9_IF_TRIM_VD9_IF_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD9_IF_TRIM_VD9_IF_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD9_O_TRIM_VD9_O (RW) */
#define RBA_REG_PMCDIG_TRIM_VD9_O_TRIM_VD9_O_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD9_O_TRIM_VD9_O_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD10_F_TRIM_VD10_F (RW) */
#define RBA_REG_PMCDIG_TRIM_VD10_F_TRIM_VD10_F_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD10_F_TRIM_VD10_F_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD12_F_TRIM_VD12_F (RW) */
#define RBA_REG_PMCDIG_TRIM_VD12_F_TRIM_VD12_F_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD12_F_TRIM_VD12_F_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD13_IM_TRIM_VD13_IM (RW) */
#define RBA_REG_PMCDIG_TRIM_VD13_IM_TRIM_VD13_IM_POS                       RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD13_IM_TRIM_VD13_IM_LEN                       RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD13_A_TRIM_VD13_A (RW) */
#define RBA_REG_PMCDIG_TRIM_VD13_A_TRIM_VD13_A_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD13_A_TRIM_VD13_A_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD14_IM_TRIM_VD14_IM (RW) */
#define RBA_REG_PMCDIG_TRIM_VD14_IM_TRIM_VD14_IM_POS                       RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD14_IM_TRIM_VD14_IM_LEN                       RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD14_A_TRIM_VD14_A (RW) */
#define RBA_REG_PMCDIG_TRIM_VD14_A_TRIM_VD14_A_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD14_A_TRIM_VD14_A_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD15_C_TRIM_VD15_C (RW) */
#define RBA_REG_PMCDIG_TRIM_VD15_C_TRIM_VD15_C_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD15_C_TRIM_VD15_C_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_TRIM_VD15_A_TRIM_VD15_A (RW) */
#define RBA_REG_PMCDIG_TRIM_VD15_A_TRIM_VD15_A_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_TRIM_VD15_A_TRIM_VD15_A_LEN                         RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_CTRIM_C_BG_CTRIM_C (RW) */
#define RBA_REG_PMCDIG_BG_CTRIM_C_BG_CTRIM_C_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BG_CTRIM_C_BG_CTRIM_C_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_CTRIM_C_BG_CTRIM_C_EN (RW) */
#define RBA_REG_PMCDIG_BG_CTRIM_C_BG_CTRIM_C_EN_POS                        RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_BG_CTRIM_C_BG_CTRIM_C_EN_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BG_CTRIM_R_BG_CTRIM_R (RW) */
#define RBA_REG_PMCDIG_BG_CTRIM_R_BG_CTRIM_R_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BG_CTRIM_R_BG_CTRIM_R_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_CTRIM_R_BG_CTRIM_R_EN (RW) */
#define RBA_REG_PMCDIG_BG_CTRIM_R_BG_CTRIM_R_EN_POS                        RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_BG_CTRIM_R_BG_CTRIM_R_EN_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BG_CTRIM_H_BG_CTRIM_H (RW) */
#define RBA_REG_PMCDIG_BG_CTRIM_H_BG_CTRIM_H_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BG_CTRIM_H_BG_CTRIM_H_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_CTRIM_H_BG_CTRIM_H_EN (RW) */
#define RBA_REG_PMCDIG_BG_CTRIM_H_BG_CTRIM_H_EN_POS                        RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_BG_CTRIM_H_BG_CTRIM_H_EN_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BG_ATRIM_C_BG_ATRIM_C (RW) */
#define RBA_REG_PMCDIG_BG_ATRIM_C_BG_ATRIM_C_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BG_ATRIM_C_BG_ATRIM_C_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_ATRIM_C_BG_ATRIM_C_EN (RW) */
#define RBA_REG_PMCDIG_BG_ATRIM_C_BG_ATRIM_C_EN_POS                        RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_BG_ATRIM_C_BG_ATRIM_C_EN_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BG_ATRIM_R_BG_ATRIM_R (RW) */
#define RBA_REG_PMCDIG_BG_ATRIM_R_BG_ATRIM_R_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BG_ATRIM_R_BG_ATRIM_R_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_ATRIM_R_BG_ATRIM_R_EN (RW) */
#define RBA_REG_PMCDIG_BG_ATRIM_R_BG_ATRIM_R_EN_POS                        RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_BG_ATRIM_R_BG_ATRIM_R_EN_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_BG_ATRIM_H_BG_ATRIM_H (RW) */
#define RBA_REG_PMCDIG_BG_ATRIM_H_BG_ATRIM_H_POS                           RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_BG_ATRIM_H_BG_ATRIM_H_LEN                           RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_BG_ATRIM_H_BG_ATRIM_H_EN (RW) */
#define RBA_REG_PMCDIG_BG_ATRIM_H_BG_ATRIM_H_EN_POS                        RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_BG_ATRIM_H_BG_ATRIM_H_EN_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VREG3P3_TRIM_VREG3P3_TRIM (RW) */
#define RBA_REG_PMCDIG_VREG3P3_TRIM_VREG3P3_TRIM_POS                       RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_VREG3P3_TRIM_VREG3P3_TRIM_LEN                       RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_VREG1P2_TRIM_VREG1P2_TRIM (RW) */
#define RBA_REG_PMCDIG_VREG1P2_TRIM_VREG1P2_TRIM_POS                       RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_VREG1P2_TRIM_VREG1P2_TRIM_LEN                       RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_EPR_TD_TEMP_0 (W1C) */
#define RBA_REG_PMCDIG_EPR_TD_TEMP_0_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_TD_TEMP_0_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_TD_TEMP_2 (W1C) */
#define RBA_REG_PMCDIG_EPR_TD_TEMP_2_POS                                   RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_EPR_TD_TEMP_2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_TD_TEMP_3 (W1C) */
#define RBA_REG_PMCDIG_EPR_TD_TEMP_3_POS                                   RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_EPR_TD_TEMP_3_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_TD_TEMP_0 (RW) */
#define RBA_REG_PMCDIG_REE_TD_TEMP_0_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_TD_TEMP_0_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_TD_TEMP_2 (RW) */
#define RBA_REG_PMCDIG_REE_TD_TEMP_2_POS                                   RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_REE_TD_TEMP_2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_TD_TEMP_3 (RW) */
#define RBA_REG_PMCDIG_REE_TD_TEMP_3_POS                                   RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_REE_TD_TEMP_3_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_TD_TEMP_0 (RW) */
#define RBA_REG_PMCDIG_RES_TD_TEMP_0_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_TD_TEMP_0_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_TD_TEMP_2 (RW) */
#define RBA_REG_PMCDIG_RES_TD_TEMP_2_POS                                   RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_RES_TD_TEMP_2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_TD_TEMP_3 (RW) */
#define RBA_REG_PMCDIG_RES_TD_TEMP_3_POS                                   RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_RES_TD_TEMP_3_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS0 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS0_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS0_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS2 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS2_POS                                  RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS2_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS3 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS3_POS                                  RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS3_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_AOUT_EN (RW) */
#define RBA_REG_PMCDIG_CTL_TD_AOUT_EN_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_CTL_TD_AOUT_EN_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_DOUT_EN (RW) */
#define RBA_REG_PMCDIG_CTL_TD_DOUT_EN_POS                                  RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_CTL_TD_DOUT_EN_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER_POS                           RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER_LEN                           RBA_REG_PMCDIG_UL(5)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER_POS                            RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER_LEN                            RBA_REG_PMCDIG_UL(5)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_TS0IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_TS0IE_POS                               RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_TS0IE_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_TS2IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_TS2IE_POS                               RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_TS2IE_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_TS3IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_TS3IE_POS                               RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_TS3IE_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_NT_TD0_TRIM_TEMP0 (RW) */
#define RBA_REG_PMCDIG_NT_TD0_TRIM_TEMP0_POS                               RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_NT_TD0_TRIM_TEMP0_LEN                               RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_NT_TD2_TRIM_TEMP2 (RW) */
#define RBA_REG_PMCDIG_NT_TD2_TRIM_TEMP2_POS                               RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_NT_TD2_TRIM_TEMP2_LEN                               RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_ADC_BGT_LVI_TRIM (RW) */
#define RBA_REG_PMCDIG_ADC_BGT_LVI_TRIM_POS                                RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_ADC_BGT_LVI_TRIM_LEN                                RBA_REG_PMCDIG_UL(4)

/* RBA_REG_PMCDIG_ADC_BGT_VREF_ATRIM (RW) */
#define RBA_REG_PMCDIG_ADC_BGT_VREF_ATRIM_POS                              RBA_REG_PMCDIG_UL(4)
#define RBA_REG_PMCDIG_ADC_BGT_VREF_ATRIM_LEN                              RBA_REG_PMCDIG_UL(5)

/* RBA_REG_PMCDIG_ADC_BGT_VBG_CTRIM (RW) */
#define RBA_REG_PMCDIG_ADC_BGT_VBG_CTRIM_POS                               RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_ADC_BGT_VBG_CTRIM_LEN                               RBA_REG_PMCDIG_UL(4)

/* RBA_REG_PMCDIG_ADC_BGT_BG_SLCT (RW) */
#define RBA_REG_PMCDIG_ADC_BGT_BG_SLCT_POS                                 RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_ADC_BGT_BG_SLCT_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VD_UTST (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VD_UTST_POS                                 RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_VD_UTST_VD_UTST_LEN                                 RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_ADC_CH_ADC_CS (RW) */
#define RBA_REG_PMCDIG_ADC_CH_ADC_CS_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_ADC_CH_ADC_CS_LEN                                   RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_VSIO_VSIO_IM (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IM_POS                                    RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_VSIO_VSIO_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IJ (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IJ_POS                                    RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_VSIO_VSIO_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IF (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IF_POS                                    RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_VSIO_VSIO_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_SBRAM_BRDET_SBRAM_BRDET (W1C) */
#define RBA_REG_PMCDIG_SBRAM_BRDET_SBRAM_BRDET_POS                         RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_SBRAM_BRDET_SBRAM_BRDET_LEN                         RBA_REG_PMCDIG_UL(1)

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
