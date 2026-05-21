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

 #ifndef RBA_EMEM_IFX_DEV3B_H
 #define RBA_EMEM_IFX_DEV3B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_EMEM_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module EMEM on TC29/7/6/4/3xED
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF90E6000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF90E6004...0xF90E6007] : reserved space
    volatile uint32 ID;                                              //[0xF90E6008] : Module Identification Register
    volatile uint32 RESERVED1[5];                                    //[0xF90E600C...0xF90E601F] : reserved space
    volatile uint32 TILECONFIG;                                      //[0xF90E6020] : Tile Configuration Register
    volatile uint32 TILECC;                                          //[0xF90E6024] : Calibration Tile Control Register
    volatile uint32 TILECT;                                          //[0xF90E6028] : Trace Tile Control Register
    volatile uint32 TILESTATE;                                       //[0xF90E602C] : Tile Status Register
    volatile uint32 RESERVED2[1];                                    //[0xF90E6030...0xF90E6033] : reserved space
    volatile uint32 SBRCTR;                                          //[0xF90E6034] : Standby RAM Control Register
    volatile uint32 RESERVED3[2];                                    //[0xF90E6038...0xF90E603F] : reserved space
    volatile uint32 TILECONFIGXM;                                    //[0xF90E6040] : Extended Tile Configuration Register
    volatile uint32 RESERVED4[2];                                    //[0xF90E6044...0xF90E604B] : reserved space
    volatile uint32 TILESTATEXM;                                     //[0xF90E604C] : Extended Tile Status Register
} rba_Reg_EMEM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_EMEM_tst EMEM            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_EMEM_CLC_DISR (RW) */
#define RBA_REG_EMEM_CLC_DISR_POS                                          RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_CLC_DISR_LEN                                          RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_CLC_DISS (RH) */
#define RBA_REG_EMEM_CLC_DISS_POS                                          RBA_REG_EMEM_UL(1)
#define RBA_REG_EMEM_CLC_DISS_LEN                                          RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_ID_MODREV (r) */
#define RBA_REG_EMEM_ID_MODREV_POS                                         RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_ID_MODREV_LEN                                         RBA_REG_EMEM_UL(8)

/* RBA_REG_EMEM_ID_MODTYPE (r) */
#define RBA_REG_EMEM_ID_MODTYPE_POS                                        RBA_REG_EMEM_UL(8)
#define RBA_REG_EMEM_ID_MODTYPE_LEN                                        RBA_REG_EMEM_UL(8)

/* RBA_REG_EMEM_ID_MODNUMBER (r) */
#define RBA_REG_EMEM_ID_MODNUMBER_POS                                      RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_ID_MODNUMBER_LEN                                      RBA_REG_EMEM_UL(16)

