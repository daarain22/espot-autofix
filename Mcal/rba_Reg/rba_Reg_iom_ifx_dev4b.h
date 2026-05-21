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

 #ifndef RBA_IOM_IFX_DEV4B_H
 #define RBA_IOM_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_IOM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module IOM on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0035000] : IOM Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0035004...0xF0035007] : reserved space
    volatile uint32 ID;                                              //[0xF0035008] : IOM Identification Register
    volatile uint32 RESERVED1[4];                                    //[0xF003500C...0xF003501B] : reserved space
    volatile uint32 KRSTCLR;                                         //[0xF003501C] : IOM Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0035020] : IOM Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0035024] : IOM Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF0035028] : IOM Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF003502C] : IOM Access Enable Register 0
    volatile uint32 ECMCCFG;                                         //[0xF0035030] : IOM Event Combiner Module Counter Configuration Register
    volatile uint32 ECMSELR;                                         //[0xF0035034] : IOM Event Combiner Module Global Event Selection Register
    volatile uint32 ECMETH0;                                         // [0xF0035038] : IOM Event Combiner Module Event Trigger History Register 0
    volatile uint32 ECMETH1;                                         // [0xF003503C] : IOM Event Combiner Module Event Trigger History Register 1
    volatile uint32 GTMEXR;                                          //[0xF0035040] : IOM GTM Input EXOR Combiner Selection Register
    volatile uint32 RESERVED2[13];                                   //[0xF0035044...0xF0035077] : reserved space
    volatile uint32 FPCESR;                                          //[0xF0035078] : IOM Filter and Prescaler Cells Rising & Falling Edge Status Register
    volatile uint32 RESERVED3[1];                                    //[0xF003507C...0xF003507F] : reserved space
    volatile uint32 FPCCTR[16];                                      //[0xF0035080...0xF00350BC] : IOM Filter and Prescaler Cell Control Register0
    volatile uint32 FPCTIM[16];                                      //[0xF00350C0...0xF00350FC] : IOM Filter and Prescaler Cell 0Timer Registerk
    volatile uint32 LAMEWC[16];                                      //[0xF0035100...0xF003513C] : IOM Logic Analyzer Module Event Window Count Status Register0
    volatile uint32 RESERVED4[16];                                   //[0xF0035140...0xF003517F] : reserved space
    volatile uint32 LAMCFG[16];                                      //[0xF0035180...0xF00351BC] : IOM Logic Analyzer Module Configuration Register0
    volatile uint32 LAMEWS[16];                                      //[0xF00351C0...0xF00351F8] : IOM Logic Analyzer Module Event Window Configuration Register0
} rba_Reg_IOM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_IOM_tst IOM              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_IOM_CLC_DISR (RW) */
#define RBA_REG_IOM_CLC_DISR_POS                                           RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_CLC_DISR_LEN                                           RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_CLC_DISS (RH) */
#define RBA_REG_IOM_CLC_DISS_POS                                           RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_CLC_DISS_LEN                                           RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_CLC_EDIS (RW) */
#define RBA_REG_IOM_CLC_EDIS_POS                                           RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_CLC_EDIS_LEN                                           RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_CLC_RMC (RW) */
#define RBA_REG_IOM_CLC_RMC_POS                                            RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_CLC_RMC_LEN                                            RBA_REG_IOM_UL(8)

/* RBA_REG_IOM_ID_MOD_REV (R) */
#define RBA_REG_IOM_ID_MODREV_POS                                          RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ID_MODREV_LEN                                          RBA_REG_IOM_UL(8)

/* RBA_REG_IOM_ID_MOD_TYPE (R) */
#define RBA_REG_IOM_ID_MODTYPE_POS                                         RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_ID_MODTYPE_LEN                                         RBA_REG_IOM_UL(8)

/* RBA_REG_IOM_ID_MOD_NUM (R) */
#define RBA_REG_IOM_ID_MODNUMBER_POS                                       RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ID_MODNUMBER_LEN                                       RBA_REG_IOM_UL(16)

