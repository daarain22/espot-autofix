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

#ifndef RBA_MPR_IFX_DEV4_H
#define RBA_MPR_IFX_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MPR_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MPR on tc29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_MPR_DPR0_L_MXCR_OFFSET        0xC000
#define RBA_REG_MPR_DPR1_L_MXCR_OFFSET        0xC008
#define RBA_REG_MPR_DPR2_L_MXCR_OFFSET        0xC010
#define RBA_REG_MPR_DPR3_L_MXCR_OFFSET        0xC018
#define RBA_REG_MPR_DPR4_L_MXCR_OFFSET        0xC020
#define RBA_REG_MPR_DPR5_L_MXCR_OFFSET        0xC028
#define RBA_REG_MPR_DPR6_L_MXCR_OFFSET        0xC030
#define RBA_REG_MPR_DPR7_L_MXCR_OFFSET        0xC038
#define RBA_REG_MPR_DPR8_L_MXCR_OFFSET        0xC040
#define RBA_REG_MPR_DPR9_L_MXCR_OFFSET        0xC048
#define RBA_REG_MPR_DPR10_L_MXCR_OFFSET        0xC050
#define RBA_REG_MPR_DPR11_L_MXCR_OFFSET        0xC058
#define RBA_REG_MPR_DPR12_L_MXCR_OFFSET        0xC060
#define RBA_REG_MPR_DPR13_L_MXCR_OFFSET        0xC068
#define RBA_REG_MPR_DPR14_L_MXCR_OFFSET        0xC070
#define RBA_REG_MPR_DPR15_L_MXCR_OFFSET        0xC078
#define RBA_REG_MPR_DPR0_U_MXCR_OFFSET        0xC004
#define RBA_REG_MPR_DPR1_U_MXCR_OFFSET        0xC00C
#define RBA_REG_MPR_DPR2_U_MXCR_OFFSET        0xC014
#define RBA_REG_MPR_DPR3_U_MXCR_OFFSET        0xC01C
#define RBA_REG_MPR_DPR4_U_MXCR_OFFSET        0xC024
#define RBA_REG_MPR_DPR5_U_MXCR_OFFSET        0xC02C
#define RBA_REG_MPR_DPR6_U_MXCR_OFFSET        0xC034
#define RBA_REG_MPR_DPR7_U_MXCR_OFFSET        0xC03C
#define RBA_REG_MPR_DPR8_U_MXCR_OFFSET        0xC044
#define RBA_REG_MPR_DPR9_U_MXCR_OFFSET        0xC04C
#define RBA_REG_MPR_DPR10_U_MXCR_OFFSET        0xC054
#define RBA_REG_MPR_DPR11_U_MXCR_OFFSET        0xC05C
#define RBA_REG_MPR_DPR12_U_MXCR_OFFSET        0xC064
#define RBA_REG_MPR_DPR13_U_MXCR_OFFSET        0xC06C
#define RBA_REG_MPR_DPR14_U_MXCR_OFFSET        0xC074
#define RBA_REG_MPR_DPR15_U_MXCR_OFFSET        0xC07C
#define RBA_REG_MPR_CPR0_L_MXCR_OFFSET        0xD000
#define RBA_REG_MPR_CPR1_L_MXCR_OFFSET        0xD008
#define RBA_REG_MPR_CPR2_L_MXCR_OFFSET        0xD010
#define RBA_REG_MPR_CPR3_L_MXCR_OFFSET        0xD018
#define RBA_REG_MPR_CPR4_L_MXCR_OFFSET        0xD020
#define RBA_REG_MPR_CPR5_L_MXCR_OFFSET        0xD028
#define RBA_REG_MPR_CPR6_L_MXCR_OFFSET        0xD030
#define RBA_REG_MPR_CPR7_L_MXCR_OFFSET        0xD038
#define RBA_REG_MPR_CPR0_U_MXCR_OFFSET        0xD004
#define RBA_REG_MPR_CPR1_U_MXCR_OFFSET        0xD00C
#define RBA_REG_MPR_CPR2_U_MXCR_OFFSET        0xD014
#define RBA_REG_MPR_CPR3_U_MXCR_OFFSET        0xD01C
#define RBA_REG_MPR_CPR4_U_MXCR_OFFSET        0xD024
#define RBA_REG_MPR_CPR5_U_MXCR_OFFSET        0xD02C
#define RBA_REG_MPR_CPR6_U_MXCR_OFFSET        0xD034
#define RBA_REG_MPR_CPR7_U_MXCR_OFFSET        0xD03C
#define RBA_REG_MPR_DPRE_0_MXCR_OFFSET        0xE010
#define RBA_REG_MPR_DPRE_1_MXCR_OFFSET        0xE014
#define RBA_REG_MPR_DPRE_2_MXCR_OFFSET        0xE018
#define RBA_REG_MPR_DPRE_3_MXCR_OFFSET        0xE01C
#define RBA_REG_MPR_DPWE_0_MXCR_OFFSET        0xE020
#define RBA_REG_MPR_DPWE_1_MXCR_OFFSET        0xE024
#define RBA_REG_MPR_DPWE_2_MXCR_OFFSET        0xE028
#define RBA_REG_MPR_DPWE_3_MXCR_OFFSET        0xE02C
#define RBA_REG_MPR_CPXE_0_MXCR_OFFSET        0xE000
#define RBA_REG_MPR_CPXE_1_MXCR_OFFSET        0xE004
#define RBA_REG_MPR_CPXE_2_MXCR_OFFSET        0xE008
#define RBA_REG_MPR_CPXE_3_MXCR_OFFSET        0xE00C
#define RBA_REG_MPR_TPS_TIMER0_MXCR_OFFSET    0xE404
#define RBA_REG_MPR_TPS_TIMER1_MXCR_OFFSET    0xE408
#define RBA_REG_MPR_TPS_TIMER2_MXCR_OFFSET    0xE40C
#define RBA_REG_MPR_TPS_CON_MXCR_OFFSET        0xE400

