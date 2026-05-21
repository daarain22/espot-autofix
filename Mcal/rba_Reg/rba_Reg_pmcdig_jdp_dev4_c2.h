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

 #ifndef RBA_PMCDIG_JDP_DEV4_C2_H
 #define RBA_PMCDIG_JDP_DEV4_C2_H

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
    volatile uint32 RESERVED0[9];                                    //[0xFFFA040C...0xFFFA042F] : reserved space
    volatile uint32 EPR_VD3;                                         //[0xFFFA0430] : Event Pending Register
    volatile uint32 REE_VD3;                                         //[0xFFFA0434] : Reset Event Enable Register
    volatile uint32 RES_VD3;                                         //[0xFFFA0438] : Reset Event Select Register
    volatile uint32 FEE_VD3;                                         //[0xFFFA043C] : FCCU Event Enable Register
    volatile uint32 EPR_VD4;                                         //[0xFFFA0440] : LVD108 Event Pending Register
    volatile uint32 REE_VD4;                                         //[0xFFFA0444] : Reset Event Select Register
    volatile uint32 RES_VD4;                                         //[0xFFFA0448] : Reset Event Select Register
    volatile uint32 FEE_VD4;                                         //[0xFFFA044C] : FCCU Event Enable Register
    volatile uint32 RESERVED1[8];                                    //[0xFFFA0450...0xFFFA046F] : reserved space
    volatile uint32 EPR_VD7;                                         //[0xFFFA0470] : Event Pending Register
    volatile uint32 REE_VD7;                                         //[0xFFFA0474] : Reset Event Enable VD7 Register
    volatile uint32 RES_VD7;                                         //[0xFFFA0478] : Reset Event Select Register
    volatile uint32 FEE_VD7;                                         //[0xFFFA047C] : FCCU Event Enable Register
    volatile uint32 EPR_VD8;                                         //[0xFFFA0480] : Event Pending Register
    volatile uint32 REE_VD8;                                         //[0xFFFA0484] : Reset Event Enable Register
    volatile uint32 RES_VD8;                                         //[0xFFFA0488] : Reset Event Select Registerr
    volatile uint32 FEE_VD8;                                         //[0xFFFA048C] : FCCU Event Enable Register
    volatile uint32 EPR_VD9;                                         //[0xFFFA0490] : LVD270 Event Pending Register
    volatile uint32 REE_VD9;                                         //[0xFFFA0494] : Reset Event Enable Register
    volatile uint32 RES_VD9;                                         //[0xFFFA0498] : Reset Event Select Register
    volatile uint32 FEE_VD9;                                         //[0xFFFA049C] : FCCU Event Enable VD9
    volatile uint32 EPR_VD10;                                        //[0xFFFA04A0] : LVD295 Event Pending Register
    volatile uint32 REE_VD10;                                        //[0xFFFA04A4] : Reset Event Enable Register
    volatile uint32 RESERVED2[1];                                    //[0xFFFA04A8...0xFFFA04AB] : reserved space
    volatile uint32 FEE_VD10;                                        //[0xFFFA04AC] : FCCU Event Enable Register
    volatile uint32 RESERVED3[4];                                    //[0xFFFA04B0...0xFFFA04BF] : reserved space
    volatile uint32 EPR_VD12;                                        //[0xFFFA04C0] : HVD360 Event Pending Register
    volatile uint32 REE_VD12;                                        //[0xFFFA04C4] : Reset Event Enable Register
    volatile uint32 RES_VD12;                                        //[0xFFFA04C8] : Reset Event Select Register
    volatile uint32 FEE_VD12;                                        //[0xFFFA04CC] : FCCU Event Enable Register
    volatile uint32 EPR_VD13;                                        //[0xFFFA04D0] : Event Pending Register
    volatile uint32 REE_VD13;                                        //[0xFFFA04D4] : Reset Event Enable Register
    volatile uint32 RES_VD13;                                        //[0xFFFA04D8] : Reset Event Select Register
    volatile uint32 FEE_VD13;                                        //[0xFFFA04DC] : FCCU Event Enable Register
    volatile uint32 EPR_VD14;                                        //[0xFFFA04E0] : Event Pending Register
    volatile uint32 REE_VD14;                                        //[0xFFFA04E4] : Reset Event Enable Register
    volatile uint32 RES_VD14;                                        //[0xFFFA04E8] : Reset Event Select Register
    volatile uint32 FEE_VD14;                                        //[0xFFFA04EC] : FCCU Event Enable Register
    volatile uint32 EPR_VD15;                                        //[0xFFFA04F0] : Event Pending Register
    volatile uint32 REE_VD15;                                        //[0xFFFA04F4] : Reset Event Enable Register
    volatile uint32 RES_VD15;                                        //[0xFFFA04F8] : Reset Event Select Register
    volatile uint32 FEE_VD15;                                        //[0xFFFA04FC] : FCCU Event Enable Register
    volatile uint32 RESERVED4[1];                                    //[0xFFFA0500...0xFFFA0503] : reserved space
    volatile uint32 VSIO;                                            //[0xFFFA0504] : Voltage Supply for I/O Segment Register
    volatile uint32 RESERVED5[126];                                  //[0xFFFA0508...0xFFFA06FF] : reserved space
    volatile uint32 EPR_TD;                                          //[0xFFFA0700] : Event Pending Register
    volatile uint32 REE_TD;                                          //[0xFFFA0704] : Reset Event Enable Register
    volatile uint32 RES_TD;                                          //[0xFFFA0708] : Reset Event Select Register
    volatile uint32 CTL_TD;                                          //[0xFFFA070C] : Temperature Sensor Configuration Register
    volatile uint32 RESERVED6[2];                                    //[0xFFFA0710...0xFFFA0717] : reserved space
    volatile uint32 FEE_TD;                                          //[0xFFFA0718] : Temp Sensor FCCU Event Enable Register
    volatile uint32 RESERVED7[9];                                    //[0xFFFA071C...0xFFFA073F] : reserved space
    volatile uint32 VD_UTST;                                         //[0xFFFA0740] : Voltage Detect User Mode Test Register
    volatile uint32 ADC_CH;                                          //[0xFFFA0744] : ADC Channel Select Register
    volatile uint32 RESERVED8[1];                                    //[0xFFFA0748...0xFFFA074B] : reserved space
    volatile uint32 VREG1P2_CTRL;                                    //[0xFFFA074C] : Voltage Regulator 1.2V Control Register
    volatile uint32 MCR;                                             //[0xFFFA0750] : Module Control Register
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

