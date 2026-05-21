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

#ifndef RBA_DSADC_IFX_DEV3_H
#define RBA_DSADC_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DSADC_UL(x) x##UL

#define RBA_REG_DSADC_NUM_UNIT      (6)

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DSADC on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 MODCFG;                                          //[0xF0024100] : Modulator Configuration Register
    volatile uint32 RESERVED0[1];                                    //[0xF0024104...0xF0024107] : reserved space
    volatile uint32 DICFG;                                           //[0xF0024108] : Demodulator Input Configuration Register
    volatile uint32 RESERVED1[1];                                    //[0xF002410C...0xF002410F] : reserved space
    volatile uint32 FCFGM;                                           //[0xF0024110] : Filter Configuration Register , Main Filter Chain
    volatile uint32 FCFGC;                                           //[0xF0024114] : Filter Configuration Register , Main Comb Filter
    volatile uint32 FCFGA;                                           //[0xF0024118] : Filter Configuration Register , Auxiliary Filter
    volatile uint32 RESERVED2[1];                                    //[0xF002411C...0xF002411F] : reserved space
    volatile uint32 IWCTR;                                           //[0xF0024120] : Integration Window Control Register
    volatile uint32 RESERVED3[1];                                    //[0xF0024124...0xF0024127] : reserved space
    volatile uint32 BOUNDSEL;                                        //[0xF0024128] : Boundary Select Register
    volatile uint32 RESERVED4[1];                                    //[0xF002412C...0xF002412F] : reserved space
    volatile uint32 RESM;                                            //[0xF0024130] : Result Register  Main Filter
    volatile uint32 RESERVED5[1];                                    //[0xF0024134...0xF0024137] : reserved space
    volatile uint32 OFFM;                                            //[0xF0024138] : Offset Register  Main Filter
    volatile uint32 RESERVED6[1];                                    //[0xF002413C...0xF002413F] : reserved space
    volatile uint32 RESA;                                            //[0xF0024140] : Result Register  Auxiliary Filter
    volatile uint32 RESERVED7[3];                                    //[0xF0024144...0xF002414F] : reserved space
    volatile uint32 TSTMP;                                           //[0xF0024150] : Time-Stamp Register
    volatile uint32 RESERVED8[19];                                   //[0xF0024154...0xF002419F] : reserved space
    volatile uint32 CGSYNC;                                          //[0xF00241A0] : Carrier Generator Synchronization Register
    volatile uint32 RESERVED9[1];                                    //[0xF00241A4...0xF00241A7] : reserved space
    volatile uint32 RECTCFG;                                         //[0xF00241A8] : Rectification Configuration Register
    volatile uint32 RESERVED10[21];                                  //[0xF00241AC...0xF00241FF] : reserved space
} rba_Reg_ADCDS_Unit_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0024000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0024004...0xF0024007] : reserved space
    volatile uint32 ID;                                              //[0xF0024008] : Module Identification Register
    volatile uint32 RESERVED1[7];                                    //[0xF002400C...0xF0024027] : reserved space
    volatile uint32 OCS;                                             //[0xF0024028] : OCDS Control and Status Register
    volatile uint32 KRSTCLR;                                         //[0xF002402C] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0024030] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0024034] : Kernel Reset Register 0
    volatile uint32 RESERVED2[1];                                    //[0xF0024038...0xF002403B] : reserved space
    volatile uint32 ACCEN0;                                          //[0xF002403C] : Access Enable Register 0
    volatile uint32 RESERVED3[16];                                   //[0xF0024040...0xF002407F] : reserved space
    volatile uint32 GLOBCFG;                                         //[0xF0024080] : Global Configuration Register
    volatile uint32 RESERVED4[1];                                    //[0xF0024084...0xF0024087] : reserved space
    volatile uint32 GLOBRC;                                          //[0xF0024088] : Global Run Control Register
    volatile uint32 RESERVED5[1];                                    //[0xF002408C...0xF002408F] : reserved space
    volatile uint32 ACCPROT;                                         //[0xF0024090] : Access Protection Register
    volatile uint32 RESERVED6[3];                                    //[0xF0024094...0xF002409F] : reserved space
    volatile uint32 CGCFG;                                           //[0xF00240A0] : Carrier Generator Configuration Register
    volatile uint32 RESERVED7[15];                                   //[0xF00240A4...0xF00240DF] : reserved space
    volatile uint32 EVFLAG;                                          //[0xF00240E0] : Event Flag Register
    volatile uint32 EVFLAGCLR;                                       //[0xF00240E4] : Event Flag Clear Register
    volatile uint32 RESERVED8[6];                                    //[0xF00240E8...0xF00240FF] : reserved space
} rba_Reg_ADCDS_Cmn_tst;