#if 0
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 DPR0_L;                                          //[0xF881C000] : CPU0 Data Protection Range 0, Lower Bound Register
    volatile uint32 DPR0_U;                                          //[0xF881C004] : CPU0 Data Protection Range 0, Upper Bound Register
    volatile uint32 DPR1_L;                                          //[0xF881C008] : CPU0 Data Protection Range 1, Lower Bound Register
    volatile uint32 DPR1_U;                                          //[0xF881C00C] : CPU0 Data Protection Range 1, Upper Bound Register
    volatile uint32 DPR2_L;                                          //[0xF881C010] : CPU0 Data Protection Range 2, Lower Bound Register
    volatile uint32 DPR2_U;                                          //[0xF881C014] : CPU0 Data Protection Range 2, Upper Bound Register
    volatile uint32 DPR3_L;                                          //[0xF881C018] : CPU0 Data Protection Range 3, Lower Bound Register
    volatile uint32 DPR3_U;                                          //[0xF881C01C] : CPU0 Data Protection Range 3, Upper Bound Register
    volatile uint32 DPR4_L;                                          //[0xF881C020] : CPU0 Data Protection Range 4, Lower Bound Register
    volatile uint32 DPR4_U;                                          //[0xF881C024] : CPU0 Data Protection Range 4, Upper Bound Register
    volatile uint32 DPR5_L;                                          //[0xF881C028] : CPU0 Data Protection Range 5, Lower Bound Register
    volatile uint32 DPR5_U;                                          //[0xF881C02C] : CPU0 Data Protection Range 5, Upper Bound Register
    volatile uint32 DPR6_L;                                          //[0xF881C030] : CPU0 Data Protection Range 6, Lower Bound Register
    volatile uint32 DPR6_U;                                          //[0xF881C034] : CPU0 Data Protection Range 6, Upper Bound Register
    volatile uint32 DPR7_L;                                          //[0xF881C038] : CPU0 Data Protection Range 7, Lower Bound Register
    volatile uint32 DPR7_U;                                          //[0xF881C03C] : CPU0 Data Protection Range 7, Upper Bound Register
    volatile uint32 DPR8_L;                                          //[0xF881C040] : CPU0 Data Protection Range 8, Lower Bound Register
    volatile uint32 DPR8_U;                                          //[0xF881C044] : CPU0 Data Protection Range 8, Upper Bound Register
    volatile uint32 DPR9_L;                                          //[0xF881C048] : CPU0 Data Protection Range 9, Lower Bound Register
    volatile uint32 DPR9_U;                                          //[0xF881C04C] : CPU0 Data Protection Range 9, Upper Bound Register
    volatile uint32 DPR10_L;                                         //[0xF881C050] : CPU0 Data Protection Range 10, Lower Bound Register
    volatile uint32 DPR10_U;                                         //[0xF881C054] : CPU0 Data Protection Range 10, Upper Bound Register
    volatile uint32 DPR11_L;                                         //[0xF881C058] : CPU0 Data Protection Range 11, Lower Bound Register
    volatile uint32 DPR11_U;                                         //[0xF881C05C] : CPU0 Data Protection Range 11, Upper Bound Register
    volatile uint32 DPR12_L;                                         //[0xF881C060] : CPU0 Data Protection Range 12, Lower Bound Register
    volatile uint32 DPR12_U;                                         //[0xF881C064] : CPU0 Data Protection Range 12, Upper Bound Register
    volatile uint32 DPR13_L;                                         //[0xF881C068] : CPU0 Data Protection Range 13, Lower Bound Register
    volatile uint32 DPR13_U;                                         //[0xF881C06C] : CPU0 Data Protection Range 13, Upper Bound Register
    volatile uint32 DPR14_L;                                         //[0xF881C070] : CPU0 Data Protection Range 14, Lower Bound Register
    volatile uint32 DPR14_U;                                         //[0xF881C074] : CPU0 Data Protection Range 14, Upper Bound Register
    volatile uint32 DPR15_L;                                         //[0xF881C078] : CPU0 Data Protection Range 15, Lower Bound Register
    volatile uint32 DPR15_U;                                         //[0xF881C07C] : CPU0 Data Protection Range 15, Upper Bound Register
    volatile uint32 RESERVED0[992];                                  //[0xF881C080...0xF881CFFF] : reserved space
    volatile uint32 CPR0_L;                                          //[0xF881D000] : CPU0 Code Protection Range 0 Lower Bound Register
    volatile uint32 CPR0_U;                                          //[0xF881D004] : CPU0 Code Protection Range 0 Upper Bound Register
    volatile uint32 CPR1_L;                                          //[0xF881D008] : CPU0 Code Protection Range 1 Lower Bound Register
    volatile uint32 CPR1_U;                                          //[0xF881D00C] : CPU0 Code Protection Range 1 Upper Bound Register
    volatile uint32 CPR2_L;                                          //[0xF881D010] : CPU0 Code Protection Range 2 Lower Bound Register
    volatile uint32 CPR2_U;                                          //[0xF881D014] : CPU0 Code Protection Range 2 Upper Bound Register
    volatile uint32 CPR3_L;                                          //[0xF881D018] : CPU0 Code Protection Range 3 Lower Bound Register
    volatile uint32 CPR3_U;                                          //[0xF881D01C] : CPU0 Code Protection Range 3 Upper Bound Register
    volatile uint32 CPR4_L;                                          //[0xF881D020] : CPU0 Code Protection Range 4 Lower Bound Register
    volatile uint32 CPR4_U;                                          //[0xF881D024] : CPU0 Code Protection Range 4 Upper Bound Register
    volatile uint32 CPR5_L;                                          //[0xF881D028] : CPU0 Code Protection Range 5 Lower Bound Register
    volatile uint32 CPR5_U;                                          //[0xF881D02C] : CPU0 Code Protection Range 5 Upper Bound Register
    volatile uint32 CPR6_L;                                          //[0xF881D030] : CPU0 Code Protection Range 6 Lower Bound Register
    volatile uint32 CPR6_U;                                          //[0xF881D034] : CPU0 Code Protection Range 6 Upper Bound Register
    volatile uint32 CPR7_L;                                          //[0xF881D038] : CPU0 Code Protection Range 7 Lower Bound Register
    volatile uint32 CPR7_U;                                          //[0xF881D03C] : CPU0 Code Protection Range 7 Upper Bound Register
    volatile uint32 RESERVED1[1008];                                 //[0xF881D040...0xF881DFFF] : reserved space
    volatile uint32 CPXE_0;                                          // [0xF881E000] : Code Protection Execute Enable Register Set 0
    volatile uint32 CPXE_1;                                          // [0xF881E004] : Code Protection Execute Enable Register Set 1
    volatile uint32 CPXE_2;                                          // [0xF881E008] : Code Protection Execute Enable Register Set 2
    volatile uint32 CPXE_3;                                          // [0xF881E00C] : Code Protection Execute Enable Register Set 3
    volatile uint32 DPRE_0;                                          // [0xF881E010] : Data Protection Read Enable Register Set 0
    volatile uint32 DPRE_1;                                          // [0xF881E014] : Data Protection Read Enable Register Set 1
    volatile uint32 DPRE_2;                                          // [0xF881E018] : Data Protection Read Enable Register Set 2
    volatile uint32 DPRE_3;                                          // [0xF881E01C] : Data Protection Read Enable Register Set 3
    volatile uint32 DPWE_0;                                          // [0xF881E020] : Data Protection Write Enable Register Set 0
    volatile uint32 DPWE_1;                                          // [0xF881E024] : Data Protection Write Enable Register Set 1
    volatile uint32 DPWE_2;                                          // [0xF881E028] : Data Protection Write Enable Register Set 2
    volatile uint32 DPWE_3;                                          // [0xF881E02C] : Data Protection Write Enable Register Set 3
    volatile uint32 RESERVED2[244];                                  //[0xF881E030...0xF881E3FF] : reserved space
    volatile uint32 TPS_CON;                                         //[0xF881E400] : CPU0 Temporal Protection System Control Register
    volatile uint32 TPS_TIMER0;                                      //[0xF881E404] : CPU0 Temporal Protection System Timer Register 0
    volatile uint32 TPS_TIMER1;                                      //[0xF881E408] : CPU0 Temporal Protection System Timer Register 0
    volatile uint32 TPS_TIMER2;                                      //[0xF881E40C] : CPU0 Temporal Protection System Timer Register 0
} rba_Reg_MPR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MPR_tst MPR0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MPR_tst MPR1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_MPR_tst MPR2             RBA_REG_ATTR_MEM_BSS_SECTION;

