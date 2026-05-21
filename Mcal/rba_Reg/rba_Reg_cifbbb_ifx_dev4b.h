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

 #ifndef RBA_CIFBBB_IFX_DEV4B_H
 #define RBA_CIFBBB_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CIFBBB_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CIFBBB on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF00E1F00] : Clock Control Register
    volatile uint32 MODID;                                           //[0xF00E1F04] : Module Identification Register
    volatile uint32 GPCTL;                                           //[0xF00E1F08] : General Purpose Control Register
    volatile uint32 ACCEN[2];                                        //[0xF00E1F0C...0xF00E1F10] : Access Enable Register 0
    volatile uint32 KRST[2];                                         //[0xF00E1F14...0xF00E1F18] : Kernel Reset Register 0
    volatile uint32 KRSTCLR;                                         //[0xF00E1F1C] : Kernel Reset Status Clear Register
} rba_Reg_CIFBBB_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CIFBBB_tst CIFBBB        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CIFBBB_CLC_DISR (RW) */
#define RBA_REG_CIFBBB_CLC_DISR_POS                                        RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_CLC_DISR_LEN                                        RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_CLC_DISS (RH) */
#define RBA_REG_CIFBBB_CLC_DISS_POS                                        RBA_REG_CIFBBB_UL(1)
#define RBA_REG_CIFBBB_CLC_DISS_LEN                                        RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_MODID_MOD_REV (R) */
#define RBA_REG_CIFBBB_MODID_MOD_REV_POS                                   RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_MODID_MOD_REV_LEN                                   RBA_REG_CIFBBB_UL(8)

/* RBA_REG_CIFBBB_MODID_MOD_TYPE (R) */
#define RBA_REG_CIFBBB_MODID_MOD_TYPE_POS                                  RBA_REG_CIFBBB_UL(8)
#define RBA_REG_CIFBBB_MODID_MOD_TYPE_LEN                                  RBA_REG_CIFBBB_UL(8)

/* RBA_REG_CIFBBB_MODID_MOD_NUMBER (R) */
#define RBA_REG_CIFBBB_MODID_MOD_NUMBER_POS                                RBA_REG_CIFBBB_UL(16)
#define RBA_REG_CIFBBB_MODID_MOD_NUMBER_LEN                                RBA_REG_CIFBBB_UL(16)