/* RBA_REG_IOM_KRSTCLR_CLR (W) */
#define RBA_REG_IOM_KRSTCLR_CLR_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_KRSTCLR_CLR_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_KRST1_RST (RWH) */
#define RBA_REG_IOM_KRST1_RST_POS                                          RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_KRST1_RST_LEN                                          RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_KRST0_RST (RWH) */
#define RBA_REG_IOM_KRST0_RST_POS                                          RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_KRST0_RST_LEN                                          RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_KRST0_RSTSTAT (RH) */
#define RBA_REG_IOM_KRST0_RSTSTAT_POS                                      RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_KRST0_RSTSTAT_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN0 (RW) */
#define RBA_REG_IOM_ACCEN0_EN0_POS                                         RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ACCEN0_EN0_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN1 (RW) */
#define RBA_REG_IOM_ACCEN0_EN1_POS                                         RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_ACCEN0_EN1_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN2 (RW) */
#define RBA_REG_IOM_ACCEN0_EN2_POS                                         RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_ACCEN0_EN2_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN3 (RW) */
#define RBA_REG_IOM_ACCEN0_EN3_POS                                         RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_ACCEN0_EN3_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN4 (RW) */
#define RBA_REG_IOM_ACCEN0_EN4_POS                                         RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_ACCEN0_EN4_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN5 (RW) */
#define RBA_REG_IOM_ACCEN0_EN5_POS                                         RBA_REG_IOM_UL(5)
#define RBA_REG_IOM_ACCEN0_EN5_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN6 (RW) */
#define RBA_REG_IOM_ACCEN0_EN6_POS                                         RBA_REG_IOM_UL(6)
#define RBA_REG_IOM_ACCEN0_EN6_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN7 (RW) */
#define RBA_REG_IOM_ACCEN0_EN7_POS                                         RBA_REG_IOM_UL(7)
#define RBA_REG_IOM_ACCEN0_EN7_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN8 (RW) */
#define RBA_REG_IOM_ACCEN0_EN8_POS                                         RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_ACCEN0_EN8_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN9 (RW) */
#define RBA_REG_IOM_ACCEN0_EN9_POS                                         RBA_REG_IOM_UL(9)
#define RBA_REG_IOM_ACCEN0_EN9_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN10 (RW) */
#define RBA_REG_IOM_ACCEN0_EN10_POS                                        RBA_REG_IOM_UL(10)
#define RBA_REG_IOM_ACCEN0_EN10_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN11 (RW) */
#define RBA_REG_IOM_ACCEN0_EN11_POS                                        RBA_REG_IOM_UL(11)
#define RBA_REG_IOM_ACCEN0_EN11_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN12 (RW) */
#define RBA_REG_IOM_ACCEN0_EN12_POS                                        RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_ACCEN0_EN12_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN13 (RW) */
#define RBA_REG_IOM_ACCEN0_EN13_POS                                        RBA_REG_IOM_UL(13)
#define RBA_REG_IOM_ACCEN0_EN13_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN14 (RW) */
#define RBA_REG_IOM_ACCEN0_EN14_POS                                        RBA_REG_IOM_UL(14)
#define RBA_REG_IOM_ACCEN0_EN14_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN15 (RW) */
#define RBA_REG_IOM_ACCEN0_EN15_POS                                        RBA_REG_IOM_UL(15)
#define RBA_REG_IOM_ACCEN0_EN15_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN16 (RW) */
#define RBA_REG_IOM_ACCEN0_EN16_POS                                        RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ACCEN0_EN16_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN17 (RW) */
#define RBA_REG_IOM_ACCEN0_EN17_POS                                        RBA_REG_IOM_UL(17)
#define RBA_REG_IOM_ACCEN0_EN17_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN18 (RW) */
#define RBA_REG_IOM_ACCEN0_EN18_POS                                        RBA_REG_IOM_UL(18)
#define RBA_REG_IOM_ACCEN0_EN18_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN19 (RW) */
#define RBA_REG_IOM_ACCEN0_EN19_POS                                        RBA_REG_IOM_UL(19)
#define RBA_REG_IOM_ACCEN0_EN19_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN20 (RW) */
#define RBA_REG_IOM_ACCEN0_EN20_POS                                        RBA_REG_IOM_UL(20)
#define RBA_REG_IOM_ACCEN0_EN20_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN21 (RW) */
#define RBA_REG_IOM_ACCEN0_EN21_POS                                        RBA_REG_IOM_UL(21)
#define RBA_REG_IOM_ACCEN0_EN21_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN22 (RW) */
#define RBA_REG_IOM_ACCEN0_EN22_POS                                        RBA_REG_IOM_UL(22)
#define RBA_REG_IOM_ACCEN0_EN22_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN23 (RW) */
#define RBA_REG_IOM_ACCEN0_EN23_POS                                        RBA_REG_IOM_UL(23)
#define RBA_REG_IOM_ACCEN0_EN23_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN24 (RW) */
#define RBA_REG_IOM_ACCEN0_EN24_POS                                        RBA_REG_IOM_UL(24)
#define RBA_REG_IOM_ACCEN0_EN24_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN25 (RW) */
#define RBA_REG_IOM_ACCEN0_EN25_POS                                        RBA_REG_IOM_UL(25)
#define RBA_REG_IOM_ACCEN0_EN25_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN26 (RW) */
#define RBA_REG_IOM_ACCEN0_EN26_POS                                        RBA_REG_IOM_UL(26)
#define RBA_REG_IOM_ACCEN0_EN26_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN27 (RW) */
#define RBA_REG_IOM_ACCEN0_EN27_POS                                        RBA_REG_IOM_UL(27)
#define RBA_REG_IOM_ACCEN0_EN27_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN28 (RW) */
#define RBA_REG_IOM_ACCEN0_EN28_POS                                        RBA_REG_IOM_UL(28)
#define RBA_REG_IOM_ACCEN0_EN28_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN29 (RW) */
#define RBA_REG_IOM_ACCEN0_EN29_POS                                        RBA_REG_IOM_UL(29)
#define RBA_REG_IOM_ACCEN0_EN29_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN30 (RW) */
#define RBA_REG_IOM_ACCEN0_EN30_POS                                        RBA_REG_IOM_UL(30)
#define RBA_REG_IOM_ACCEN0_EN30_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ACCEN0_EN31 (RW) */
#define RBA_REG_IOM_ACCEN0_EN31_POS                                        RBA_REG_IOM_UL(31)
#define RBA_REG_IOM_ACCEN0_EN31_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMCCFG_SELC0 (RW) */
#define RBA_REG_IOM_ECMCCFG_SELC0_POS                                      RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ECMCCFG_SELC0_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_THRC0 (RW) */
#define RBA_REG_IOM_ECMCCFG_THRC0_POS                                      RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_ECMCCFG_THRC0_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_SELC1 (RW) */
#define RBA_REG_IOM_ECMCCFG_SELC1_POS                                      RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_ECMCCFG_SELC1_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_THCR1 (RW) */
#define RBA_REG_IOM_ECMCCFG_THCR1_POS                                      RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_ECMCCFG_THCR1_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_SELC2 (RW) */
#define RBA_REG_IOM_ECMCCFG_SELC2_POS                                      RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ECMCCFG_SELC2_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_THCR2 (RW) */
#define RBA_REG_IOM_ECMCCFG_THCR2_POS                                      RBA_REG_IOM_UL(20)
#define RBA_REG_IOM_ECMCCFG_THCR2_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_SELC3 (RW) */
#define RBA_REG_IOM_ECMCCFG_SELC3_POS                                      RBA_REG_IOM_UL(24)
#define RBA_REG_IOM_ECMCCFG_SELC3_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMCCFG_THCR3 (RW) */
#define RBA_REG_IOM_ECMCCFG_THCR3_POS                                      RBA_REG_IOM_UL(28)
#define RBA_REG_IOM_ECMCCFG_THCR3_LEN                                      RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_ECMSELR_CES0 (RW) */
#define RBA_REG_IOM_ECMSELR_CES0_POS                                       RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ECMSELR_CES0_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES1 (RW) */
#define RBA_REG_IOM_ECMSELR_CES1_POS                                       RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_ECMSELR_CES1_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES2 (RW) */
#define RBA_REG_IOM_ECMSELR_CES2_POS                                       RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_ECMSELR_CES2_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES3 (RW) */
#define RBA_REG_IOM_ECMSELR_CES3_POS                                       RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_ECMSELR_CES3_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES4 (RW) */
#define RBA_REG_IOM_ECMSELR_CES4_POS                                       RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_ECMSELR_CES4_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES5 (RW) */
#define RBA_REG_IOM_ECMSELR_CES5_POS                                       RBA_REG_IOM_UL(5)
#define RBA_REG_IOM_ECMSELR_CES5_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES6 (RW) */
#define RBA_REG_IOM_ECMSELR_CES6_POS                                       RBA_REG_IOM_UL(6)
#define RBA_REG_IOM_ECMSELR_CES6_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES7 (RW) */
#define RBA_REG_IOM_ECMSELR_CES7_POS                                       RBA_REG_IOM_UL(7)
#define RBA_REG_IOM_ECMSELR_CES7_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES8 (RW) */
#define RBA_REG_IOM_ECMSELR_CES8_POS                                       RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_ECMSELR_CES8_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES9 (RW) */
#define RBA_REG_IOM_ECMSELR_CES9_POS                                       RBA_REG_IOM_UL(9)
#define RBA_REG_IOM_ECMSELR_CES9_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES10 (RW) */
#define RBA_REG_IOM_ECMSELR_CES10_POS                                      RBA_REG_IOM_UL(10)
#define RBA_REG_IOM_ECMSELR_CES10_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES11 (RW) */
#define RBA_REG_IOM_ECMSELR_CES11_POS                                      RBA_REG_IOM_UL(11)
#define RBA_REG_IOM_ECMSELR_CES11_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES12 (RW) */
#define RBA_REG_IOM_ECMSELR_CES12_POS                                      RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_ECMSELR_CES12_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES13 (RW) */
#define RBA_REG_IOM_ECMSELR_CES13_POS                                      RBA_REG_IOM_UL(13)
#define RBA_REG_IOM_ECMSELR_CES13_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES14 (RW) */
#define RBA_REG_IOM_ECMSELR_CES14_POS                                      RBA_REG_IOM_UL(14)
#define RBA_REG_IOM_ECMSELR_CES14_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CES15 (RW) */
#define RBA_REG_IOM_ECMSELR_CES15_POS                                      RBA_REG_IOM_UL(15)
#define RBA_REG_IOM_ECMSELR_CES15_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CTS0 (RW) */
#define RBA_REG_IOM_ECMSELR_CTS0_POS                                       RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ECMSELR_CTS0_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CTS1 (RW) */
#define RBA_REG_IOM_ECMSELR_CTS1_POS                                       RBA_REG_IOM_UL(17)
#define RBA_REG_IOM_ECMSELR_CTS1_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CTS2 (RW) */
#define RBA_REG_IOM_ECMSELR_CTS2_POS                                       RBA_REG_IOM_UL(18)
#define RBA_REG_IOM_ECMSELR_CTS2_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMSELR_CTS3 (RW) */
#define RBA_REG_IOM_ECMSELR_CTS3_POS                                       RBA_REG_IOM_UL(19)
#define RBA_REG_IOM_ECMSELR_CTS3_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA0 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA0_POS                                       RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ECMETH0_ETA0_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA1 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA1_POS                                       RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_ECMETH0_ETA1_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA2 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA2_POS                                       RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_ECMETH0_ETA2_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA3 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA3_POS                                       RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_ECMETH0_ETA3_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA4 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA4_POS                                       RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_ECMETH0_ETA4_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA5 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA5_POS                                       RBA_REG_IOM_UL(5)
#define RBA_REG_IOM_ECMETH0_ETA5_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA6 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA6_POS                                       RBA_REG_IOM_UL(6)
#define RBA_REG_IOM_ECMETH0_ETA6_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA7 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA7_POS                                       RBA_REG_IOM_UL(7)
#define RBA_REG_IOM_ECMETH0_ETA7_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA8 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA8_POS                                       RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_ECMETH0_ETA8_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA9 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA9_POS                                       RBA_REG_IOM_UL(9)
#define RBA_REG_IOM_ECMETH0_ETA9_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA10 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA10_POS                                      RBA_REG_IOM_UL(10)
#define RBA_REG_IOM_ECMETH0_ETA10_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA11 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA11_POS                                      RBA_REG_IOM_UL(11)
#define RBA_REG_IOM_ECMETH0_ETA11_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA12 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA12_POS                                      RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_ECMETH0_ETA12_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA13 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA13_POS                                      RBA_REG_IOM_UL(13)
#define RBA_REG_IOM_ECMETH0_ETA13_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA14 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA14_POS                                      RBA_REG_IOM_UL(14)
#define RBA_REG_IOM_ECMETH0_ETA14_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETA15 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA15_POS                                      RBA_REG_IOM_UL(15)
#define RBA_REG_IOM_ECMETH0_ETA15_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB0 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB0_POS                                       RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ECMETH0_ETB0_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB1 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB1_POS                                       RBA_REG_IOM_UL(17)
#define RBA_REG_IOM_ECMETH0_ETB1_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB2 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB2_POS                                       RBA_REG_IOM_UL(18)
#define RBA_REG_IOM_ECMETH0_ETB2_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB3 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB3_POS                                       RBA_REG_IOM_UL(19)
#define RBA_REG_IOM_ECMETH0_ETB3_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB4 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB4_POS                                       RBA_REG_IOM_UL(20)
#define RBA_REG_IOM_ECMETH0_ETB4_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB5 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB5_POS                                       RBA_REG_IOM_UL(21)
#define RBA_REG_IOM_ECMETH0_ETB5_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB6 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB6_POS                                       RBA_REG_IOM_UL(22)
#define RBA_REG_IOM_ECMETH0_ETB6_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB7 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB7_POS                                       RBA_REG_IOM_UL(23)
#define RBA_REG_IOM_ECMETH0_ETB7_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB8 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB8_POS                                       RBA_REG_IOM_UL(24)
#define RBA_REG_IOM_ECMETH0_ETB8_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB9 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB9_POS                                       RBA_REG_IOM_UL(25)
#define RBA_REG_IOM_ECMETH0_ETB9_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB10 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB10_POS                                      RBA_REG_IOM_UL(26)
#define RBA_REG_IOM_ECMETH0_ETB10_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB11 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB11_POS                                      RBA_REG_IOM_UL(27)
#define RBA_REG_IOM_ECMETH0_ETB11_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB12 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB12_POS                                      RBA_REG_IOM_UL(28)
#define RBA_REG_IOM_ECMETH0_ETB12_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB13 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB13_POS                                      RBA_REG_IOM_UL(29)
#define RBA_REG_IOM_ECMETH0_ETB13_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB14 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB14_POS                                      RBA_REG_IOM_UL(30)
#define RBA_REG_IOM_ECMETH0_ETB14_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH0_ETB15 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETB15_POS                                      RBA_REG_IOM_UL(31)
#define RBA_REG_IOM_ECMETH0_ETB15_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC0 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC0_POS                                       RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ECMETH1_ETC0_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC1 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC1_POS                                       RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_ECMETH1_ETC1_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC2 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC2_POS                                       RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_ECMETH1_ETC2_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC3 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC3_POS                                       RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_ECMETH1_ETC3_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC4 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC4_POS                                       RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_ECMETH1_ETC4_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC5 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC5_POS                                       RBA_REG_IOM_UL(5)
#define RBA_REG_IOM_ECMETH1_ETC5_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC6 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC6_POS                                       RBA_REG_IOM_UL(6)
#define RBA_REG_IOM_ECMETH1_ETC6_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC7 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC7_POS                                       RBA_REG_IOM_UL(7)
#define RBA_REG_IOM_ECMETH1_ETC7_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC8 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC8_POS                                       RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_ECMETH1_ETC8_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC9 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC9_POS                                       RBA_REG_IOM_UL(9)
#define RBA_REG_IOM_ECMETH1_ETC9_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC10 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC10_POS                                      RBA_REG_IOM_UL(10)
#define RBA_REG_IOM_ECMETH1_ETC10_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC11 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC11_POS                                      RBA_REG_IOM_UL(11)
#define RBA_REG_IOM_ECMETH1_ETC11_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC12 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC12_POS                                      RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_ECMETH1_ETC12_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC13 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC13_POS                                      RBA_REG_IOM_UL(13)
#define RBA_REG_IOM_ECMETH1_ETC13_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC14 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC14_POS                                      RBA_REG_IOM_UL(14)
#define RBA_REG_IOM_ECMETH1_ETC14_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETC15 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC15_POS                                      RBA_REG_IOM_UL(15)
#define RBA_REG_IOM_ECMETH1_ETC15_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD0 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD0_POS                                       RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ECMETH1_ETD0_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD1 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD1_POS                                       RBA_REG_IOM_UL(17)
#define RBA_REG_IOM_ECMETH1_ETD1_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD2 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD2_POS                                       RBA_REG_IOM_UL(18)
#define RBA_REG_IOM_ECMETH1_ETD2_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD3 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD3_POS                                       RBA_REG_IOM_UL(19)
#define RBA_REG_IOM_ECMETH1_ETD3_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD4 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD4_POS                                       RBA_REG_IOM_UL(20)
#define RBA_REG_IOM_ECMETH1_ETD4_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD5 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD5_POS                                       RBA_REG_IOM_UL(21)
#define RBA_REG_IOM_ECMETH1_ETD5_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD6 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD6_POS                                       RBA_REG_IOM_UL(22)
#define RBA_REG_IOM_ECMETH1_ETD6_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD7 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD7_POS                                       RBA_REG_IOM_UL(23)
#define RBA_REG_IOM_ECMETH1_ETD7_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD8 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD8_POS                                       RBA_REG_IOM_UL(24)
#define RBA_REG_IOM_ECMETH1_ETD8_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD9 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD9_POS                                       RBA_REG_IOM_UL(25)
#define RBA_REG_IOM_ECMETH1_ETD9_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD10 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD10_POS                                      RBA_REG_IOM_UL(26)
#define RBA_REG_IOM_ECMETH1_ETD10_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD11 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD11_POS                                      RBA_REG_IOM_UL(27)
#define RBA_REG_IOM_ECMETH1_ETD11_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD12 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD12_POS                                      RBA_REG_IOM_UL(28)
#define RBA_REG_IOM_ECMETH1_ETD12_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD13 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD13_POS                                      RBA_REG_IOM_UL(29)
#define RBA_REG_IOM_ECMETH1_ETD13_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD14 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD14_POS                                      RBA_REG_IOM_UL(30)
#define RBA_REG_IOM_ECMETH1_ETD14_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_ECMETH1_ETD15 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETD15_POS                                      RBA_REG_IOM_UL(31)
#define RBA_REG_IOM_ECMETH1_ETD15_LEN                                      RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN0 (RW) */
#define RBA_REG_IOM_GTMEXR_EN0_POS                                         RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_GTMEXR_EN0_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN1 (RW) */
#define RBA_REG_IOM_GTMEXR_EN1_POS                                         RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_GTMEXR_EN1_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN2 (RW) */
#define RBA_REG_IOM_GTMEXR_EN2_POS                                         RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_GTMEXR_EN2_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN3 (RW) */
#define RBA_REG_IOM_GTMEXR_EN3_POS                                         RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_GTMEXR_EN3_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN4 (RW) */
#define RBA_REG_IOM_GTMEXR_EN4_POS                                         RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_GTMEXR_EN4_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN5 (RW) */
#define RBA_REG_IOM_GTMEXR_EN5_POS                                         RBA_REG_IOM_UL(5)
#define RBA_REG_IOM_GTMEXR_EN5_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN6 (RW) */
#define RBA_REG_IOM_GTMEXR_EN6_POS                                         RBA_REG_IOM_UL(6)
#define RBA_REG_IOM_GTMEXR_EN6_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_GTMEXR_EN7 (RW) */
#define RBA_REG_IOM_GTMEXR_EN7_POS                                         RBA_REG_IOM_UL(7)
#define RBA_REG_IOM_GTMEXR_EN7_LEN                                         RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG0 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG0_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_FPCESR_FEG0_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG1 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG1_POS                                        RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_FPCESR_FEG1_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG2 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG2_POS                                        RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_FPCESR_FEG2_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG3 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG3_POS                                        RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_FPCESR_FEG3_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG4 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG4_POS                                        RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_FPCESR_FEG4_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG5 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG5_POS                                        RBA_REG_IOM_UL(5)
#define RBA_REG_IOM_FPCESR_FEG5_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG6 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG6_POS                                        RBA_REG_IOM_UL(6)
#define RBA_REG_IOM_FPCESR_FEG6_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG7 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG7_POS                                        RBA_REG_IOM_UL(7)
#define RBA_REG_IOM_FPCESR_FEG7_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG8 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG8_POS                                        RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_FPCESR_FEG8_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG9 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG9_POS                                        RBA_REG_IOM_UL(9)
#define RBA_REG_IOM_FPCESR_FEG9_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG10 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG10_POS                                       RBA_REG_IOM_UL(10)
#define RBA_REG_IOM_FPCESR_FEG10_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG11 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG11_POS                                       RBA_REG_IOM_UL(11)
#define RBA_REG_IOM_FPCESR_FEG11_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG12 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG12_POS                                       RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_FPCESR_FEG12_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG13 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG13_POS                                       RBA_REG_IOM_UL(13)
#define RBA_REG_IOM_FPCESR_FEG13_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG14 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG14_POS                                       RBA_REG_IOM_UL(14)
#define RBA_REG_IOM_FPCESR_FEG14_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_FEG15 (RWH) */
#define RBA_REG_IOM_FPCESR_FEG15_POS                                       RBA_REG_IOM_UL(15)
#define RBA_REG_IOM_FPCESR_FEG15_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG0 (RWH) */
#define RBA_REG_IOM_FPCESR_REG0_POS                                        RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_FPCESR_REG0_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG1 (RWH) */
#define RBA_REG_IOM_FPCESR_REG1_POS                                        RBA_REG_IOM_UL(17)
#define RBA_REG_IOM_FPCESR_REG1_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG2 (RWH) */
#define RBA_REG_IOM_FPCESR_REG2_POS                                        RBA_REG_IOM_UL(18)
#define RBA_REG_IOM_FPCESR_REG2_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG3 (RWH) */
#define RBA_REG_IOM_FPCESR_REG3_POS                                        RBA_REG_IOM_UL(19)
#define RBA_REG_IOM_FPCESR_REG3_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG4 (RWH) */
#define RBA_REG_IOM_FPCESR_REG4_POS                                        RBA_REG_IOM_UL(20)
#define RBA_REG_IOM_FPCESR_REG4_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG5 (RWH) */
#define RBA_REG_IOM_FPCESR_REG5_POS                                        RBA_REG_IOM_UL(21)
#define RBA_REG_IOM_FPCESR_REG5_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG6 (RWH) */
#define RBA_REG_IOM_FPCESR_REG6_POS                                        RBA_REG_IOM_UL(22)
#define RBA_REG_IOM_FPCESR_REG6_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG7 (RWH) */
#define RBA_REG_IOM_FPCESR_REG7_POS                                        RBA_REG_IOM_UL(23)
#define RBA_REG_IOM_FPCESR_REG7_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG8 (RWH) */
#define RBA_REG_IOM_FPCESR_REG8_POS                                        RBA_REG_IOM_UL(24)
#define RBA_REG_IOM_FPCESR_REG8_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG9 (RWH) */
#define RBA_REG_IOM_FPCESR_REG9_POS                                        RBA_REG_IOM_UL(25)
#define RBA_REG_IOM_FPCESR_REG9_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG10 (RWH) */
#define RBA_REG_IOM_FPCESR_REG10_POS                                       RBA_REG_IOM_UL(26)
#define RBA_REG_IOM_FPCESR_REG10_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG11 (RWH) */
#define RBA_REG_IOM_FPCESR_REG11_POS                                       RBA_REG_IOM_UL(27)
#define RBA_REG_IOM_FPCESR_REG11_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG12 (RWH) */
#define RBA_REG_IOM_FPCESR_REG12_POS                                       RBA_REG_IOM_UL(28)
#define RBA_REG_IOM_FPCESR_REG12_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG13 (RWH) */
#define RBA_REG_IOM_FPCESR_REG13_POS                                       RBA_REG_IOM_UL(29)
#define RBA_REG_IOM_FPCESR_REG13_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG14 (RWH) */
#define RBA_REG_IOM_FPCESR_REG14_POS                                       RBA_REG_IOM_UL(30)
#define RBA_REG_IOM_FPCESR_REG14_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCESR_REG15 (RWH) */
#define RBA_REG_IOM_FPCESR_REG15_POS                                       RBA_REG_IOM_UL(31)
#define RBA_REG_IOM_FPCESR_REG15_LEN                                       RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCCTRx_CMP (RW) */
#define RBA_REG_IOM_FPCCTRx_CMP_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_FPCCTRx_CMP_LEN                                        RBA_REG_IOM_UL(16)