#endif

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

/* RBA_REG_MPR_DPR0_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR0_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR0_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR0_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR0_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR0_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR1_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR1_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR1_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR1_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR1_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR1_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR2_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR2_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR2_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR2_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR2_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR2_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR3_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR3_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR3_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR3_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR3_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR3_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR4_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR4_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR4_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR4_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR4_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR4_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR5_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR5_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR5_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR5_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR5_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR5_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR6_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR6_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR6_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR6_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR6_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR6_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR7_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR7_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR7_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR7_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR7_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR7_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR8_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR8_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR8_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR8_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR8_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR8_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR9_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR9_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR9_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR9_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR9_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR9_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR10_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR10_L_LOWBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR10_L_LOWBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR10_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR10_U_UPPBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR10_U_UPPBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR11_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR11_L_LOWBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR11_L_LOWBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR11_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR11_U_UPPBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR11_U_UPPBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR12_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR12_L_LOWBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR12_L_LOWBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR12_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR12_U_UPPBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR12_U_UPPBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR13_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR13_L_LOWBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR13_L_LOWBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR13_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR13_U_UPPBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR13_U_UPPBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR14_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR14_L_LOWBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR14_L_LOWBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR14_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR14_U_UPPBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR14_U_UPPBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR15_L_LOWBND (RW) */
#define RBA_REG_MPR_DPR15_L_LOWBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR15_L_LOWBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_DPR15_U_UPPBND (RW) */
#define RBA_REG_MPR_DPR15_U_UPPBND_POS                                     RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_DPR15_U_UPPBND_LEN                                     RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR0_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR0_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR0_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR0_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR0_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR0_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR1_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR1_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR1_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR1_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR1_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR1_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR2_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR2_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR2_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR2_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR2_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR2_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR3_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR3_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR3_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR3_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR3_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR3_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR4_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR4_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR4_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR4_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR4_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR4_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR5_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR5_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR5_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR5_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR5_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR5_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR6_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR6_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR6_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR6_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR6_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR6_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR7_L_LOWBND (RW) */
#define RBA_REG_MPR_CPR7_L_LOWBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR7_L_LOWBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPR7_U_UPPBND (RW) */
#define RBA_REG_MPR_CPR7_U_UPPBND_POS                                      RBA_REG_MPR_UL(3)
#define RBA_REG_MPR_CPR7_U_UPPBND_LEN                                      RBA_REG_MPR_UL(29)