/* RBA_REG_EMEM_TILECONFIG_T0 (W) */
#define RBA_REG_EMEM_TILECONFIG_T0_POS                                     RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_TILECONFIG_T0_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T1 (W) */
#define RBA_REG_EMEM_TILECONFIG_T1_POS                                     RBA_REG_EMEM_UL(2)
#define RBA_REG_EMEM_TILECONFIG_T1_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T2 (W) */
#define RBA_REG_EMEM_TILECONFIG_T2_POS                                     RBA_REG_EMEM_UL(4)
#define RBA_REG_EMEM_TILECONFIG_T2_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T3 (W) */
#define RBA_REG_EMEM_TILECONFIG_T3_POS                                     RBA_REG_EMEM_UL(6)
#define RBA_REG_EMEM_TILECONFIG_T3_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T4 (W) */
#define RBA_REG_EMEM_TILECONFIG_T4_POS                                     RBA_REG_EMEM_UL(8)
#define RBA_REG_EMEM_TILECONFIG_T4_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T5 (W) */
#define RBA_REG_EMEM_TILECONFIG_T5_POS                                     RBA_REG_EMEM_UL(10)
#define RBA_REG_EMEM_TILECONFIG_T5_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T6 (W) */
#define RBA_REG_EMEM_TILECONFIG_T6_POS                                     RBA_REG_EMEM_UL(12)
#define RBA_REG_EMEM_TILECONFIG_T6_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T7 (W) */
#define RBA_REG_EMEM_TILECONFIG_T7_POS                                     RBA_REG_EMEM_UL(14)
#define RBA_REG_EMEM_TILECONFIG_T7_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T8 (W) */
#define RBA_REG_EMEM_TILECONFIG_T8_POS                                     RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_TILECONFIG_T8_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T9 (W) */
#define RBA_REG_EMEM_TILECONFIG_T9_POS                                     RBA_REG_EMEM_UL(18)
#define RBA_REG_EMEM_TILECONFIG_T9_LEN                                     RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T10 (W) */
#define RBA_REG_EMEM_TILECONFIG_T10_POS                                    RBA_REG_EMEM_UL(20)
#define RBA_REG_EMEM_TILECONFIG_T10_LEN                                    RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T11 (W) */
#define RBA_REG_EMEM_TILECONFIG_T11_POS                                    RBA_REG_EMEM_UL(22)
#define RBA_REG_EMEM_TILECONFIG_T11_LEN                                    RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T12 (W) */
#define RBA_REG_EMEM_TILECONFIG_T12_POS                                    RBA_REG_EMEM_UL(24)
#define RBA_REG_EMEM_TILECONFIG_T12_LEN                                    RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T13 (W) */
#define RBA_REG_EMEM_TILECONFIG_T13_POS                                    RBA_REG_EMEM_UL(26)
#define RBA_REG_EMEM_TILECONFIG_T13_LEN                                    RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T14 (W) */
#define RBA_REG_EMEM_TILECONFIG_T14_POS                                    RBA_REG_EMEM_UL(28)
#define RBA_REG_EMEM_TILECONFIG_T14_LEN                                    RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIG_T15 (W) */
#define RBA_REG_EMEM_TILECONFIG_T15_POS                                    RBA_REG_EMEM_UL(30)
#define RBA_REG_EMEM_TILECONFIG_T15_LEN                                    RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECC_T0 (W) */
#define RBA_REG_EMEM_TILECC_T0_POS                                         RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_TILECC_T0_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T1 (W) */
#define RBA_REG_EMEM_TILECC_T1_POS                                         RBA_REG_EMEM_UL(1)
#define RBA_REG_EMEM_TILECC_T1_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T2 (W) */
#define RBA_REG_EMEM_TILECC_T2_POS                                         RBA_REG_EMEM_UL(2)
#define RBA_REG_EMEM_TILECC_T2_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T3 (W) */
#define RBA_REG_EMEM_TILECC_T3_POS                                         RBA_REG_EMEM_UL(3)
#define RBA_REG_EMEM_TILECC_T3_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T4 (W) */
#define RBA_REG_EMEM_TILECC_T4_POS                                         RBA_REG_EMEM_UL(4)
#define RBA_REG_EMEM_TILECC_T4_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T5 (W) */
#define RBA_REG_EMEM_TILECC_T5_POS                                         RBA_REG_EMEM_UL(5)
#define RBA_REG_EMEM_TILECC_T5_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T6 (W) */
#define RBA_REG_EMEM_TILECC_T6_POS                                         RBA_REG_EMEM_UL(6)
#define RBA_REG_EMEM_TILECC_T6_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T7 (W) */
#define RBA_REG_EMEM_TILECC_T7_POS                                         RBA_REG_EMEM_UL(7)
#define RBA_REG_EMEM_TILECC_T7_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T8 (W) */
#define RBA_REG_EMEM_TILECC_T8_POS                                         RBA_REG_EMEM_UL(8)
#define RBA_REG_EMEM_TILECC_T8_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T9 (W) */
#define RBA_REG_EMEM_TILECC_T9_POS                                         RBA_REG_EMEM_UL(9)
#define RBA_REG_EMEM_TILECC_T9_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T10 (W) */
#define RBA_REG_EMEM_TILECC_T10_POS                                        RBA_REG_EMEM_UL(10)
#define RBA_REG_EMEM_TILECC_T10_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T11 (W) */
#define RBA_REG_EMEM_TILECC_T11_POS                                        RBA_REG_EMEM_UL(11)
#define RBA_REG_EMEM_TILECC_T11_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T12 (W) */
#define RBA_REG_EMEM_TILECC_T12_POS                                        RBA_REG_EMEM_UL(12)
#define RBA_REG_EMEM_TILECC_T12_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T13 (W) */
#define RBA_REG_EMEM_TILECC_T13_POS                                        RBA_REG_EMEM_UL(13)
#define RBA_REG_EMEM_TILECC_T13_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T14 (W) */
#define RBA_REG_EMEM_TILECC_T14_POS                                        RBA_REG_EMEM_UL(14)
#define RBA_REG_EMEM_TILECC_T14_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_T15 (W) */
#define RBA_REG_EMEM_TILECC_T15_POS                                        RBA_REG_EMEM_UL(15)
#define RBA_REG_EMEM_TILECC_T15_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_XTM0 (W) */
#define RBA_REG_EMEM_TILECC_XTM0_POS                                       RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_TILECC_XTM0_LEN                                       RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECC_XTM1 (W) */
#define RBA_REG_EMEM_TILECC_XTM1_POS                                       RBA_REG_EMEM_UL(17)
#define RBA_REG_EMEM_TILECC_XTM1_LEN                                       RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T0 (W) */
#define RBA_REG_EMEM_TILECT_T0_POS                                         RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_TILECT_T0_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T1 (W) */
#define RBA_REG_EMEM_TILECT_T1_POS                                         RBA_REG_EMEM_UL(1)
#define RBA_REG_EMEM_TILECT_T1_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T2 (W) */
#define RBA_REG_EMEM_TILECT_T2_POS                                         RBA_REG_EMEM_UL(2)
#define RBA_REG_EMEM_TILECT_T2_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T3 (W) */
#define RBA_REG_EMEM_TILECT_T3_POS                                         RBA_REG_EMEM_UL(3)
#define RBA_REG_EMEM_TILECT_T3_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T4 (W) */
#define RBA_REG_EMEM_TILECT_T4_POS                                         RBA_REG_EMEM_UL(4)
#define RBA_REG_EMEM_TILECT_T4_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T5 (W) */
#define RBA_REG_EMEM_TILECT_T5_POS                                         RBA_REG_EMEM_UL(5)
#define RBA_REG_EMEM_TILECT_T5_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T6 (W) */
#define RBA_REG_EMEM_TILECT_T6_POS                                         RBA_REG_EMEM_UL(6)
#define RBA_REG_EMEM_TILECT_T6_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T7 (W) */
#define RBA_REG_EMEM_TILECT_T7_POS                                         RBA_REG_EMEM_UL(7)
#define RBA_REG_EMEM_TILECT_T7_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T8 (W) */
#define RBA_REG_EMEM_TILECT_T8_POS                                         RBA_REG_EMEM_UL(8)
#define RBA_REG_EMEM_TILECT_T8_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T9 (W) */
#define RBA_REG_EMEM_TILECT_T9_POS                                         RBA_REG_EMEM_UL(9)
#define RBA_REG_EMEM_TILECT_T9_LEN                                         RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T10 (W) */
#define RBA_REG_EMEM_TILECT_T10_POS                                        RBA_REG_EMEM_UL(10)
#define RBA_REG_EMEM_TILECT_T10_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T11 (W) */
#define RBA_REG_EMEM_TILECT_T11_POS                                        RBA_REG_EMEM_UL(11)
#define RBA_REG_EMEM_TILECT_T11_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T12 (W) */
#define RBA_REG_EMEM_TILECT_T12_POS                                        RBA_REG_EMEM_UL(12)
#define RBA_REG_EMEM_TILECT_T12_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T13 (W) */
#define RBA_REG_EMEM_TILECT_T13_POS                                        RBA_REG_EMEM_UL(13)
#define RBA_REG_EMEM_TILECT_T13_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T14 (W) */
#define RBA_REG_EMEM_TILECT_T14_POS                                        RBA_REG_EMEM_UL(14)
#define RBA_REG_EMEM_TILECT_T14_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_T15 (W) */
#define RBA_REG_EMEM_TILECT_T15_POS                                        RBA_REG_EMEM_UL(15)
#define RBA_REG_EMEM_TILECT_T15_LEN                                        RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_XTM0 (W) */
#define RBA_REG_EMEM_TILECT_XTM0_POS                                       RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_TILECT_XTM0_LEN                                       RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECT_XTM1 (W) */
#define RBA_REG_EMEM_TILECT_XTM1_POS                                       RBA_REG_EMEM_UL(17)
#define RBA_REG_EMEM_TILECT_XTM1_LEN                                       RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILESTATE_TILE0 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE0_POS                                   RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_TILESTATE_TILE0_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE1 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE1_POS                                   RBA_REG_EMEM_UL(2)
#define RBA_REG_EMEM_TILESTATE_TILE1_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE2 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE2_POS                                   RBA_REG_EMEM_UL(4)
#define RBA_REG_EMEM_TILESTATE_TILE2_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE3 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE3_POS                                   RBA_REG_EMEM_UL(6)
#define RBA_REG_EMEM_TILESTATE_TILE3_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE4 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE4_POS                                   RBA_REG_EMEM_UL(8)
#define RBA_REG_EMEM_TILESTATE_TILE4_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE5 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE5_POS                                   RBA_REG_EMEM_UL(10)
#define RBA_REG_EMEM_TILESTATE_TILE5_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE6 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE6_POS                                   RBA_REG_EMEM_UL(12)
#define RBA_REG_EMEM_TILESTATE_TILE6_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE7 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE7_POS                                   RBA_REG_EMEM_UL(14)
#define RBA_REG_EMEM_TILESTATE_TILE7_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE8 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE8_POS                                   RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_TILESTATE_TILE8_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE9 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE9_POS                                   RBA_REG_EMEM_UL(18)
#define RBA_REG_EMEM_TILESTATE_TILE9_LEN                                   RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE10 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE10_POS                                  RBA_REG_EMEM_UL(20)
#define RBA_REG_EMEM_TILESTATE_TILE10_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE11 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE11_POS                                  RBA_REG_EMEM_UL(22)
#define RBA_REG_EMEM_TILESTATE_TILE11_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE12 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE12_POS                                  RBA_REG_EMEM_UL(24)
#define RBA_REG_EMEM_TILESTATE_TILE12_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE13 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE13_POS                                  RBA_REG_EMEM_UL(26)
#define RBA_REG_EMEM_TILESTATE_TILE13_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE14 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE14_POS                                  RBA_REG_EMEM_UL(28)
#define RBA_REG_EMEM_TILESTATE_TILE14_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATE_TILE15 (RH) */
#define RBA_REG_EMEM_TILESTATE_TILE15_POS                                  RBA_REG_EMEM_UL(30)
#define RBA_REG_EMEM_TILESTATE_TILE15_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_SBRCTR_STBLOCK (RH) */
#define RBA_REG_EMEM_SBRCTR_STBLOCK_POS                                    RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_SBRCTR_STBLOCK_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_STBULK (W) */
#define RBA_REG_EMEM_SBRCTR_STBULK_POS                                     RBA_REG_EMEM_UL(1)
#define RBA_REG_EMEM_SBRCTR_STBULK_LEN                                     RBA_REG_EMEM_UL(3)