typedef struct
{
    rba_Reg_ADCDS_Cmn_tst          CMN;
    rba_Reg_ADCDS_Unit_tst         UNIT[RBA_REG_DSADC_NUM_UNIT];
} rba_Reg_ADCDS_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_ADCDS_tst DSADC          RBA_REG_ATTR_MEM_BSS_SECTION;
// Map to correct name.
#define ADCDS DSADC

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

/* RBA_REG_DSADC_CLC_DISR (rw) */
#define RBA_REG_DSADC_CLC_DISR_POS                                         RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_CLC_DISR_LEN                                         RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CLC_DISS (r) */
#define RBA_REG_DSADC_CLC_DISS_POS                                         RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_CLC_DISS_LEN                                         RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CLC_EDIS (rw) */
#define RBA_REG_DSADC_CLC_EDIS_POS                                         RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_CLC_EDIS_LEN                                         RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ID_MODREV (r) */
#define RBA_REG_DSADC_ID_MODREV_POS                                        RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_ID_MODREV_LEN                                        RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_ID_MODTYPE (r) */
#define RBA_REG_DSADC_ID_MODTYPE_POS                                       RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_ID_MODTYPE_LEN                                       RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_ID_MODNUMBER (r) */
#define RBA_REG_DSADC_ID_MODNUMBER_POS                                     RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_ID_MODNUMBER_LEN                                     RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_OCS_SUS (rw) */
#define RBA_REG_DSADC_OCS_SUS_POS                                          RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_OCS_SUS_LEN                                          RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_OCS_SUS_P (w) */
#define RBA_REG_DSADC_OCS_SUS_P_POS                                        RBA_REG_DSADC_UL(28)
#define RBA_REG_DSADC_OCS_SUS_P_LEN                                        RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_OCS_SUSSTA (rh) */
#define RBA_REG_DSADC_OCS_SUSSTA_POS                                       RBA_REG_DSADC_UL(29)
#define RBA_REG_DSADC_OCS_SUSSTA_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_KRSTCLR_CLR (w) */
#define RBA_REG_DSADC_KRSTCLR_CLR_POS                                      RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_KRSTCLR_CLR_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_KRST1_RST (rwh) */
#define RBA_REG_DSADC_KRST1_RST_POS                                        RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_KRST1_RST_LEN                                        RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_KRST0_RST (rwh) */
#define RBA_REG_DSADC_KRST0_RST_POS                                        RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_KRST0_RST_LEN                                        RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_KRST0_RSTSTAT (rh) */
#define RBA_REG_DSADC_KRST0_RSTSTAT_POS                                    RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_KRST0_RSTSTAT_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN0 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN0_POS                                       RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_ACCEN0_EN0_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN1 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN1_POS                                       RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_ACCEN0_EN1_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN2 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN2_POS                                       RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_ACCEN0_EN2_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN3 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN3_POS                                       RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_ACCEN0_EN3_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN4 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN4_POS                                       RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_ACCEN0_EN4_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN5 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN5_POS                                       RBA_REG_DSADC_UL(5)
#define RBA_REG_DSADC_ACCEN0_EN5_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN6 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN6_POS                                       RBA_REG_DSADC_UL(6)
#define RBA_REG_DSADC_ACCEN0_EN6_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN7 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN7_POS                                       RBA_REG_DSADC_UL(7)
#define RBA_REG_DSADC_ACCEN0_EN7_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN8 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN8_POS                                       RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_ACCEN0_EN8_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN9 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN9_POS                                       RBA_REG_DSADC_UL(9)
#define RBA_REG_DSADC_ACCEN0_EN9_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN10 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN10_POS                                      RBA_REG_DSADC_UL(10)
#define RBA_REG_DSADC_ACCEN0_EN10_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN11 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN11_POS                                      RBA_REG_DSADC_UL(11)
#define RBA_REG_DSADC_ACCEN0_EN11_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN12 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN12_POS                                      RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_ACCEN0_EN12_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN13 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN13_POS                                      RBA_REG_DSADC_UL(13)
#define RBA_REG_DSADC_ACCEN0_EN13_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN14 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN14_POS                                      RBA_REG_DSADC_UL(14)
#define RBA_REG_DSADC_ACCEN0_EN14_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN15 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN15_POS                                      RBA_REG_DSADC_UL(15)
#define RBA_REG_DSADC_ACCEN0_EN15_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN16 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN16_POS                                      RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_ACCEN0_EN16_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN17 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN17_POS                                      RBA_REG_DSADC_UL(17)
#define RBA_REG_DSADC_ACCEN0_EN17_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN18 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN18_POS                                      RBA_REG_DSADC_UL(18)
#define RBA_REG_DSADC_ACCEN0_EN18_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN19 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN19_POS                                      RBA_REG_DSADC_UL(19)
#define RBA_REG_DSADC_ACCEN0_EN19_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN20 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN20_POS                                      RBA_REG_DSADC_UL(20)
#define RBA_REG_DSADC_ACCEN0_EN20_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN21 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN21_POS                                      RBA_REG_DSADC_UL(21)
#define RBA_REG_DSADC_ACCEN0_EN21_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN22 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN22_POS                                      RBA_REG_DSADC_UL(22)
#define RBA_REG_DSADC_ACCEN0_EN22_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN23 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN23_POS                                      RBA_REG_DSADC_UL(23)
#define RBA_REG_DSADC_ACCEN0_EN23_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN24 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN24_POS                                      RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_ACCEN0_EN24_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN25 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN25_POS                                      RBA_REG_DSADC_UL(25)
#define RBA_REG_DSADC_ACCEN0_EN25_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN26 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN26_POS                                      RBA_REG_DSADC_UL(26)
#define RBA_REG_DSADC_ACCEN0_EN26_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN27 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN27_POS                                      RBA_REG_DSADC_UL(27)
#define RBA_REG_DSADC_ACCEN0_EN27_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN28 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN28_POS                                      RBA_REG_DSADC_UL(28)
#define RBA_REG_DSADC_ACCEN0_EN28_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN29 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN29_POS                                      RBA_REG_DSADC_UL(29)
#define RBA_REG_DSADC_ACCEN0_EN29_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN30 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN30_POS                                      RBA_REG_DSADC_UL(30)
#define RBA_REG_DSADC_ACCEN0_EN30_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCEN0_EN31 (rw) */
#define RBA_REG_DSADC_ACCEN0_EN31_POS                                      RBA_REG_DSADC_UL(31)
#define RBA_REG_DSADC_ACCEN0_EN31_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_GLOBCFG_MCSEL (rw) */
#define RBA_REG_DSADC_GLOBCFG_MCSEL_POS                                    RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_GLOBCFG_MCSEL_LEN                                    RBA_REG_DSADC_UL(3)