/* RBA_REG_MPR_CPXE_0_XE (RW) */
#define RBA_REG_MPR_CPXE_0_XE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_CPXE_0_XE_LEN                                          RBA_REG_MPR_UL(8)

/* RBA_REG_MPR_CPXE_1_XE (RW) */
#define RBA_REG_MPR_CPXE_1_XE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_CPXE_1_XE_LEN                                          RBA_REG_MPR_UL(8)

/* RBA_REG_MPR_CPXE_2_XE (RW) */
#define RBA_REG_MPR_CPXE_2_XE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_CPXE_2_XE_LEN                                          RBA_REG_MPR_UL(8)

/* RBA_REG_MPR_CPXE_3_XE (RW) */
#define RBA_REG_MPR_CPXE_3_XE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_CPXE_3_XE_LEN                                          RBA_REG_MPR_UL(8)

/* RBA_REG_MPR_DPRE_0_RE (RW) */
#define RBA_REG_MPR_DPRE_0_RE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPRE_0_RE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPRE_1_RE (RW) */
#define RBA_REG_MPR_DPRE_1_RE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPRE_1_RE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPRE_2_RE (RW) */
#define RBA_REG_MPR_DPRE_2_RE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPRE_2_RE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPRE_3_RE (RW) */
#define RBA_REG_MPR_DPRE_3_RE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPRE_3_RE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPWE_0_WE (RW) */
#define RBA_REG_MPR_DPWE_0_WE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPWE_0_WE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPWE_1_WE (RW) */
#define RBA_REG_MPR_DPWE_1_WE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPWE_1_WE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPWE_2_WE (RW) */
#define RBA_REG_MPR_DPWE_2_WE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPWE_2_WE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_DPWE_3_WE (RW) */
#define RBA_REG_MPR_DPWE_3_WE_POS                                          RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_DPWE_3_WE_LEN                                          RBA_REG_MPR_UL(16)