/* RBA_REG_EMEM_SBRCTR_STBSLK (W) */
#define RBA_REG_EMEM_SBRCTR_STBSLK_POS                                     RBA_REG_EMEM_UL(4)
#define RBA_REG_EMEM_SBRCTR_STBSLK_LEN                                     RBA_REG_EMEM_UL(4)

/* RBA_REG_EMEM_SBRCTR_ACGSXCM0 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGSXCM0_POS                                   RBA_REG_EMEM_UL(8)
#define RBA_REG_EMEM_SBRCTR_ACGSXCM0_LEN                                   RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGEN (RW) */
#define RBA_REG_EMEM_SBRCTR_ACGEN_POS                                      RBA_REG_EMEM_UL(12)
#define RBA_REG_EMEM_SBRCTR_ACGEN_LEN                                      RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGSXTM0 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGSXTM0_POS                                   RBA_REG_EMEM_UL(13)
#define RBA_REG_EMEM_SBRCTR_ACGSXTM0_LEN                                   RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGSXTM1 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGSXTM1_POS                                   RBA_REG_EMEM_UL(14)
#define RBA_REG_EMEM_SBRCTR_ACGSXTM1_LEN                                   RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST0 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST0_POS                                     RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_SBRCTR_ACGST0_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST1 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST1_POS                                     RBA_REG_EMEM_UL(17)
#define RBA_REG_EMEM_SBRCTR_ACGST1_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST2 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST2_POS                                     RBA_REG_EMEM_UL(18)
#define RBA_REG_EMEM_SBRCTR_ACGST2_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST3 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST3_POS                                     RBA_REG_EMEM_UL(19)
#define RBA_REG_EMEM_SBRCTR_ACGST3_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST4 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST4_POS                                     RBA_REG_EMEM_UL(20)
#define RBA_REG_EMEM_SBRCTR_ACGST4_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST5 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST5_POS                                     RBA_REG_EMEM_UL(21)
#define RBA_REG_EMEM_SBRCTR_ACGST5_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST6 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST6_POS                                     RBA_REG_EMEM_UL(22)
#define RBA_REG_EMEM_SBRCTR_ACGST6_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST7 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST7_POS                                     RBA_REG_EMEM_UL(23)
#define RBA_REG_EMEM_SBRCTR_ACGST7_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST8 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST8_POS                                     RBA_REG_EMEM_UL(24)
#define RBA_REG_EMEM_SBRCTR_ACGST8_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST9 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST9_POS                                     RBA_REG_EMEM_UL(25)
#define RBA_REG_EMEM_SBRCTR_ACGST9_LEN                                     RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST10 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST10_POS                                    RBA_REG_EMEM_UL(26)
#define RBA_REG_EMEM_SBRCTR_ACGST10_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST11 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST11_POS                                    RBA_REG_EMEM_UL(27)
#define RBA_REG_EMEM_SBRCTR_ACGST11_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST12 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST12_POS                                    RBA_REG_EMEM_UL(28)
#define RBA_REG_EMEM_SBRCTR_ACGST12_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST13 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST13_POS                                    RBA_REG_EMEM_UL(29)
#define RBA_REG_EMEM_SBRCTR_ACGST13_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST14 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST14_POS                                    RBA_REG_EMEM_UL(30)
#define RBA_REG_EMEM_SBRCTR_ACGST14_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_SBRCTR_ACGST15 (RH) */
#define RBA_REG_EMEM_SBRCTR_ACGST15_POS                                    RBA_REG_EMEM_UL(31)
#define RBA_REG_EMEM_SBRCTR_ACGST15_LEN                                    RBA_REG_EMEM_UL(1)