/* RBA_REG_IOM_FPCCTRx_MOD (RW) */
#define RBA_REG_IOM_FPCCTRx_MOD_POS                                        RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_FPCCTRx_MOD_LEN                                        RBA_REG_IOM_UL(3)

/* RBA_REG_IOM_FPCCTRx_ISM (RW) */
#define RBA_REG_IOM_FPCCTRx_ISM_POS                                        RBA_REG_IOM_UL(19)
#define RBA_REG_IOM_FPCCTRx_ISM_LEN                                        RBA_REG_IOM_UL(2)

/* RBA_REG_IOM_FPCCTRx_RTG (RW) */
#define RBA_REG_IOM_FPCCTRx_RTG_POS                                        RBA_REG_IOM_UL(22)
#define RBA_REG_IOM_FPCCTRx_RTG_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_FPCCTRx_ISR (RW) */
#define RBA_REG_IOM_FPCCTRx_ISR_POS                                        RBA_REG_IOM_UL(24)
#define RBA_REG_IOM_FPCCTRx_ISR_LEN                                        RBA_REG_IOM_UL(3)

/* RBA_REG_IOM_FPCTIMx_TIM (RWH) */
#define RBA_REG_IOM_FPCTIMx_TIM_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_FPCTIMx_TIM_LEN                                        RBA_REG_IOM_UL(16)