/* RBA_REG_MPR_TPS_CON_TEXP0 (RH) */
#define RBA_REG_MPR_TPS_CON_TEXP0_POS                                      RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_TPS_CON_TEXP0_LEN                                      RBA_REG_MPR_UL(1)

/* RBA_REG_MPR_TPS_CON_TEXP1 (RH) */
#define RBA_REG_MPR_TPS_CON_TEXP1_POS                                      RBA_REG_MPR_UL(1)
#define RBA_REG_MPR_TPS_CON_TEXP1_LEN                                      RBA_REG_MPR_UL(1)

/* RBA_REG_MPR_TPS_CON_TEXP2 (RH) */
#define RBA_REG_MPR_TPS_CON_TEXP2_POS                                      RBA_REG_MPR_UL(2)
#define RBA_REG_MPR_TPS_CON_TEXP2_LEN                                      RBA_REG_MPR_UL(1)

/* RBA_REG_MPR_TPS_CON_TTRAP (RH) */
#define RBA_REG_MPR_TPS_CON_TTRAP_POS                                      RBA_REG_MPR_UL(16)
#define RBA_REG_MPR_TPS_CON_TTRAP_LEN                                      RBA_REG_MPR_UL(1)

/* RBA_REG_MPR_TPS_TIMER0_TIMER (RWH) */
#define RBA_REG_MPR_TPS_TIMER0_TIMER_POS                                   RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_TPS_TIMER0_TIMER_LEN                                   RBA_REG_MPR_UL(32)

/* RBA_REG_MPR_TPS_TIMER1_TIMER (RWH) */
#define RBA_REG_MPR_TPS_TIMER1_TIMER_POS                                   RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_TPS_TIMER1_TIMER_LEN                                   RBA_REG_MPR_UL(32)

/* RBA_REG_MPR_TPS_TIMER2_TIMER (RWH) */
#define RBA_REG_MPR_TPS_TIMER2_TIMER_POS                                   RBA_REG_MPR_UL(0)
#define RBA_REG_MPR_TPS_TIMER2_TIMER_LEN                                   RBA_REG_MPR_UL(32)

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