/* RBA_REG_DSADC_GLOBCFG_IRM0 (rw) */
#define RBA_REG_DSADC_GLOBCFG_IRM0_POS                                     RBA_REG_DSADC_UL(11)
#define RBA_REG_DSADC_GLOBCFG_IRM0_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_GLOBCFG_IRM2 (rw) */
#define RBA_REG_DSADC_GLOBCFG_IRM2_POS                                     RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_GLOBCFG_IRM2_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_GLOBCFG_IRM4 (rw) */
#define RBA_REG_DSADC_GLOBCFG_IRM4_POS                                     RBA_REG_DSADC_UL(13)
#define RBA_REG_DSADC_GLOBCFG_IRM4_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_GLOBRC_CHRUN (rw) */
#define RBA_REG_DSADC_GLOBRC_CHRUN_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_GLOBRC_CHRUN_LEN                                     RBA_REG_DSADC_UL(6)

/* RBA_REG_DSADC_GLOBRC_MRUN (rw) */
#define RBA_REG_DSADC_GLOBRC_MRUN_POS                                      RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_GLOBRC_MRUN_LEN                                      RBA_REG_DSADC_UL(6)

/* RBA_REG_DSADC_ACCPROT_RG00 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG00_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_ACCPROT_RG00_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG01 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG01_POS                                     RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_ACCPROT_RG01_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG02 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG02_POS                                     RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_ACCPROT_RG02_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG03 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG03_POS                                     RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_ACCPROT_RG03_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG04 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG04_POS                                     RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_ACCPROT_RG04_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG10 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG10_POS                                     RBA_REG_DSADC_UL(14)
#define RBA_REG_DSADC_ACCPROT_RG10_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG11 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG11_POS                                     RBA_REG_DSADC_UL(15)
#define RBA_REG_DSADC_ACCPROT_RG11_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG40 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG40_POS                                     RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_ACCPROT_RG40_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG41 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG41_POS                                     RBA_REG_DSADC_UL(17)
#define RBA_REG_DSADC_ACCPROT_RG41_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG42 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG42_POS                                     RBA_REG_DSADC_UL(18)
#define RBA_REG_DSADC_ACCPROT_RG42_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG43 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG43_POS                                     RBA_REG_DSADC_UL(19)
#define RBA_REG_DSADC_ACCPROT_RG43_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_ACCPROT_RG44 (rw) */
#define RBA_REG_DSADC_ACCPROT_RG44_POS                                     RBA_REG_DSADC_UL(20)
#define RBA_REG_DSADC_ACCPROT_RG44_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CGCFG_CGMOD (rw) */
#define RBA_REG_DSADC_CGCFG_CGMOD_POS                                      RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_CGCFG_CGMOD_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_CGCFG_BREV (rw) */
#define RBA_REG_DSADC_CGCFG_BREV_POS                                       RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_CGCFG_BREV_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CGCFG_SIGPOL (rw) */
#define RBA_REG_DSADC_CGCFG_SIGPOL_POS                                     RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_CGCFG_SIGPOL_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CGCFG_DIVCG (rw) */
#define RBA_REG_DSADC_CGCFG_DIVCG_POS                                      RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_CGCFG_DIVCG_LEN                                      RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_CGCFG_RUN (rh) */
#define RBA_REG_DSADC_CGCFG_RUN_POS                                        RBA_REG_DSADC_UL(15)
#define RBA_REG_DSADC_CGCFG_RUN_LEN                                        RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CGCFG_BITCOUNT (rh) */
#define RBA_REG_DSADC_CGCFG_BITCOUNT_POS                                   RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_CGCFG_BITCOUNT_LEN                                   RBA_REG_DSADC_UL(5)