/* RBA_REG_IOM_LAMEWCx_CNT (R) */
#define RBA_REG_IOM_LAMEWCx_CNT_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_LAMEWCx_CNT_LEN                                        RBA_REG_IOM_UL(24)

/* RBA_REG_IOM_LAMCFGx_IVR (RW) */
#define RBA_REG_IOM_LAMCFGx_IVR_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_LAMCFGx_IVR_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_LAMCFGx_IVM (RW) */
#define RBA_REG_IOM_LAMCFGx_IVM_POS                                        RBA_REG_IOM_UL(1)
#define RBA_REG_IOM_LAMCFGx_IVM_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_LAMCFGx_MOS (RW) */
#define RBA_REG_IOM_LAMCFGx_MOS_POS                                        RBA_REG_IOM_UL(2)
#define RBA_REG_IOM_LAMCFGx_MOS_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_LAMCFGx_RMS (RW) */
#define RBA_REG_IOM_LAMCFGx_RMS_POS                                        RBA_REG_IOM_UL(3)
#define RBA_REG_IOM_LAMCFGx_RMS_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_LAMCFGx_EWS (RW) */
#define RBA_REG_IOM_LAMCFGx_EWS_POS                                        RBA_REG_IOM_UL(4)
#define RBA_REG_IOM_LAMCFGx_EWS_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_LAMCFGx_EDS (RW) */
#define RBA_REG_IOM_LAMCFGx_EDS_POS                                        RBA_REG_IOM_UL(8)
#define RBA_REG_IOM_LAMCFGx_EDS_LEN                                        RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_LAMCFGx_IVW (RW) */
#define RBA_REG_IOM_LAMCFGx_IVW_POS                                        RBA_REG_IOM_UL(12)
#define RBA_REG_IOM_LAMCFGx_IVW_LEN                                        RBA_REG_IOM_UL(1)