/* RBA_REG_PMCDIG_GR_S_VD8 (RO) */
#define RBA_REG_PMCDIG_GR_S_VD8_POS                                        RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_GR_S_VD8_LEN                                        RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_GR_S_TS0 (RO) */
#define RBA_REG_PMCDIG_GR_S_TS0_POS                                        RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_GR_S_TS0_LEN                                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_TS2 (RO) */
#define RBA_REG_PMCDIG_GR_S_TS2_POS                                        RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_GR_S_TS2_LEN                                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_S_TS3 (RO) */
#define RBA_REG_PMCDIG_GR_S_TS3_POS                                        RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_GR_S_TS3_LEN                                        RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_GR_P_VD8_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD8_F_POS                                      RBA_REG_PMCDIG_UL(5)
#define RBA_REG_PMCDIG_GR_P_VD8_F_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD8_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD8_C_POS                                      RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_GR_P_VD8_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_C (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_C_POS                                      RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_GR_P_VD9_C_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_EBI (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_EBI_POS                                    RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_GR_P_VD9_EBI_LEN                                    RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_GR_P_VD9_IF2 (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_IF2_POS                                    RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_GR_P_VD9_IF2_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD9_O (RO) */
#define RBA_REG_PMCDIG_GR_P_VD9_O_POS                                      RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_GR_P_VD9_O_LEN                                      RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD10_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD10_F_POS                                     RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_GR_P_VD10_F_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD10_A (RO) */
#define RBA_REG_PMCDIG_GR_P_VD10_A_POS                                     RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_GR_P_VD10_A_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD12_F (RO) */
#define RBA_REG_PMCDIG_GR_P_VD12_F_POS                                     RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_GR_P_VD12_F_LEN                                     RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_GR_P_VD13_IM (RO) */
#define RBA_REG_PMCDIG_GR_P_VD13_IM_POS                                    RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_GR_P_VD13_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_IE_P_VD8IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD8IE_F_POS                                    RBA_REG_PMCDIG_UL(5)
#define RBA_REG_PMCDIG_IE_P_VD8IE_F_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD8IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD8IE_C_POS                                    RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_IE_P_VD8IE_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_C (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_C_POS                                    RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_IE_P_VD9IE_C_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_EBI (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_EBI_POS                                  RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_IE_P_VD9IE_EBI_LEN                                  RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_IE_P_VD9IE_IF2 (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_IF2_POS                                  RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_IE_P_VD9IE_IF2_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD9IE_O (RW) */
#define RBA_REG_PMCDIG_IE_P_VD9IE_O_POS                                    RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_IE_P_VD9IE_O_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD10IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD10IE_F_POS                                   RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_IE_P_VD10IE_F_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD10IE_A (RW) */
#define RBA_REG_PMCDIG_IE_P_VD10IE_A_POS                                   RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_IE_P_VD10IE_A_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD12IE_F (RW) */
#define RBA_REG_PMCDIG_IE_P_VD12IE_F_POS                                   RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_IE_P_VD12IE_F_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_IE_P_VD13IE_IM (RW) */
#define RBA_REG_PMCDIG_IE_P_VD13IE_IM_POS                                  RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_IE_P_VD13IE_IM_LEN                                  RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_REE_VD7_HVD7_C (RW) */
#define RBA_REG_PMCDIG_REE_VD7_HVD7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD7_HVD7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD7_HVD7_C (RW) */
#define RBA_REG_PMCDIG_RES_VD7_HVD7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD7_HVD7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD7_FEE7_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD7_FEE7_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD7_FEE7_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD8_HVD8_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD8_HVD8_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD8_HVD8_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD8_HVD8_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD8_HVD8_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD8_HVD8_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD8_HVD8_C (RW) */
#define RBA_REG_PMCDIG_REE_VD8_HVD8_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD8_HVD8_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD8_HVD8_F (RW) */
#define RBA_REG_PMCDIG_REE_VD8_HVD8_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD8_HVD8_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD8_HVD8_C (RW) */
#define RBA_REG_PMCDIG_RES_VD8_HVD8_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_RES_VD8_HVD8_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD8_HVD8_F (RW) */
#define RBA_REG_PMCDIG_RES_VD8_HVD8_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_RES_VD8_HVD8_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD8_FEE8_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD8_FEE8_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD8_FEE8_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD8_FEE8_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD8_FEE8_F_POS                                  RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD8_FEE8_F_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_C (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_EBI (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_EBI_POS                                RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_EBI_LEN                                RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_IF2 (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IF2_POS                                RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_IF2_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD9_LVD9_O (W1C) */
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_EPR_VD9_LVD9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_C (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_EBI (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_EBI_POS                                RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_EBI_LEN                                RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_REE_VD9_LVD9_IF2 (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IF2_POS                                RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_IF2_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD9_LVD9_O (RW) */
#define RBA_REG_PMCDIG_REE_VD9_LVD9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_REE_VD9_LVD9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_EBI (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_EBI_POS                                RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_EBI_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_IF (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IF_POS                                 RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IF_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD9_LVD9_IF2 (RW) */
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IF2_POS                                RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_RES_VD9_LVD9_IF2_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_C (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_C_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_C_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_EBI (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_EBI_POS                                RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_EBI_LEN                                RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_IF2 (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IF2_POS                                RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_IF2_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD9_FEE9_O (RW) */
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_O_POS                                  RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_FEE_VD9_FEE9_O_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD10_LVD10_F (W1C) */
#define RBA_REG_PMCDIG_EPR_VD10_LVD10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_EPR_VD10_LVD10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_EPR_VD10_LVD10_A (W1C) */
#define RBA_REG_PMCDIG_EPR_VD10_LVD10_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_EPR_VD10_LVD10_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD10_LVD10_F (RW) */
#define RBA_REG_PMCDIG_REE_VD10_LVD10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_REE_VD10_LVD10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_REE_VD10_LVD10_A (RW) */
#define RBA_REG_PMCDIG_REE_VD10_LVD10_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_REE_VD10_LVD10_A_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD10_FEE10_F (RW) */
#define RBA_REG_PMCDIG_FEE_VD10_FEE10_F_POS                                RBA_REG_PMCDIG_UL(6)
#define RBA_REG_PMCDIG_FEE_VD10_FEE10_F_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD10_FEE10_A (RW) */
#define RBA_REG_PMCDIG_FEE_VD10_FEE10_A_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_FEE_VD10_FEE10_A_LEN                                RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_REE_VD13_LVD13_IM (RW) */
#define RBA_REG_PMCDIG_REE_VD13_LVD13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_REE_VD13_LVD13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_RES_VD13_LVD13_IM (RW) */
#define RBA_REG_PMCDIG_RES_VD13_LVD13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_RES_VD13_LVD13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_VD13_FEE13_IM (RW) */
#define RBA_REG_PMCDIG_FEE_VD13_FEE13_IM_POS                               RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_FEE_VD13_FEE13_IM_LEN                               RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_VSIO_VSIO_IM (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IM_POS                                    RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_VSIO_VSIO_IM_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IJ (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IJ_POS                                    RBA_REG_PMCDIG_UL(9)
#define RBA_REG_PMCDIG_VSIO_VSIO_IJ_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IF (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IF_POS                                    RBA_REG_PMCDIG_UL(10)
#define RBA_REG_PMCDIG_VSIO_VSIO_IF_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VSIO_VSIO_IF2 (RW) */
#define RBA_REG_PMCDIG_VSIO_VSIO_IF2_POS                                   RBA_REG_PMCDIG_UL(11)
#define RBA_REG_PMCDIG_VSIO_VSIO_IF2_LEN                                   RBA_REG_PMCDIG_UL(1)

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

/* RBA_REG_PMCDIG_CTL_TD_AOUT_EN (RW) */
#define RBA_REG_PMCDIG_CTL_TD_AOUT_EN_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_CTL_TD_AOUT_EN_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_DOUT_EN (RW) */
#define RBA_REG_PMCDIG_CTL_TD_DOUT_EN_POS                                  RBA_REG_PMCDIG_UL(1)
#define RBA_REG_PMCDIG_CTL_TD_DOUT_EN_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER_POS                           RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_UNDER_LEN                           RBA_REG_PMCDIG_UL(4)

/* RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER_POS                            RBA_REG_PMCDIG_UL(8)
#define RBA_REG_PMCDIG_CTL_TD_TRIM_ADJ_OVER_LEN                            RBA_REG_PMCDIG_UL(4)

/* RBA_REG_PMCDIG_CTL_TD_TS0IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TS0IE_POS                                    RBA_REG_PMCDIG_UL(13)
#define RBA_REG_PMCDIG_CTL_TD_TS0IE_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TS2IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TS2IE_POS                                    RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_CTL_TD_TS2IE_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_CTL_TD_TS3IE (RW) */
#define RBA_REG_PMCDIG_CTL_TD_TS3IE_POS                                    RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_CTL_TD_TS3IE_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS0 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS0_POS                                  RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS0_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS2 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS2_POS                                  RBA_REG_PMCDIG_UL(2)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS2_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_FEE_TD_FEE_TS3 (RW) */
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS3_POS                                  RBA_REG_PMCDIG_UL(3)
#define RBA_REG_PMCDIG_FEE_TD_FEE_TS3_LEN                                  RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VD_UTST (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VD_UTST_POS                                 RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_VD_UTST_VD_UTST_LEN                                 RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_VD_UTST_VOLT1 (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT1_POS                                   RBA_REG_PMCDIG_UL(16)
#define RBA_REG_PMCDIG_VD_UTST_VOLT1_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT2 (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT2_POS                                   RBA_REG_PMCDIG_UL(17)
#define RBA_REG_PMCDIG_VD_UTST_VOLT2_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT3 (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT3_POS                                   RBA_REG_PMCDIG_UL(18)
#define RBA_REG_PMCDIG_VD_UTST_VOLT3_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT4 (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT4_POS                                   RBA_REG_PMCDIG_UL(19)
#define RBA_REG_PMCDIG_VD_UTST_VOLT4_LEN                                   RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT1_EN (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT1_EN_POS                                RBA_REG_PMCDIG_UL(24)
#define RBA_REG_PMCDIG_VD_UTST_VOLT1_EN_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT2_EN (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT2_EN_POS                                RBA_REG_PMCDIG_UL(25)
#define RBA_REG_PMCDIG_VD_UTST_VOLT2_EN_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT3_EN (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT3_EN_POS                                RBA_REG_PMCDIG_UL(26)
#define RBA_REG_PMCDIG_VD_UTST_VOLT3_EN_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_VD_UTST_VOLT4_EN (RW) */
#define RBA_REG_PMCDIG_VD_UTST_VOLT4_EN_POS                                RBA_REG_PMCDIG_UL(27)
#define RBA_REG_PMCDIG_VD_UTST_VOLT4_EN_LEN                                RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_ADC_CH_ADC_CS (RW) */
#define RBA_REG_PMCDIG_ADC_CH_ADC_CS_POS                                   RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_ADC_CH_ADC_CS_LEN                                   RBA_REG_PMCDIG_UL(6)

/* RBA_REG_PMCDIG_VREG1P2_CTRL_VREG1P2_DIS (RW) */
#define RBA_REG_PMCDIG_VREG1P2_CTRL_VREG1P2_DIS_POS                        RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_VREG1P2_CTRL_VREG1P2_DIS_LEN                        RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_MCR_SBRAM_BRDET (W1C) */
#define RBA_REG_PMCDIG_MCR_SBRAM_BRDET_POS                                 RBA_REG_PMCDIG_UL(0)
#define RBA_REG_PMCDIG_MCR_SBRAM_BRDET_LEN                                 RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_MCR_TEST_PIN (RO) */
#define RBA_REG_PMCDIG_MCR_TEST_PIN_POS                                    RBA_REG_PMCDIG_UL(7)
#define RBA_REG_PMCDIG_MCR_TEST_PIN_LEN                                    RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_MCR_USER_SELF_TEST_EN (RW) */
#define RBA_REG_PMCDIG_MCR_USER_SELF_TEST_EN_POS                           RBA_REG_PMCDIG_UL(14)
#define RBA_REG_PMCDIG_MCR_USER_SELF_TEST_EN_LEN                           RBA_REG_PMCDIG_UL(1)

/* RBA_REG_PMCDIG_MCR_ADC_CHSEL_EN (RW) */
#define RBA_REG_PMCDIG_MCR_ADC_CHSEL_EN_POS                                RBA_REG_PMCDIG_UL(15)
#define RBA_REG_PMCDIG_MCR_ADC_CHSEL_EN_LEN                                RBA_REG_PMCDIG_UL(1)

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