/* RBA_REG_DSADC_CGCFG_STEPCOUNT (rh) */
#define RBA_REG_DSADC_CGCFG_STEPCOUNT_POS                                  RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_CGCFG_STEPCOUNT_LEN                                  RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_CGCFG_STEPS (rh) */
#define RBA_REG_DSADC_CGCFG_STEPS_POS                                      RBA_REG_DSADC_UL(28)
#define RBA_REG_DSADC_CGCFG_STEPS_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CGCFG_STEPD (rh) */
#define RBA_REG_DSADC_CGCFG_STEPD_POS                                      RBA_REG_DSADC_UL(29)
#define RBA_REG_DSADC_CGCFG_STEPD_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_CGCFG_SGNCG (rh) */
#define RBA_REG_DSADC_CGCFG_SGNCG_POS                                      RBA_REG_DSADC_UL(30)
#define RBA_REG_DSADC_CGCFG_SGNCG_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_RESEV0 (rwh) */
#define RBA_REG_DSADC_EVFLAG_RESEV0_POS                                    RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_EVFLAG_RESEV0_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_RESEV1 (rwh) */
#define RBA_REG_DSADC_EVFLAG_RESEV1_POS                                    RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_EVFLAG_RESEV1_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_RESEV2 (rwh) */
#define RBA_REG_DSADC_EVFLAG_RESEV2_POS                                    RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_EVFLAG_RESEV2_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_RESEV3 (rwh) */
#define RBA_REG_DSADC_EVFLAG_RESEV3_POS                                    RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_EVFLAG_RESEV3_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_RESEV4 (rwh) */
#define RBA_REG_DSADC_EVFLAG_RESEV4_POS                                    RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_EVFLAG_RESEV4_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_RESEV5 (rwh) */
#define RBA_REG_DSADC_EVFLAG_RESEV5_POS                                    RBA_REG_DSADC_UL(5)
#define RBA_REG_DSADC_EVFLAG_RESEV5_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_ALEV0 (rwh) */
#define RBA_REG_DSADC_EVFLAG_ALEV0_POS                                     RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_EVFLAG_ALEV0_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_ALEV1 (rwh) */
#define RBA_REG_DSADC_EVFLAG_ALEV1_POS                                     RBA_REG_DSADC_UL(17)
#define RBA_REG_DSADC_EVFLAG_ALEV1_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_ALEV2 (rwh) */
#define RBA_REG_DSADC_EVFLAG_ALEV2_POS                                     RBA_REG_DSADC_UL(18)
#define RBA_REG_DSADC_EVFLAG_ALEV2_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_ALEV3 (rwh) */
#define RBA_REG_DSADC_EVFLAG_ALEV3_POS                                     RBA_REG_DSADC_UL(19)
#define RBA_REG_DSADC_EVFLAG_ALEV3_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_ALEV4 (rwh) */
#define RBA_REG_DSADC_EVFLAG_ALEV4_POS                                     RBA_REG_DSADC_UL(20)
#define RBA_REG_DSADC_EVFLAG_ALEV4_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAG_ALEV5 (rwh) */
#define RBA_REG_DSADC_EVFLAG_ALEV5_POS                                     RBA_REG_DSADC_UL(21)
#define RBA_REG_DSADC_EVFLAG_ALEV5_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_RESEC0 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_RESEC0_POS                                 RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_EVFLAGCLR_RESEC0_LEN                                 RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_RESEC1 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_RESEC1_POS                                 RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_EVFLAGCLR_RESEC1_LEN                                 RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_RESEC2 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_RESEC2_POS                                 RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_EVFLAGCLR_RESEC2_LEN                                 RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_RESEC3 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_RESEC3_POS                                 RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_EVFLAGCLR_RESEC3_LEN                                 RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_RESEC4 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_RESEC4_POS                                 RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_EVFLAGCLR_RESEC4_LEN                                 RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_RESEC5 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_RESEC5_POS                                 RBA_REG_DSADC_UL(5)
#define RBA_REG_DSADC_EVFLAGCLR_RESEC5_LEN                                 RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_ALEC0 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_ALEC0_POS                                  RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_EVFLAGCLR_ALEC0_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_ALEC1 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_ALEC1_POS                                  RBA_REG_DSADC_UL(17)
#define RBA_REG_DSADC_EVFLAGCLR_ALEC1_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_ALEC2 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_ALEC2_POS                                  RBA_REG_DSADC_UL(18)
#define RBA_REG_DSADC_EVFLAGCLR_ALEC2_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_ALEC3 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_ALEC3_POS                                  RBA_REG_DSADC_UL(19)
#define RBA_REG_DSADC_EVFLAGCLR_ALEC3_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_ALEC4 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_ALEC4_POS                                  RBA_REG_DSADC_UL(20)
#define RBA_REG_DSADC_EVFLAGCLR_ALEC4_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_EVFLAGCLR_ALEC5 (w) */
#define RBA_REG_DSADC_EVFLAGCLR_ALEC5_POS                                  RBA_REG_DSADC_UL(21)
#define RBA_REG_DSADC_EVFLAGCLR_ALEC5_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_MODCFGx_INCFGP (rw) */
#define RBA_REG_DSADC_MODCFGx_INCFGP_POS                                   RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_MODCFGx_INCFGP_LEN                                   RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_INCFGN (rw) */
#define RBA_REG_DSADC_MODCFGx_INCFGN_POS                                   RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_MODCFGx_INCFGN_LEN                                   RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_GAINSEL (rw) */
#define RBA_REG_DSADC_MODCFGx_GAINSEL_POS                                  RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_MODCFGx_GAINSEL_LEN                                  RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_MODCFGx_INSEL (rw) */
#define RBA_REG_DSADC_MODCFGx_INSEL_POS                                    RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_MODCFGx_INSEL_LEN                                    RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_INMUX (rh) */
#define RBA_REG_DSADC_MODCFGx_INMUX_POS                                    RBA_REG_DSADC_UL(10)
#define RBA_REG_DSADC_MODCFGx_INMUX_LEN                                    RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_INMODE (rw) */
#define RBA_REG_DSADC_MODCFGx_INMODE_POS                                   RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_MODCFGx_INMODE_LEN                                   RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_INMAC (rw) */
#define RBA_REG_DSADC_MODCFGx_INMAC_POS                                    RBA_REG_DSADC_UL(14)
#define RBA_REG_DSADC_MODCFGx_INMAC_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_MODCFGx_INCWC (w) */
#define RBA_REG_DSADC_MODCFGx_INCWC_POS                                    RBA_REG_DSADC_UL(15)
#define RBA_REG_DSADC_MODCFGx_INCWC_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_MODCFGx_DIVM (rw) */
#define RBA_REG_DSADC_MODCFGx_DIVM_POS                                     RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_MODCFGx_DIVM_LEN                                     RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_MODCFGx_DWC (w) */
#define RBA_REG_DSADC_MODCFGx_DWC_POS                                      RBA_REG_DSADC_UL(23)
#define RBA_REG_DSADC_MODCFGx_DWC_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_MODCFGx_CMVS (rw) */
#define RBA_REG_DSADC_MODCFGx_CMVS_POS                                     RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_MODCFGx_CMVS_LEN                                     RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_MCFG (rw) */
#define RBA_REG_DSADC_MODCFGx_MCFG_POS                                     RBA_REG_DSADC_UL(26)
#define RBA_REG_DSADC_MODCFGx_MCFG_LEN                                     RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_MODCFGx_GCEN (rw) */
#define RBA_REG_DSADC_MODCFGx_GCEN_POS                                     RBA_REG_DSADC_UL(28)
#define RBA_REG_DSADC_MODCFGx_GCEN_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_MODCFGx_APC (rw) */
#define RBA_REG_DSADC_MODCFGx_APC_POS                                      RBA_REG_DSADC_UL(29)
#define RBA_REG_DSADC_MODCFGx_APC_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_MODCFGx_MWC (w) */
#define RBA_REG_DSADC_MODCFGx_MWC_POS                                      RBA_REG_DSADC_UL(31)
#define RBA_REG_DSADC_MODCFGx_MWC_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_DICFGx_DSRC (rw) */
#define RBA_REG_DSADC_DICFGx_DSRC_POS                                      RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_DICFGx_DSRC_LEN                                      RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_DICFGx_DSWC (w) */
#define RBA_REG_DSADC_DICFGx_DSWC_POS                                      RBA_REG_DSADC_UL(7)
#define RBA_REG_DSADC_DICFGx_DSWC_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_DICFGx_ITRMODE (rw) */
#define RBA_REG_DSADC_DICFGx_ITRMODE_POS                                   RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_DICFGx_ITRMODE_LEN                                   RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_DICFGx_TSTRMODE (rw) */
#define RBA_REG_DSADC_DICFGx_TSTRMODE_POS                                  RBA_REG_DSADC_UL(10)
#define RBA_REG_DSADC_DICFGx_TSTRMODE_LEN                                  RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_DICFGx_TRSEL (rw) */
#define RBA_REG_DSADC_DICFGx_TRSEL_POS                                     RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_DICFGx_TRSEL_LEN                                     RBA_REG_DSADC_UL(3)