/* RBA_REG_IOM_LAMCFGx_MCS (RW) */
#define RBA_REG_IOM_LAMCFGx_MCS_POS                                        RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_LAMCFGx_MCS_LEN                                        RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_LAMCFGx_RCS (RW) */
#define RBA_REG_IOM_LAMCFGx_RCS_POS                                        RBA_REG_IOM_UL(20)
#define RBA_REG_IOM_LAMCFGx_RCS_LEN                                        RBA_REG_IOM_UL(4)

/* RBA_REG_IOM_LAMEWSx_THR (RW) */
#define RBA_REG_IOM_LAMEWSx_THR_POS                                        RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_LAMEWSx_THR_LEN                                        RBA_REG_IOM_UL(24)

/* Compatibility macros */

/* RBA_REG_IOM_ECMETH0_ETA0_15 (RWH) */
#define RBA_REG_IOM_ECMETH0_ETA0_15_POS                                    RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ECMETH0_ETA0_15_LEN                                    RBA_REG_IOM_UL(16)

/* RBA_REG_IOM_ECMETH0_ETB0_15 (rw) */
#define RBA_REG_IOM_ECMETH0_ETB0_15_POS                                    RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ECMETH0_ETB0_15_LEN                                    RBA_REG_IOM_UL(16)

/* RBA_REG_IOM_ECMETH1_ETC0_15 (RWH) */
#define RBA_REG_IOM_ECMETH1_ETC0_15_POS                                    RBA_REG_IOM_UL(0)
#define RBA_REG_IOM_ECMETH1_ETC0_15_LEN                                    RBA_REG_IOM_UL(16)

/* RBA_REG_IOM_ECMETH1_ETD0_15 (rw) */
#define RBA_REG_IOM_ECMETH1_ETD0_15_POS                                    RBA_REG_IOM_UL(16)
#define RBA_REG_IOM_ECMETH1_ETD0_15_LEN                                    RBA_REG_IOM_UL(16)

/* End of compatibility */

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