/* RBA_REG_CIFBBB_GPCTL_PISEL (R) */
#define RBA_REG_CIFBBB_GPCTL_PISEL_POS                                     RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_GPCTL_PISEL_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN0 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN0_POS                                      RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_ACCEN0_EN0_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN1 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN1_POS                                      RBA_REG_CIFBBB_UL(1)
#define RBA_REG_CIFBBB_ACCEN0_EN1_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN2 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN2_POS                                      RBA_REG_CIFBBB_UL(2)
#define RBA_REG_CIFBBB_ACCEN0_EN2_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN3 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN3_POS                                      RBA_REG_CIFBBB_UL(3)
#define RBA_REG_CIFBBB_ACCEN0_EN3_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN4 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN4_POS                                      RBA_REG_CIFBBB_UL(4)
#define RBA_REG_CIFBBB_ACCEN0_EN4_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN5 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN5_POS                                      RBA_REG_CIFBBB_UL(5)
#define RBA_REG_CIFBBB_ACCEN0_EN5_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN6 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN6_POS                                      RBA_REG_CIFBBB_UL(6)
#define RBA_REG_CIFBBB_ACCEN0_EN6_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN7 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN7_POS                                      RBA_REG_CIFBBB_UL(7)
#define RBA_REG_CIFBBB_ACCEN0_EN7_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN8 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN8_POS                                      RBA_REG_CIFBBB_UL(8)
#define RBA_REG_CIFBBB_ACCEN0_EN8_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN9 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN9_POS                                      RBA_REG_CIFBBB_UL(9)
#define RBA_REG_CIFBBB_ACCEN0_EN9_LEN                                      RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN10 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN10_POS                                     RBA_REG_CIFBBB_UL(10)
#define RBA_REG_CIFBBB_ACCEN0_EN10_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN11 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN11_POS                                     RBA_REG_CIFBBB_UL(11)
#define RBA_REG_CIFBBB_ACCEN0_EN11_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN12 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN12_POS                                     RBA_REG_CIFBBB_UL(12)
#define RBA_REG_CIFBBB_ACCEN0_EN12_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN13 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN13_POS                                     RBA_REG_CIFBBB_UL(13)
#define RBA_REG_CIFBBB_ACCEN0_EN13_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN14 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN14_POS                                     RBA_REG_CIFBBB_UL(14)
#define RBA_REG_CIFBBB_ACCEN0_EN14_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN15 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN15_POS                                     RBA_REG_CIFBBB_UL(15)
#define RBA_REG_CIFBBB_ACCEN0_EN15_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN16 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN16_POS                                     RBA_REG_CIFBBB_UL(16)
#define RBA_REG_CIFBBB_ACCEN0_EN16_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN17 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN17_POS                                     RBA_REG_CIFBBB_UL(17)
#define RBA_REG_CIFBBB_ACCEN0_EN17_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN18 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN18_POS                                     RBA_REG_CIFBBB_UL(18)
#define RBA_REG_CIFBBB_ACCEN0_EN18_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN19 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN19_POS                                     RBA_REG_CIFBBB_UL(19)
#define RBA_REG_CIFBBB_ACCEN0_EN19_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN20 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN20_POS                                     RBA_REG_CIFBBB_UL(20)
#define RBA_REG_CIFBBB_ACCEN0_EN20_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN21 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN21_POS                                     RBA_REG_CIFBBB_UL(21)
#define RBA_REG_CIFBBB_ACCEN0_EN21_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN22 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN22_POS                                     RBA_REG_CIFBBB_UL(22)
#define RBA_REG_CIFBBB_ACCEN0_EN22_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN23 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN23_POS                                     RBA_REG_CIFBBB_UL(23)
#define RBA_REG_CIFBBB_ACCEN0_EN23_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN24 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN24_POS                                     RBA_REG_CIFBBB_UL(24)
#define RBA_REG_CIFBBB_ACCEN0_EN24_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN25 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN25_POS                                     RBA_REG_CIFBBB_UL(25)
#define RBA_REG_CIFBBB_ACCEN0_EN25_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN26 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN26_POS                                     RBA_REG_CIFBBB_UL(26)
#define RBA_REG_CIFBBB_ACCEN0_EN26_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN27 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN27_POS                                     RBA_REG_CIFBBB_UL(27)
#define RBA_REG_CIFBBB_ACCEN0_EN27_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN28 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN28_POS                                     RBA_REG_CIFBBB_UL(28)
#define RBA_REG_CIFBBB_ACCEN0_EN28_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN29 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN29_POS                                     RBA_REG_CIFBBB_UL(29)
#define RBA_REG_CIFBBB_ACCEN0_EN29_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN30 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN30_POS                                     RBA_REG_CIFBBB_UL(30)
#define RBA_REG_CIFBBB_ACCEN0_EN30_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN0_EN31 (RW) */
#define RBA_REG_CIFBBB_ACCEN0_EN31_POS                                     RBA_REG_CIFBBB_UL(31)
#define RBA_REG_CIFBBB_ACCEN0_EN31_LEN                                     RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_ACCEN1_RES (R) */
#define RBA_REG_CIFBBB_ACCEN1_RES_POS                                      RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_ACCEN1_RES_LEN                                      RBA_REG_CIFBBB_UL(32)

/* RBA_REG_CIFBBB_KRST0_RST (RWH) */
#define RBA_REG_CIFBBB_KRST0_RST_POS                                       RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_KRST0_RST_LEN                                       RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_KRST0_RSTSTAT (RH) */
#define RBA_REG_CIFBBB_KRST0_RSTSTAT_POS                                   RBA_REG_CIFBBB_UL(1)
#define RBA_REG_CIFBBB_KRST0_RSTSTAT_LEN                                   RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_KRST1_RST (RWH) */
#define RBA_REG_CIFBBB_KRST1_RST_POS                                       RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_KRST1_RST_LEN                                       RBA_REG_CIFBBB_UL(1)

/* RBA_REG_CIFBBB_KRSTCLR_CLR (W) */
#define RBA_REG_CIFBBB_KRSTCLR_CLR_POS                                     RBA_REG_CIFBBB_UL(0)
#define RBA_REG_CIFBBB_KRSTCLR_CLR_LEN                                     RBA_REG_CIFBBB_UL(1)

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