/* RBA_REG_DSADC_DICFGx_TRWC (w) */
#define RBA_REG_DSADC_DICFGx_TRWC_POS                                      RBA_REG_DSADC_UL(15)
#define RBA_REG_DSADC_DICFGx_TRWC_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_DICFGx_CSRC (rw) */
#define RBA_REG_DSADC_DICFGx_CSRC_POS                                      RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_DICFGx_CSRC_LEN                                      RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_DICFGx_STROBE (rw) */
#define RBA_REG_DSADC_DICFGx_STROBE_POS                                    RBA_REG_DSADC_UL(20)
#define RBA_REG_DSADC_DICFGx_STROBE_LEN                                    RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_DICFGx_SCWC (w) */
#define RBA_REG_DSADC_DICFGx_SCWC_POS                                      RBA_REG_DSADC_UL(31)
#define RBA_REG_DSADC_DICFGx_SCWC_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_FCFGMx_FIR0EN (rw) */
#define RBA_REG_DSADC_FCFGMx_FIR0EN_POS                                    RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_FCFGMx_FIR0EN_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_FCFGMx_FIR1EN (rw) */
#define RBA_REG_DSADC_FCFGMx_FIR1EN_POS                                    RBA_REG_DSADC_UL(1)
#define RBA_REG_DSADC_FCFGMx_FIR1EN_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_FCFGMx_OCEN (rw) */
#define RBA_REG_DSADC_FCFGMx_OCEN_POS                                      RBA_REG_DSADC_UL(2)
#define RBA_REG_DSADC_FCFGMx_OCEN_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_FCFGMx_DSH (rw) */
#define RBA_REG_DSADC_FCFGMx_DSH_POS                                       RBA_REG_DSADC_UL(3)
#define RBA_REG_DSADC_FCFGMx_DSH_LEN                                       RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGCx_CFMDF (rw) */
#define RBA_REG_DSADC_FCFGCx_CFMDF_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_FCFGCx_CFMDF_LEN                                     RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_FCFGCx_CFMC (rw) */
#define RBA_REG_DSADC_FCFGCx_CFMC_POS                                      RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_FCFGCx_CFMC_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGCx_CFEN (rw) */
#define RBA_REG_DSADC_FCFGCx_CFEN_POS                                      RBA_REG_DSADC_UL(10)
#define RBA_REG_DSADC_FCFGCx_CFEN_LEN                                      RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_FCFGCx_MFSC (rw) */
#define RBA_REG_DSADC_FCFGCx_MFSC_POS                                      RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_FCFGCx_MFSC_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGCx_SRGM (rw) */
#define RBA_REG_DSADC_FCFGCx_SRGM_POS                                      RBA_REG_DSADC_UL(14)
#define RBA_REG_DSADC_FCFGCx_SRGM_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGCx_CFMSV (rw) */
#define RBA_REG_DSADC_FCFGCx_CFMSV_POS                                     RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_FCFGCx_CFMSV_LEN                                     RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_FCFGCx_CFMDCNT (rh) */
#define RBA_REG_DSADC_FCFGCx_CFMDCNT_POS                                   RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_FCFGCx_CFMDCNT_LEN                                   RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_FCFGAx_CFADF (rw) */
#define RBA_REG_DSADC_FCFGAx_CFADF_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_FCFGAx_CFADF_LEN                                     RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_FCFGAx_CFAC (rw) */
#define RBA_REG_DSADC_FCFGAx_CFAC_POS                                      RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_FCFGAx_CFAC_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGAx_SRGA (rw) */
#define RBA_REG_DSADC_FCFGAx_SRGA_POS                                      RBA_REG_DSADC_UL(10)
#define RBA_REG_DSADC_FCFGAx_SRGA_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGAx_ESEL (rw) */
#define RBA_REG_DSADC_FCFGAx_ESEL_POS                                      RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_FCFGAx_ESEL_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGAx_EGT (rw) */
#define RBA_REG_DSADC_FCFGAx_EGT_POS                                       RBA_REG_DSADC_UL(14)
#define RBA_REG_DSADC_FCFGAx_EGT_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_FCFGAx_AFSC (rw) */
#define RBA_REG_DSADC_FCFGAx_AFSC_POS                                      RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_FCFGAx_AFSC_LEN                                      RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_FCFGAx_CFADCNT (rh) */
#define RBA_REG_DSADC_FCFGAx_CFADCNT_POS                                   RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_FCFGAx_CFADCNT_LEN                                   RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_IWCTRx_NVALCNT (rh) */
#define RBA_REG_DSADC_IWCTRx_NVALCNT_POS                                   RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_IWCTRx_NVALCNT_LEN                                   RBA_REG_DSADC_UL(6)

