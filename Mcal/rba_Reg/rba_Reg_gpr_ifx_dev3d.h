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

 #ifndef RBA_GPR_IFX_DEV3D_H
 #define RBA_GPR_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_GPR_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module GPR on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_GPR_D0_MXCR_OFFSET        0xFF00
#define RBA_REG_GPR_D1_MXCR_OFFSET        0xFF04
#define RBA_REG_GPR_D2_MXCR_OFFSET        0xFF08
#define RBA_REG_GPR_D3_MXCR_OFFSET        0xFF0C
#define RBA_REG_GPR_D4_MXCR_OFFSET        0xFF10
#define RBA_REG_GPR_D5_MXCR_OFFSET        0xFF14
#define RBA_REG_GPR_D6_MXCR_OFFSET        0xFF18
#define RBA_REG_GPR_D7_MXCR_OFFSET        0xFF1C
#define RBA_REG_GPR_D8_MXCR_OFFSET        0xFF20
#define RBA_REG_GPR_D9_MXCR_OFFSET        0xFF24
#define RBA_REG_GPR_D10_MXCR_OFFSET        0xFF28
#define RBA_REG_GPR_D11_MXCR_OFFSET        0xFF2C
#define RBA_REG_GPR_D12_MXCR_OFFSET        0xFF30
#define RBA_REG_GPR_D13_MXCR_OFFSET        0xFF34
#define RBA_REG_GPR_D14_MXCR_OFFSET        0xFF38
#define RBA_REG_GPR_D15_MXCR_OFFSET        0xFF3C
#define RBA_REG_GPR_A0_MXCR_OFFSET        0xFF80
#define RBA_REG_GPR_A1_MXCR_OFFSET        0xFF84
#define RBA_REG_GPR_A2_MXCR_OFFSET        0xFF88
#define RBA_REG_GPR_A3_MXCR_OFFSET        0xFF8C
#define RBA_REG_GPR_A4_MXCR_OFFSET        0xFF90
#define RBA_REG_GPR_A5_MXCR_OFFSET        0xFF94
#define RBA_REG_GPR_A6_MXCR_OFFSET        0xFF98
#define RBA_REG_GPR_A7_MXCR_OFFSET        0xFF9C
#define RBA_REG_GPR_A8_MXCR_OFFSET        0xFFA0
#define RBA_REG_GPR_A9_MXCR_OFFSET        0xFFA4
#define RBA_REG_GPR_A10_MXCR_OFFSET        0xFFA8
#define RBA_REG_GPR_A11_MXCR_OFFSET        0xFFAC
#define RBA_REG_GPR_A12_MXCR_OFFSET        0xFFB0
#define RBA_REG_GPR_A13_MXCR_OFFSET        0xFFB4
#define RBA_REG_GPR_A14_MXCR_OFFSET        0xFFB8
#define RBA_REG_GPR_A15_MXCR_OFFSET        0xFFBC

#if 0
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 D0;                                              // [0xF881FF00] : Data General Purpose Register 0
    volatile uint32 D1;                                              // [0xF881FF04] : Data General Purpose Register 1
    volatile uint32 D2;                                              // [0xF881FF08] : Data General Purpose Register 2
    volatile uint32 D3;                                              // [0xF881FF0C] : Data General Purpose Register 3
    volatile uint32 D4;                                              // [0xF881FF10] : Data General Purpose Register 4
    volatile uint32 D5;                                              // [0xF881FF14] : Data General Purpose Register 5
    volatile uint32 D6;                                              // [0xF881FF18] : Data General Purpose Register 6
    volatile uint32 D7;                                              // [0xF881FF1C] : Data General Purpose Register 7
    volatile uint32 D8;                                              // [0xF881FF20] : Data General Purpose Register 8
    volatile uint32 D9;                                              // [0xF881FF24] : Data General Purpose Register 9
    volatile uint32 D10;                                             // [0xF881FF28] : Data General Purpose Register 10
    volatile uint32 D11;                                             // [0xF881FF2C] : Data General Purpose Register 11
    volatile uint32 D12;                                             // [0xF881FF30] : Data General Purpose Register 12
    volatile uint32 D13;                                             // [0xF881FF34] : Data General Purpose Register 13
    volatile uint32 D14;                                             // [0xF881FF38] : Data General Purpose Register 14
    volatile uint32 D15;                                             // [0xF881FF3C] : Data General Purpose Register 15
    volatile uint32 RESERVED0[16];                                   // [0xF881FF40...0xF881FF7F] : reserved space
    volatile uint32 A0;                                              // [0xF881FF80] : Address General Purpose Register 0
    volatile uint32 A1;                                              // [0xF881FF84] : Address General Purpose Register 1
    volatile uint32 A2;                                              // [0xF881FF88] : Address General Purpose Register 2
    volatile uint32 A3;                                              // [0xF881FF8C] : Address General Purpose Register 3
    volatile uint32 A4;                                              // [0xF881FF90] : Address General Purpose Register 4
    volatile uint32 A5;                                              // [0xF881FF94] : Address General Purpose Register 5
    volatile uint32 A6;                                              // [0xF881FF98] : Address General Purpose Register 6
    volatile uint32 A7;                                              // [0xF881FF9C] : Address General Purpose Register 7
    volatile uint32 A8;                                              // [0xF881FFA0] : Address General Purpose Register 8
    volatile uint32 A9;                                              // [0xF881FFA4] : Address General Purpose Register 9
    volatile uint32 A10;                                             // [0xF881FFA8] : Address General Purpose Register 10
    volatile uint32 A11;                                             // [0xF881FFAC] : Address General Purpose Register 11
    volatile uint32 A12;                                             // [0xF881FFB0] : Address General Purpose Register 12
    volatile uint32 A13;                                             // [0xF881FFB4] : Address General Purpose Register 13
    volatile uint32 A14;                                             // [0xF881FFB8] : Address General Purpose Register 14
    volatile uint32 A15;                                             // [0xF881FFBC] : Address General Purpose Register 15
} rba_Reg_GPR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_GPR_tst GPR0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_GPR_tst GPR1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_GPR_tst GPR2             RBA_REG_ATTR_MEM_BSS_SECTION;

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