/* RBA_REG_EMEM_TILECONFIGXM_XCM0 (W) */
#define RBA_REG_EMEM_TILECONFIGXM_XCM0_POS                                 RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_TILECONFIGXM_XCM0_LEN                                 RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIGXM_XTM0 (W) */
#define RBA_REG_EMEM_TILECONFIGXM_XTM0_POS                                 RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_TILECONFIGXM_XTM0_LEN                                 RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILECONFIGXM_XTM1 (W) */
#define RBA_REG_EMEM_TILECONFIGXM_XTM1_POS                                 RBA_REG_EMEM_UL(18)
#define RBA_REG_EMEM_TILECONFIGXM_XTM1_LEN                                 RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATEXM_XCM0 (RH) */
#define RBA_REG_EMEM_TILESTATEXM_XCM0_POS                                  RBA_REG_EMEM_UL(0)
#define RBA_REG_EMEM_TILESTATEXM_XCM0_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATEXM_XTM0 (RH) */
#define RBA_REG_EMEM_TILESTATEXM_XTM0_POS                                  RBA_REG_EMEM_UL(16)
#define RBA_REG_EMEM_TILESTATEXM_XTM0_LEN                                  RBA_REG_EMEM_UL(2)

/* RBA_REG_EMEM_TILESTATEXM_XTM1 (RH) */
#define RBA_REG_EMEM_TILESTATEXM_XTM1_POS                                  RBA_REG_EMEM_UL(18)
#define RBA_REG_EMEM_TILESTATEXM_XTM1_LEN                                  RBA_REG_EMEM_UL(2)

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