/* RBA_REG_DSADC_IWCTRx_INTEN (rh) */
#define RBA_REG_DSADC_IWCTRx_INTEN_POS                                     RBA_REG_DSADC_UL(7)
#define RBA_REG_DSADC_IWCTRx_INTEN_LEN                                     RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_IWCTRx_REPCNT (rh) */
#define RBA_REG_DSADC_IWCTRx_REPCNT_POS                                    RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_IWCTRx_REPCNT_LEN                                    RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_IWCTRx_REPVAL (rw) */
#define RBA_REG_DSADC_IWCTRx_REPVAL_POS                                    RBA_REG_DSADC_UL(12)
#define RBA_REG_DSADC_IWCTRx_REPVAL_LEN                                    RBA_REG_DSADC_UL(4)

/* RBA_REG_DSADC_IWCTRx_NVALDIS (rw) */
#define RBA_REG_DSADC_IWCTRx_NVALDIS_POS                                   RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_IWCTRx_NVALDIS_LEN                                   RBA_REG_DSADC_UL(6)

/* RBA_REG_DSADC_IWCTRx_IWS (rw) */
#define RBA_REG_DSADC_IWCTRx_IWS_POS                                       RBA_REG_DSADC_UL(23)
#define RBA_REG_DSADC_IWCTRx_IWS_LEN                                       RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_IWCTRx_NVALINT (rw) */
#define RBA_REG_DSADC_IWCTRx_NVALINT_POS                                   RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_IWCTRx_NVALINT_LEN                                   RBA_REG_DSADC_UL(6)

/* RBA_REG_DSADC_BOUNDSELx_BOUNDARYL (rw) */
#define RBA_REG_DSADC_BOUNDSELx_BOUNDARYL_POS                              RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_BOUNDSELx_BOUNDARYL_LEN                              RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_BOUNDSELx_BOUNDARYU (rw) */
#define RBA_REG_DSADC_BOUNDSELx_BOUNDARYU_POS                              RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_BOUNDSELx_BOUNDARYU_LEN                              RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_RESMx_RESULT (rh) */
#define RBA_REG_DSADC_RESMx_RESULT_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_RESMx_RESULT_LEN                                     RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_OFFMx_OFFSET (rw) */
#define RBA_REG_DSADC_OFFMx_OFFSET_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_OFFMx_OFFSET_LEN                                     RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_RESAx_RESULT (rh) */
#define RBA_REG_DSADC_RESAx_RESULT_POS                                     RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_RESAx_RESULT_LEN                                     RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_TSTMPx_RESULT (rh) */
#define RBA_REG_DSADC_TSTMPx_RESULT_POS                                    RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_TSTMPx_RESULT_LEN                                    RBA_REG_DSADC_UL(16)

/* RBA_REG_DSADC_TSTMPx_CFMDCNT (rh) */
#define RBA_REG_DSADC_TSTMPx_CFMDCNT_POS                                   RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_TSTMPx_CFMDCNT_LEN                                   RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_TSTMPx_NVALCNT (rh) */
#define RBA_REG_DSADC_TSTMPx_NVALCNT_POS                                   RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_TSTMPx_NVALCNT_LEN                                   RBA_REG_DSADC_UL(6)

/* RBA_REG_DSADC_CGSYNCx_SDCOUNT (rh) */
#define RBA_REG_DSADC_CGSYNCx_SDCOUNT_POS                                  RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_CGSYNCx_SDCOUNT_LEN                                  RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_CGSYNCx_SDCAP (rh) */
#define RBA_REG_DSADC_CGSYNCx_SDCAP_POS                                    RBA_REG_DSADC_UL(8)
#define RBA_REG_DSADC_CGSYNCx_SDCAP_LEN                                    RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_CGSYNCx_SDPOS (rw) */
#define RBA_REG_DSADC_CGSYNCx_SDPOS_POS                                    RBA_REG_DSADC_UL(16)
#define RBA_REG_DSADC_CGSYNCx_SDPOS_LEN                                    RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_CGSYNCx_SDNEG (rw) */
#define RBA_REG_DSADC_CGSYNCx_SDNEG_POS                                    RBA_REG_DSADC_UL(24)
#define RBA_REG_DSADC_CGSYNCx_SDNEG_LEN                                    RBA_REG_DSADC_UL(8)

/* RBA_REG_DSADC_RECTCFGx_RFEN (rw) */
#define RBA_REG_DSADC_RECTCFGx_RFEN_POS                                    RBA_REG_DSADC_UL(0)
#define RBA_REG_DSADC_RECTCFGx_RFEN_LEN                                    RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_RECTCFGx_SSRC (rw) */
#define RBA_REG_DSADC_RECTCFGx_SSRC_POS                                    RBA_REG_DSADC_UL(4)
#define RBA_REG_DSADC_RECTCFGx_SSRC_LEN                                    RBA_REG_DSADC_UL(2)

/* RBA_REG_DSADC_RECTCFGx_SDCVAL (rh) */
#define RBA_REG_DSADC_RECTCFGx_SDCVAL_POS                                  RBA_REG_DSADC_UL(15)
#define RBA_REG_DSADC_RECTCFGx_SDCVAL_LEN                                  RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_RECTCFGx_SGNCS (rh) */
#define RBA_REG_DSADC_RECTCFGx_SGNCS_POS                                   RBA_REG_DSADC_UL(30)
#define RBA_REG_DSADC_RECTCFGx_SGNCS_LEN                                   RBA_REG_DSADC_UL(1)

/* RBA_REG_DSADC_RECTCFGx_SGND (rh) */
#define RBA_REG_DSADC_RECTCFGx_SGND_POS                                    RBA_REG_DSADC_UL(31)
#define RBA_REG_DSADC_RECTCFGx_SGND_LEN                                    RBA_REG_DSADC_UL(1)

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
